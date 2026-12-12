#!/usr/bin/env python3
"""Check a change before sending it: the checks a pull request has to pass.

On the commit your change starts from:
  python3 configure.py && ninja
  python3 tools/check_pr.py --save-baseline
Then, with your change in place:
  python3 tools/check_pr.py

It runs, in order:
  1. ninja: rebuilds everything and checks main.nso against the original's SHA-1.
  2. report_delta.py --check against build/XC2_SW2_301/baseline.json: no exact function,
     linked unit or data range may be lost, compared by original address.
  3. files: no game files, build outputs, scratch files or agent configs are tracked in git.

With --json PATH it also writes the result of each check and the report delta to PATH,
which CI turns into the pull request comment. Standard library only.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASELINE = ROOT / "build/XC2_SW2_301/baseline.json"
REPORT = ROOT / "build/XC2_SW2_301/report.json"

FORBIDDEN_PATHS = (
    (re.compile(r"(?:^|/)orig/"), "extracted game files (orig/)"),
    (re.compile(r"^rom/(?!\.gitkeep$)"), "game packages in rom/"),
    (re.compile(r"(?:^|/)build/"), "build output (build/)"),
    (re.compile(r"^build\.ninja$"), "generated build.ninja"),
    (re.compile(r"(?:^|/)objdiff\.json$"), "generated objdiff.json"),
    (re.compile(r"\.(?:nup|nsp|xci|nsz|xcz|nca|nso|keys)$", re.I), "Nintendo Switch game/key file"),
    (re.compile(r"\.(?:o|d|bc|pyc|pyo)$", re.I), "compiled or intermediate object"),
    (re.compile(r"(?:^|/)__pycache__/"), "Python bytecode cache"),
    (re.compile(r"^\.(?:claude|cursor|gemini|windsurf|codex|aider)(?:/|$)"), "agent configuration folder"),
    (re.compile(r"(?:^|/)(?:CLAUDE|AGENTS|GEMINI)\.md$"), "agent instruction file"),
    (re.compile(r"(?:^|/)(?:HANDOFF|SESSION|NOTES|SCRATCH|TODO)(?:[-_][^/]*)?\.md$", re.I), "session or scratch note"),
    (re.compile(r"\.(?:log|tmp|bak|orig|rej|swp)$", re.I), "temporary or backup file"),
)


def find_ninja() -> str | None:
    found = shutil.which("ninja")
    if found:
        return found
    candidate = ROOT / "build/env" / ("Scripts/ninja.exe" if os.name == "nt" else "bin/ninja")
    return str(candidate) if candidate.is_file() else None


def run(title: str, command: list[str]) -> tuple[bool, str]:
    print(f"== {title}", flush=True)
    result = subprocess.run(command, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                            encoding="utf-8", errors="replace")
    return result.returncode == 0, result.stdout


def check_files() -> tuple[bool, str]:
    print("== tracked files", flush=True)
    result = subprocess.run(["git", "ls-files", "-z"], cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if result.returncode != 0:
        return False, result.stderr.decode("utf-8", "replace")
    paths = [p for p in result.stdout.decode("utf-8", "surrogateescape").split("\0") if p]
    bad = []
    for path in paths:
        for pattern, reason in FORBIDDEN_PATHS:
            if pattern.search(path):
                bad.append(f"  {path}: {reason}")
                break
    if bad:
        return False, f"{len(bad)} forbidden tracked file(s):\n" + "\n".join(bad[:40])
    return True, f"{len(paths):,} tracked files: clean"


def check(name: str, ok: bool | None, output: str = "", reason: str = "") -> dict:
    return {"name": name, "ok": ok, "reason": reason, "output": "\n".join(output.strip().splitlines()[-40:])}


def write_json(path: Path | None, checks: list[dict], delta: dict | None) -> None:
    if path is None:
        return
    passed = all(c["ok"] is not False for c in checks) and any(c["name"] == "build" and c["ok"] is True for c in checks)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps({"result": "pass" if passed else "fail", "checks": checks, "delta": delta},
                               indent=2) + "\n", encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--baseline", type=Path, default=BASELINE)
    parser.add_argument("--no-build", action="store_true", help="use the current build instead of running ninja")
    parser.add_argument("--save-baseline", action="store_true",
                        help="copy the current report.json to baseline.json and exit")
    parser.add_argument("--json", type=Path, metavar="PATH", help="also write the results to PATH as JSON")
    args = parser.parse_args()

    if args.save_baseline:
        if not REPORT.is_file():
            parser.exit(2, f"missing {REPORT}: build the project first\n")
        args.baseline.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(REPORT, args.baseline)
        print(f"saved baseline to {args.baseline}")
        return 0

    if not args.baseline.exists():
        parser.exit(2, f"missing {args.baseline}: run `python3 tools/check_pr.py --save-baseline` on the base commit\n")

    python = sys.executable
    failed: list[str] = []
    checks: list[dict] = []

    if not args.no_build:
        ninja = find_ninja()
        if not ninja:
            reason = "ninja not found (install ninja or run python3 configure.py)"
            print(f"FAIL: {reason}")
            write_json(args.json, [check("build", False, reason, reason),
                                   check("report_delta", None), check("files", None)], None)
            return 1
        ok, out = run("ninja", [ninja])
        lines = out.strip().splitlines()
        print("\n".join(lines[-20:] if not ok else lines[-5:]))
        if not ok:
            reason = "the build failed or main.nso does not match the original"
            print(f"FAIL: {reason}")
            write_json(args.json, [check("build", False, "\n".join(lines[-40:]), reason),
                                   check("report_delta", None), check("files", None)], None)
            return 1
        checks.append(check("build", True, "\n".join(lines[-5:])))
    else:
        checks.append(check("build", True, "skipped (--no-build)"))

    ok, out = run("report_delta.py --check", [python, "tools/report_delta.py", str(args.baseline), str(REPORT),
                                              "--check"])
    print(out.rstrip())
    reason = "something that matched, linked or was covered before is lost"
    if not ok:
        failed.append(f"report_delta.py: {reason}")
    checks.append(check("report_delta", ok, out, "" if ok else reason))

    delta = None
    if args.json:
        result = subprocess.run([python, "tools/report_delta.py", str(args.baseline), str(REPORT), "--json"],
                                cwd=ROOT, stdout=subprocess.PIPE, text=True, encoding="utf-8", errors="replace")
        if result.returncode == 0:
            delta = json.loads(result.stdout)

    ok, out = check_files()
    print(out.rstrip())
    reason = "files that must not be committed are tracked"
    if not ok:
        failed.append(f"files: {reason}")
    checks.append(check("files", ok, out, "" if ok else reason))

    write_json(args.json, checks, delta)
    if failed:
        print("\nFAIL:")
        for item in failed:
            print(f"  - {item}")
        return 1
    print("\nPASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
