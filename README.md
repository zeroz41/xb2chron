# Xenoblade Chronicles 2

A work-in-progress matching decompilation of *Xenoblade Chronicles 2* for the Nintendo Switch 2, version 3.0.1:
C++ source that compiles to the same code as the game's executable, function for function, in its original
translation units.

Nothing from the game is included here. You need your own copy of the game to build it; see [Legal](#legal).

## Progress

[![Code matched]][progress page] [![Data matched]][progress page] [![Functions matched]][progress page]<br>
[![Code linked]][progress page] [![Data linked]][progress page] [![Units linked]][progress page]

[progress page]: https://zeroz41.github.io/xb2chron/
[treemap]: https://zeroz41.github.io/xb2chron/treemap.html
[Code matched]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fxb2chron%2Fbadges%2Fcode.json
[Data matched]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fxb2chron%2Fbadges%2Fdata.json
[Functions matched]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fxb2chron%2Fbadges%2Ffunctions.json
[Code linked]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fxb2chron%2Fbadges%2Fcode-linked.json
[Data linked]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fxb2chron%2Fbadges%2Fdata-linked.json
[Units linked]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fxb2chron%2Fbadges%2Funits-linked.json

Measured on the Switch 2 `main` from the latest build of `master`. The [progress page] breaks it down by unit and
function, and the [treemap] shows every function and data section as a tile sized by its bytes. A function is
matched when it compiles to the original's exact bytes. Code, data and units are linked when the build takes them
from compiled source instead of the original. Data includes `.bss`.

## Target

| | |
|---|---|
| Game | Xenoblade Chronicles 2 for Nintendo Switch 2, version 3.0.1 (`0400E95004038001`) |
| Executable | `main`, SHA-1 `4df9903acbad9ff6fc7070b51bad6a38aaf62e16` |
| Compiler | NintendoSDK 21.4.4's clang, reproduced with LLVM 19.1.7 (optimisation) and 22.1.8 (code generation) |

The Switch 2 version is the only one built. The project started on the Switch 1 version 3.0.1, where 31,862 of
35,531 functions matched and the rebuilt executable was identical to the original. That source is kept in
[archive/switch1/](archive/switch1/README.md) as donor code: the Switch 2 version is the same code base, and a
Switch 1 match is usually most of the way to a Switch 2 one. The Switch 1 versions 1.0.0 and 2.0.0 only supply
the original names ([Names](docs/architecture.md#names)).

## Building

You need Python 3.11 or newer and your own dump of the Switch 2 version 3.0.1 (its `.nup`, which includes the
update), on Linux (x86-64), Windows (x86-64) or macOS (Apple silicon).

1. Put the `.nup` in `rom/`.
2. Run:

       python3 configure.py
       ninja

   On Windows, `py configure.py`. Without Ninja installed, run the one `configure.py` installs: it prints its
   path.

`configure.py` uses any [zkit](https://github.com/zeroz41/zkit-gcnx) and [Ninja](https://ninja-build.org/) already
on your `PATH` (or installs them unpinned into `build/env` if missing), takes the executable out of the `.nup` and
downloads the compilers into `build/`. It finds the executable in your files by its SHA-1, whatever they are named.
If they are somewhere else, pass `--rom <path>`. After that, `ninja` is the build: it runs `configure.py` again by
itself when it or the project's settings change. `build/zkit` (`build\zkit` on Windows) runs zkit on this project.

The build rebuilds `main` as `build/XC2_SW2_301/link/main.nso` and checks it against the original's SHA-1. Code that
is not decompiled yet still comes from the original, so a passing build does not mean the decompilation is complete.

## Objdiff and the progress page

- **objdiff.** Download [objdiff](https://github.com/encounter/objdiff/releases) and open the repository folder
  in it. It reads the `objdiff.json` the build writes, rebuilds a unit when you save its source and shows each
  function next to the original.
- **Progress page.** Turn the report into a page you can browse by unit and function:

      python3 tools/progress_map.py build/XC2_SW2_301/report.json -o build/progress

  Then open `build/progress/index.html`, or `build/progress/treemap.html` for the treemap, in a browser. They
  are the pages the [progress page] and [treemap] links show for `master`.

## Working on it

- **Check for regressions.** Run `python3 tools/check_pr.py --save-baseline` before a change and
  `python3 tools/check_pr.py` after it, the same check CI runs on every pull request. It rebuilds `main.nso` and
  checks its SHA-1, compares the reports by original address (`tools/report_delta.py --check`) so renaming or
  moving functions never hides a lost match, and checks that no forbidden files are tracked.
- **Check source quality.** Run `python3 tools/source_quality.py` to see what decompiler debt your change adds or
  removes, and `python3 tools/case_labels.py` for numbered `switch` case labels. CI posts both in the pull request
  comment.
- **Start from the Switch 1 code.** `build/zkit progress --carry xc2_301` lists every function the
  Switch 1 decompilation matched and where it stands on Switch 2: exact, compiled but not exact yet, no source
  file, or not found. `archive/switch1/src/<unit>` is the Switch 1 version of `src/<unit>`.

[CONTRIBUTING.md](CONTRIBUTING.md) covers what a change can do and the rules for it.
[docs/architecture.md](docs/architecture.md) describes how the executable and the source tree are laid out.

## Credits

Built with [zkit](https://github.com/zeroz41/zkit-gcnx), [objdiff](https://github.com/encounter/objdiff),
[LLVM](https://llvm.org/) and [Ninja](https://ninja-build.org/). The game links zlib, libc++, the Mersenne Twister
and dlmalloc; [third_party/](third_party/README.md) lists the source adapted from them.

## Legal

This repository contains no game assets, no game files and no assembly or code copied from the game. The source was
written for this project, or adapted from the open-source projects credited above, to compile into the same machine
code as the original; the tables and strings the code uses are written out in it, as matching requires. Everything
else the build needs comes from your own legally obtained copy of the game, on your machine, when you build.

*Xenoblade Chronicles* is a trademark of Nintendo. This project is not affiliated with or endorsed by Nintendo or
Monolith Soft.

## License

[MIT](LICENSE). Code adapted from other projects keeps its own licence; [third_party/](third_party/README.md) lists
them.
