# How the project is organised

What you need to know to find your way around the code and the repository. [CONTRIBUTING.md](../CONTRIBUTING.md)
says how to work on a function; this page explains what you are looking at.

## The game's code

The project targets one version of the game: the Nintendo Switch 2 version 3.0.1 (`0400E95004038001`). The
Switch 1 versions are a source of names and of code ([Names](#names), [Switch 1](#switch-1)).

The game's code is one executable, `main`. The package's other code modules (`rtld`, `sdk`, `subsdk0` to
`subsdk3`) are not part of this project.

`main` loads at `0x7100000000`. Names, comments and the tools use full addresses, such as `fn_71006010E0` or
`zkit lookup 0x71006010E0`. `symbols.txt` and `splits.txt` give offsets from the start of `main` instead
(`.text:0x006010E0`).

| Section | Range | Holds |
|---|---|---|
| `.text` | `0x7100000000`–`0x7100BEFE40` | the code |
| `.rodata` | `0x7100BFFFC0`–`0x7100C62EAC` | the game's constants: strings, numbers, tables (the rest of the read-only segment, `0x7100BF0000`–`0x7100E15E18`, is mostly the linker's: relocations, dynamic symbols and unwind tables) |
| `.data` | `0x7100E16000`–`0x7100E95480` | initialised variables and virtual tables, after the list of static initializers (`.init_array`); the linker's `.got` is in it too |
| `.bss` | `0x7100E95480`–`0x71018FB0C0` | zero-initialised variables |

It was built without RTTI and without C++ exceptions, and it exports almost no symbols. So Switch 2's `main` alone
names nothing: the names come from the Switch 1 versions of the game (see [Names](#names)).

## The repository

| Path | What it is | Edit it? |
|---|---|---|
| `src/` | the decompiled source: one file per original source file ([unit](#units)), at its original path | yes |
| `include/` | headers: the game's own (by folder, like `src/`), the SDK's C library (`string.h`, `math.h`, ...) and the SDK's settings for libc++ (`__config_site`, ...) | yes |
| `include/classes/` | one header per class with a virtual table ([Classes](#classes)) | yes, by hand |
| `config/XC2_SW2_301/symbols.txt` | every function and data object in `main`: name, address, size | to name things |
| `config/XC2_SW2_301/splits.txt` | which unit owns each address range | to fix a unit |
| `config/XC2_100/` | the same for the Switch 1 version 1.0.0, where most names come from: its [symbols](../config/XC2_100/symbols.txt) and [splits](../config/XC2_100/splits.txt). A reference only; 1.0.0 is not built | no |
| `archive/switch1/` | the decompilation of the Switch 1 version 3.0.1, kept as donor code ([Switch 1](#switch-1)) | no |
| `xc2.project.json` | the build's settings: the original's SHA-1, the compilers and their flags, the progress categories, and the archived Switch 1 target | rarely |
| `build.py` | the build | rarely |
| `third_party/` | notices of the open-source code the game links (zlib, libc++, ...) | when adding such code |
| `rom/`, `orig/`, `build/` | your game files, the executable the build takes out of them, and the build's output | never committed |

After a build, `build/XC2_SW2_301/report.json` is objdiff's report (what matches), `build/progress/` the progress
pages, and `build/XC2_SW2_301/link/main.nso` the rebuilt executable.

## Units

A unit is one original source file: one `.cpp` in `src/`, compiled to one object, owning a range of code and data
in `main`. Switch 2's `main` names none of the game's files, but the Switch 1 version's assertions printed them, as
they were on the developers' machines: `D:/Monolithsoft/BF2/prog/application/BF2/gf/gf_menu_hud.cpp` is unit
`src/application/BF2/gf/gf_menu_hud.cpp`. Switch 2 was built in `C:\Monolithsoft\BFUG2\prog` (`main` keeps the path
of the build's output, `C:\Monolithsoft\BFUG2\prog\application\BF2\Ounce64\Rom_Final\BF2.nss`), and the build
compiles each unit under that path.

- `src/application/BF2/`: the game. `gf/` (the game framework: objects, menus, fields, data), `ui/`,
  `framework/`, `battle/`, `execute/`, `minigame/`, `plugin/`.
- `src/libs/`: Monolith Soft's libraries: `monolib_mm` (namespace `ml`), `mcl/mm_lib` (`mm`: maths, containers,
  threads), `anmlib` (animation), `eflib` (effects), `wndlib` (wind), `aiLib`, `skdlib`.
- Top-level folders and files of `src/` (`ui/`, `ml/`, `fw/`, `grlib/`, `File.cpp`, ...): code whose file the game
  never names, placed by its namespace and its position in the executable.
- `AkAudiolib/`, `Plugins/`, `samples/Plugins/`, `source/SpatialAudio/`: Wwise, Audiokinetic's sound engine,
  which the Switch 2 version links. Its code names its own files (`D:/wwise/SDK/source/...`).
- `unit_<address>.cpp`: a unit whose original file name is unknown. A class-named file (such as
  `AddBlendTree.cpp`) is the same: named after its main class until evidence names the file.

A unit **links** when every function and data object in it matches: the build then takes that part of the game
from the compiled source instead of from the original, and the result must still be identical. `zkit unit
--blocked` lists units that match but don't link yet, and why.

**If a unit boundary looks wrong**, these are the kinds of evidence that place a function, strongest first:
the file its own code names (`__FILE__`: Switch 1's assertions, Wwise); being an inline or template copy emitted
right after the first code in that unit that uses it; a static initializer, which always ends its unit; the class
it belongs to (a class's non-inline functions are compiled in one file); Switch 1's units and 1.0.0's; and data
that only one run of code uses. A change to `splits.txt` should say which of these it rests on.

## Names

Switch 2's `main` names almost nothing, but the Switch 1 versions of the game do. They are used only for that and
as donor code; the project does not build them:

- **1.0.0** exports nearly every symbol: 49,128 of its 49,907 functions and 5,221 data objects, with their
  original mangled names.
- **2.0.0** survives as an IDA Pro export with original names too. It names code the updates added after 1.0.0
  and corrects some of 1.0.0's.
- **3.0.1**, the Switch 1 decompilation ([Switch 1](#switch-1)): its names, and its source compiled with the
  Switch 2 compilers, which names the Switch 2 functions it compiles to.

Switch 2's 3.0.1 is the same code base, rebuilt with a newer compiler, so most of its functions are Switch 1
functions, recognised by their code, what they refer to and their place between already-named functions. A
function whose source compiles to exactly its code is named by that source.

A name is only carried over when the evidence allows exactly one. Everything else keeps a placeholder until
evidence replaces it:

| Placeholder | Means |
|---|---|
| `fn_<address>` | a function with no proven name (code Switch 2 or an update added or changed) |
| `lbl_<address>` | a data object with no proven name |
| `TUnk_<offset>` | a class whose name is unknown, named after its virtual table's offset in `main` |
| `vf<slot>` | a virtual function whose name is unknown |
| `pad_<offset>` | class fields nothing has explained yet |

Never guess a name. CONTRIBUTING.md's [Names](../CONTRIBUTING.md#names) section says what counts as evidence.

## Classes

The game has no RTTI, but its virtual tables say a lot: a table names nearly every slot (from 1.0.0), and its
layout shows the class's bases. `include/classes/` has a header for each class with a table, first generated from
Switch 1's tables; where a Switch 2 table differs (some gained slots), its header follows Switch 2. Each declares
its bases and its virtual functions in slot order.

The headers are a starting point. They don't know fields, return types (they say `void` until code proves one)
or bases no table shows. Add those by hand as functions need them, named on evidence. A header that can't
reproduce its table yet says why at its top.

## Compiler and flags

The game was built with the clang of NintendoSDK 21.4.4, a fork of LLVM that is not public. The build reproduces
it with official LLVM releases, in two stages: clang 19.1.7 optimises each file to bitcode, and clang 22.1.8
generates the code from it. The flags are:

    --target=aarch64-none-elf -mcpu=cortex-a78c -mtune=cortex-x1 -Xclang -target-feature
    -Xclang +disable-latency-sched-heuristic -fPIC -O3 -mbranch-protection=pac-ret+b-key -fno-exceptions -fno-rtti
    -fno-slp-vectorize -fno-vectorize -mllvm -partial-unrolling-threshold=64 -mllvm -unroll-runtime-multi-exit=false
    -fno-strict-aliasing -ffunction-sections -fdata-sections -fno-asynchronous-unwind-tables -funwind-tables
    -std=gnu++14 -nostdlibinc -g -DNDEBUG -mno-implicit-float

`xc2.project.json` holds them, and the build uses them for every file (mm_lib, aiLib, anmlib, wndlib and skdlib
add a define of their own). The CPU, tuning and target features are attributes in the bitcode, so they only take
effect when the first stage sees them.

Where the fork is measured to differ from the official releases, zkit changes them the same way on every host. The
downloads are checked by SHA-256, and the changed copies are kept beside them. `xc2.project.json` names each change:

- the optimiser evaluates a file's static constructors at compile time, but gives up on all of them when they
  initialise a `const` object (`ctor-evaluation-stops-at-invariant-start`);
- the code generator doesn't split a large constant offset into an `add` and the load's own offset
  (`no-large-offset-merge`), doesn't hoist a constant's `fmov` out of the loop that uses it (`licm-cheap-copies`),
  and folds a pointer's increment into a load (`ldr x0, [x20], #8`) only when both are in one block
  (`no-successor-update-merge`);
- libc++'s `vector` destroys its elements as the SDK's copy does (`vector-destruct-end-first`);
- a trap is `udf #0x8002`, not clang's `brk #1`.

The game was linked with lld's relaxations: a load from the GOT next to its `adrp` became an `add`, and an
`adrp`+`add` within 1 MB became `nop`+`adr`. The build compares with them folded back, so source never has to deal
with them.

What the flags mean for the code you write:

- **No file names or line numbers.** Assertions are compiled out (`-DNDEBUG`), and the game's allocations pass an
  empty file name and line 0. `__FILE__` and `__LINE__` never show in the game's own code.
- **No host headers** (`-nostdlibinc`). The C library is the SDK's, declared in `include/`; add a declaration
  there when code needs one. The C++ library is libc++ 19.1.7, downloaded with the compilers, with the SDK's
  settings for it in `include/` (`__config_site`, `__assertion_handler`, `__external_threading`).
- **One section per function** (`-ffunction-sections`). The linker dropped functions nothing called. A call to a
  function in the same file is an ordinary relocated call.
- **No strict aliasing, no vectorisers, no implicit floating point.** The compiler never moves memory through
  vector registers on its own. Where the original does (`ldr q`, `str q`, NEON arithmetic), the source uses NEON
  types, as `mm::Vec3` and `mm::Mat44` do.
- **`-g` doesn't change the code.** It is kept from Switch 1, where it did. On Switch 2, turning it off made no
  difference to the whole tree's matches.

The `+arith-bcc-fusion` target feature is left out. Measured over the whole tree, leaving it out makes 76 functions
match and loses 14, and `+cmp-bcc-fusion` and `+arith-cbz-fusion` do no better. The 14 functions that need it,
whose cause is still open, are:

- the nine `ui::UIUtil::make*FileName`
- `btl::BladeArtsManager::GetButtonChallengeID` and `GetTargetHandle`
- `gmk::GmkManager::collectGameObjsUnbound<GmkMob>` and `<GmkRoutedMob>`
- `gf::GfGameSalvage::setPartyDisp`

## Data

Data is matched like code: each unit defines its own tables, strings and variables, in source, at the addresses
`splits.txt` gives it.

The linker kept one copy of each string literal and each 4- and 8-byte constant for the whole executable, so a
literal belongs to the first unit that uses it. Each unit's other read-only data (tables) follows in link order.
An inline function's static or a template's table is in every unit that uses it, and the linker kept the first
copy.

Never copy data the code does not use: no textures, models, sounds, text or other assets.

## Switch 1

The project began as a decompilation of the Switch 1 version 3.0.1: the base game and its 3.0.1 update, combined
(`main`, SHA-1 `55a82580cd6826cfb9ffbbb2da5fe9a4c5a4b4c8`), built with clang 3.9.1. 31,862 of its 35,531
functions matched, and its rebuilt `main` was identical to the original. It is frozen in
[archive/switch1/](../archive/switch1/README.md): every source file and header that build used, its symbols and
splits, and its last report. The tag `switch1-final` is the last commit that built it.

`xc2.project.json` keeps it as the target `xc2_301`, with no build, so zkit still answers questions about it:
`zkit progress --carry xc2_301` lists where each function it matched stands on Switch 2, and
`zkit --target xc2_301 lookup <name or address>` finds a function there.

A Switch 1 match is a start, not an answer: Switch 2's compiler chooses and orders instructions differently, some
classes changed layout, and some code changed. `archive/switch1/src/<unit>` is the Switch 1 version of
`src/<unit>` where the unit kept its name. A few Switch 1 units are split into several units on Switch 2.

## Redoing the name transfer

Maintainers only. `zkit analyze` names the target from the donors in zkit's cache (`zkit signatures list`):
executables with names, such as 1.0.0's `main` with `config/XC2_100/` and Switch 1 3.0.1's with
`archive/switch1/config/`, and compiled objects (`zkit signatures build <name> --objects <folder>`), which name
the functions they compile to. Rebuild a source-built donor after the source changes, or it names nothing new.

    zkit signatures build xc2_100 --image orig/XC2_100/main --symbols config/XC2_100/symbols.txt \
        --splits config/XC2_100/splits.txt
    zkit analyze --out build/XC2_SW2_301/analysis

`build/XC2_SW2_301/analysis/analysis.json` then lists the evidence for every name it proposes. Take a name into
`symbols.txt` only where the evidence allows exactly one. 2.0.0's IDA export is not in the repository and is read
through its own signatures (`xc2_200`).
