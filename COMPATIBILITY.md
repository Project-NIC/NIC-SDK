<div align="center">

# Compatibility

**What runs on which system, from which version, and why not elsewhere.**

↑ [NIC-SDK](README.md)

</div>

---

Every line rests on its maker's own page, the sources numbered at the end. **Tried** says where it
has run; the rest is by the documents alone. The SDK's parts run on a computer, in a browser or in
a unit; none of them is an application for a phone. A dash: not made for it.

| part | Windows | macOS | Linux | Android | iPhone, iPad | what it needs | tried |
|---|---|---|---|---|---|---|---|
| the Python tools and the tests (`tools/*.py`, `tests/`) | ✓ | ✓ | ✓ | — | — | Python 3.8 or later [1]; ObsPy for miniSEED read by `nrcmeasure.py` and one check of `test_mseed.py`, SciPy for `test_iaga_reference.py` | Linux, Python 3.13 |
| the C cores and the C tools (`muf/`, `mlf/`, `nrc/`, `mseed/`, `iaga/`, `bootlog/`, `tools/*.c`) | ✓ | ✓ | ✓ | — | — | a C11 compiler, `mlf/` and `nrc/` C99; the standard library alone | Linux, GCC 13 |
| `muf_view` in a page (WebAssembly) | Chrome 57, Edge 16, Firefox 52, Opera 44 | the same, Safari 11 | Chrome 57, Firefox 52 | Chrome 57, Firefox 52, Samsung Internet 7.0 | Safari 11 (iOS 11), and the browsers there on its engine | `WebAssembly.instantiate` [2]; the page's own features may ask more | Node 22; Chromium, in a page of a project that carries it |
| `muf_view` built and its test (`test_view.py`) | untried | untried | ✓ | — | — | clang with WASI's libc, Node | Linux, clang 18, Node 22 |
| the nRF modules (`nrf/`) | Windows 11, x64 | macOS 26, ARM64 | Ubuntu 24.04 LTS, x64 | — | — | the nRF Connect SDK v3.4.0 [3] | built on Linux; run on no hardware |

## Why not elsewhere

- **The tools on a phone:** Python and a C compiler are a computer's; the records come to a
  computer as files and are read there.
- **`muf_view`'s build on Windows and macOS:** untried.
- **The nRF modules:** they are code for a unit, built with the nRF Connect SDK; the systems in the
  table are the ones Nordic builds and tests it on, x64 or ARM64 as given, and no other is
  supported by Nordic [3].

## Sources

1. The lowest Python by the code's syntax and library, found by vermin 1.6
   ([pypi.org/project/vermin](https://pypi.org/project/vermin/)); ObsPy and SciPy have floors of
   their own.
2. MDN's browser compatibility data 8.1.14, `webassembly.api.instantiate_static`
   ([github.com/mdn/browser-compat-data](https://github.com/mdn/browser-compat-data)). On an
   iPhone a browser is built on WebKit, Safari's engine, unless Apple allows it another in the EU
   or Japan (Apple, App Review Guidelines, 2.5.6,
   [developer.apple.com](https://developer.apple.com/app-store/review/guidelines/)).
3. Nordic, nRF Connect SDK v3.4.0, *Requirements reference*, "Supported operating systems
   (firmware)" (`doc/nrf/installation/recommended_versions.rst`).
