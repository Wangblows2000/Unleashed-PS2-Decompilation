#!/usr/bin/env python3
"""Group functions with identical code across SLUS_218.46 and the 11 MWo3 overlays.

    python3 tools/scripts/find_duplicates.py            # writes analysis/reports/duplicates.tsv

Two keys per single-range function from analysis/functions/inventory.tsv:
  exact  : SHA-1 of the raw bytes. Same bytes at any address.
  masked : SHA-1 after masking address-dependent fields only:
             j/jal target (26 bits); lui immediate; the 16-bit immediate of any I-type instruction whose base
             register is $gp or $at, or that follows a lui of the same register within the function
             (the %lo half of a %hi/%lo pair). Branch offsets, registers and opcodes are NOT masked.
A masked group is a *candidate* for code sharing (e.g. the same source compiled into two overlays, or
identical inline/template code). It is not proof; each member must still be matched with match_function.py.
Output columns: key_type, key, size, count, members (module@address, comma-separated).
Functions shorter than 16 bytes are skipped (too many trivial collisions).
"""
from __future__ import annotations

import csv
import hashlib
import struct
from collections import defaultdict
from pathlib import Path

import mwmatch

REPO = Path(__file__).resolve().parents[2]
INV = REPO / "analysis" / "functions" / "inventory.tsv"
OUT = REPO / "analysis" / "reports" / "duplicates.tsv"
GP, AT = 28, 1


def masked(code: bytes) -> bytes:
    ws = list(struct.unpack(f"<{len(code) // 4}I", code))
    hi_regs: set[int] = set()
    out = []
    for w in ws:
        op = w >> 26
        rs, rt = (w >> 21) & 31, (w >> 16) & 31
        if op in (2, 3):                                   # j / jal
            w &= 0xFC000000
        elif op == 0x0F:                                   # lui
            hi_regs.add(rt)
            w &= 0xFFFF0000
        elif op >= 0x08 and op not in (0x1C,) and (rs in (GP, AT) or rs in hi_regs):
            w &= 0xFFFF0000                                # immediate of a gp/at/%lo access
        out.append(w)
    return struct.pack(f"<{len(out)}I", *out)


def main() -> None:
    images = {}
    groups: dict[tuple[str, str], list[str]] = defaultdict(list)
    sizes: dict[tuple[str, str], int] = {}
    with INV.open() as f:
        for r in csv.DictReader(f, delimiter="\t"):
            size = int(r["size"])
            if r["ranges"] != "1" or size < 16:
                continue
            mod = r["module"]
            if mod not in images:
                images[mod] = REPO / "orig" / mod
            try:
                code = mwmatch.original_bytes(images[mod], int(r["address"], 16), size)
            except ValueError:
                continue
            member = f"{mod}@{r['address']}"
            for kind, data in (("exact", code), ("masked", masked(code))):
                k = (kind, hashlib.sha1(data).hexdigest())
                groups[k].append(member)
                sizes[k] = size
    OUT.parent.mkdir(parents=True, exist_ok=True)
    rows = [(k[0], k[1], sizes[k], len(v), ",".join(v)) for k, v in groups.items() if len(v) > 1]
    rows.sort(key=lambda x: (x[0], -x[3], -x[2]))
    with OUT.open("w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["key_type", "key", "size", "count", "members"])
        w.writerows(rows)
    for kind in ("exact", "masked"):
        g = [x for x in rows if x[0] == kind]
        fns = sum(x[3] for x in g)
        cross = sum(1 for x in g if len({m.split("@")[0] for m in x[4].split(",")}) > 1)
        print(f"{kind}: {len(g)} groups covering {fns} functions; {cross} groups span more than one module")
    print(f"wrote {OUT.relative_to(REPO)}")


if __name__ == "__main__":
    main()
