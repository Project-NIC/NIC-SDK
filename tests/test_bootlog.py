#!/usr/bin/env python3
"""NIC-SDK — the boot log, the twins held to each other: python3 tests/test_bootlog.py
BOOTLOG.md's byte table counted on to its 64 B; records — the page's own, the widest, a new one
and five hundred drawn at random — packed by the Python, read and packed again by the C the same
byte for byte; their lines by the C and by the Python the same byte for byte, with a unit's names
and with none; the page's examples the lines the code writes; a record with a bit turned passed
over by both; a line refused by every room too small for it."""
import os, random, re, subprocess, sys, tempfile
here = os.path.dirname(os.path.abspath(__file__))
root = os.path.join(here, "..")
sys.path.insert(0, os.path.join(root, "tools"))
import bootlog

tmp = tempfile.mkdtemp()
fails = []

NAMES = dict(reset=["pin", "watchdog", "soft", "lockup"] + [""] * 12,
             pmic=["ship", "watchdog", "hot", "low"] + [""] * 4,
             step=["clock", "power", "settings", "card", "fs", "sensor", "radio", "usb"]
             + [""] * 4,
             fatal=["cpu_exception", "spurious_irq", "stack_chk_fail", "kernel_oops",
                    "kernel_panic"],
             own=["state", ""], own_word=[["off", "idle", "recording"], []])


def check(what, good):
    if not good:
        fails.append(what)
    print(("ok    " if good else "FAIL  ") + what)


def c_list(name, words):
    return "static const char *const %s[] = { %s };\n" % (name,
                                                         ", ".join('"%s"' % w for w in words))


def names_h():
    n = NAMES
    return (c_list("t_reset", n["reset"]) + c_list("t_pmic", n["pmic"])
            + c_list("t_step", n["step"]) + c_list("t_fatal", n["fatal"])
            + c_list("t_own0", n["own_word"][0])
            + "static const struct bootlog_names test_names = {\n"
              "\tt_reset, t_pmic, t_step, t_fatal, %d,\n"
              '\t{ "%s", "%s" }, { t_own0, NULL }, { %d, 0 } };\n'
            % (len(n["fatal"]), n["own"][0], n["own"][1], len(n["own_word"][0])))


def host(mode, data=b""):
    return subprocess.run([os.path.join(tmp, "host"), mode], input=data, stdout=subprocess.PIPE,
                          check=True).stdout


def page_examples(page):
    """The page's blocks marked `log`: a line of BOOT.LOG broken at its spaces to fit the page,
    an empty line between two."""
    out = []
    for block in re.findall(r"```log\n(.*?)```", page, re.S):
        out += [" ".join(p.split()) + "\n" for p in block.split("\n\n") if p.strip()]
    return out


# the page's two examples, as records
def example(number, **over):
    b = bootlog.new(number, 0)
    b.update(pmic=1, fw=(1, 4, 2), commit=0x1A2B3C4D, confirmed=True, utc=1805016067, cell_mv=3920,
             temp_c=21, took_10ms=65, end=bootlog.END.index("switch"), own=(2, 0xFF), ran_s=2210,
             step=[bootlog.step(0, ms) for ms in (3, 12, 2, 180, 95, 4, 22)]
             + [bootlog.step(bootlog.NOT_REACHED, 0)] * 5)
    b.update(over)
    return b


first = example(412)
second = example(413, reset=0b10, pmic=0xFF, utc=0, cell_mv=3310, temp_c=-4, took_10ms=0, err=5,
                 end=bootlog.END.index("fault"), fatal=2, pc=0x0001A2F4, own=(1, 0xFF), ran_s=95,
                 step=[bootlog.step(0, 3), bootlog.step(0, 12), bootlog.step(0, 2),
                       bootlog.step(bootlog.ERROR, 180), bootlog.step(0, 95),
                       bootlog.step(bootlog.ABSENT, 4), bootlog.step(bootlog.TIMEOUT, 9000)]
                 + [bootlog.step(bootlog.NOT_REACHED, 0)] * 5)
widest = dict(number=0xFFFFFFFF, reset=0xFFFF, pmic=0xFE, end=15, confirmed=True, first_run=True,
              fw=(255, 255, 255), err=255, commit=0xFFFFFFFF, utc=0xFFFFFFFF, cell_mv=0xFFFF,
              temp_c=-127, fatal=0xFE, step=[bootlog.step(6, 9999)] * 12, took_10ms=0xFFFF,
              own=(0xFE, 0xFE), pc=0xFFFFFFFF, ran_s=0xFFFFFFFE)

rnd = random.Random(20261209)


def drawn(number):
    pick = lambda *v: rnd.choice(v)
    return dict(number=number, reset=pick(0, 1, 2, 0x8001, rnd.getrandbits(16)),
                pmic=pick(0, 1, 0xFF, rnd.getrandbits(8)), end=rnd.randrange(16),
                confirmed=pick(True, False), first_run=pick(True, False),
                fw=tuple(rnd.randrange(256) for _ in range(3)), err=pick(0, 5, rnd.randrange(256)),
                commit=pick(0, rnd.getrandbits(32)), utc=pick(0, rnd.getrandbits(32), 951782400,
                                                              4107542399),
                cell_mv=pick(0, rnd.getrandbits(16)), temp_c=rnd.randrange(-128, 128),
                fatal=pick(0xFF, rnd.randrange(8)),
                step=[bootlog.step(rnd.randrange(8), pick(0, 7, 8190, 8191, rnd.getrandbits(13)))
                      for _ in range(12)],
                took_10ms=pick(0, 0xFFFF, rnd.getrandbits(16)),
                own=(pick(0xFF, rnd.randrange(5)), pick(0xFF, rnd.randrange(256))),
                pc=pick(0, rnd.getrandbits(32)), ran_s=pick(0xFFFFFFFF, rnd.getrandbits(32)))


page = open(os.path.join(root, "BOOTLOG.md"), encoding="utf-8").read()
table = page[page.index("## The record"):page.index("**A step's word")]
at = 0
for a, b in re.findall(r"^\| (\d+)(?:–(\d+))? \|", table, re.M):
    at = int(b or a) + 1 if int(a) == at else -1000
check("BOOTLOG.md: the record's table counts on to %d B" % bootlog.BYTES, at == bootlog.BYTES)

open(os.path.join(tmp, "names.h"), "w").write(names_h())
subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic", "-I", tmp,
                "-I", os.path.join(root, "bootlog"), os.path.join(here, "bootlog_host.c"),
                os.path.join(root, "bootlog", "bootlog.c"), "-o", os.path.join(tmp, "host")],
               check=True)

records = [first, second, widest, bootlog.new(1, 0)] + [drawn(500 + i) for i in range(500)]
raw = b"".join(bootlog.pack(b) for b in records)
check("a record is %d B" % bootlog.BYTES, len(raw) == bootlog.BYTES * len(records))
check("the Python reads what it packed", [bootlog.unpack(raw[i:i + 64]) for i in
                                          range(0, len(raw), 64)] == records)
check("the C reads and packs %d records the same bytes" % len(records), host("repack", raw) == raw)
check("a new record the same bytes", host("new") == bootlog.pack(bootlog.new(1, 0)))

py = "".join(bootlog.line(b, NAMES, running=b is records[-1]) for b in records)
check("the lines with a unit's names the same bytes", host("lines", raw).decode() == py)
py = "".join(bootlog.line(b, None, running=b is records[-1]) for b in records)
check("the lines with no names the same bytes", host("plain", raw).decode() == py)

turned = bytearray(raw[:64 * 3])
turned[64 + 20] ^= 0x04
check("a record with a bit turned passed over by both",
      bootlog.unpack(bytes(turned[64:128])) is None
      and host("lines", bytes(turned)).decode()
      == bootlog.line(first, NAMES) + bootlog.line(widest, NAMES, running=True))

examples = page_examples(page)
check("BOOTLOG.md's two examples are the lines the code writes",
      examples == [bootlog.line(first, NAMES), bootlog.line(second, NAMES)])
check("a line refused by every room too small for it",
      int(host("cap", raw)) == len(bootlog.line(first, NAMES)))
longest = max(len(bootlog.line(widest, n)) for n in (NAMES, None))
check("the widest line, %d B, within the page's 640" % longest, longest <= 640)

shuffled = [raw[i:i + 64] for i in range(0, 64 * 3, 64)] + [bytes(turned[64:128])]
rnd.shuffle(shuffled)
check("BOOT.LOG whole: oldest first, the newest one's run not over",
      bootlog.text(shuffled, NAMES) == bootlog.line(first, NAMES) + bootlog.line(second, NAMES)
      + bootlog.line(widest, NAMES, running=True))
check("the ring: a start's place its number modulo %d" % bootlog.KEPT,
      [bootlog.slot(n) for n in (1, 63, 64, 65, 412)] == [1, 63, 0, 1, 28])

print("\n%d failed" % len(fails) if fails else "\nall good")
sys.exit(1 if fails else 0)
