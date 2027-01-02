<div align="center">

<img src="pictures/NIC-SDK.jpg" width="600" alt="SDK"/>

★ N.I.C. ★

# NIC-SDK

**English** · [Čeština](README.cs.md) · [Русский](README.ru.md)

**Project-NIC's shared libraries, formats and tools** — one home for what more than one project
uses, so that it is written once and never copied: each project takes a version and pins it.

[![License: MIT](https://img.shields.io/badge/License-MIT-red.svg)](https://opensource.org/licenses/MIT)
![Version: 0.5.5 — concept](https://img.shields.io/badge/version-0.5.5%20concept-blue.svg)

</div>

> ⚠️ **Concept 0.5.5:** the formats, their libraries and their tools are written, and the tests
> hold the C and the Python to each other on a computer; the modules for Nordic's nRF54 and
> nPM1300 are built for a unit only and have not run on hardware.

## What it is

The libraries, the formats and the tools that more than one project uses: the record formats MUF
and MLF, the codec NRC, the boot log, the exporters to CSV, GPX, miniSEED and IAGA-2002, a reader
for a page in the browser, the file explorer VMFE, and the modules for a unit on Nordic's nRF54 and
nPM1300. The SDK names no project; each project takes a version and pins it.

## Do you know this?

The formats are young, so an answer can still change them. One sentence is enough. GitHub needs an
account, e-mail does not.

- **Do you record from a small device to a card?** In what format, and what annoys you about it?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Do%20you%20record%20from%20a%20small%20device%20to%20a%20card%3F&body=Do%20you%20record%20from%20a%20small%20device%20to%20a%20card%3F%20In%20what%20format%2C%20and%20what%20annoys%20you%20about%20it%3F%0A%0AAnswer%3A%20) · [by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Do%20you%20record%20from%20a%20small%20device%20to%20a%20card%3F&body=Do%20you%20record%20from%20a%20small%20device%20to%20a%20card%3F%20In%20what%20format%2C%20and%20what%20annoys%20you%20about%20it%3F%0A%0AAnswer%3A%20)
- **Do you open measured data in another program?** Which converter do you miss: ULog, EDF, C3D,
  or something else?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Do%20you%20open%20measured%20data%20in%20another%20program%3F&body=Do%20you%20open%20measured%20data%20in%20another%20program%3F%20Which%20converter%20do%20you%20miss%3A%20ULog%2C%20EDF%2C%20C3D%2C%20or%20something%20else%3F%0A%0AAnswer%3A%20) · [by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Do%20you%20open%20measured%20data%20in%20another%20program%3F&body=Do%20you%20open%20measured%20data%20in%20another%20program%3F%20Which%20converter%20do%20you%20miss%3A%20ULog%2C%20EDF%2C%20C3D%2C%20or%20something%20else%3F%0A%0AAnswer%3A%20)
- **Do you have a long series of measurements?** May we try our lossless codec on it?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Do%20you%20have%20a%20long%20series%20of%20measurements%3F&body=Do%20you%20have%20a%20long%20series%20of%20measurements%3F%20May%20we%20try%20our%20lossless%20codec%20on%20it%3F%0A%0AAnswer%3A%20) · [by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Do%20you%20have%20a%20long%20series%20of%20measurements%3F&body=Do%20you%20have%20a%20long%20series%20of%20measurements%3F%20May%20we%20try%20our%20lossless%20codec%20on%20it%3F%0A%0AAnswer%3A%20)

<details>
<summary><b>More questions</b></summary>

- **Have you lost data to a power cut?** What could still be read from the card?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Have%20you%20lost%20data%20to%20a%20power%20cut%3F&body=Have%20you%20lost%20data%20to%20a%20power%20cut%3F%20What%20could%20still%20be%20read%20from%20the%20card%3F%0A%0AAnswer%3A%20) · [by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Have%20you%20lost%20data%20to%20a%20power%20cut%3F&body=Have%20you%20lost%20data%20to%20a%20power%20cut%3F%20What%20could%20still%20be%20read%20from%20the%20card%3F%0A%0AAnswer%3A%20)
- **Have you opened old data after years?** Which piece of information was missing from the file?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Have%20you%20opened%20old%20data%20after%20years%3F&body=Have%20you%20opened%20old%20data%20after%20years%3F%20Which%20piece%20of%20information%20was%20missing%20from%20the%20file%3F%0A%0AAnswer%3A%20) · [by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Have%20you%20opened%20old%20data%20after%20years%3F&body=Have%20you%20opened%20old%20data%20after%20years%3F%20Which%20piece%20of%20information%20was%20missing%20from%20the%20file%3F%0A%0AAnswer%3A%20)
- **Do you read measured data with a program of your own?** In which language? We have C and
  Python.
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Do%20you%20read%20measured%20data%20with%20a%20program%20of%20your%20own%3F&body=Do%20you%20read%20measured%20data%20with%20a%20program%20of%20your%20own%3F%20In%20which%20language%3F%20We%20have%20C%20and%20Python.%0A%0AAnswer%3A%20) · [by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Do%20you%20read%20measured%20data%20with%20a%20program%20of%20your%20own%3F&body=Do%20you%20read%20measured%20data%20with%20a%20program%20of%20your%20own%3F%20In%20which%20language%3F%20We%20have%20C%20and%20Python.%0A%0AAnswer%3A%20)
- **Do you look through long records?** What do you want to see first when the file opens?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Do%20you%20look%20through%20long%20records%3F&body=Do%20you%20look%20through%20long%20records%3F%20What%20do%20you%20want%20to%20see%20first%20when%20the%20file%20opens%3F%0A%0AAnswer%3A%20) · [by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Do%20you%20look%20through%20long%20records%3F&body=Do%20you%20look%20through%20long%20records%3F%20What%20do%20you%20want%20to%20see%20first%20when%20the%20file%20opens%3F%0A%0AAnswer%3A%20)
- **Do you hand over data as miniSEED or IAGA-2002?** What has an archive sent them back for?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Do%20you%20hand%20over%20data%20as%20miniSEED%20or%20IAGA-2002%3F&body=Do%20you%20hand%20over%20data%20as%20miniSEED%20or%20IAGA-2002%3F%20What%20has%20an%20archive%20sent%20them%20back%20for%3F%0A%0AAnswer%3A%20) · [by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20Do%20you%20hand%20over%20data%20as%20miniSEED%20or%20IAGA-2002%3F&body=Do%20you%20hand%20over%20data%20as%20miniSEED%20or%20IAGA-2002%3F%20What%20has%20an%20archive%20sent%20them%20back%20for%3F%0A%0AAnswer%3A%20)

</details>

<details>
<summary><b>Technical questions</b></summary>

Five things no manual says, for someone who has done them. One sentence is enough here too,
[by e-mail](mailto:n.i.c.laboratories@gmail.com?subject=NIC-SDK%3A%20a%20technical%20question) as well.

- **A file with its room taken in advance and a power cut:** what did FAT leave you?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20record%20file%20with%20its%20room%20taken%20in%20advance%2C%20and%20the%20power%20cut%20in%20the%20middle%3A%20what%20did%20FAT%20leave%20you%3F&body=A%20record%20file%20with%20its%20room%20taken%20in%20advance%2C%20and%20the%20power%20cut%20in%20the%20middle%3A%20what%20did%20FAT%20leave%20you%3F%0A%0AAnswer%3A%20)
- **Lossless coding of 24-bit series:** what beats Steim-2 for you?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Lossless%20coding%20of%2024-bit%20seismic%20data%20on%20a%20small%20processor%3A%20what%20beats%20Steim-2%20for%20you%3F&body=Lossless%20coding%20of%2024-bit%20seismic%20data%20on%20a%20small%20processor%3A%20what%20beats%20Steim-2%20for%20you%3F%0A%0AAnswer%3A%20)
- **Linear prediction far from zero:** the mean, or differences first?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Linear%20prediction%20on%20a%20series%20far%20from%20zero%3A%20do%20you%20carry%20the%20mean%2C%20or%20take%20differences%20first%3F&body=Linear%20prediction%20on%20a%20series%20far%20from%20zero%3A%20do%20you%20carry%20the%20mean%2C%20or%20take%20differences%20first%3F%0A%0AAnswer%3A%20)
- **A page that works in a folder:** what do you do in Firefox and Safari?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20web%20page%20that%20works%20in%20a%20folder%3A%20what%20do%20you%20do%20in%20Firefox%20and%20Safari%3F&body=A%20web%20page%20that%20works%20in%20a%20folder%3A%20what%20do%20you%20do%20in%20Firefox%20and%20Safari%3F%0A%0AAnswer%3A%20)
- **A boot log in 64 bytes a start:** what do you wish yours had recorded?
  → [answer on GitHub](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20boot%20log%20in%2064%20bytes%20a%20start%3A%20what%20do%20you%20wish%20yours%20had%20recorded%3F&body=A%20boot%20log%20in%2064%20bytes%20a%20start%3A%20what%20do%20you%20wish%20yours%20had%20recorded%3F%0A%0AAnswer%3A%20)

</details>

## The parts

| part | what it is |
|---|---|
| [**MUF**](MUF.md) | the record format: blocks of a sector, each with its CRC; streams at their own rates; every stream and value described in the file's head |
| [**MLF**](MLF.md) | the Matroshka Log File, the dynamic container beside MUF: records of any length as they come, a codec chosen per segment |
| [**NRC**](NRC.md) | the NIC Rice Codec: lossless integer series into one bit stream, no table |
| [**The boot log**](BOOTLOG.md) | one record for every unit, 64 B a start, the last 64 kept through power-off, read as the same text everywhere |
| **The exporters** | MUF and MLF to CSV; MUF to GPX; MUF and MLF to miniSEED 2.4 and IAGA-2002 |
| **The browser's reader** | MUF's reader for a page in the browser, in WebAssembly |
| [**VMFE**](VMFE.md) | the Volkov Matroshka File Explorer: one HTML page that opens folders and MUF and MLF files in a browser, draws a record's values and writes them out as CSV or SQLite |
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
| [`muf/muf_view.c`](muf/muf_view.c), [`muf/muf_view.h`](muf/muf_view.h) | **MUF's reader for a page in the browser** (WebAssembly, 14 kB stripped): a record's groups and their steps, a group's value over a window drawn as an oscilloscope draws it — each column of pixels its lowest and its highest, a missing value left out; up to three values in one reading of the file; the window found by a binary search of the index blocks, so a long record is read where it is shown; the blocks handed over by the page on the module's request |
| [`tools/muf_view.mjs`](tools/muf_view.mjs) | `muf_view.wasm` run by Node, the page's calls made as a page makes them |
| [`VMFE.md`](VMFE.md), [`vmfe/`](vmfe/) | **VMFE**, the Volkov Matroshka File Explorer — one HTML file opened in a browser, nothing installed and nothing sent: two panels over the computer's folders and over what lies in MUF and MLF files; a record's values listed with their time, drawn, checked for damage and written out as CSV or SQLite; an MLF file's parts listed; files copied, moved, renamed and deleted; in five languages |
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
| [`tests/`](tests/) | the twins held to each other: a recorder's file of 60 s at 1 kHz written by the C and by the Python **the same byte for byte**, read by both readers to **the same CSV byte for byte**, and its content checked; a track exported to GPX by both twins, the same byte for byte; an MLF sample file written by the C and by the Python the same byte for byte, every series read back, random series round-tripped through NRC; MUF and MLF to miniSEED and IAGA-2002 and MLF to CSV, the two twins the same bytes, ObsPy reading the records where it is installed; both containers read through their mirrors with the head destroyed; `muf_view` built for the browser and for the host the same bytes, each column the lowest and the highest of the Python reader's steps, a second of a minute read through the index in 237 blocks of 3565; VMFE's engine run by Node: its raw CSV the same table as `muf2csv`'s, its CSV and its SQLite file the Python reader's values, an MLF file's parts as the Python reader gives them, its texts whole in five languages, the page gone through by its keys in Chromium where Playwright is there; the boot log's records packed by the Python and packed again by the C the same bytes, their lines the same bytes with a unit's names and with none, `BOOTLOG.md`'s table counted on to its 64 B and its examples the lines the code writes |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | how a change comes in |

Run the tests: `python3 tests/test_muf.py`, `test_gpx.py`, `test_mlf.py`, `test_mseed.py`,
`test_iaga.py`, `test_mlf_export.py`, `test_bootlog.py` (a C compiler and Python 3),
`test_vmfe.py` (Node too) and `test_view.py` (clang with WASI's libc and Node too);
`test_iaga_reference.py` holds the filters to SciPy's and, with `BDV_SEC` and `BDV_MIN` set,
Budkov's own minutes to its seconds.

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

More exporters — ULog, EDF, C3D — each when a project needs it. The nRF modules wait for a unit on
the bench.

The software under the MIT licence, see [LICENSE](LICENSE).

## Acknowledgements

To the AI assistant Claude (Anthropic), for its great help with this project.

Vive la résistance ! ✊
