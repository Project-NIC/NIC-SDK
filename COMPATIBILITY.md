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
| the Python tools and the tests (`tools/*.py`, `tests/`) | ✓ | ✓ | ✓ | — | — | Python 3.8 or later [1]; ObsPy for miniSEED read by `nrcmeasure.py` and one check of `test_mseed.py`, SciPy for `test_iaga_reference.py`, Node for `test_vmfe.py` and Playwright for its run of the page | Linux, Python 3.13 |
| the C cores and the C tools (`muf/`, `mlf/`, `nrc/`, `mseed/`, `iaga/`, `bootlog/`, `tools/*.c`) | ✓ | ✓ | ✓ | — | — | a C11 compiler, `mlf/` and `nrc/` C99; the standard library alone | Linux, GCC 13 |
| `muf_view` in a page (WebAssembly) | Chrome 57, Edge 16, Firefox 52, Opera 44 | the same, Safari 11 | Chrome 57, Firefox 52 | Chrome 57, Firefox 52, Samsung Internet 7.0 | Safari 11 (iOS 11), and the browsers there on its engine | `WebAssembly.instantiate` [2]; the page's own features may ask more | Node 22; Chromium, in a page of a project that carries it |
| `muf_view` built and its test (`test_view.py`), VMFE's C built (`vmfe/build.sh`) | untried | untried | ✓ | — | — | clang with WASI's libc, Node | Linux, clang 18, Node 22 |
| [VMFE](VMFE.md), folders opened | Chrome 108, Edge 108, Opera 94 | the same | the same | Chrome 132, Samsung Internet 29 | — | `showDirectoryPicker`, and for the page's look the unit `dvh` [2] | Linux, Chromium 159, the page opened from the disk; a phone only as a narrow window with touch |
| VMFE, files opened one by one | Chrome 108, Edge 108, Opera 94, Firefox 101 | the same, Safari 15.4 | Chrome 108, Edge 108, Opera 94, Firefox 101 | Chrome 108, Firefox 101, Samsung Internet 21 | Safari 15.4 (iOS 15.4), and the browsers there on its engine | the unit `dvh`, the newest thing the page uses [2] | Linux, Chromium 159 |
| the nRF modules (`nrf/`) | Windows 11, x64 | macOS 26, ARM64 | Ubuntu 24.04 LTS, x64 | — | — | the nRF Connect SDK v3.4.0 [3] | built on Linux; run on no hardware |

## Why not elsewhere

- **The tools on a phone:** Python and a C compiler are a computer's; the records come to a
  computer as files and are read there.
- **`muf_view`'s and VMFE's build on Windows and macOS:** untried. The page itself needs no build.
- **VMFE's folders in Firefox and Safari:** neither has `showDirectoryPicker` [2]; what the page
  writes goes there to the downloads.
- **The nRF modules:** they are code for a unit, built with the nRF Connect SDK; the systems in the
  table are the ones Nordic builds and tests it on, x64 or ARM64 as given, and no other is
  supported by Nordic [3].

## Sources

1. The lowest Python by the code's syntax and library, found by vermin 1.6
   ([pypi.org/project/vermin](https://pypi.org/project/vermin/)); ObsPy and SciPy have floors of
   their own.
2. MDN's browser compatibility data 8.1.14, `webassembly.api.instantiate_static`,
   `api.Window.showDirectoryPicker`, `css.types.length.viewport_percentage_units_dynamic`
   ([github.com/mdn/browser-compat-data](https://github.com/mdn/browser-compat-data)). On an
   iPhone a browser is built on WebKit, Safari's engine, unless Apple allows it another in the EU
   or Japan (Apple, App Review Guidelines, 2.5.6,
   [developer.apple.com](https://developer.apple.com/app-store/review/guidelines/)).
3. Nordic, nRF Connect SDK v3.4.0, *Requirements reference*, "Supported operating systems
   (firmware)" (`doc/nrf/installation/recommended_versions.rst`).
