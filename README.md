<div align="center">

<img src="pictures/NIC-SDK.jpg" width="600" alt="SDK"/>

★ N.I.C. ★

# NIC-SDK

**English** · [Čeština](README.cs.md) · [Русский](README.ru.md)

**Project-NIC's shared libraries, formats and tools** — one home for what more than one project
uses, so that it is written once and never copied: each project takes a version and pins it.

[![License: MIT](https://img.shields.io/badge/License-MIT-red.svg)](https://opensource.org/licenses/MIT)
![Version: 0.5.4 — concept](https://img.shields.io/badge/version-0.5.4%20concept-blue.svg)

</div>

> ⚠️ **Concept 0.5.4:** the formats, their libraries and their tools are written, and the tests
> hold the C and the Python to each other on a computer; the modules for Nordic's nRF54 and
> nPM1300 are built for a unit only and have not run on hardware.

## What it is

The libraries, the formats and the tools that more than one project uses: the record formats MUF
and MLF, the codec NRC, the boot log, the exporters to CSV, GPX, miniSEED and IAGA-2002, a reader
for a page in the browser, and the modules for a unit on Nordic's nRF54 and nPM1300. The SDK names
no project; each project takes a version and pins it.

## The parts

| part | what it is |
|---|---|
| [**MUF**](MUF.md) | the record format: blocks of a sector, each with its CRC; streams at their own rates; every stream and value described in the file's head |
| [**MLF**](MLF.md) | the Matroshka Log File, the dynamic container beside MUF: records of any length as they come, a codec chosen per segment |
| [**NRC**](NRC.md) | the NIC Rice Codec: lossless integer series into one bit stream, no table |
| [**The boot log**](BOOTLOG.md) | one record for every unit, 64 B a start, the last 64 kept through power-off, read as the same text everywhere |
| **The exporters** | MUF and MLF to CSV; MUF to GPX; MUF and MLF to miniSEED 2.4 and IAGA-2002 |
| **The browser's reader** | MUF's reader for a page in the browser, in WebAssembly |
| [**The nRF modules**](NRF.md) | the PMIC, the two-coloured light and the fuel gauge for a unit on Nordic's nRF54 and nPM1300; the VBUS gate for its MCUboot |

## How it works

**Two twins at one level:** C for the units, the computer and the browser (WebAssembly); Python
the same, for trying things without compiling — each held to the other.

The SDK's libraries are general: they know the containers — MUF and MLF — and the formats they
export to, never what a project keeps in them. **Between a file and the libraries there is always
the program's glue**: a thin layer that knows its profile, named by the fourth letter of the mark
(a letter for each program), and tells the libraries what the tables and the records hold. **The
letter is only a shortcut**, as a FourCC beside a container: it says whose file it is at a glance;
the file still describes itself, so whoever understands it can write its glue. **The SDK carries no
glue — only the libraries and the socket a glue plugs into** (`tools/mlfseries.h` and
`tools/mlfseries.py`: a channel — with SEED's orientation, if the glue knows it better than the
name's last letter —, the station, a segment's samples). Each
program writes its own glue and keeps it in its own repository. MUF's head describes its values in
the core's own form, so its exporters read the values without help; what lies beyond — a stream
with no groups, the station's place, what Appendix A suggests — is the glue's too. The glue in
`tests/glue_example.*` is an example for a made-up profile `X`, for the tests only, not a profile
of the SDK.

## Where to find what

The pages are in English.

| | what |
|---|---|
| [`MUF.md`](MUF.md) | **MUF**, the record format — blocks of a sector, each with its CRC; streams at their own rates; every stream and value described in the file's head; a profile on its core for each device |
| [`muf/muf.c`](muf/muf.c), [`muf/muf.h`](muf/muf.h) | **MUF's writer in C**, for any unit: the head and its continuations, the set's table, the constants, every stream's blocks as they fill, pauses as jumps in the steps, an index after every 200 numbered blocks, the end |
| [`muf/muf_read.c`](muf/muf_read.c), [`muf/muf_read.h`](muf/muf_read.h) | **MUF's reader in C**: through a callback — a file, a buffer, a browser — every block's CRC, the head and its groups, the values raw and physical, every type letter |
| [`muf/muf_view.c`](muf/muf_view.c), [`muf/muf_view.h`](muf/muf_view.h) | **MUF's reader for a page in the browser** (WebAssembly, 13 kB stripped): a record's groups and their steps, a group's value over a window drawn as an oscilloscope draws it — each column of pixels its lowest and its highest; the window found by a binary search of the index blocks, so a long record is read where it is shown; the blocks handed over by the page on the module's request |
| [`tools/muf_view.mjs`](tools/muf_view.mjs) | `muf_view.wasm` run by Node, the page's calls made as a page makes them |
| [`tools/muf2csv.c`](tools/muf2csv.c) | MUF to CSV in C, a file a stream |
| [`tools/mufwrite.py`](tools/mufwrite.py), [`tools/muf.py`](tools/muf.py) | **the writer and the reader in Python** — the C's twins, tried on a computer with nothing compiled; the reader checks the index and writes CSV |
| [`tools/muf2gpx.c`](tools/muf2gpx.c), [`tools/muf2gpx.py`](tools/muf2gpx.py) | **MUF to GPX**, twins in C and Python, the same bytes: the position found by its description — two values in degrees, a height in metres — each point's time from the head's start and the stream's rate, a missing fix left out |
| [`MLF.md`](MLF.md) | **MLF**, the Matroshka Log File — the dynamic container beside MUF: records of any length as they come, a codec chosen per segment, the description growing down from the file's end and allowed to change mid-file; a profile on its core for each use |
| [`NRC.md`](NRC.md) | **NRC**, the NIC Rice Codec — lossless integer series into one bit stream: predict, Rice-code the residue, no table; carried by an MLF segment or packing another container's data |
| [`mlf/mlf.c`](mlf/mlf.c), [`mlf/mlf.h`](mlf/mlf.h), [`nrc/nrc.c`](nrc/nrc.c), [`nrc/nrc.h`](nrc/nrc.h) | **MLF's and NRC's cores in C99**, malloc and free their only dependencies |
| [`tools/mlf.py`](tools/mlf.py), [`tools/nrc.py`](tools/nrc.py) | **the same cores in Python**, the C's twins |
| [`mseed/mseed.c`](mseed/mseed.c), [`tools/mseed.py`](tools/mseed.py) | **miniSEED 2.4** — integers as Steim-2 in 512 B records, blockettes 1000 and 1001, the quality bits, FDSN StationXML 1.2 beside; bound to no container; twins |
| [`iaga/iaga.c`](iaga/iaga.c), [`tools/iaga.py`](tools/iaga.py) | **IAGA-2002** — a magnetometer's day, minute values by INTERMAGNET's Gaussian or second values, faster samples brought to 1 Hz by a low-pass; bound to no container; twins |
| [`tools/muf2mseed.c`](tools/muf2mseed.c), [`tools/muf2mseed.py`](tools/muf2mseed.py), [`tools/muf2iaga.c`](tools/muf2iaga.c), [`tools/muf2iaga.py`](tools/muf2iaga.py) | **MUF to miniSEED and to IAGA-2002**, the values found by their description in the head; twins |
| [`tools/mlfseries.h`](tools/mlfseries.h), [`tools/mlfseries.c`](tools/mlfseries.c), [`tools/mlfseries.py`](tools/mlfseries.py) | **the socket for a program's glue**: a series of MLF files walked, the configs applied, each segment handed to the glue for its profile (above, *How it works*) |
| [`tools/mlf2mseed.c`](tools/mlf2mseed.c), [`tools/mlf2mseed.py`](tools/mlf2mseed.py), [`tools/mlf2iaga.c`](tools/mlf2iaga.c), [`tools/mlf2iaga.py`](tools/mlf2iaga.py) | **MLF to miniSEED and to IAGA-2002** through the program's glue; twins |
| [`tools/mlf2csv.c`](tools/mlf2csv.c), [`tools/mlf2csv.py`](tools/mlf2csv.py) | **MLF to CSV** through the program's glue: the channels named, of one rate, in one table — the time in UTC, then each channel's raw value; twins |
| [`tools/nrcmeasure.py`](tools/nrcmeasure.py) | **NRC measured against Steim-2** on recorded series, miniSEED or IAGA-2002, per segment length and per mode, `--ref` coding paired channels against each other — the tool behind `NRC.md` §8 |
| [`BOOTLOG.md`](BOOTLOG.md) | **the boot log**, one record for every unit — 64 B a start, the last 64 kept through power-off: the reset's cause, the firmware, each step of the start with its time and result, how long the start took, how the run ended and its last words; the same record read as the same text, a start a line, in `BOOT.LOG` on the unit's disk and by whoever reads the records over its link |
| [`bootlog/bootlog.c`](bootlog/bootlog.c), [`bootlog/bootlog.h`](bootlog/bootlog.h), [`tools/bootlog.py`](tools/bootlog.py) | **the boot log's record and its line**, twins in C and Python, the same bytes: a new record, a step's word, the record packed and read with its CRC, the ring's place, the line written with the unit's own names; no allocation in the C |
| [`NRF.md`](NRF.md), [`nrf/`](nrf/) | **for a unit on Nordic's nRF54 and nPM1300**, on the nRF Connect SDK: the PMIC — its events, the cable, ship mode, the rails, the charge's end; the two-coloured light on its LED drivers, with its patterns; Nordic's fuel gauge fed each second, its state the unit's to keep; the VBUS gate, MCUboot's wait for a command on the USB port only with the cable there. Built for the unit only, no twin in Python; not run on hardware |
| [`tests/`](tests/) | the twins held to each other: a recorder's file of 60 s at 1 kHz written by the C and by the Python **the same byte for byte**, read by both readers to **the same CSV byte for byte**, and its content checked; a track exported to GPX by both twins, the same byte for byte; an MLF sample file written by the C and by the Python the same byte for byte, every series read back, random series round-tripped through NRC; MUF and MLF to miniSEED and IAGA-2002 and MLF to CSV, the two twins the same bytes, ObsPy reading the records where it is installed; both containers read through their mirrors with the head destroyed; `muf_view` built for the browser and for the host the same bytes, each column the lowest and the highest of the Python reader's steps, a second of a minute read through the index in 237 blocks of 3565; the boot log's records packed by the Python and packed again by the C the same bytes, their lines the same bytes with a unit's names and with none, `BOOTLOG.md`'s table counted on to its 64 B and its examples the lines the code writes |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | how a change comes in |

Run the tests: `python3 tests/test_muf.py`, `test_gpx.py`, `test_mlf.py`, `test_mseed.py`,
`test_iaga.py`, `test_mlf_export.py`, `test_bootlog.py` (a C compiler and Python 3) and
`test_view.py` (clang with WASI's libc and Node too); `test_iaga_reference.py` holds the filters
to SciPy's and, with `BDV_SEC` and `BDV_MIN` set, Budkov's own minutes to its seconds.

**The series `NRC.md` was measured on** are open data, fetched as they are:

```
curl -o morc_quiet.mseed "https://geofon.gfz.de/fdsnws/dataselect/1/query?net=GE&sta=MORC&cha=HH?&starttime=2024-01-10T00:00:00&endtime=2024-01-10T00:20:00"
curl -o morc_noto.mseed "https://geofon.gfz.de/fdsnws/dataselect/1/query?net=GE&sta=MORC&cha=HH?&starttime=2024-01-01T07:20:00&endtime=2024-01-01T07:40:00"
curl -o bdv_20240110.sec "https://imag-data.bgs.ac.uk/GIN_V1/GINServices?Request=GetData&format=IAGA2002&testObsys=0&observatoryIagaCode=BDV&samplesPerDay=second&dataStartDate=2024-01-10&dataDuration=1&publicationState=adj-or-rep&orientation=native"
curl -o bdv_20240110.min "https://imag-data.bgs.ac.uk/GIN_V1/GINServices?Request=GetData&format=IAGA2002&testObsys=0&observatoryIagaCode=BDV&samplesPerDay=minute&dataStartDate=2024-01-10&dataDuration=1&publicationState=adj-or-rep&orientation=native"
python3 tools/nrcmeasure.py morc_quiet.mseed morc_noto.mseed --seconds 1,2,4,8,16,32
python3 tools/nrcmeasure.py bdv_20240110.sec --seconds 8,64,512,4096
BDV_SEC=bdv_20240110.sec BDV_MIN=bdv_20240110.min python3 tests/test_iaga_reference.py
```

`nrcmeasure.py` reads miniSEED through ObsPy and IAGA-2002 itself; a trace is one integer series
and the field width the smallest whole-byte width its values fit.

## Open

More exporters — ULog, EDF, C3D — and a viewer, each when a project needs it. The nRF modules
wait for a unit on the bench.

The software under the MIT licence, see [LICENSE](LICENSE).

## Acknowledgements

To the AI assistant Claude (Anthropic), for its great help with this project.

Vive la résistance ! ✊
