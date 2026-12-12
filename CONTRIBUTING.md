# Contributing

This is a matching decompilation: a function is done when its source compiles to exactly the original's bytes, in
the source file (unit) that owns its address, as a real member of its class, with names backed by evidence.
objdiff's report decides what matches. Use whatever tools you like and send a clean pull request.

## Setup

1. Build the project once: follow [Building](README.md#building) in the README.
2. The helper commands in this guide are [zkit](https://github.com/zeroz41/zkit-gcnx)'s. Run them with `zkit` on
   your `PATH` or through `build/zkit`: `zkit lookup 0x710067A41C` (`build\zkit ...` on Windows). `zkit doctor`
   checks your setup.
3. Get [objdiff](https://github.com/encounter/objdiff/releases) and open the repository folder in it. It shows
   each function next to the original and rebuilds the file when you save.

**Optional: Ghidra.** `zkit decompile <function>` shows Ghidra's decompilation of an original function. It needs
[Ghidra](https://github.com/NationalSecurityAgency/ghidra/releases) 11.3 or newer (with JDK 21), and one run of
`configure.py` with `--ghidra` (`python3 configure.py --ghidra`, or `py configure.py --ghidra` on Windows). Set
`GHIDRA_INSTALL_DIR` to the Ghidra folder unless it is on your `PATH` or in `/opt/ghidra`.

Never commit the game or anything made from it. `rom/`, `orig/`, `build/`, `build.ninja` and `objdiff.json` are
ignored by git for that reason.

[docs/architecture.md](docs/architecture.md) explains how the repository is organised: units, names, classes,
and the compiler.

## What you can work on

- **Match functions**: write C++ for a function that isn't matched yet, until objdiff reports it exact.
- **Carry Switch 1 matches**: `zkit progress --carry xc2_301` lists every function the Switch 1 decompilation
  matched that isn't exact on Switch 2 yet. Its Switch 1 source, `archive/switch1/src/<unit>`, is the place to
  start: copy what you need into `src/` and change it to Switch 2's code.
- **Define data**: a unit's tables, strings and variables in source, so its data matches.
- **Link a unit**: once everything in a unit matches, the build uses that unit's compiled code in the rebuilt
  game. `zkit unit --blocked` lists units that match but don't link yet, and what stops them.
- **Fix units**: move functions or data to the unit that really owns them, in `config/XC2_SW2_301/splits.txt`,
  with the evidence ([Units](docs/architecture.md#units)).
- **Name things**: real names for functions, classes, members and data, with the evidence in the same change.
- **Clean up matched code**: real types, members and names in place of what a first match left behind, without
  changing a byte ([Checking a change](#checking-a-change)).

## Working on a function

1. **Find its file.** `zkit lookup <address or name>` shows its unit, status, callers and callees; the source file
   is `src/<unit path>`. `zkit unit <unit>` shows the whole unit.
2. **Read the original.** `zkit asm <function>`, and with Ghidra, `zkit decompile <function>`.
3. **Write it** as a member of its class, using the class's header in `include/classes/` and the existing
   declarations of what it calls. Add the fields, static members and return types it needs to the header, named
   on evidence ([Classes](docs/architecture.md#classes)).
4. **Compare.** In objdiff, pick the unit and save. Or from the command line: `zkit compiled <function>` compares
   what is in `src/` with the original, and `zkit try <function> <file>` compiles a separate candidate file the
   same way. (`zkit try` stops after four tries of one function, a guard for AI agents; add `--force` to keep
   going.)
5. **Keep the functions in a file in address order.**

Things the original's source did that yours has to do too:

- **No file names or line numbers.** The game's own code prints neither: assertions are compiled out (`NDEBUG`)
  and its allocations pass an empty file name and line 0. The `#line` directives in the source are left from the
  Switch 1 version, which printed them; they don't change Switch 2's code.
- **The C library is the SDK's.** `include/string.h` and its neighbours declare what the game imports; the
  build never reads your system's headers. Add a declaration there when code needs one.
- **Empty destructors.** A destructor whose code stores its class's table and returns had a statement the build
  compiles away. clang skips the store for an empty body, so write a null statement (`;`) with a comment saying
  so.
- **Unknown fields** stay `pad_<offset>` arrays so the class keeps its layout. A field the code uses gets a name
  from what it demonstrably does (a setter that writes it, an assertion that names it), never `m_<offset>`.

## Checking a change

Before you start, build and save the result as your baseline:

    ninja
    python3 tools/check_pr.py --save-baseline

Then make your change and run the same check CI runs on every pull request:

    python3 tools/check_pr.py

It must end in `PASS`. It runs these checks, which you can also run one at a time:

- `ninja` rebuilds `build/XC2_SW2_301/link/main.nso` and checks it against the original's SHA-1.
- `python3 tools/report_delta.py build/XC2_SW2_301/baseline.json build/XC2_SW2_301/report.json --check` compares
  the reports by original address, so renames, splits and folds can't hide a loss: no exact function, linked unit
  or data range may go missing.
- **Clean tracked files**: checks that no game files, build outputs, scratch files or agent configs are tracked.

A change that must not change any code, such as a cleanup or a rename, is proven by comparing objects:
`zkit objects --save` before it, then build and `zkit objects --compare` after.

## Source quality

A byte match proves the code compiles to the original. It says nothing about whether the source reads as the
program's own C++. `tools/source_quality.py` counts what is still decompiler output in `src/` and `include/` and
compares your change with the commit it branched from on `master`:

    python3 tools/source_quality.py                         # working tree against master
    python3 tools/source_quality.py --base master --head my-branch
    python3 tools/source_quality.py --tree                  # whole-tree counts and the worst files

CI runs the same script from `master` on every pull request and adds the result to the CI comment: a table of the
checks the change moved, with what it removed and added, and every check by category in a collapsed table under it.
It never fails a pull request. Aim to remove more than you add and to add nothing on the lines you write. Every
check is a rule: a pattern on the text, a file name, or a relation read from the declarations, `symbols.txt` and
`splits.txt`, so a finding is never a guess. A finding is matched with the line it is on: a line that only moves
between files or functions, or a rename within the lines a hunk rewrites, counts as neither added nor removed, while
a finding on a new line is added even when its text matches debt removed elsewhere.

**Debt**, the total:

| Check | Finds | Write instead |
|---|---|---|
| `extern_c`, `local_decl` | `extern "C"` declarations, prototypes and `extern` data written in a source file (also inside a function body), of what another file defines | include the owner's header |
| `decl_mismatch` | a declaration of a free function or an `extern` variable that disagrees with its one definition, typedefs resolved | include the owner's header instead of the local declaration; where the two disagree, use the type the evidence proves and put one comment at the declaration stating the game fact that pins it |
| `header_extern_c` | `extern "C"` in a header on a function a C++ unit defines, read from `symbols.txt` and `splits.txt` | declare it with C++ linkage, as a member where it is one |
| `self_param` | `self` receivers in C++ files: `void widget_draw(Widget *self)` | a member function using `this` |
| `extern_c_cxx` | functions defined inside `extern "C"` whose symbol in `symbols.txt` is mangled | define it outside the `extern "C"` block |
| `mangled_itanium` | hand-mangled Itanium names in source: `_ZN2gf12GfMenuObject6updateEv` | the real C++ declaration or member call |
| `flat_name` | members spelled as C names: `GfObj__update` | a member or static member of the class |
| `raw_offset`, `offset_cast`, `punned_deref` | `(u8 *)p + 0x30`, `(Vec3 *)(p + 0x178)`, `*(f32 *)&x`, `*(s32 *)(p + 0x18)` | a field of the right type |
| `offset_member` | fields named after their offset: `unk_30`, `m_30c`, `field_96`, `unresolved_20`, `set_field_378`, `p->x7A`, `p->b9` | a name from evidence, or `pad_<offset>` for bytes nothing uses |
| `pad_access` | `pad_<offset>` fields the code reads or writes: `p->pad_3E = 0` | a named field: bytes the code uses are not padding |
| `offsetof_access`, `scalar_view` | `offsetof` used as an address, and an object read as an array of scalars, `((s16 *)this)[9]` | the field: `p->pos` |
| `byte_view` | a value read or written a byte at a time through a byte pointer to it: `((u8 *)&value)[3]` | the field the bytes belong to, or a shift and mask on the value |
| `byte_count` | memory copies, fills and allocations given their byte count as a number: `memcpy(dst, src, 0x30)` | `sizeof` the object, type or field (or `count * sizeof` one element) |
| `size_assert`, `blob_type` | hand-written `typedef char check[sizeof(T) == 8 ? 1 : -1];`, size-named copy types `ByteBlock_28` | `static_assert`; the real type being copied |
| `overlay_type` | structs no file uses as a type, only casts pointers to, that start with padding or are one array | the fields in the class or data they overlay |
| `fp_cast`, `string_cast` | calls through function-pointer casts, string literals cast to integers or `void *` | a declared function or typed pointer; a `const char *` parameter |
| `address_int` | `saddr` and `uaddr` holding addresses as integers | a pointer to what the address holds |
| `fn_cast` | a function, or a value, cast to a function-pointer type it does not have | give the function, table or parameter the signature it is called with |
| `this_alias`, `alias_macro`, `cast_macro`, `ptr_int_roundtrip` | `Widget *self = (Widget *)this;`, `#define obj ((T *)this)`, casting macros, casts between pointers and integers | `this` and the class's fields; real declarations and members; the pointer's real type |
| `repeat_cast` | one name or member chain cast to the same pointer type more than once in a function | a parameter, local or field declared with that type |
| `redundant_cast`, `void_value`, `cross_cast`, `pointer_as_int` | casts to the type a value already has; `void *` locals/params cast back to a type; casts between unrelated classes; pointers cast to integers | declare the value with its real type |
| `void_arg`, `void_table`, `byte_new`, `static_this` | `void *` casts on arguments, tables of `void *`, `operator new(0x1C)`, `Widget::update(this, dt)` | typed parameters, typed tables, `new Widget`, `update(dt)` |
| `void_function` | functions kept as `void *` | a function-pointer typedef for the field, variable or parameter |
| `decomp_temp`, `stack_local`, `arg_name`, `ghidra_temp`, `ghidra_type`, `m2c_macro` | `temp_r3`, `sp1C`, `arg0`, `param1`, `iVar1`, `undefined4`, `M2C_FIELD` | names for what they hold, real types |
| `register_name`, `decomp_label`, `permuter_var`, `no_op` | register-named locals/params, `goto block_12;`, `new_var2`, `x = x;`, `if (0)` | meaningful names, structured control flow, nothing |
| `address_comment` | comments naming an address in the executable or a placeholder: `// moved from 0x71006010E0`, `// was fn_71006010E0` | nothing; where code came from belongs in commit history |
| `data_label`, `function_placeholder`, `address_in_name`, `address_type`, `address_ident`, `hash_type`, `hex_name` | names built from addresses or hex numbers: `lbl_7100E16000`, `fn_71006010E0`, `TUnk_00E16000`, `set_mode_0x15` | a name from evidence; without evidence, keep the placeholder |
| `number_name`, `vague_name` | names built on a constant (`set_flag_400`) or saying nothing (`controller_stuff`, `m_smth`) | name by evidence; rename names the code proves wrong |
| `param_name_split` | a parameter with a placeholder name on one side and a real name on the other (`f(int arg0);` / `f(int count) {`) | the real name on both sides |
| `vtable_symbol`, `hand_vtable`, `filler_virtual`, `slot_name`, `local_virtual` | vtables written by hand, `_ZTV...`, `vfunc_67`, `vf12`, virtuals declared in a `.cpp` file | virtual functions declared in the class's header |
| `address_unit` | units and headers named after an address: `unit_7100652854.cpp` | fold it into its unit, or name the unit from evidence |
| `local_class`, `duplicate_class`, `duplicate_decl` | classes declared in `.cpp` files or multiple files; free function prototypes in multiple headers | one declaration per class/function, in its owning header |
| `misplaced_unit`, `misowned_member` | units in `unk/` or split away from their header/family; member functions touching nothing of their class hierarchy | move to the owning folder or class |
| `retype_macro`, `inline_asm` | `#define` re-typings of globals, assembly in source | real declarations; see the assembly rule below |

**Members in the wrong class** are reported next to the total, not in it: `this_cast` (`this` cast to an unrelated class) and `subobject_call` (a function named for the calling class called on part of it).

**Symbols.** Renamed or new names in `config/XC2_SW2_301/symbols.txt` are flagged when they are flat C names, still built from an address, or named after a vtable slot.

**Numbered case labels** are listed by `python3 tools/case_labels.py`, not counted in the total: `switch` statements whose labels are bare numbers (`case 3:`). Where the executable names the values, write an enum. CI shows the counts before and after a pull request and lists the switches it adds or changes.

## Rules

- Nothing that matches or links today may stop matching or linking.
- One source file per unit, functions in address order, class declarations in `include/`.
- No assembly. A function that can only be matched with it stays unmatched. (The traps the original's compiler
  wrote, `udf #0x8002`, need none: the build rewrites clang's trap, `brk #1`, to that instruction.)
- No data from the game beyond what its code needs: no textures, models, sounds, text or other assets.
- Write source, not decompiler output: class members and real types, not raw pointer offsets, `void *`
  parameters, hand-mangled names, decompiler macros or hand-written vtables.
- Comment what the code can't say itself: the evidence for a name, why a statement has an odd shape, what is still
  missing. Never point at files outside the repository.
- Names come from evidence ([Names](#names)). If there is none, keep the placeholder; never guess.
- Code copied or adapted from another project keeps its notices. Add the project to
  [third_party/README.md](third_party/README.md), with its license under `third_party/LICENSES/` if its terms
  require a copy.

## Names

The names in `config/XC2_SW2_301/symbols.txt` are the game's original ones, carried over from the Switch 1 versions
1.0.0 and 2.0.0 and the Switch 1 decompilation where the code proves them ([Names](docs/architecture.md#names)). A
placeholder (`fn_<address>` for a function, `lbl_<address>` for data) means nothing has proven a name yet.

Evidence that can name something: strings tied to the code, the vtable a constructor installs, `this` passed from
methods with proven names, or the function 1.0.0 or Switch 1 had in the same place. Data the symbols leave unnamed
can get a proposed name, with a comment giving its `lbl_<address>`. A rename changes every file that uses the
symbol.

## Pull requests

- Keep a pull request to one piece of work, such as one class or one unit, so it is quick to review. A bigger one
  is welcome too when all of it is solid, such as many related functions across several units: say in the
  description what it covers.
- Title it with the result: `Match GfMenuObjOCG`, `Link ui_input_pad.cpp`, `Name the quest task functions`.
- Give the evidence for any unit boundary or name in the description.
- Base it on the current `master`, and run the checks again after rebasing.
- Commit messages are one short line in plain words, under your own name. Pull requests are squash-merged.

## CI

Every pull request is built on the project's own build machine, which has the game's executable, and runs
`python3 tools/check_pr.py` against the commit it starts from. CI then runs `tools/source_quality.py` and
`tools/case_labels.py` from `master` and comments the result on the pull request: each check, what changed in
matched and linked code, data, functions and units, and the advisory source quality and case-label reports. A
first-time contributor's pull request waits for a maintainer to start its run.

When a pull request is merged, the [progress page](https://zeroz41.github.io/xb2chron/), the
[treemap](https://zeroz41.github.io/xb2chron/treemap.html) and the README's badges update by themselves via
`tools/progress_map.py`.
