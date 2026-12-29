"""NIC-SDK — muf_view.c held to the readers: built for WebAssembly and run by Node, and built for
the host, the same groups and the same bytes; each column the lowest and the highest of the steps
that the Python reader reads in it; a short window read through the index, not the whole file.
Needs a C compiler, clang with WASI's libc (`--sysroot=/usr`, Debian's wasi-libc and
libclang-rt-dev-wasm32) and Node."""
import math, os, re, struct, subprocess, sys, tempfile

here = os.path.dirname(os.path.abspath(__file__))
root = os.path.join(here, "..")
sdk = os.environ.get("NIC_SDK") or (root if os.path.exists(os.path.join(root, "muf", "muf_read.c"))
                                    else os.path.join(root, "..", "..", "..", "NIC-SDK"))
sys.path.insert(0, os.path.join(sdk, "tools"))
import muf  # noqa: E402

tmp = tempfile.mkdtemp()
fails = 0


def check(c, what):
    global fails
    if not c:
        fails += 1
        print("FAIL", what)


def run(cmd):
    return subprocess.run(cmd, check=True, capture_output=True, text=True).stdout


# the sample: SDK's own, 60 s at 1 kHz, written as it is and in a room with the head mirrored
writer = os.path.join(tmp, "write_sample")
run(["cc", "-std=c11", "-O2", "-o", writer, os.path.join(sdk, "tests", "write_sample.c"),
     os.path.join(sdk, "muf", "muf.c")])
plain, roomy = os.path.join(tmp, "plain.muf"), os.path.join(tmp, "room.muf")
run([writer, plain])
run([writer, roomy, "8000"])

src = [os.path.join(root, "muf", "muf_view.c"), os.path.join(sdk, "muf", "muf_read.c")]
inc = ["-I" + os.path.join(sdk, "muf")]
host = os.path.join(tmp, "view_host")
run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-O2", "-o", host,
     os.path.join(here, "view_host.c")] + src + inc + ["-lm"])
wasm = os.path.join(tmp, "muf_view.wasm")
names = sorted(set(re.findall(r"\b(view_\w+)\(", open(src[0].replace(".c", ".h")).read())) - {"view_read"})
run(["clang", "--target=wasm32-wasi", "--sysroot=/usr", "-std=c11", "-Wall", "-Wextra", "-Werror",
     "-O2", "-nostartfiles", "-Wl,--no-entry", "-Wl,--allow-undefined", "-o", wasm] + src + inc +
    ["-Wl,--export=" + n for n in names])
node = ["node", os.path.join(root, "tools", "muf_view.mjs"), wasm]
print(f"  muf_view.wasm {os.path.getsize(wasm)} B")

listing = run([host, plain])
check(listing == run(node + [plain]), "the groups listed alike by the host and the browser's build")
check(listing == run([host, roomy]), "the record in a room read as the plain one")
heads = int(listing.split()[1])
check(heads == open(plain, "rb").read(512)[22], "the head's blocks as the head says")

f = muf.read(plain)
groups = [(p[1], int(p[-4]), int(p[-3], 16), float(p[-2]), int(p[-1]))   # name, count, kind, rate, steps
          for p in (ln.split() for ln in listing.splitlines()[1:])]
for name, _, kind, _, n in groups:
    if kind != 0x06:
        rows = f["steps"][kind]
        check(n == (rows[-1][0] + 1 if rows else 0), f"{name}: {n} steps, as the Python reader's")


def brute(g, k, frm, to, cols):
    """the columns' lowest and highest from the Python reader's steps"""
    name, _, kind, _, _ = groups[g]
    stream = next(s for s in f["streams"] if s["kind"] == kind)
    lo, hi, n = [math.nan] * cols, [math.nan] * cols, 0
    for step, values in f["steps"][kind]:
        if frm <= step < to:
            v = muf.physical(stream, values)[name]
            v = v[k] if isinstance(v, list) else v
            c = (step - frm) * cols // (to - frm)
            lo[c] = v if math.isnan(lo[c]) else min(lo[c], v)
            hi[c] = v if math.isnan(hi[c]) else max(hi[c], v)
            n += 1
    return lo, hi, n


def same(a, b):
    return all((math.isnan(x) and math.isnan(y)) or abs(x - y) <= 1e-12 * max(1.0, abs(y))
               for x, y in zip(a, b))


fast = max(range(len(groups)), key=lambda g: groups[g][3])
slow = min((g for g in range(len(groups)) if groups[g][3] > 0), key=lambda g: groups[g][3])
total = os.path.getsize(plain) // 512
steps = len(f["steps"][groups[fast][2]])
windows = [(fast, 0, 0, steps, 800, "the whole fast stream, 800 columns"),
           (fast, groups[fast][1] - 1, 30000, 31000, 800, "a second of it, fewer steps than columns"),
           (fast, 0, 45000, 45010, 100, "ten steps, the columns between them empty"),
           (slow, 0, 0, 10 ** 6, 300, "the slowest stream, past its end")]
for g, k, frm, to, cols, what in windows:
    out_h, out_w, out_r = (os.path.join(tmp, n) for n in ("h", "w", "r"))
    said = run([host, plain, out_h, str(g), str(k), str(frm), str(to), str(cols)])
    check(said == run(node + [plain, out_w, str(g), str(k), str(frm), str(to), str(cols)]),
          what + ": the browser's build said the same")
    raw = open(out_h, "rb").read()
    check(raw == open(out_w, "rb").read(), what + ": the same bytes from the browser's build")
    run([host, roomy, out_r, str(g), str(k), str(frm), str(to), str(cols)])
    check(raw == open(out_r, "rb").read(), what + ": the same from the record in a room")
    vals = struct.unpack(f"<{2 * cols}d", raw)
    lo, hi, n = brute(g, k, frm, to, cols)
    drawn, read = (int(x) for x in said.split()[1::2])
    check(drawn == n and drawn > 0, f"{what}: {drawn} steps drawn, {n} read by the Python reader")
    check(same(vals[:cols], lo) and same(vals[cols:], hi), what + ": each column's lowest and highest")
    print(f"  {what}: {drawn} steps, {read} blocks read of {total}")
    if to - frm <= 1000:
        check(read < total // 10, what + ": read through the index, not from the start")

# a value missing (MUF.md §6): its column empty, not a line drawn down to the least number
import mufwrite  # noqa: E402

gaps, blocks = os.path.join(tmp, "gaps.muf"), []
least = {"h": -2 ** 15, "H": 2 ** 16 - 1, "f": math.nan}
w = mufwrite.Writer(blocks.append, dict(letter="X", session=1, unit=1, chip=0, fw=(0, 0, 0), time_source=0,
                                        start_us=0, tz_q=0, name="gaps"), [(0x10, 100000, 60, 8, 0)],
                    [dict(stream=0x10, first=i, count=1, type=t, exp10=-1, mantissa=1, name=t, unit="V")
                     for i, t in enumerate(least)])
for n in range(300):
    w.step(0, struct.pack("<hHf", *[least[t] if (n + i) % 7 == 0 else n for i, t in enumerate(least)]))
w.end(16)
open(gaps, "wb").write(b"".join(bytes(b) for b in blocks))
for g, t in enumerate(least):
    out = os.path.join(tmp, "gap")
    run(node + [gaps, out, str(g), "0", "0", "300", "300"])
    vals = struct.unpack("<600d", open(out, "rb").read())
    want = [math.nan if (n + g) % 7 == 0 else n * 0.1 for n in range(300)]
    check(same(vals[:300], want) and same(vals[300:], want), f"type {t}: a missing value's column empty")

print("all good" if not fails else f"{fails} failed")
sys.exit(1 if fails else 0)
