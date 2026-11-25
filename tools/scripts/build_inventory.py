#!/usr/bin/env python3
"""Build/refresh analysis/functions/inventory.tsv from a Ghidra ExportFunctions.java dump.

    python3 tools/scripts/build_inventory.py analysis/exports/functions_SLUS_218.46.tsv

Existing rows keep their curated columns (original_symbol, inferred_name, source_file, status,
confidence, notes); Ghidra-derived columns (size, ranges, ghidra_label, callers, callees) are refreshed.
New functions enter as DISCOVERED / TENTATIVE (Ghidra auto-analysis boundary, not yet reviewed).
"""
from __future__ import annotations

import csv
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
INV = REPO / "analysis" / "functions" / "inventory.tsv"
COLS = ["module", "address", "size", "ranges", "ghidra_label", "callers", "callees", "original_symbol",
        "inferred_name", "source_file", "status", "confidence", "notes"]
STATUSES = {"UNDISCOVERED", "DISCOVERED", "ANALYSED", "DECOMPILED", "IMPLEMENTED", "COMPILING", "MATCHING",
            "MATCHED", "BLOCKED"}


def main() -> None:
    export = Path(sys.argv[1])
    module = "SLUS_218.46"
    old = {}
    if INV.exists():
        with INV.open() as f:
            old = {(r["module"], r["address"]): r for r in csv.DictReader(f, delimiter="\t")}
    rows = []
    with export.open() as f:
        for e in csv.DictReader(f, delimiter="\t"):
            addr = "0x" + e["entry"].upper().rjust(8, "0")
            r = old.get((module, addr), {})
            row = {c: r.get(c, "") for c in COLS}
            row.update(module=module, address=addr, size=e["size_bytes"], ranges=e["ranges"],
                       ghidra_label=e["name"], callers=e["callers"], callees=e["callees"])
            row["status"] = row["status"] or "DISCOVERED"
            row["confidence"] = row["confidence"] or "TENTATIVE"
            assert row["status"] in STATUSES, row
            rows.append(row)
    rows.sort(key=lambda r: int(r["address"], 16))
    INV.parent.mkdir(parents=True, exist_ok=True)
    with INV.open("w", newline="") as f:
        w = csv.DictWriter(f, COLS, delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    counts = {}
    for r in rows:
        counts[r["status"]] = counts.get(r["status"], 0) + 1
    print(f"{INV.relative_to(REPO)}: {len(rows)} functions; {counts}")


if __name__ == "__main__":
    main()
