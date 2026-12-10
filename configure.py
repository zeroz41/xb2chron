#!/usr/bin/env python3
"""Sets up the build of the Xenoblade Chronicles 2 decompilation (Nintendo Switch 2, version 3.0.1); `ninja` then
builds it. Needs Python 3.11 or newer.

    python configure.py                 set up the build, with the game from rom/
    python configure.py --rom PATH      take the game from PATH instead: its package, or a folder holding it
    python configure.py --keys FILE     use this prod.keys (a .nsp or .xci needs them; a .nup does not)
    python configure.py --ghidra        also install what `zkit decompile` needs (Ghidra itself is separate)
    python configure.py --tools-only    only install zkit and Ninja, for build/zkit (no game needed)

It installs zkit (its newest commit on GitHub, again whenever that moves) and Ninja in a Python environment (build/env)
and writes build/zkit (build\\zkit.cmd on Windows), which runs that zkit: `build/zkit progress`. zkit then takes the game's executable out of its package (orig/),
downloads the compilers and tools the project pins (build/) and writes the build (build/build.ninja), and this
writes build.ninja around it. Ninja runs this again by itself when it changes. Delete build/ to start over.
"""
import argparse
import os
import platform
import re
import shlex
import shutil
import subprocess
import sys
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent
PROJECT = ROOT / "xc2.project.json"
BUILD = ROOT / "build"
ENV = BUILD / "env"
TARGET = "xc2_sw2_301"  # the project's target: the Switch 2 executable (archive/switch1 has the Switch 1 one)
EXECUTABLE = ROOT / "orig" / "XC2_SW2_301" / "main"
ROMS = ROOT / "rom"
GAME_FILES = (".nup", ".nsp", ".xci", ".nsz", ".xcz")
MANIFEST = ROOT / "build.ninja"     # this script's: runs it again, and includes zkit's
BUILD_MANIFEST = BUILD / "build.ninja"  # zkit's: the build itself, which zkit writes again when its inputs change

# The build tooling: zkit's newest commit on this branch, Ninja at a release.
ZKIT_REPO = "zeroz41/zkit-gcnx"
ZKIT_BRANCH = "master"
NINJA = "ninja==1.13.0"


def fail(message):
    sys.exit(f"\n{message}")


def scripts():
    return ENV / ("Scripts" if os.name == "nt" else "bin")


def env_python():
    return scripts() / ("python.exe" if os.name == "nt" else "python")


def with_extra(spec, extra):
    """The pip requirement for zkit from spec with its optional dependencies `extra`."""
    name, at, url = spec.partition(" @ ")
    if at:
        return f"{name.strip()}[{extra}] @ {url.strip()}"
    if "://" in spec:
        return f"zkit[{extra}] @ {spec}"
    return f"{spec}[{extra}]"  # a local checkout


def zkit_archive(ref):
    return f"zkit @ https://github.com/{ZKIT_REPO}/archive/{ref}.zip"


def newest_zkit():
    """The pip requirement for zkit's newest commit on ZKIT_BRANCH, or None when GitHub does not answer."""
    request = urllib.request.Request(f"https://api.github.com/repos/{ZKIT_REPO}/commits/{ZKIT_BRANCH}",
                                     headers={"Accept": "application/vnd.github.sha", "User-Agent": "configure.py"})
    try:
        with urllib.request.urlopen(request, timeout=20) as response:
            sha = response.read().decode("ascii", "replace").strip()
    except OSError:
        return None
    return zkit_archive(sha) if re.fullmatch(r"[0-9a-f]{40}", sha) else None


def setup(spec, ghidra=False, refresh=True):
    """Make build/env with zkit and Ninja, once (again when zkit or Ninja changes); whether it installed anything.
    Without spec, zkit is its newest commit: looked up again with refresh, the installed one kept without. With
    ghidra, and on every run after that, also zkit's `decompile` dependencies."""
    stamp = ENV / "installed.txt"
    before = stamp.read_text(encoding="utf-8") if stamp.is_file() else ""
    ghidra = ghidra or "ghidra" in before.splitlines()
    if spec is None:
        kept = before.splitlines()[0] if before and env_python().is_file() else None
        # GitHub out of reach: the installed zkit, or the branch's archive (looked up again on the next run)
        spec = (None if kept and not refresh else newest_zkit()) or kept or zkit_archive(f"refs/heads/{ZKIT_BRANCH}")
    wanted = "\n".join([spec, NINJA, *(["ghidra"] if ghidra else [])]) + "\n"
    if env_python().is_file() and before == wanted:
        return False
    print(f"Setting up build/env (zkit{', pyghidra' if ghidra else ''} and Ninja)...", flush=True)
    if not env_python().is_file():
        made = subprocess.run([sys.executable, "-m", "venv", str(ENV)])
        if made.returncode != 0 or not env_python().is_file():
            shutil.rmtree(ENV, ignore_errors=True)
            fail("Could not make a Python environment. On Debian or Ubuntu, install python3-venv "
                 "(sudo apt install python3-venv) and run this again.")
    # forced: a newer commit of the same zkit version is otherwise "already satisfied" and the old code stays
    installed = subprocess.run([str(env_python()), "-m", "pip", "install", "--quiet", "--disable-pip-version-check",
                                "--upgrade", "--force-reinstall", with_extra(spec, "ghidra") if ghidra else spec, NINJA])
    if installed.returncode != 0:
        fail("Installing zkit and Ninja failed (see above). Check the internet connection and run this again.")
    stamp.write_text(wanted, encoding="utf-8")
    return True


def tool_path():
    """PATH for zkit: the system's first, then build/env's (its Ninja, when the system has none). One Ninja for
    everything: Ninja releases write their logs differently and start over on the other's."""
    return os.environ.get("PATH", "") + os.pathsep + str(scripts())


def write_launcher():
    """build/zkit (build\\zkit.cmd on Windows): runs build/env's zkit on this project, from anywhere."""
    python, project = str(env_python()), str(PROJECT)
    if os.name == "nt":
        escape = lambda text: text.replace("%", "%%")
        text = ("@echo off\r\n"
                "rem Written by configure.py: runs the build's zkit on this project, e.g. `build\\zkit progress`.\r\n"
                "setlocal\r\n"
                f'set "PATH=%PATH%;{escape(str(scripts()))}"\r\n'
                f'"{escape(python)}" -m zkit.cli --project "{escape(project)}" %*\r\n'
                "exit /b %ERRORLEVEL%\r\n")
        (BUILD / "zkit.cmd").write_text(text, encoding="utf-8", newline="")
        return
    launcher = BUILD / "zkit"
    launcher.write_text("#!/bin/sh\n"
                        "# Written by configure.py: runs the build's zkit on this project, e.g. `build/zkit progress`.\n"
                        f'PATH="$PATH:"{shlex.quote(str(scripts()))} exec {shlex.quote(python)} -m zkit.cli '
                        f'--project {shlex.quote(project)} "$@"\n', encoding="utf-8")
    launcher.chmod(0o755)


def zkit(*args):
    """Run build/env's zkit on this project; its exit code."""
    return subprocess.run([str(env_python()), "-m", "zkit.cli", "--project", str(PROJECT), *args],
                          cwd=ROOT, env={**os.environ, "PATH": tool_path()}).returncode


def command(argv):
    """argv as Ninja hands it to the system (sh on POSIX, CreateProcess on Windows), with `$` escaped for Ninja."""
    text = subprocess.list2cmdline(argv) if os.name == "nt" else shlex.join(argv)
    return text.replace("$", "$$")


def write_manifest(again):
    """build.ninja: zkit's build, and an edge that runs this again (with `again`) when this script or zkit's
    build changes, so a change to it takes effect before the build goes on."""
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


def has_game():
    """Whether the executable is out already, or there are game files in rom/ (or its subfolders)."""
    return EXECUTABLE.is_file() or any(path.suffix.lower() in GAME_FILES for path in ROMS.rglob("*"))


def local(spec):
    """spec, with a local checkout's path made absolute (Ninja runs this again from the repository's top)."""
    return str(Path(spec).expanduser().resolve()) if Path(spec).expanduser().exists() else spec


def ninja_hint():
    if shutil.which("ninja"):
        return "ninja"
    found = scripts() / ("ninja.exe" if os.name == "nt" else "ninja")
    return str(found.relative_to(ROOT)) if found.is_file() else "ninja"


def main():
    if sys.version_info < (3, 11):
        fail(f"This needs Python 3.11 or newer; this is {platform.python_version()}. Get it from "
             "https://www.python.org/downloads/ (on Windows, run it as `py configure.py`).")
    parser = argparse.ArgumentParser(description="Set up the build of the Xenoblade Chronicles 2 decompilation; "
                                                 "`ninja` then builds it.",
                                     epilog="build/zkit ARGS (build\\zkit ARGS on Windows) runs the build's zkit.")
    parser.add_argument("--rom", type=Path, action="append", metavar="PATH",
                        help="the game's package, or a folder holding it (searched with its subfolders)")
    parser.add_argument("--keys", type=Path, metavar="FILE", help="prod.keys, if no emulator here has it")
    parser.add_argument("--zkit", metavar="SPEC",
                        help="install this zkit instead of the newest one (a pip requirement or a local checkout)")
    parser.add_argument("--ghidra", action="store_true",
                        help="also install pyghidra for `zkit decompile`, from now on (Ghidra 11.3+ is separate)")
    parser.add_argument("--tools-only", action="store_true",
                        help="only install zkit and Ninja and write build/zkit: no game needed, nothing built")
    parser.add_argument("--regenerate", action="store_true", help=argparse.SUPPRESS)  # Ninja's, from build.ninja
    args = parser.parse_args()
    spec = local(args.zkit) if args.zkit else None

    if not (args.regenerate or args.tools_only or args.rom or has_game()):
        fail("The game is missing. Put your copy of Xenoblade Chronicles 2 for Nintendo Switch 2, version 3.0.1\n"
             "(its .nup), in the rom/ folder. Or point the build at the file or the folder it is in:\n"
             "  python configure.py --rom <path>")
    BUILD.mkdir(exist_ok=True)
    installed = setup(spec, args.ghidra, refresh=not args.regenerate)
    write_launcher()
    launcher = "build\\zkit" if os.name == "nt" else "build/zkit"
    if args.tools_only:
        print(f"zkit is ready: {launcher} ARGS runs it (no game needed for most commands).")
        return 0

    # Ninja's run: zkit writes its build again only when it may differ, so an edit to this script costs little
    stale = not BUILD_MANIFEST.is_file() or BUILD_MANIFEST.stat().st_mtime < Path(__file__).stat().st_mtime
    if not args.regenerate:
        found = zkit("--target", TARGET, "extract", *[str(path.expanduser().resolve()) for path in args.rom or []],
                     *(["--keys", str(args.keys.expanduser().resolve())] if args.keys else []))
        if found != 0:
            return found
    if not args.regenerate or installed or stale:
        configured = zkit("--target", TARGET, "configure", "--download-build-tools")
        if configured != 0:
            return configured
    write_manifest(["--zkit", spec] if spec else [])
    if not args.regenerate:
        print(f"\nReady. Build with: {ninja_hint()}\n{launcher} ARGS runs the build's zkit, e.g. `{launcher} progress`.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
