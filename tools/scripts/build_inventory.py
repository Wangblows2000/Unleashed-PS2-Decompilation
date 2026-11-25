#!/usr/bin/env python3
"""Build/refresh analysis/functions/inventory.tsv from a Ghidra ExportFunctions.java dump.

    python3 tools/scripts/build_inventory.py analysis/exports/functions_SLUS_218.46.tsv

Existing rows keep their curated columns (original_symbol, inferred_name, source_file, status,
confidence, notes); Ghidra-derived columns (size, ranges, ghidra_label, callers, callees) are refreshed.
New functions enter as DISCOVERED / TENTATIVE (Ghidra auto-analysis boundary, not yet reviewed).
Rows for functions that no longer exist in the export are dropped unless their status is beyond DECOMPILED.

Overlay functions (Ghidra blocks "ovlNN_<NAME>", see tools/ghidra/LoadMWo3Overlays.java) get
module = "PS2ROOT/BIN/<NAME>.BIN" and their runtime address (the overlay-space prefix is removed). The same
address can therefore appear under several modules; (module, address) is the key.
"""
from __future__ import annotations

import csv
import json
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
INV = REPO / "analysis" / "functions" / "inventory.tsv"
COLS = ["module", "address", "size", "ranges", "ghidra_label", "callers", "callees", "original_symbol",
        "inferred_name", "source_file", "status", "confidence", "notes", "category", "category_confidence",
        "category_evidence"]
STATUSES = {"UNDISCOVERED", "DISCOVERED", "ANALYSED", "DECOMPILED", "IMPLEMENTED", "COMPILING", "MATCHING",
            "MATCHED", "BLOCKED", "LIBRARY_CODE", "EXCLUDED"}


def apply_evidence(rows: list[dict]) -> None:
    """Status MATCHED comes only from evidence files in analysis/matches/ (counts_as_match == true).
    A row marked MATCHED without evidence is demoted to IMPLEMENTED with a note."""
    ev: dict[tuple[str, str], tuple[str, str, str]] = {}
    for p in sorted((REPO / "analysis" / "matches").glob("*.json")):
        e = json.loads(p.read_text())
        items = e["results"] if "results" in e else [e]
        for it in items:
            if not it.get("counts_as_match"):
                continue
            mod = it.get("module", "SLUS_218.46")
            src = e.get("generated_source") or it.get("inputs", {}).get("source", "")
            comp = e.get("compiler") or it.get("inputs", {}).get("compiler", "")
            flags = e.get("flags") or it.get("inputs", {}).get("flags", "")
            ev[(mod, it["function"])] = (it["category"], src, f"{comp} {flags}; evidence {p.relative_to(REPO)}")
    for r in rows:
        k = (r["module"], r["address"])
        if k in ev:
            cat, src, note = ev[k]
            r["status"], r["confidence"], r["source_file"] = "MATCHED", "CONFIRMED", src
            if not r["notes"].startswith(cat):
                r["notes"] = f"{cat}. {note}" + (f" | {r['notes']}" if r["notes"] else "")
        elif r["status"] == "MATCHED":
            r["status"] = "IMPLEMENTED"
            r["notes"] = (r["notes"] + " [MATCHED removed: no evidence file]").strip()


def main() -> None:
    export = Path(sys.argv[1])
    old = {}
    if INV.exists():
        with INV.open() as f:
            old = {(r["module"], r["address"]): r for r in csv.DictReader(f, delimiter="\t")}
    rows = []
    with export.open() as f:
        for e in csv.DictReader(f, delimiter="\t"):
            blk = e["block"]
            if blk.startswith("ovl"):
                module = "PS2ROOT/BIN/" + blk.split("_", 1)[1] + ".BIN"
            else:
                module = "SLUS_218.46"
            entry = e["entry"].split("::")[-1]
            addr = "0x" + entry.upper().rjust(8, "0")
            r = old.get((module, addr), {})
            row = {c: r.get(c, "") for c in COLS}
            row.update(module=module, address=addr, size=e["size_bytes"], ranges=e["ranges"],
                       ghidra_label=e["name"], callers=e["callers"], callees=e["callees"])
            row["status"] = row["status"] or "DISCOVERED"
            if row["status"] == "LIBRARY_CODE":
                row["status"] = "DISCOVERED"          # classify.py re-derives it
            row["confidence"] = row["confidence"] or "TENTATIVE"
            assert row["status"] in STATUSES, row
            rows.append(row)
    apply_evidence(rows)
    seen = {(r["module"], r["address"]) for r in rows}
    keep = {"IMPLEMENTED", "COMPILING", "MATCHING", "MATCHED", "BLOCKED", "LIBRARY_CODE", "EXCLUDED"}
    for k, r in old.items():
        if k not in seen and r.get("status") in keep:
            r["notes"] = (r.get("notes", "") + " [not in latest Ghidra export]").strip()
            rows.append(r)
    rows.sort(key=lambda r: (r["module"] != "SLUS_218.46", r["module"], int(r["address"], 16)))
    INV.parent.mkdir(parents=True, exist_ok=True)
    with INV.open("w", newline="") as f:
        w = csv.DictWriter(f, COLS, delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    counts: dict[str, int] = {}
    mods: dict[str, int] = {}
    for r in rows:
        counts[r["status"]] = counts.get(r["status"], 0) + 1
        mods[r["module"]] = mods.get(r["module"], 0) + 1
    print(f"{INV.relative_to(REPO)}: {len(rows)} functions; {counts}")
    print("per module: " + ", ".join(f"{k} {v}" for k, v in sorted(mods.items())))


if __name__ == "__main__":
    main()
