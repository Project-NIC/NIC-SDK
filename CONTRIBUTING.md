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
