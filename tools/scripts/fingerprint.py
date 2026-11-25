#!/usr/bin/env python3
"""Per-function compiler fingerprint from prologue shape and idioms (heuristic, documented).

    python3 tools/scripts/fingerprint.py          # writes analysis/reports/fingerprints.tsv, prints runs

Labels:
  mw   : `addiu $sp,-N`, first save `sd $ra`, then `sq $s*` saves  (mwccps2 3.0.x shape, experiment X1)
  gcc  : `sd $s*` saves with `sd $ra` last, or a `break 7` divide-by-zero trap (ee-gcc 2.9x idioms)
  mw?  : frame with only `sd $ra` saved (MW and ee-gcc can both produce it; weak MW lean)
  -    : no frame / no saves (leaf) -- no evidence
  ?    : other shapes
These are evidence for classification, not proof of authorship.
"""
from __future__ import annotations

import csv
import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mwmatch  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
BREAK7 = 0x000001CD


def fingerprint(b: bytes) -> str:
    ws = struct.unpack(f"<{len(b) // 4}I", b[: len(b) // 4 * 4])
    if BREAK7 in ws:
        return "gcc"
    if not ws or (ws[0] >> 16) != 0x27BD:
        return "-"
    saves = []
    for w in ws[1:12]:
        op = w >> 26
        if op in (0x3F, 0x1F) and ((w >> 21) & 31) == 29:
            rt = (w >> 16) & 31
            saves.append(("sq" if op == 0x1F else "sd", "ra" if rt == 31 else "s" if 16 <= rt <= 23 or rt == 30 else "o"))
    if not saves:
        return "-"
    if saves[0] == ("sd", "ra") and ("sq", "s") in saves:
        return "mw"
    if ("sd", "s") in saves and ("sd", "ra") in saves and saves.index(("sd", "ra")) > saves.index(("sd", "s")):
        return "gcc"
    if saves == [("sd", "ra")]:
        return "mw?"
    return "?"


def main() -> None:
    rows = list(csv.DictReader((REPO / "analysis" / "functions" / "inventory.tsv").open(), delimiter="\t"))
    out = []
    for r in rows:
        a, n = int(r["address"], 16), int(r["size"])
        try:
            b = mwmatch.original_bytes(REPO / "orig" / r["module"], a, n - n % 4)
        except ValueError:
            continue
        out.append((r["module"], a, n, fingerprint(b)))
    p = REPO / "analysis" / "reports" / "fingerprints.tsv"
    with p.open("w") as f:
        f.write("module\taddress\tsize\tfingerprint\n")
        for m, a, n, k in out:
            f.write(f"{m}\t0x{a:08X}\t{n}\t{k}\n")
    for mod in sorted({o[0] for o in out}):
        print(mod, dict(Counter(o[3] for o in out if o[0] == mod)))
    print(f"wrote {p.relative_to(REPO)}")


if __name__ == "__main__":
    main()
