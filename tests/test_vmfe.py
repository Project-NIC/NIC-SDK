"""NIC-SDK — VMFE held to the readers. Its engine out of the page, run by Node: the raw CSV the same
bytes as muf2csv's, the physical one and the SQLite files the Python reader's values to the last
digit, a missing value empty; a file with its head lost read through the mirror, a damaged one
counted; an MLF file's parts the Python reader's. The page's words complete in its five languages.
With clang and WASI's libc its C built again does the same; with Playwright the page itself goes
through its keys in Chromium. Needs a C compiler and Node."""
import json, math, os, re, shutil, sqlite3, struct, subprocess, sys, tempfile
from decimal import Decimal
from fractions import Fraction

here = os.path.dirname(os.path.abspath(__file__))
root = os.path.join(here, "..")
sys.path.insert(0, os.path.join(root, "tools"))
import mlf, muf, mufwrite  # noqa: E401, E402

page = os.path.join(root, "vmfe", "vmfe.html")
runner = os.path.join(here, "vmfe_engine.mjs")
tmp = tempfile.mkdtemp()
fails = 0


def check(c, what):
    global fails
    if not c:
        fails += 1
        print("FAIL", what)


def at(*names):
    return os.path.join(tmp, *names)


def run(cmd, **more):
    return subprocess.run(cmd, check=True, capture_output=True, text=True, **more).stdout


def load(*names):
    return json.load(open(at(*names)))


def put(name, data):
    with open(at(name), "wb") as out:
        out.write(data)


def build(out, *sources):
    run(["cc", "-std=c11", "-O2", "-o", at(out)] + [os.path.join(root, s) for s in sources] +
        ["-I" + os.path.join(root, d) for d in ("muf", "mlf", "nrc")] + ["-lm"])


# ---------------------------------------------------------------- the files the engine is tried on
build("muf2csv", "tools/muf2csv.c", "muf/muf_read.c")
build("write_sample", "tests/write_sample.c", "muf/muf.c")
build("write_mlf", "tests/write_mlf_sample.c", "mlf/mlf.c", "nrc/nrc.c")
run([at("write_sample"), at("plain.muf")])
run([at("write_sample"), at("room.muf"), "8000"])
run([at("write_mlf"), at("plain.mlf")])
plain = open(at("plain.muf"), "rb").read()
heads = plain[22]
bad = bytearray(plain)
for block in (40, 41, 900):
    bad[block * 512 + 100] ^= 255
put("bad.muf", bad)
lost = bytearray(open(at("room.muf"), "rb").read())
lost[:512 * heads] = bytes(512 * heads)
put("lost.muf", lost)
box = open(at("plain.mlf"), "rb").read()
entries = mlf.Reader(box).entries
put("lost.mlf", bytes(512) + box[512:])
put("bad.mlf", box[:entries[1][1] + 40] + b"\x55" * 60 + box[entries[1][1] + 100:])

# every type with a value missing, a scale below zero, one added, a unit to be quoted, float; a
# value of five parts; the irregular stream's time in its T_STEP
MISSING = {"b": -2 ** 7, "h": -2 ** 15, "i": -2 ** 31, "B": 2 ** 8 - 1, "H": 2 ** 16 - 1,
           "I": 2 ** 32 - 1, "f": math.nan}
TYPES = [("b", 0, 1, 0), ("B", -1, 5, 0), ("h", -3, -7, 0), ("H", -2, 1, -4000), ("i", -6, 15625, 0),
         ("I", 0, 1, 0), ("f", 0, 1, 0)]                    # the type, 10^x, times, add


def group(stream, first, type_, exp10, mantissa, add, name, unit):
    return dict(stream=stream, first=first, count=1, type=type_, exp10=exp10, mantissa=mantissa,
                add=add, name=name, unit=unit)


groups = [group(0x10, i, *t, f"V_{t[0]}_{i}", 'a,"b"' if i == 2 else "V") for i, t in enumerate(TYPES)]
groups += [dict(group(0x12, 0, "h", -1, 1, 0, "FIVE", "V"), count=5),
           group(0x13, 0, "I", 0, 1, 0, "T_STEP", ""), group(0x13, 1, "B", 0, 1, 0, "EVENT", "")]
layout = "<" + "".join(t for t, *_ in TYPES)
size = struct.calcsize(layout)
blocks = []
head = dict(letter="X", session=1, unit=2, chip=3, fw=(1, 2, 3), time_source=0, start_us=0, tz_q=0,
            name="types")
w = mufwrite.Writer(blocks.append, head, [(0x10, 100000, 480 // size, size, 0), (0x12, 1000, 48, 10, 0),
                                          (0x13, 0, 96, 5, 1)], groups)
for n in range(300):
    row = [n % 100 - 50, n % 200, 37 * n - 5000, 100 * n, 1000003 * n - 10 ** 8, 4000000 * n, n / 7]
    w.step(0, struct.pack(layout, *[MISSING[TYPES[k][0]] if (n + k) % 11 == 0 else v
                                    for k, v in enumerate(row)]))
    if n in (17, 200):
        w.step(2, struct.pack("<IB", n, n & 7))
    if n % 100 == 0:
        w.step(1, struct.pack("<5h", *range(n, n + 5)))
w.end(16)
put("types.muf", b"".join(bytes(b) for b in blocks))


# -------------------------------------------------------------------------- MUF against the readers
def cells(stream, values):
    """a step's cells as the page is to write them: exact decimals by the scale, a missing one empty"""
    out, i = [], 0
    for g in stream["groups"]:
        for v in values[i:i + g["count"]]:
            if v != v or v == MISSING[g["type"]]:
                out.append("")
            elif g["type"] == "f":
                out.append(v)
            else:
                exact = Decimal((v + g["add"]) * g["mantissa"]).scaleb(g["exp10"])
                out.append(f"{exact:.{max(0, -g['exp10'])}f}")
        i += g["count"]
    return out


def same(cell, want):
    if isinstance(want, float):
        return struct.pack("<f", float(cell)) == struct.pack("<f", want)
    return cell == want or (bool(cell and want) and Decimal(cell) == Decimal(want) == 0)     # −0.00


def held(page, name, reference):
    """the engine's files of one record against muf2csv and the Python reader"""
    out = name + ".out"
    shutil.rmtree(at(out), True)
    run(["node", runner, page, at(name), at(out)])
    f = muf.read(at(reference))
    theirs = at(reference + ".csv")
    os.makedirs(theirs, exist_ok=True)
    run([at("muf2csv"), at(reference), theirs])
    fast = next(s["rate_mhz"] for s in f["streams"] if s["kind"] == 0x10)
    look = load(out, "look.json")
    check([s["kind"] for s in look["streams"]] == [s["kind"] for s in f["streams"]] and
          all(look[k] == f[k] for k in ("session", "name", "table")), name + ": the head and the table")
    dbs = {w: sqlite3.connect(at(out, w + ".db")) for w in ("raw", "physical")}
    for word, db in dbs.items():
        check(db.execute("pragma integrity_check").fetchall() == [("ok",)], f"{name}: {word}.db sound")
    for s in f["streams"]:
        kind, rows = s["kind"], sorted(f["steps"][s["kind"]])
        if not s["groups"]:
            continue
        what = f"{name}, stream 0x{kind:02X}: "
        ours, c = (open(os.path.join(d, n % kind), newline="").read()
                   for d, n in ((at(out), "raw_%02X.csv"), (theirs, "stream_%02X.csv")))
        if any(g["type"] in "efd" for g in s["groups"]):    # muf2csv gives a float all of its 17 digits
            ours, c = ([[repr(float(x)) for x in ln.split(",")] for ln in t.split("\r\n")[1:-1]]
                       for t in (ours, c))
        check(ours == c, what + "muf2csv's bytes")
        lines = open(at(out, f"physical_{kind:02X}.csv"), newline="").read().split("\r\n")
        check(len(lines) == len(rows) + 2 and lines[-1] == "", what + "a line a step")
        names = [g["name"] + (f"_{k}" if g["count"] > 1 else "")
                 for g in s["groups"] for k in range(g["count"])]
        clock = names.index("T_STEP") if "T_STEP" in names and not s["rate_mhz"] else None
        rate = fast if clock is not None else s["rate_mhz"]
        got = {word: iter(db.execute(f"select * from stream_{kind:02X} order by rowid"))
               for word, db in dbs.items()}
        good = {"csv": True, "raw": True, "physical": True}
        for line, (step, values) in zip(lines[1:], rows):
            want = cells(s, values)
            when = values[clock] if clock is not None else step
            time = Fraction(when * 1000, rate) if rate else step
            first, *cell = line.split(",")
            good["csv"] &= len(cell) == len(want) and Fraction(first) == time and all(map(same, cell, want))
            head = [step, float(time)] if rate else [step]
            raw, real = list(next(got["raw"])), list(next(got["physical"]))
            good["raw"] &= raw[:len(head)] == head and \
                all(a == b or (a is None and b != b) for a, b in zip(raw[len(head):], values))
            good["physical"] &= real[:len(head)] == head and len(real) == len(head) + len(want) and \
                all(a is None if b == "" else same(str(a), b) if isinstance(b, float) else a == float(b)
                    for a, b in zip(real[len(head):], want))
        for word, ok in good.items():
            check(ok, what + word)
        check(all(next(i, None) is None for i in got.values()), what + "no row more")
    return look, f


def drawn(out, f):
    """the graph's 800 columns against the lowest and the highest the Python reader reads"""
    s = f["streams"][0]
    g, rows = s["groups"][0], f["steps"][s["kind"]]
    n, wave = rows[-1][0] + 1, load(out, "wave.json")
    want = [[[None] * 800, [None] * 800] for _ in range(min(3, g["count"]))]
    for step, values in rows:
        c = step * 800 // n
        for k, pair in enumerate(want):
            v = (values[k] + g["add"]) * g["mantissa"] * 10.0 ** g["exp10"]
            pair[0][c] = v if pair[0][c] is None else min(pair[0][c], v)
            pair[1][c] = v if pair[1][c] is None else max(pair[1][c], v)
    near = all((a is None) == (b is None) and (a is None or abs(a - b) <= 1e-9) for x, y in
               zip(wave["together"], want) for p, q in zip(x, y) for a, b in zip(p, q))
    return near and wave["together"] == wave["single"]


def everything(page, word):
    look, f = held(page, "plain.muf", "plain.muf")
    check(drawn("plain.muf.out", f), word + ": the graph's columns")
    check(not look["mirror"], word + ": the head itself read")
    held(page, "bad.muf", "bad.muf")
    held(page, "types.muf", "types.muf")
    look, _ = held(page, "lost.muf", "plain.muf")
    check(look["mirror"], word + ": the head lost, its mirror read")
    c = {n: load(n + ".muf.out", "check.json") for n in ("plain", "bad", "lost")}
    total = len(plain) // 512
    check(c["plain"] == dict(done=True, all=total, whole=total - heads, damaged=0, lost=0, twin=0, empty=0,
                             closed=True, own=True), word + ": the check of a whole file")
    check(c["bad"]["damaged"] == 3 and c["bad"]["whole"] == total - heads - 3,
          word + ": three damaged blocks found")
    check(c["lost"]["own"] is False and c["lost"]["twin"] == heads, word + ": the lost head reported")
    for name in ("plain.mlf", "lost.mlf", "bad.mlf"):
        run(["node", runner, page, at(name), at(name + ".out")])
        look, parts = load(name + ".out", "look.json"), load(name + ".out", "parts.json")
        r = mlf.Reader(open(at(name), "rb").read())
        check([[e["second"], e["offset"], e["length"], e["type"]] for e in look["list"]] ==
              [list(e) for e in r.entries], f"{word}, {name}: the parts listed")
        check(look["mirror"] == (name == "lost.mlf"), f"{word}, {name}: its header or the mirror")
        whole = 0
        for i, p in enumerate(parts):
            try:
                t, obj = r.object(i)
            except ValueError:
                check(p["type"] == 0 and not os.path.exists(at(name + ".out", f"part_{i}.bin")),
                      f"{word}, {name}: part {i} damaged")
                continue
            whole += 1
            if t == mlf.CFG:
                body, ends = mlf.sections_bytes(obj["sections"]), [obj["from"]] * 2
            else:
                body, ends = obj["body"], [obj["first"], obj["last"]]
                check(p["codec"] == obj["codec"], f"{word}, {name}: part {i}'s codec")
            check(p["type"] == t and [p["first"], p["last"]] == ends and
                  open(at(name + ".out", f"part_{i}.bin"), "rb").read() == body, f"{word}, {name}: part {i}")
        c = load(name + ".out", "check.json")
        check(c == {"done": True, "all": len(parts), "whole": whole, "damaged": len(parts) - whole,
                    "own": name != "lost.mlf"}, f"{word}, {name}: the check")
        check(whole == len(parts) - (name == "bad.mlf"), f"{word}, {name}: the damaged part")


everything(page, "the page")
print("  the engine: MUF against muf2csv and muf.py, MLF against mlf.py")

# ----------------------------------------------------------------------------------- the page's words
p = json.loads(run(["node", runner, page]))
words, code = p["words"], p["code"]
for key, own in words.items():
    marks = sorted(re.findall(r"\{\d\}", key))
    check(len(own) == 4 and all(s.strip() and sorted(re.findall(r"\{\d\}", s)) == marks for s in own),
          f"the words of “{key}”")
    check(f"'{key}'" in code or f" {key}:" in code, f"“{key}” used by the page")
used = set(re.findall(r"\bt\('([^']+)'", code)) | set(re.findall(r"\['([A-Z][^']+)',", code)) | \
    set(re.findall(r"^  (\w+): (?:byName|null|\(a, b\))", code, re.M))
check(not used - set(words), f"translated: {sorted(used - set(words))}")
check(all(len(k.split(" ")) == 12 and max(map(len, k.split(" "))) <= 8 for k in p["keys"].values()) and
      len(p["keys"]) == 5, "the keys' labels")
print(f"  {len(words)} texts in {len(p['keys'])} languages")

# ------------------------------------------------------------------------------ its C, built again
try:
    shutil.copy(page, at("again.html"))
    said = run(["sh", os.path.join(root, "vmfe", "build.sh")], env={**os.environ, "PAGE": at("again.html")})
except subprocess.CalledProcessError:
    print("  the page's C not built again: that takes clang with WASI's libc")
else:
    everything(at("again.html"), "built again")
    print("  built again, the same:", said.strip())

# ------------------------------------------------------------------------- the page itself, in Chromium
said = run(["node", os.path.join(here, "vmfe_page.js"), page, tmp])
check("FAIL" not in said, "the page in Chromium")
print(said.rstrip())

shutil.rmtree(tmp)
print("all good" if not fails else f"{fails} failed")
sys.exit(1 if fails else 0)
