<div align="center">

# Contributing

**How a change comes into NIC-SDK.**

↑ [NIC-SDK](README.md)

</div>

---

NIC-SDK holds the libraries, the formats and the tools the projects share; its pages are the
formats' definitions. This repository holds the published code and pages; the work goes on in a
private repository and comes here in whole steps. A change is welcome all the same: open an issue
or a discussion with what you found, or a pull request against `main`. It is read, taken into the
work, and comes out with the next step, credited in its commit.

## What helps most

A reader or a writer of a format in another language, held to the tests; a file a reader gets
wrong; and the nRF modules run on a unit on the bench, which they wait for. What is to come is in
the [README](README.md#open).

## Technical questions

What no manual says and only someone who has done it knows. Each may be answered by an issue or
in [Discussions](https://github.com/Project-NIC/NIC-SDK/discussions/categories/q-a); a measurement, a photo of
what broke or one sentence is enough.

| if you have | the question | what it decides |
|---|---|---|
| logged to a card that loses its power | [A record file with its room taken in advance, and the power cut in the middle: what did FAT leave you](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20record%20file%20with%20its%20room%20taken%20in%20advance%2C%20and%20the%20power%20cut%20in%20the%20middle%3A%20what%20did%20FAT%20leave%20you%3F&body=A%20record%20file%20with%20its%20room%20taken%20in%20advance%2C%20and%20the%20power%20cut%20in%20the%20middle%3A%20what%20did%20FAT%20leave%20you%3F%0A%0AAnswer%3A%20) | how MUF survives a cut ([MUF](MUF.md)) |
| compressed seismic or similar series | [Lossless coding of 24-bit seismic data on a small processor: what beats Steim-2 for you](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Lossless%20coding%20of%2024-bit%20seismic%20data%20on%20a%20small%20processor%3A%20what%20beats%20Steim-2%20for%20you%3F&body=Lossless%20coding%20of%2024-bit%20seismic%20data%20on%20a%20small%20processor%3A%20what%20beats%20Steim-2%20for%20you%3F%0A%0AAnswer%3A%20) | whether NRC is worth keeping ([NRC](NRC.md)) |
| written a lossless coder with prediction | [Linear prediction on a series far from zero: do you carry the mean, or take differences first](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20Linear%20prediction%20on%20a%20series%20far%20from%20zero%3A%20do%20you%20carry%20the%20mean%2C%20or%20take%20differences%20first%3F&body=Linear%20prediction%20on%20a%20series%20far%20from%20zero%3A%20do%20you%20carry%20the%20mean%2C%20or%20take%20differences%20first%3F%0A%0AAnswer%3A%20) | NRC's next predictor ([NRC](NRC.md)) |
| written a file tool as a web page | [A web page that works in a folder: what do you do in Firefox and Safari](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20web%20page%20that%20works%20in%20a%20folder%3A%20what%20do%20you%20do%20in%20Firefox%20and%20Safari%3F&body=A%20web%20page%20that%20works%20in%20a%20folder%3A%20what%20do%20you%20do%20in%20Firefox%20and%20Safari%3F%0A%0AAnswer%3A%20) | VMFE in Firefox and Safari ([VMFE](VMFE.md)) |
| looked for a fault in a device far away | [A boot log in 64 bytes a start: what do you wish yours had recorded](https://github.com/Project-NIC/NIC-SDK/issues/new?title=NIC-SDK%3A%20A%20boot%20log%20in%2064%20bytes%20a%20start%3A%20what%20do%20you%20wish%20yours%20had%20recorded%3F&body=A%20boot%20log%20in%2064%20bytes%20a%20start%3A%20what%20do%20you%20wish%20yours%20had%20recorded%3F%0A%0AAnswer%3A%20) | what the boot log holds ([boot log](BOOTLOG.md)) |

## The pages

- **One page owns each fact.** A format is defined once, on its page; the code follows the page.
- **Every fact cites its source:** the standard with its revision, the maker's document, the
  measurement; and gives the figure as the source gives it.
- **The form:** English; the decimal point, a space between thousands and before the unit (3.2 V,
  12 000 mAh); lines of 100 characters at most outside tables and links.
- **Prices are rough,** only an idea of what a thing costs: a part's price beside the part, with
  where it comes from, and what a whole unit costs in the README once it is known; a price that
  decides a choice stays in the `WHY.md` that tells it. No stock: it changes faster than the pages.
- **The three READMEs go together:** a change to `README.md` is made in `README.cs.md` and
  `README.ru.md` too, in the same place.
- **Links hold:** relative links and `#anchors` keep working; a moved section takes its links with
  it.
- **No project is named:** the SDK serves every project alike.

## The code

- **Two twins:** every format has a C and a Python side, and [`tests/`](tests/) holds them to each
  other, byte for byte; how each test runs is in the [README](README.md#where-to-find-what).
- A change to a format goes into its page first, then into both twins, then into the tests.

## Licence

By contributing you agree that your contribution is licensed as the repository is: the software
under the MIT licence ([`LICENSE`](LICENSE)).
