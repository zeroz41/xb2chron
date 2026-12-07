# Switch 1 archive

The decompilation of the original Nintendo Switch version 3.0.1 (the base game `0100E95004038000` and its 3.0.1
update combined; `main`, SHA-1 `55a82580cd6826cfb9ffbbb2da5fe9a4c5a4b4c8`), frozen when the project moved to the
Switch 2 version. Its last build matched 31,862 of 35,531 functions exactly, linked 503 of 869 units from source and
rebuilt `main` byte-identical to the original.

It is kept as donor code for the Switch 2 target, which shares most of its source. Nothing here is built.

| | |
|---|---|
| `src/`, `include/` | every file the Switch 1 build compiled or included, as that build saw them |
| `config/` | the Switch 1 `symbols.txt` and `splits.txt` |
| `report.json.gz` | the objdiff report of its last build |

A unit keeps its path: `archive/switch1/src/<unit>` is the Switch 1 version of `src/<unit>`.

## Using it

The project's `xc2_301` target reads this archive, so zkit answers questions about Switch 1 as before:

    python3 build.py zkit --target xc2_sw2_301 progress --carry xc2_301
    python3 build.py zkit --target xc2_301 lookup <name or address>

`progress --carry` lists where each function Switch 1 matched stands in Switch 2: exact, compiled but not exact
yet, no source file, or absent. `lookup` gives a function's Switch 1 address, unit and callers. Commands that read
the Switch 1 executable, such as `asm`, need it extracted first:
`python3 build.py zkit --target xc2_301 extract rom/switch1`.

Copy what you need into the main tree and change it there; the archive does not change.

## Rebuilding Switch 1

The tag `switch1-final` is the last commit that built Switch 1. Check it out, put the base game, its 3.0.1 update
and `prod.keys` in `rom/`, and run `python3 build.py zkit --target xc2_301 build --download-build-tools`.
