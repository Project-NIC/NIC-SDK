<div align="center">

# The boot log

**One record for every unit: 64 B a start, the last 64 kept through power-off.**

↑ [NIC-SDK](README.md)

</div>

---

**Every start of a unit leaves one record of 64 B, the same in every unit, and the last 64 are
kept through power-off:** why the unit started, which firmware ran, how each step of the start
went and how long it took, and how the run ended, with its last words where it fell. A unit that
will not start, or went dark in the field, says why.

The record is one for all units, whatever their processor. A unit gives only its **names**: the
bits of its reset register, its steps, the words of its own state. The same record is read as
**the same text**, a start a line, by the unit itself into a file on its disk, `BOOT.LOG`, and by
whoever reads the records over the unit's link.

| taken from | what |
|---|---|
| a PLC's diagnostic buffer | a ring of the last events that survives power-off |
| Linux's journal per boot, `systemd-analyze blame` | a record a start; each step of the start with its time |
| Linux's pstore | the last words of a run that fell, kept through the reset and read at the next start |
| Zephyr | the reset's cause as the processor's register reads it; a fatal error's reason |
| MCUboot | an image on test until it is confirmed |
| [logfmt](https://brandur.org/logfmt) | the text: `key=value`, a space between two |
| zlib's CRC-32 (IEEE 802.3) | the record's check |

## Where it is kept

- **In the processor's own memory, not on the card:** the card and its file system are steps of
  the start themselves, and the very things that may fail. 64 records of 64 B are 4 kB, before
  what the store adds to each.
- **A ring of 64:** a start's record lies at its number modulo 64, so the 65th start takes the
  first's place; the newest is the one with the highest number.
- **Written as the start goes:** the record is written when the start begins and again as its
  steps are done, so that a start that hangs shows the step it hung in.
- **Closed by the next start:** how a run ended is written into that run's own record — at once
  when the unit switches off in order, at the next start when it fell. A fault's reason and
  address, the unit's state and the run's length wait in memory that a reset leaves alone, and the
  next start takes them into the record. After a power-off there are none, and the record says so:
  the end not known, the length not known.
- **A unit with a disk writes the whole log as text at every start,** once its file system is up:
  `BOOT.LOG`, below. Every unit gives its records over its own link, 64 B each.

## The record, 64 B

Little-endian. A record is one run of the unit: its start in bytes 0–49, its end in byte 7's low
bits and bytes 50–59.

| bytes | the field | |
|---|---|---|
| 0–3 | the start's number, u32 | from 1, counting every start over the unit's life |
| 4–5 | the reset's cause, u16 | the processor's reset flags as read, a bit a cause, the register's own order from bit 0; none set: a power-on |
| 6 | the power chip's cause, u8 | its reset-cause register as read, a bit a cause; FFh not read, or no such chip |
| 7 | the end and the image, u8 | bits 0–3 how the run ended, below; bit 4 the image confirmed; bit 5 the firmware's first run; bits 6–7 zero |
| 8–10 | the firmware's version, 3 × u8 | major, minor, patch |
| 11 | the first failed step's error, u8 | the system's errno, positive; 0 none |
| 12–15 | the firmware's commit, u32 | the first 8 hex digits of its git commit; 0 not known |
| 16–19 | UTC at the start, u32 | s since 1970; 0 not known — written in when the unit learns the time |
| 20–21 | the cell at the start, u16 | mV; 0 not known, or no cell |
| 22 | the temperature, i8 | °C, the processor's own sensor; 80h not read |
| 23 | a fatal error's reason, u8 | the system's own code; FFh none |
| 24–47 | the steps, 12 × u16 | each a word, below; a step the unit does not have stays not reached |
| 48–49 | the whole start, u16 | 10 ms a step, FFFFh 655.35 s or more; 0 the start not whole |
| 50–51 | the unit's own state at the end, 2 × u8 | each unit's meaning; FFh none |
| 52–55 | a fault's address, u32 | the program counter; 0 none |
| 56–59 | the run's length, u32 | s; FFFFFFFFh not known |
| 60–63 | CRC-32, u32 | of bytes 0–59, IEEE's, as zlib's `crc32` |

A new record has every step not reached, the end 0 and everything else not known.

**A step's word:** its low 13 bits the step's time in ms, 8191 that or more; its top 3 bits the
result:

| result | | in the text |
|---|---|---|
| 0 | good | the time alone |
| 1 | the part is not there | `absent` |
| 2 | it answered, wrongly | `wrong` |
| 3 | no answer in time; the step a start stopped in, marked so by the next start | `timeout` |
| 4 | an error; the first one's errno in byte 11 | `error` |
| 5, 6 | not used | `r5`, `r6` |
| 7 | not reached | `-` in place of the time |

**How a run ended,** byte 7's bits 0–3:

| end | | in the text |
|---|---|---|
| 0 | not known: the power went | `unknown` |
| 1 | a fault: a fatal error, its reason in byte 23 and its address in 52–55 | `fault` |
| 2 | the watchdog | `watchdog` |
| 3 | the firmware's own stop, an assert | `assert` |
| 4 | a restart, asked or the unit's own | `restart` |
| 5 | switched off by its switch | `switch` |
| 6 | switched off by a command | `command` |
| 7 | the cell empty | `cell` |
| 8 | switched itself off, left alone | `alone` |
| 9 | woken and not switched on | `not_on` |
| 10–15 | not used | `end10` … `end15` |

## The text — `BOOT.LOG`

A start a line, the oldest first, at most 64 lines, each ended by a line feed. A line is
`key=value` pairs with one space between two, the keys always in this order; **a key whose field
says "not known" or "none" is left out**, and so is the end on the last line, the start whose run
is not over. A record whose CRC fails gives no line.

| key | from bytes | written |
|---|---|---|
| `start` | 0–3 | the number |
| `reset` | 4–5 | the names of the bits set, `+` between two, bit 0 first; `power` when none is set |
| `pmic` | 6 | the same, of the power chip's bits; left out at 0 and FFh |
| `fw` | 8–10 | `1.4.2` |
| `commit` | 12–15 | 8 hex digits |
| `image` | 7, bits 4–5 | `confirmed`, `first_run` or `confirmed+first_run` |
| `utc` | 16–19 | `2027-03-14T09:21:07Z` |
| `cell` | 20–21 | `3920mV` |
| `temp` | 22 | `21C` |
| `steps` | 24–47 | every step the unit names, a comma between two: `name:ms`, `name:ms:result`, `name:-`; `8191+` for 8191 ms or more |
| `took` | 48–49 | `650ms`; `655350+ms` at FFFFh |
| `errno` | 11 | the number |
| `end` | 7, bits 0–3 | the word above |
| `fatal` | 23 | the reason's word, the unit's, or its number |
| `pc` | 52–55 | 8 hex digits |
| the unit's own two keys | 50, 51 | the value's word, the unit's, or its number |
| `ran` | 56–59 | `2210s` |

A bit the unit gives no name is written `bit9`, by its number. Two lines of a unit with eight
steps and one byte of its own, `state` — each one line in the file, broken here to fit the page:

```log
start=412 reset=power pmic=ship fw=1.4.2 commit=1a2b3c4d image=confirmed utc=2027-03-14T09:21:07Z
cell=3920mV temp=21C steps=clock:3,power:12,settings:2,card:180,fs:95,sensor:4,radio:22,usb:-
took=650ms end=switch state=recording ran=2210s

start=413 reset=watchdog fw=1.4.2 commit=1a2b3c4d image=confirmed cell=3310mV temp=-4C
steps=clock:3,power:12,settings:2,card:180:error,fs:95,sensor:4:absent,radio:8191+:timeout,usb:-
errno=5 end=fault fatal=stack_chk_fail pc=0001A2F4 state=idle ran=95s
```

A line is some 250 B and at most 640 B with names of ordinary length; the file some 16 kB.

## What a unit gives

Its names, and nothing of the record: the names of its reset register's bits and of its power
chip's; of its steps, up to twelve, in the order its start takes them; the words of the fatal
reasons its system has; the keys and the words of its own two bytes. A unit with fewer steps
names fewer, and the rest are not written. They belong in the unit's own project, beside its
firmware.

## The code

| | |
|---|---|
| [`bootlog/bootlog.h`](bootlog/bootlog.h), [`bootlog/bootlog.c`](bootlog/bootlog.c) | **the record and its line in plain C**, for any unit: a new record, a step's word, the record packed and read with its CRC, the ring's place, the line written into the caller's room — no allocation, no library beyond `memset` and `memcpy` |
| [`tools/bootlog.py`](tools/bootlog.py) | **the same in Python**, the C's twin, the same bytes; `text()` the whole of `BOOT.LOG` from the records a unit gave; run on a file of records it prints them |
| [`tests/test_bootlog.py`](tests/test_bootlog.py) | the twins held to each other: this page's table counted on to its 64 B, records packed by the Python and packed again by the C the same bytes, their lines the same bytes with a unit's names and with none, this page's examples the lines the code writes |
