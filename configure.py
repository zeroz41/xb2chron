#!/usr/bin/env python3
"""Set up the build of the Xenoblade Chronicles 2 decompilation (Nintendo Switch 2, version 3.0.1); `ninja` then
builds it. Needs Python 3.11 or newer.

    python3 configure.py                 set up the build, with the game from rom/
    python3 configure.py --rom PATH      take the game from PATH instead: its package, or a folder holding it
    python3 configure.py --keys FILE     use this prod.keys (a .nsp or .xci needs them; a .nup does not)
    python3 configure.py --ghidra        also install pyghidra in build/env for `zkit decompile` (Ghidra is separate)
    python3 configure.py --zkit SPEC     install or use this zkit (pip requirement, local checkout or executable)
    python3 configure.py --upgrade-tools upgrade zkit and Ninja inside build/env

Uses any `zkit` and `ninja` already installed on PATH without pinning versions or creating a virtualenv. If either
is missing (or `--zkit` / `--ghidra` / `--upgrade-tools` is passed), installs it unpinned into `build/env` once.
zkit then extracts the game's executable (orig/), downloads the compilers (build/) and writes `build/build.ninja`,
and this script writes `build.ninja` around it. Delete `build/` to start over.
"""
from __future__ import annotations

import argparse
import os
import platform
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
PROJECT = ROOT / "xc2.project.json"
BUILD = ROOT / "build"
ENV = BUILD / "env"
TARGET = "xc2_sw2_301"  # the project's target: the Switch 2 executable (archive/switch1 has the Switch 1 one)
EXECUTABLE = ROOT / "orig" / "XC2_SW2_301" / "main"
ROMS = ROOT / "rom"
GAME_FILES = (".nup", ".nsp", ".xci", ".nsz", ".xcz")
MANIFEST = ROOT / "build.ninja"          # this script's: runs it again, and includes zkit's
BUILD_MANIFEST = BUILD / "build.ninja"   # zkit's: the build itself, rewritten when its inputs change

ZKIT_DEFAULT = "zkit @ https://github.com/zeroz41/zkit-gcnx/archive/refs/heads/master.zip"


def fail(message: str) -> None:
    sys.exit(f"\n{message}")


def scripts() -> Path:
    return ENV / ("Scripts" if os.name == "nt" else "bin")


def env_python() -> Path:
    return scripts() / ("python.exe" if os.name == "nt" else "python")


def env_ninja() -> Path:
    return scripts() / ("ninja.exe" if os.name == "nt" else "ninja")


def with_extra(spec: str, extra: str) -> str:
    """The pip requirement for zkit from spec with optional dependency `extra`."""
    name, at, url = spec.partition(" @ ")
    if at:
        return f"{name.strip()}[{extra}] @ {url.strip()}"
    if "://" in spec:
        return f"zkit[{extra}] @ {spec}"
    return f"{spec}[{extra}]"


def ensure_venv() -> None:
    if env_python().is_file():
        return
    made = subprocess.run([sys.executable, "-m", "venv", str(ENV)])
    if made.returncode != 0 or not env_python().is_file():
        shutil.rmtree(ENV, ignore_errors=True)
        fail("Could not make a Python environment. On Debian or Ubuntu, install python3-venv "
             "(sudo apt install python3-venv) and run this again.")


def has_env_zkit() -> bool:
    if not env_python().is_file():
        return False
    return subprocess.run([str(env_python()), "-c", "import zkit"],
                          stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL).returncode == 0


def resolve_tools(spec: str | None, ghidra: bool = False, upgrade: bool = False,
                  regenerate: bool = False) -> tuple[list[str], bool]:
    """Return (zkit_argv_prefix, installed_anything).

    Prefers system `zkit` and `ninja` on PATH unless overridden (`--zkit`, `--ghidra`, `--upgrade-tools`).
    Falls back to installing unpinned tools into `build/env` only when missing.
    """
    stamp = ENV / "installed.txt"
    before = stamp.read_text(encoding="utf-8") if stamp.is_file() else ""
    ghidra = ghidra or "ghidra" in before.splitlines()

    if spec and Path(spec).is_file() and os.access(spec, os.X_OK):
        zkit_cmd = [spec]
        need_zkit_venv = False
    else:
        system_zkit = None if (spec or ghidra or upgrade) else shutil.which("zkit")
        if system_zkit:
            zkit_cmd = [system_zkit]
            need_zkit_venv = False
        else:
            zkit_cmd = [str(env_python()), "-m", "zkit.cli"]
            need_zkit_venv = True

    need_ninja_venv = shutil.which("ninja") is None and not env_ninja().is_file()
    if regenerate:
        return zkit_cmd, False

    packages: list[str] = []
    target_spec = spec or ZKIT_DEFAULT
    zkit_req = with_extra(target_spec, "ghidra") if ghidra else target_spec
    if need_zkit_venv:
        already = has_env_zkit() and (not spec or spec in before.splitlines()) and (not ghidra or "ghidra" in before.splitlines())
        if upgrade or not already:
            packages.append(zkit_req)
    if need_ninja_venv or (upgrade and env_ninja().is_file()):
        packages.append("ninja")

    if not packages:
        return zkit_cmd, False

    print(f"Setting up build/env ({', '.join(p.split(' @ ')[0] for p in packages)})...", flush=True)
    ensure_venv()
    cmd = [str(env_python()), "-m", "pip", "install", "--quiet", "--disable-pip-version-check"]
    if upgrade or (spec and spec not in before.splitlines()):
        cmd += ["--upgrade", "--force-reinstall"]
    cmd += packages
    installed = subprocess.run(cmd)
    if installed.returncode != 0:
        fail("Installing build tools failed (see above). Install `zkit` and `ninja` on PATH or check the "
             "internet connection and run this again.")
    lines = [target_spec] if need_zkit_venv else []
    if ghidra:
        lines.append("ghidra")
    if env_ninja().is_file():
        lines.append("ninja")
    stamp.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return zkit_cmd, True


def tool_path() -> str:
    """PATH for zkit: system first, then build/env's bin/Scripts if present."""
    path = os.environ.get("PATH", "")
    extra = scripts()
    return f"{path}{os.pathsep}{extra}" if extra.is_dir() else path


def write_launcher(zkit_cmd: list[str]) -> None:
    """build/zkit (build\\zkit.cmd on Windows): runs the configured zkit on this project, from anywhere."""
    project = str(PROJECT)
    if os.name == "nt":
        escape = lambda text: text.replace("%", "%%")
        argv = " ".join(f'"{escape(part)}"' for part in zkit_cmd)
        text = ("@echo off\r\n"
                "rem Written by configure.py: runs zkit on this project, e.g. `build\\zkit progress`.\r\n"
                "setlocal\r\n"
                f'set "PATH=%PATH%;{escape(str(scripts()))}"\r\n'
                f'{argv} --project "{escape(project)}" %*\r\n'
                "exit /b %ERRORLEVEL%\r\n")
        (BUILD / "zkit.cmd").write_text(text, encoding="utf-8", newline="")
        return
    launcher = BUILD / "zkit"
    argv = " ".join(shlex.quote(part) for part in zkit_cmd)
    launcher.write_text("#!/bin/sh\n"
                        "# Written by configure.py: runs zkit on this project, e.g. `build/zkit progress`.\n"
                        f'PATH="$PATH:"{shlex.quote(str(scripts()))} exec {argv} '
                        f'--project {shlex.quote(project)} "$@"\n', encoding="utf-8")
    launcher.chmod(0o755)


def run_zkit(zkit_cmd: list[str], *args: str) -> int:
    return subprocess.run([*zkit_cmd, "--project", str(PROJECT), *args],
                          cwd=ROOT, env={**os.environ, "PATH": tool_path()}).returncode


def command(argv: list[str]) -> str:
    text = subprocess.list2cmdline(argv) if os.name == "nt" else shlex.join(argv)
    return text.replace("$", "$$")


def write_manifest(again: list[str]) -> None:
    MANIFEST.write_text(
        "# Written by configure.py, which Ninja runs again when it changes. Never edit or commit it.\n"
        "ninja_required_version = 1.10\n"
        "builddir = build\n"
        "\n"
        "rule configure\n"
        f"  command = {command([sys.executable, 'configure.py', '--regenerate', *again])}\n"
        "  generator = 1\n"
        "  pool = console\n"
        "  description = CONFIGURE $out\n"
        "\n"
        "build build.ninja: configure | configure.py build/build.ninja\n"
        "\n"
        "subninja build/build.ninja\n", encoding="utf-8")


def has_game() -> bool:
    return EXECUTABLE.is_file() or any(path.suffix.lower() in GAME_FILES for path in ROMS.rglob("*"))


def local(spec: str) -> str:
    return str(Path(spec).expanduser().resolve()) if Path(spec).expanduser().exists() else spec


def ninja_hint() -> str:
    if shutil.which("ninja"):
        return "ninja"
    found = env_ninja()
    return str(found.relative_to(ROOT)) if found.is_file() else "ninja"


def main() -> int:
    if sys.version_info < (3, 11):
        fail(f"This needs Python 3.11 or newer; this is {platform.python_version()}. Get it from "
             "https://www.python.org/downloads/ (on Windows, run it as `py configure.py`).")
    parser = argparse.ArgumentParser(description="Set up the build of the Xenoblade Chronicles 2 decompilation; "
                                                 "`ninja` then builds it.",
                                     epilog="build/zkit ARGS (build\\zkit ARGS on Windows) runs zkit on this project.")
    parser.add_argument("--rom", type=Path, action="append", metavar="PATH",
                        help="the game's package, or a folder holding it (searched with its subfolders)")
    parser.add_argument("--keys", type=Path, metavar="FILE", help="prod.keys, if no emulator here has it")
    parser.add_argument("--zkit", metavar="SPEC",
                        help="use or install this zkit (pip requirement, local checkout or executable)")
    parser.add_argument("--ghidra", action="store_true",
                        help="also install pyghidra in build/env for `zkit decompile` (Ghidra 11.3+ is separate)")
    parser.add_argument("--upgrade-tools", action="store_true",
                        help="upgrade zkit and Ninja inside build/env")
    parser.add_argument("--regenerate", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    spec = local(args.zkit) if args.zkit else None

    if not (args.regenerate or args.rom or has_game()):
        fail("The game is missing. Put your copy of Xenoblade Chronicles 2 for Nintendo Switch 2, version 3.0.1\n"
             "(its .nup), in the rom/ folder. Or point the build at the file or the folder it is in:\n"
             "  python3 configure.py --rom <path>")
    BUILD.mkdir(exist_ok=True)
    zkit_cmd, installed = resolve_tools(spec, args.ghidra, args.upgrade_tools, args.regenerate)
    write_launcher(zkit_cmd)
    launcher = "build\\zkit" if os.name == "nt" else "build/zkit"

    stale = not BUILD_MANIFEST.is_file() or BUILD_MANIFEST.stat().st_mtime < Path(__file__).stat().st_mtime
    if not args.regenerate:
        found = run_zkit(zkit_cmd, "--target", TARGET, "extract",
                         *[str(path.expanduser().resolve()) for path in args.rom or []],
                         *(["--keys", str(args.keys.expanduser().resolve())] if args.keys else []))
        if found != 0:
            return found
    if not args.regenerate or installed or stale:
        configured = run_zkit(zkit_cmd, "--target", TARGET, "configure", "--download-build-tools")
        if configured != 0:
            return configured
    write_manifest(["--zkit", spec] if spec else [])
    if not args.regenerate:
        print(f"\nReady. Build with: {ninja_hint()}\n"
              f"Check a change with: python3 tools/check_pr.py\n"
              f"{launcher} ARGS runs zkit on this project, e.g. `{launcher} progress`.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
