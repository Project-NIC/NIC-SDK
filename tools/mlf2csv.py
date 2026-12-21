#!/usr/bin/env python3
"""NIC-SDK — MLF to CSV: python3 tools/mlf2csv.py GLUE.py OUT.csv NAME[,NAME…] FILE…
— the twin of tools/mlf2csv.c, the same bytes.

With the program's glue for its profile (tools/mlfseries.py says what a glue holds): up to sixteen
channels by their names, of one rate, in one table. A row for each sample's number that any of them
has: its time in UTC to the microsecond, rounded a half up, then each channel's raw value as the
file holds it, empty where the channel has none. The header the channels' names, as tools/muf.py
--csv writes its own."""
import csv, datetime, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mlfseries

MAX_CHANNELS = 16


def utc(index, num, den):
    """A sample's number at num / den a second since 1970 UTC as its time, to the microsecond."""
    sec, rem = divmod(index * den, num)
    us = (2 * rem * 1000000 + num) // (2 * num)
    if us == 1000000:
        sec, us = sec + 1, 0
    t = datetime.datetime.fromtimestamp(sec, datetime.timezone.utc)
    return t.strftime("%Y-%m-%dT%H:%M:%S") + ".%06dZ" % us


def export(glue, out, names, paths):
    names = [n for n in names.split(",") if n]
    if len(names) > MAX_CHANNELS:
        raise SystemExit("at most %d channels" % MAX_CHANNELS)
    cols, rate = [], None
    for name in names:
        ch, _, v = mlfseries.series(paths, glue, name)
        if rate and ch["rate_num"] * rate[1] != rate[0] * ch["rate_den"]:
            raise SystemExit("the channels named differ in rate")
        rate = rate or (ch["rate_num"], ch["rate_den"])
        cols.append({i: raw for i, raw, _ in v})
    with open(out, "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["time"] + names)
        for i in sorted(set().union(*cols)):
            w.writerow([utc(i, *rate)] + [c.get(i, "") for c in cols])


if __name__ == "__main__":
    if len(sys.argv) < 5:
        sys.exit(__doc__)
    export(mlfseries.load_glue(sys.argv[1]), sys.argv[2], sys.argv[3], sys.argv[4:])
