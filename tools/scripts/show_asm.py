#!/usr/bin/env python3
"""Print the original disassembly of a function (R5900, rabbitizer).

    python3 tools/scripts/show_asm.py ADDR [SIZE] [--module SLUS_218.46|PS2ROOT/BIN/X.BIN]
SIZE defaults to the inventory size for (module, ADDR).
"""
from __future__ import annotations

import argparse
import csv
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mwmatch  # noqa: E402

REPO = Path(__file__).resolve().parents[2]


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("addr")
    ap.add_argument("size", nargs="?")
    ap.add_argument("--module", default="SLUS_218.46")
    a = ap.parse_args()
    addr = int(a.addr, 16) if not a.addr.startswith("0x") else int(a.addr, 0)
    size = int(a.size, 0) if a.size else None
    if size is None:
        with (REPO / "analysis" / "functions" / "inventory.tsv").open() as f:
            for r in csv.DictReader(f, delimiter="\t"):
                if r["module"] == a.module and int(r["address"], 16) == addr:
                    size = int(r["size"])
                    break
    if size is None:
        raise SystemExit("size unknown: pass it explicitly")
    b = mwmatch.original_bytes(REPO / "orig" / a.module, addr, size)
    print(f"== {a.module} 0x{addr:08X} ({size} bytes)")
    for i in range(0, size, 4):
        w = struct.unpack_from("<I", b, i)[0]
        print(f"  {addr + i:08X} {w:08x}  {mwmatch.disasm(w, addr + i)}")


if __name__ == "__main__":
    main()
