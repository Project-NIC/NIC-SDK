#!/usr/bin/env python3
"""NIC-SDK — the boot log in Python (BOOTLOG.md), the twin of bootlog/bootlog.c, the same bytes:
a start's record of 64 B packed and read, and the line of text it makes in BOOT.LOG.
    python3 tools/bootlog.py records.bin      the records as a unit gave them, as text
A record is a dict of bootlog.c's fields; a unit's names a dict of lists — reset (16), pmic (8),
step (12), fatal, own (2 keys), own_word (2 lists) — any of them missing or empty."""
import datetime, struct, sys, zlib

BYTES, KEPT, STEPS, MS_MAX, NO_TEMP = 64, 64, 12, 8191, -128
GOOD, ABSENT, WRONG, TIMEOUT, ERROR, NOT_REACHED = 0, 1, 2, 3, 4, 7
RESULT = ["", "absent", "wrong", "timeout", "error", "r5", "r6"]
END = ["unknown", "fault", "watchdog", "assert", "restart", "switch", "command", "cell", "alone",
       "not_on"]
_PACK = "<IHBB3sBIIHbB12HH2sII"


def step(result, ms):
    """A step's word: its result and its time, which stops at MS_MAX."""
    return (result & 7) << 13 | min(ms, MS_MAX)


def new(number, reset):
    """A new record: every step not reached, nothing known, no end."""
    return dict(number=number, reset=reset, pmic=0xFF, end=0, confirmed=False, first_run=False,
                fw=(0, 0, 0), err=0, commit=0, utc=0, cell_mv=0, temp_c=NO_TEMP, fatal=0xFF,
                step=[step(NOT_REACHED, 0)] * STEPS, took_10ms=0, own=(0xFF, 0xFF), pc=0,
                ran_s=0xFFFFFFFF)


def pack(b):
    flags = (b["end"] & 0x0F) | (0x10 if b["confirmed"] else 0) | (0x20 if b["first_run"] else 0)
    body = struct.pack(_PACK, b["number"], b["reset"], b["pmic"], flags, bytes(b["fw"]), b["err"],
                       b["commit"], b["utc"], b["cell_mv"], b["temp_c"], b["fatal"], *b["step"],
                       b["took_10ms"], bytes(b["own"]), b["pc"], b["ran_s"])
    return body + struct.pack("<I", zlib.crc32(body))


def unpack(raw):
    """The record, or None when its CRC fails."""
    if len(raw) != BYTES or zlib.crc32(raw[:60]) != struct.unpack_from("<I", raw, 60)[0]:
        return None
    v = struct.unpack_from(_PACK, raw)
    return dict(number=v[0], reset=v[1], pmic=v[2], end=v[3] & 0x0F, confirmed=bool(v[3] & 0x10),
                first_run=bool(v[3] & 0x20), fw=tuple(v[4]), err=v[5], commit=v[6], utc=v[7],
                cell_mv=v[8], temp_c=v[9], fatal=v[10], step=list(v[11:23]), took_10ms=v[23],
                own=tuple(v[24]), pc=v[25], ran_s=v[26])


def slot(number):
    return number % KEPT


def _name(names, key, i):
    lst = (names or {}).get(key) or []
    return lst[i] if i < len(lst) and lst[i] else ""


def _bits(v, count, names, key):
    return "+".join(_name(names, key, i) or "bit%d" % i for i in range(count) if v >> i & 1)


def line(b, names=None, running=False):
    """The record's line in BOOT.LOG, with its newline. running: the newest record, whose run is
    not over — its end is not written."""
    o = ["start=%d" % b["number"], "reset=" + (_bits(b["reset"], 16, names, "reset") or "power")]
    if b["pmic"] not in (0, 0xFF):
        o.append("pmic=" + _bits(b["pmic"], 8, names, "pmic"))
    o.append("fw=%d.%d.%d" % tuple(b["fw"]))
    if b["commit"]:
        o.append("commit=%08x" % b["commit"])
    if b["confirmed"] or b["first_run"]:
        o.append("image=" + "+".join(w for w, on in (("confirmed", b["confirmed"]),
                                                     ("first_run", b["first_run"])) if on))
    if b["utc"]:
        t = datetime.datetime.fromtimestamp(b["utc"], datetime.timezone.utc)
        o.append("utc=" + t.strftime("%Y-%m-%dT%H:%M:%SZ"))
    if b["cell_mv"]:
        o.append("cell=%dmV" % b["cell_mv"])
    if b["temp_c"] != NO_TEMP:
        o.append("temp=%dC" % b["temp_c"])
    steps = []
    for i, w in enumerate(b["step"]):
        name = _name(names, "step", i) if names is not None else "s%d" % i
        if not name:
            continue
        r, ms = w >> 13, w & MS_MAX
        if r == NOT_REACHED:
            steps.append(name + ":-")
        else:
            steps.append("%s:%d%s%s" % (name, ms, "+" if ms == MS_MAX else "",
                                        ":" + RESULT[r] if r else ""))
    o.append("steps=" + ",".join(steps))
    if b["took_10ms"]:
        o.append("took=%d%sms" % (b["took_10ms"] * 10, "+" if b["took_10ms"] == 0xFFFF else ""))
    if b["err"]:
        o.append("errno=%d" % b["err"])
    if not running:
        o.append("end=" + (END[b["end"]] if b["end"] < len(END) else "end%d" % b["end"]))
        if b["fatal"] != 0xFF:
            o.append("fatal=" + (_name(names, "fatal", b["fatal"]) or "%d" % b["fatal"]))
        if b["pc"]:
            o.append("pc=%08X" % b["pc"])
        for k in range(2):
            key = _name(names, "own", k) if names is not None else "own%d" % k
            if b["own"][k] != 0xFF and key:
                words = ((names or {}).get("own_word") or [[], []])[k]
                v = b["own"][k]
                o.append("%s=%s" % (key, words[v] if v < len(words) and words[v] else "%d" % v))
        if b["ran_s"] != 0xFFFFFFFF:
            o.append("ran=%ds" % b["ran_s"])
    return " ".join(o) + "\n"


def text(records, names=None):
    """BOOT.LOG whole, as a unit writes it: the records oldest first, a record whose CRC fails
    left out, the newest one's run not over."""
    good = sorted((b for b in map(unpack, records) if b), key=lambda b: b["number"])
    return "".join(line(b, names, running=b is good[-1]) for b in good)


if __name__ == "__main__":
    data = open(sys.argv[1], "rb").read()
    sys.stdout.write(text([data[i:i + BYTES] for i in range(0, len(data) - BYTES + 1, BYTES)]))
