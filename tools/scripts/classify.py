#!/usr/bin/env python3
"""Classify every inventory function into a code-ownership category, with confidence and evidence.

    python3 tools/scripts/classify.py      # needs analysis/reports/fingerprints.tsv (fingerprint.py) and
                                           # analysis/exports/string_refs.tsv (ExportStringRefs.java)
Writes columns category / category_confidence / category_evidence into analysis/functions/inventory.tsv and
a summary to analysis/reports/classification.md. Functions still DISCOVERED in a library category get status
LIBRARY_CODE (never overrides IMPLEMENTED/MATCHED/...).

Rules, first match wins (layout facts: docs/EXECUTABLE_LAYOUT.md):
  C1 overlay module                                   -> GAME        STRONG HYPOTHESIS (enemy/boss overlays,
                                                                     MW-compiled, game-class destructors)
  C2 main ELF, inside the ee-gcc run that holds the Sony SDK strings (libc vfprintf, libkernel, libcdvd,
     libdma, libmc, libmpeg)                          -> SDK         STRONG HYPOTHESIS
  C3 main ELF, inside the ee-gcc run that holds the CRI strings (ADXPS2, PS2RNA, PL2ENC, ADXT, CRW, (c)CRI)
                                                      -> CRI         STRONG HYPOTHESIS
  C4 main ELF, 0x0077C000-0x0077E000 (small ee-gcc code area after .rodata) -> SDK TENTATIVE
  C5b main ELF, >= 0x00830000, calls code in the Havok span (Havok TU initialiser) -> HAVOK TENTATIVE
  C5 main ELF, >= 0x00830000 (static-initialiser area)  -> STATIC_INIT  STRONG HYPOTHESIS (per-TU __sinit-style
                                                                     functions; owner TU unknown)
  C6 function inside the Havok block references a Havok string (hk*/hka*/hkp*, Havok .cpp/.cxx/.inl)
                                                      -> HAVOK  STRONG HYPOTHESIS
     Havok block = first Havok-string function above the last game-file-string function, .. last Havok-string
     function (isolated Havok names inside game code are references to Havok, not Havok code)
  C7 function references a game source name (gm_*.cpp, csd*.cpp) or matched in a game-class family (family
     membership does not override the Havok span: generic leaf families also cover Havok code)
                                                      -> GAME        STRONG HYPOTHESIS
  C8 main ELF, MW code between the first and last Havok-string function      -> HAVOK  TENTATIVE (range)
  C9 main ELF, 0x000D0000 .. first Havok-string function, MW-compiled or leaf -> GAME  TENTATIVE (range bounded
                                                                     by game-file strings; may include engine
                                                                     libraries such as the Squirrel VM or csd UI)
  C10 main ELF, MW code between the SDK and CRI runs (gm_*.cpp strings)        -> GAME  TENTATIVE
  C11 anything else                                   -> UNKNOWN
"""
from __future__ import annotations

import csv
import json
import re
from collections import Counter, defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
INV = REPO / "analysis" / "functions" / "inventory.tsv"
FP = REPO / "analysis" / "reports" / "fingerprints.tsv"
SR = REPO / "analysis" / "exports" / "string_refs.tsv"
OUT = REPO / "analysis" / "reports" / "classification.md"
MAIN = "SLUS_218.46"
SDK_RX = re.compile(r"^(sce|Sce)|lib(cdvd|dma|pad|mc|graph|sd|vu0|kernel|mpeg|ipu)|rom0:|vfprintf|Libcdvd|macroblock")
CRI_RX = re.compile(r"ADXPS2|PS2RNA|PL2ENC|ADXT/|CRW:|\(c\)CRI|CRI-MW")
HAVOK_RX = re.compile(r"^hk[A-Za-z]|Havok|^hk.*\.(cpp|cxx|inl)$")
GAME_RX = re.compile(r"^(gm_|csd).*\.cpp$")
LIB_STATUS = {"SDK", "CRI", "HAVOK"}


def gcc_runs(fp_rows):
    """Maximal address runs of the main ELF whose framed functions are all 'gcc' (leaves/unknown allowed)."""
    runs, cur = [], None
    for a, n, k in fp_rows:
        if k == "gcc":
            if cur is None:
                cur = [a, a + n]
            else:
                cur[1] = a + n
        elif k == "mw":
            if cur:
                runs.append(tuple(cur))
            cur = None
    if cur:
        runs.append(tuple(cur))
    return runs


_ELF = None


def havok_callee(addr: int, size: int, hk_lo: int, hk_hi: int) -> int | None:
    """First direct `jal` target of the original function that lies in the Havok span (None if none)."""
    import struct
    global _ELF
    if _ELF is None:
        import sys
        sys.path.insert(0, str(REPO / "tools" / "scripts"))
        import mwmatch
        _ELF = mwmatch
    try:
        code = _ELF.original_bytes(REPO / "orig" / MAIN, addr, size)
    except ValueError:
        return None
    for (w,) in struct.iter_unpack("<I", code[: size // 4 * 4]):
        if w >> 26 == 3:
            t = (w & 0x03FFFFFF) << 2
            if hk_lo <= t <= hk_hi:
                return t
    return None


def main() -> None:
    fp_rows = sorted((int(r["address"], 16), int(r["size"]), r["fingerprint"])
                     for r in csv.DictReader(FP.open(), delimiter="\t") if r["module"] == MAIN)
    fp = {a: k for a, _, k in fp_rows}
    strings: dict[int, list[str]] = defaultdict(list)
    for r in csv.DictReader(SR.open(), delimiter="\t"):
        if r["block"] == "SECTION4":
            strings[int(r["function_entry"], 16)].append(r["string"])

    def run_with(rx):
        best = None
        for lo, hi in gcc_runs([x for x in fp_rows if x[0] < 0x00700000]):
            hits = sum(1 for a, ss in strings.items() if lo <= a < hi and any(rx.search(s) for s in ss))
            if hits and (best is None or hits > best[2]):
                best = (lo, hi, hits)
        return best
    sdk = run_with(SDK_RX)
    cri = run_with(CRI_RX)
    hk = sorted(a for a, ss in strings.items() if a < 0x00700000 and any(HAVOK_RX.search(s) for s in ss))
    hk_hi = hk[-1]
    # The Havok block starts at the first Havok-string function above the last game-file-string function
    # below hk_hi (isolated Havok names inside game code are references, not Havok code).
    game_below = [a for a, ss in strings.items() if a < hk_hi and any(GAME_RX.search(s) for s in ss)]
    hk_lo = min(a for a in hk if a > max(game_below))

    family_members = set()
    for p in (REPO / "analysis" / "matches").glob("family_*.json"):
        for it in json.loads(p.read_text())["results"]:
            if it["counts_as_match"]:
                family_members.add((it["module"], it["function"]))

    rows = list(csv.DictReader(INV.open(), delimiter="\t"))
    cols = list(rows[0].keys())
    for c in ("category", "category_confidence", "category_evidence"):
        if c not in cols:
            cols.append(c)
    for r in rows:
        mod, a = r["module"], int(r["address"], 16)
        k = fp.get(a, "-") if mod == MAIN else "mw"
        ss = strings.get(a, []) if mod == MAIN else []
        if mod != MAIN:
            cat = ("GAME", "STRONG HYPOTHESIS", "C1 overlay module")
        elif sdk and sdk[0] <= a < sdk[1]:
            cat = ("SDK", "STRONG HYPOTHESIS", f"C2 ee-gcc run 0x{sdk[0]:08X}-0x{sdk[1]:08X} with SDK strings")
        elif cri and cri[0] <= a < cri[1]:
            cat = ("CRI", "STRONG HYPOTHESIS", f"C3 ee-gcc run 0x{cri[0]:08X}-0x{cri[1]:08X} with CRI strings")
        elif 0x0077C000 <= a < 0x0077E000:
            cat = ("SDK", "TENTATIVE", "C4 ee-gcc code area 0x0077C000")
        elif a >= 0x00830000 and (hkc := havok_callee(a, int(r["size"]), hk_lo, hk_hi)):
            cat = ("HAVOK", "TENTATIVE", f"C5b static initialiser calling Havok-span code 0x{hkc:08X}")
        elif a >= 0x00830000:
            cat = ("STATIC_INIT", "STRONG HYPOTHESIS", "C5 static-initialiser area")
        elif hk_lo <= a <= hk_hi and any(HAVOK_RX.search(s) for s in ss):
            cat = ("HAVOK", "STRONG HYPOTHESIS", "C6 references " + next(s for s in ss if HAVOK_RX.search(s))[:60])
        elif any(GAME_RX.search(s) for s in ss) or ((mod, r["address"]) in family_members
                                                    and not hk_lo <= a <= hk_hi):
            ev = next((s for s in ss if GAME_RX.search(s)), "member of a matched game-class family")
            cat = ("GAME", "STRONG HYPOTHESIS", "C7 " + ev[:60])
        elif hk_lo <= a <= hk_hi and k != "gcc":
            cat = ("HAVOK", "TENTATIVE", f"C8 MW code inside Havok string span 0x{hk_lo:08X}-0x{hk_hi:08X}")
        elif a < hk_lo and k != "gcc":
            cat = ("GAME", "TENTATIVE", f"C9 MW/leaf code below first Havok function 0x{hk_lo:08X}")
        elif sdk and cri and sdk[1] <= a < cri[0] and k != "gcc":
            cat = ("GAME", "TENTATIVE", "C10 MW code between SDK and CRI runs (gm_*.cpp strings)")
        else:
            cat = ("UNKNOWN", "UNKNOWN", f"C11 fingerprint {k}")
        r["category"], r["category_confidence"], r["category_evidence"] = cat
        if cat[0] in LIB_STATUS and r["status"] == "DISCOVERED":
            r["status"] = "LIBRARY_CODE"
        if cat[0] not in LIB_STATUS and r["status"] == "LIBRARY_CODE":
            r["status"] = "DISCOVERED"
    with INV.open("w", newline="") as f:
        w = csv.DictWriter(f, cols, delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(rows)

    tally = Counter((r["category"], r["category_confidence"]) for r in rows)
    size = Counter()
    matched = Counter()
    for r in rows:
        size[r["category"]] += int(r["size"])
        if r["status"] == "MATCHED":
            matched[r["category"]] += 1
    lines = ["# Code classification (generated by tools/scripts/classify.py)", "",
             f"SDK ee-gcc run: 0x{sdk[0]:08X}-0x{sdk[1]:08X}; CRI ee-gcc run: 0x{cri[0]:08X}-0x{cri[1]:08X}; "
             f"Havok string span: 0x{hk_lo:08X}-0x{hk_hi:08X}.", "",
             "| category | confidence | functions |", "|---|---|---|"]
    for (c, conf), n in sorted(tally.items()):
        lines.append(f"| {c} | {conf} | {n} |")
    lines += ["", "| category | functions | bytes | matched |", "|---|---|---|---|"]
    for c in sorted(size):
        lines.append(f"| {c} | {sum(v for (cc, _), v in tally.items() if cc == c)} | {size[c]} | {matched[c]} |")
    OUT.write_text("\n".join(lines) + "\n")
    print("\n".join(lines))


if __name__ == "__main__":
    main()
