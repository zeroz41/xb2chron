#!/usr/bin/env python3
"""Compare objdiff reports by original address, surviving renames, splits and TU merges.

Save report.json before editing, then run:
  python3 tools/report_delta.py build/XC2_SW2_301/baseline.json --check

Uses only the standard library. On Switch 2 reports that record each section's original
intervals under `metadata.ranges`, data coverage and totals are checked over those exact
original ranges so non-contiguous unit pieces and inter-piece object padding do not cause
false failures.
"""
from __future__ import annotations

import argparse
import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_REPORT = ROOT / "build/XC2_SW2_301/report.json"
CODE_SECTIONS = {".init", ".text", ".fini"}


def number(value, default: float = 0.0) -> float:
    if value is None:
        return default
    result = float(value)
    if not math.isfinite(result) or result < 0:
        raise ValueError(f"Invalid nonnegative report number: {value!r}")
    return result


def address_text(address: int) -> str:
    width = 10 if address >= 0x100000000 else 8
    return f"0x{address:0{width}X}"


def module_name(unit: dict) -> str:
    metadata = unit.get("metadata") or {}
    name = metadata.get("module_name")
    if name:
        return str(name)
    module_id = metadata.get("module_id")
    if module_id is not None and int(number(module_id)):
        return f"module:{int(number(module_id))}"
    return "main"


def is_code_section(name: str) -> bool:
    return name in CODE_SECTIONS or name.startswith((".text.", ".init.", ".fini."))


def has_recorded_ranges(report: dict) -> bool:
    return any("ranges" in (section.get("metadata") or {})
               for unit in report.get("units", []) for section in unit.get("sections") or [])


def functions_by_address(report: dict, *, complete_only: bool = False) -> dict[tuple[str, int], dict]:
    functions: dict[tuple[str, int], dict] = {}
    for unit in report.get("units", []):
        if complete_only and not (unit.get("metadata") or {}).get("complete", False):
            continue
        module = module_name(unit)
        for function in unit.get("functions") or []:
            address = (function.get("metadata") or {}).get("virtual_address")
            if address is None:
                continue
            key = (module, int(number(address)))
            if key in functions:
                raise ValueError(f"Duplicate original address: {module}:{address_text(key[1])}")
            functions[key] = function
    return functions


def data_ranges(report: dict, *, exact_only: bool = False, complete_only: bool = False,
                recorded: bool = False) -> dict[tuple[str, str], list[tuple[int, int]]]:
    """Original non-code intervals per (module, section), normalized so splits and merges are not losses."""
    ranges: dict[tuple[str, str], list[tuple[int, int]]] = {}
    for unit in report.get("units", []):
        if complete_only and not (unit.get("metadata") or {}).get("complete", False):
            continue
        module = module_name(unit)
        for section in unit.get("sections") or []:
            name = str(section.get("name", ""))
            size = int(number(section.get("size")))
            if is_code_section(name) or not size:
                continue
            if exact_only and number(section.get("fuzzy_match_percent")) != 100:
                continue
            metadata = section.get("metadata") or {}
            pieces = metadata.get("ranges") if recorded else None
            if pieces is not None:
                ranges.setdefault((module, name), []).extend((int(number(a)), int(number(b))) for a, b in pieces)
                continue
            address = metadata.get("virtual_address")
            if address is None or not int(number(address)):
                continue
            start = int(number(address))
            ranges.setdefault((module, name), []).append((start, start + size))
    for key, rows in ranges.items():
        merged: list[tuple[int, int]] = []
        for start, end in sorted(rows):
            if merged and start <= merged[-1][1]:
                merged[-1] = (merged[-1][0], max(end, merged[-1][1]))
            else:
                merged.append((start, end))
        ranges[key] = merged
    return ranges


def lost_data_ranges(before: dict, after: dict, *, exact_only: bool = True, complete_only: bool = False,
                     recorded: bool = False) -> list[dict]:
    old = data_ranges(before, exact_only=exact_only, complete_only=complete_only, recorded=recorded)
    new = data_ranges(after, exact_only=exact_only, complete_only=complete_only, recorded=recorded)
    lost = []
    for (module, section), rows in sorted(old.items()):
        cover = new.get((module, section), [])
        for start, end in rows:
            cursor = start
            for first, last in cover:
                if last <= cursor:
                    continue
                if first >= end:
                    break
                if first > cursor:
                    lost.append((module, section, cursor, first))
                cursor = max(cursor, min(last, end))
            if cursor < end:
                lost.append((module, section, cursor, end))
    return [{"module": module, "section": section, "address": address_text(start), "size": end - start}
            for module, section, start, end in lost]


def compare(before: dict, after: dict) -> dict:
    old = functions_by_address(before)
    new = functions_by_address(after)
    old_exact = {k for k, f in old.items() if number(f.get("fuzzy_match_percent")) == 100}
    new_exact = {k for k, f in new.items() if number(f.get("fuzzy_match_percent")) == 100}
    old_linked = functions_by_address(before, complete_only=True)
    new_linked = functions_by_address(after, complete_only=True)

    def rows(keys, table):
        return [{"module": k[0], "address": address_text(k[1]), "name": table[k]["name"],
                 "match": number(table[k].get("fuzzy_match_percent"))} for k in sorted(keys)]

    metrics = {}
    for key in ("matched_functions", "matched_code", "matched_data", "complete_code", "complete_data",
                "total_functions", "total_code", "total_data"):
        first = int(number((before.get("measures") or {}).get(key)))
        last = int(number((after.get("measures") or {}).get(key)))
        metrics[key] = {"before": first, "after": last, "delta": last - first}

    recorded = has_recorded_ranges(before) and has_recorded_ranges(after)
    if recorded:
        original = [sum(b - a for intervals in data_ranges(rep, recorded=True).values() for a, b in intervals)
                    for rep in (before, after)]
        metrics["original_data"] = {"before": original[0], "after": original[1], "delta": original[1] - original[0]}

    data_regressions = lost_data_ranges(before, after, exact_only=True, recorded=recorded)
    data_coverage_lost = lost_data_ranges(before, after, exact_only=False, recorded=recorded)
    linked_data_lost = lost_data_ranges(before, after, exact_only=False, complete_only=True, recorded=recorded)
    data_coverage_gained = lost_data_ranges(after, before, exact_only=False, recorded=recorded)
    linked_data_gained = lost_data_ranges(after, before, exact_only=False, complete_only=True, recorded=recorded)

    failures = []
    if old_exact - new_exact:
        failures.append(f"{len(old_exact - new_exact)} previously exact function(s) regressed or disappeared")
    if old.keys() - new.keys():
        failures.append(f"{len(old.keys() - new.keys())} original function address(es) disappeared from coverage")
    if old_linked.keys() - new_linked.keys():
        failures.append(f"{len(old_linked.keys() - new_linked.keys())} previously linked function(s) no longer linked")
    if data_regressions:
        failures.append(f"{sum(r['size'] for r in data_regressions):,} bytes of previously exact data regressed")
    if data_coverage_lost:
        failures.append(f"{sum(r['size'] for r in data_coverage_lost):,} bytes of original data left coverage")
    if linked_data_lost:
        failures.append(f"{sum(r['size'] for r in linked_data_lost):,} bytes of linked data are no longer linked")

    for key in ("matched_code", "matched_data", "complete_code", "complete_data", "matched_functions"):
        if metrics[key]["delta"] < 0:
            failures.append(f"{key} decreased by {-metrics[key]['delta']:,}")
    for key in ("total_code", "original_data" if recorded else "total_data", "total_functions"):
        if metrics[key]["delta"] != 0:
            failures.append(f"{key} changed by {metrics[key]['delta']:+d}; reconcile coverage explicitly")

    structure = {}
    for label, field in (("source_bearing_units", "source_path"), ("linked_units", "complete")):
        first = sum(bool((u.get("metadata") or {}).get(field)) for u in before.get("units", []))
        last = sum(bool((u.get("metadata") or {}).get(field)) for u in after.get("units", []))
        structure[label] = {"before": first, "after": last, "delta": last - first}

    improved = [row for row in rows((old.keys() & new.keys()) - new_exact, new)
                if row["match"] > number(old[(row["module"], int(row["address"], 16))].get("fuzzy_match_percent"))]
    renamed = [{"module": k[0], "address": address_text(k[1]), "before": old[k]["name"], "after": new[k]["name"]}
               for k in sorted(old.keys() & new.keys()) if old[k]["name"] != new[k]["name"]]

    return {
        "metrics": metrics,
        "new_matches": rows(new_exact - old_exact, new),
        "regressions": rows(old_exact - new_exact, old),
        "improved": improved,
        "data_regressions": data_regressions,
        "data_coverage_lost": data_coverage_lost,
        "data_coverage_gained": data_coverage_gained,
        "linked_functions_lost": rows(old_linked.keys() - new_linked.keys(), old_linked),
        "linked_functions_gained": rows(new_linked.keys() - old_linked.keys(), new_linked),
        "linked_data_lost": linked_data_lost,
        "linked_data_gained": linked_data_gained,
        "structure": structure,
        "structure_note": "Unit counts and renames describe report structure; they do not prove "
                          "semantic naming or recovery of original translation units.",
        "renamed_functions": renamed,
        "missing_functions": rows(old.keys() - new.keys(), old),
        "failures": failures,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", nargs="?", type=Path, default=DEFAULT_REPORT)
    parser.add_argument("--check", action="store_true", help="fail on regression or lost coverage")
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()
    try:
        delta = compare(json.loads(args.before.read_text(encoding="utf-8")),
                        json.loads(args.after.read_text(encoding="utf-8")))
    except (OSError, ValueError) as error:
        parser.exit(2, f"Cannot compare reports: {error}\n")
    if args.json:
        print(json.dumps(delta, indent=2))
    else:
        for key, values in delta["metrics"].items():
            print(f"{key}: {values['before']:,} -> {values['after']:,} ({values['delta']:+,})")
        print(f"New exact functions: {len(delta['new_matches']):,}; closer: {len(delta['improved']):,}; "
              f"regressions: {len(delta['regressions']):,}")
        for key, values in delta["structure"].items():
            print(f"{key}: {values['before']:,} -> {values['after']:,} ({values['delta']:+,})")
        print(f"Renamed functions: {len(delta['renamed_functions']):,}.")
        for row in delta["new_matches"][:50]:
            print(f"  + {row['address']} {row['name']}")
        if len(delta["new_matches"]) > 50:
            print(f"  ... {len(delta['new_matches']) - 50:,} more")
        for failure in delta["failures"]:
            print(f"FAIL: {failure}")
        for row in delta["regressions"][:30]:
            print(f"  regressed: {row['address']} {row['name']}")
        for row in delta["linked_functions_lost"][:30]:
            print(f"  unlinked: {row['address']} {row['name']}")
        for row in delta["data_regressions"][:30]:
            print(f"  data: {row['section']} {row['address']} +{row['size']} bytes")
        for key, label in (("data_coverage_lost", "lost coverage"),
                           ("linked_data_lost", "lost linked data")):
            for row in delta[key][:30]:
                print(f"  {label}: {row['section']} {row['address']} +{row['size']} bytes")
    return 1 if args.check and delta["failures"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
