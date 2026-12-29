<div align="center">

# VMFE

**The Volkov Matroshka File Explorer: two panels over folders and over what lies in MUF and MLF
files.**

↑ [NIC-SDK](README.md)

</div>

---

One HTML file, [`vmfe/vmfe.html`](vmfe/vmfe.html): download it — on GitHub by the button
*Download raw file* — and open it in a browser. Nothing is installed, the page loads nothing from
the net and sends nothing. A measured record opens in it as a folder does: its values are listed,
read as numbers with their time, drawn as a graph, checked for damage and written out as CSV or
SQLite. The record itself is only read, never changed.

<img src="pictures/VMFE.png" width="800" alt="A folder in the left panel, a record's values in the right one"/>

## What it opens

- **A folder.** The browser asks which one and whether the page may see it, and asks again before
  the first write into it. The first folder opened stands in both panels.
- **A MUF record** ([`MUF.md`](MUF.md)): its values, each with its unit and its number of steps,
  and the table it carries as `table.csv`. A record with its head damaged is read by the head's
  mirror, a damaged block is left out and the rest is read.
- **An MLF file** ([`MLF.md`](MLF.md)): the list of its parts, segments and configs, each with its
  second, its codec and its length. What a segment's bytes mean is known only to the program that
  wrote them, so its values are exported by [`tools/mlf2csv.c`](tools/mlf2csv.c) with that
  program's glue.
- **Any other file** as text, its first 4 MB, or as bytes in hexadecimal.

Folders open in Chrome and Edge on a computer and in Chrome on Android. Firefox and Safari give a
page no folder to work in: files are opened there one by one, and what is written goes to the
downloads. The versions are in [`COMPATIBILITY.md`](COMPATIBILITY.md).

## The keys

| key | in a folder | in a record |
|---|---|---|
| **Tab** | the other panel | the same |
| **↑ ↓ PgUp PgDn Home End** | the cursor | the same |
| **Enter** | opens a folder, a record; shows any other file | a value's numbers with their time |
| **Backspace** | the folder above | the folder the record lies in |
| **F1** Info | the size, the time; of a record what its head says: the start, the length, the unit, the streams | a value's unit, rate, type and scale; at one of its numbers the time in UTC |
| **F2** Check | reads the whole record and counts the damaged and the lost blocks | the same |
| **F3** View, Graph | a file's text or bytes | a value over time |
| **F4** Values | | a value's numbers with their time |
| **F5** Copy | a file or a folder into the other panel's folder | the value as CSV, the table, an MLF part as its bytes |
| **F6** RenMov, CSV | a new name renames; the old one left as it is moves it into the other panel's folder | every value to CSV, a file for each stream |
| **F7** Mkdir | a new folder | |
| **F8** Delete | a file or a folder, once confirmed | |
| **F9** Menu | the menus | the same |

Everything goes by the mouse and by touch too: the keys on the bottom line are buttons, a second
click on a row is Enter. A narrow screen shows one panel, and a tenth button, *Panel*, turns to
the other. The menus hold what has no key: opening a folder or a file, the export to SQL, the
sorting by name, extension, time or size, the language — English, Czech, French, Spanish or
Russian — and *Export raw values*.

**The graph** draws in each column of the picture the lowest and the highest value that falls into
it, so no peak is lost however long the record; a pause in the record is a gap. The wheel, two
fingers, `−` and `+` change the scale, a drag or PgUp and PgDn move along the record, `↔` or Home
shows the whole of it. The arrows move the line whose time and values stand above the graph, with
Shift faster. A value with more than three parts, as a matrix, shows three at a time, ↓ and ↑ the
others.

## What it writes

Into the other panel's folder; with none open there into this one's; into the downloads where the
browser opens no folders. A file that is there already is written over only once confirmed.

| the file | what is in it |
|---|---|
| `<record>_<VALUE>.csv` | one value: the seconds from the start, then the value; the first line gives the names, the units and the start in UTC |
| `<record>_stream_10.csv` | a stream's values in one table, a line a step; `10` is the stream's kind in hexadecimal |
| `<record>_table.csv` | the table the record carries, as it is |
| `<record>.db` | the whole record as an SQLite database: `record`, what the head says; `signals`, every value's stream, unit and rate; `stream_10` and the others, a row a step, with its number, its time in seconds and a column for each value |
| `<file>_000001.bin` | a part of an MLF file, decoded from COBS: a segment's body or a config's sections |

In CSV a value has the decimals its scale gives it, a float as many as it needs to be read back
the same. A missing one is an empty cell in CSV and `NULL` in SQLite. With *Export raw values* on,
the numbers are those the unit stored, before the scale, a missing one its mark
([`MUF.md`](MUF.md) §6); the CSV is then the table [`tools/muf2csv.c`](tools/muf2csv.c) makes.

The SQLite file is written by the page itself, after SQLite's own
[*Database File Format*](https://sqlite.org/fileformat2.html).

## How it is made

The files are read by the SDK's own readers in C: [`vmfe/vmfe.c`](vmfe/vmfe.c) joins
[`muf/muf_read.c`](muf/muf_read.c), [`muf/muf_view.c`](muf/muf_view.c) and
[`mlf/mlf.c`](mlf/mlf.c), built to WebAssembly. [`vmfe/build.sh`](vmfe/build.sh) builds them and
puts the result into the page as one line of text; it takes clang with WASI's libc, and is run
when the C has changed. The rest of the page is written by hand and changed in it directly.

[`tests/test_vmfe.py`](tests/test_vmfe.py) holds what the page writes to the other readers,
[`tools/muf2csv.c`](tools/muf2csv.c), [`tools/muf.py`](tools/muf.py) and
[`tools/mlf.py`](tools/mlf.py), and goes through the page by its keys in Chromium.

## Its name and look

The two blue panels and the keys follow the
[Volkov Commander](https://en.wikipedia.org/wiki/Volkov_Commander), a file manager for DOS, and
the name says so. It is a model for the look only: none of its code is here. *Matroshka* is MLF's,
the Matroshka Log File.

## Acknowledgements

To my brother for advice during the development of this program.
