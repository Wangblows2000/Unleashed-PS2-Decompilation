#!/usr/bin/env python3
"""Match a family of functions that share code except for relocated addresses, from one template.

    python3 tools/scripts/match_family.py TEMPLATE ADDR [--module M] [--out src/families/NAME.cpp]
                                          [--compiler B] [--flags=F] [--record] [--limit N]

TEMPLATE is C/C++ source for ONE function with placeholders:
    @SELF@   the function's address as 8 hex digits (e.g. func_@SELF@)
    @A0@ .. @A9@   addresses referenced by the function, as 8 hex digits, numbered in first-use order of the
                   template author's choosing. Use them inside address-based names (D_@A0@, func_@A1@,
                   C_@A2@ for a class whose vtable is at that address).
and one header line naming the compiled symbol of the function:
    // SYMBOL: func_@SELF@        (or a MW-mangled name such as __dt__10C_@A0@Fv)
Code shared by several instances (e.g. a base class) must be wrapped in #ifndef guards keyed on its
placeholder values, because all instances are concatenated into one file.

Procedure (every step is checked; nothing is assumed):
  1. Family = the masked-duplicate group containing MODULE@ADDR (analysis/reports/duplicates.tsv;
     run find_duplicates.py first).
  2. Probe: render the template with unique 8-character dummy tokens (PH<kk>ZZZZ) and compile it once.
  3. For each member: compare the probe object with the member's original bytes (mwmatch). The member is a
     candidate only if the result is EXACT or NORMALIZED; the dummy symbols then resolve to the member's
     addresses (rule R1-R5). Members whose structure differs are reported and skipped.
  4. Instantiate the template per candidate with its resolved addresses; concatenate; compile once.
     With --separate, instances are wrapped in `#if FAMILY_INSTANCE == k` and compiled one per translation
     unit (needed when instances define the same placeholder class differently, e.g. a class that is a
     base in one instance and derived in another).
  5. Verify every instance with mwmatch.compare against its own original bytes, with symbol verification
     (R6). Only instances that count as a match are reported as matched; --record writes evidence
     analysis/matches/family_<template stem>.json and the generated source is written to --out.
"""
from __future__ import annotations

import argparse
import csv
import datetime as dt
import json
import re
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mwmatch  # noqa: E402
import match_function as mf  # noqa: E402

REPO = mf.REPO
DUPS = REPO / "analysis" / "reports" / "duplicates.tsv"
PH_RE = re.compile(r"PH(\d\d)ZZZZ")   # dummy tokens are 8 chars, like an address


def inventory_size(module: str, addr: int) -> int:
    with (REPO / "analysis" / "functions" / "inventory.tsv").open() as f:
        for r in csv.DictReader(f, delimiter="\t"):
            if r["module"] == module and int(r["address"], 16) == addr:
                return int(r["size"])
    raise SystemExit(f"{module}@0x{addr:08X} is not in the inventory")


def members_from_file(path: Path) -> list[tuple[str, int, int]]:
    """Lines: module<TAB>0xADDR (size taken from the inventory)."""
    out = []
    for line in path.read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            mod, a = line.split("\t")[:2]
            out.append((mod, int(a, 16), inventory_size(mod, int(a, 16))))
    return out


def family_of(module: str, addr: int) -> list[tuple[str, int, int]]:
    key = f"{module}@0x{addr:08X}"
    with DUPS.open() as f:
        for r in csv.DictReader(f, delimiter="\t"):
            if r["key_type"] == "masked" and key in r["members"].split(","):
                out = []
                for m in r["members"].split(","):
                    mod, a = m.split("@")
                    out.append((mod, int(a, 16), int(r["size"])))
                return out
    return [(module, addr, inventory_size(module, addr))]


def render(tpl: str, self_addr: str, values: dict[int, str]) -> str:
    s = tpl.replace("@SELF@", self_addr)
    return re.sub(r"@A(\d)@", lambda m: values[int(m.group(1))], s)


def symbol_line(tpl: str) -> str:
    m = re.search(r"^//\s*SYMBOL:\s*(\S+)", tpl, re.M)
    if not m:
        raise SystemExit("template needs a '// SYMBOL: <name>' line")
    return m.group(1)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("template", type=Path)
    ap.add_argument("addr")
    ap.add_argument("--module", default="SLUS_218.46")
    ap.add_argument("--compiler", default=mf.CONFIG["default_compiler"])
    ap.add_argument("--flags", default=mf.CONFIG["default_flags"])
    ap.add_argument("--out", type=Path)
    ap.add_argument("--record", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--separate", action="store_true", help="one translation unit per instance")
    ap.add_argument("--members", type=Path, help="explicit member list (module<TAB>0xADDR per line) "
                    "instead of the masked-duplicate group of ADDR")
    a = ap.parse_args()
    tpl = a.template.read_text()
    sym_tpl = symbol_line(tpl)
    nph = len(set(re.findall(r"@A(\d)@", tpl)))
    members = members_from_file(a.members) if a.members else family_of(a.module, int(a.addr, 0))
    if a.limit:
        members = members[: a.limit]
    print(f"family of {a.module}@{a.addr}: {len(members)} members, {nph} placeholders")
    symmap = mwmatch.load_symbol_map(mf.SYMBOLS)

    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        # 2. probe
        probe_src = td / ("probe" + a.template.suffix)
        dummy = {k: f"PH{k:02d}ZZZZ" for k in range(10)}
        probe_src.write_text(render(tpl, "ZZSELFZZ", dummy))
        ok, log = mf.compile_to_object(probe_src, a.compiler, a.flags, td / "probe.o")
        if not ok:
            print("probe compile failed:\n" + log)
            return 2
        probe = mwmatch.read_object(td / "probe.o", render(sym_tpl, "ZZSELFZZ", dummy))

        # 3. resolve each member
        cands, skipped = [], []
        for mod, addr, size in members:
            orig = mwmatch.original_bytes(REPO / "orig" / mod, addr, size)
            r = mwmatch.compare(orig, probe, addr, {})
            if r.category not in (mwmatch.EXACT, mwmatch.NORMALIZED):
                skipped.append((mod, addr, r.category, (r.reasons or [""])[0]))
                continue
            vals: dict[int, str] = {}
            bad = False
            for sym, v in r.symbols.items():
                m = PH_RE.search(sym)
                if not m:
                    continue          # fixed reference (e.g. __dl__FPv); verified in step 5
                k = int(m.group(1))
                if k in vals and vals[k] != f"{v:08X}":
                    bad = True
                    break
                vals[k] = f"{v:08X}"
            if bad or len(vals) != nph:
                skipped.append((mod, addr, "UNRESOLVED", f"placeholders resolved: {sorted(vals)}"))
                continue
            cands.append((mod, addr, len(orig), vals))
        print(f"structurally identical: {len(cands)}; skipped: {len(skipped)}")
        for s in skipped[:10]:
            print(f"  skip {s[0]}@0x{s[1]:08X}: {s[2]} {s[3]}")

        # 4. instantiate + compile once
        header = f"/* GENERATED by tools/scripts/match_family.py from {a.template.as_posix()} -- do not edit.\n" \
                 f" * {len(cands)} instances; compiler {a.compiler} {a.flags}. */\n"
        parts = [header]
        for k, (mod, addr, size, vals) in enumerate(cands):
            body = render(tpl, f"{addr:08X}", vals)
            if a.separate:
                body = f"#if FAMILY_INSTANCE == {k}\n{body}#endif\n"
            parts.append(f"/* {mod} 0x{addr:08X} ({size} bytes) */\n" + body)
        src_text = "\n".join(parts)
        out_src = a.out or (td / ("family" + a.template.suffix))
        out_src.parent.mkdir(parents=True, exist_ok=True)
        out_src.write_text(src_text)
        if not a.separate:
            ok, log = mf.compile_to_object(out_src.resolve(), a.compiler, a.flags, td / "family.o")
            if not ok:
                print("family compile failed:\n" + log[:3000])
                return 2

        # 5. verify each instance
        results = []
        for k, (mod, addr, size, vals) in enumerate(cands):
            sym = render(sym_tpl, f"{addr:08X}", vals)
            obj = td / "family.o"
            if a.separate:
                obj = td / "inst.o"
                ok, log = mf.compile_to_object(out_src.resolve(), a.compiler, f"{a.flags} -DFAMILY_INSTANCE={k}", obj)
                if not ok:
                    print(f"instance {k} compile failed:\n" + log[:2000])
                    return 2
            comp = mwmatch.read_object(obj, sym)
            orig = mwmatch.original_bytes(REPO / "orig" / mod, addr, size)
            r = mwmatch.compare(orig, comp, addr, symmap)
            results.append({"module": mod, "function": f"0x{addr:08X}", "size": size, "symbol": sym,
                            "instance": k,
                            "category": r.category, "symbols_verified": r.symbols_verified,
                            "counts_as_match": r.is_match,
                            "symbols": {k: f"0x{v:08X}" for k, v in sorted(r.symbols.items())},
                            "original_bytes_sha256": mwmatch.sha256(orig),
                            "compiled_function_sha256": mwmatch.sha256(comp.code),
                            "reasons": r.reasons})
        n_ok = sum(x["counts_as_match"] for x in results)
        cats: dict[str, int] = {}
        for x in results:
            k = x["category"] + ("+verified" if x["symbols_verified"] and x["category"] == "NORMALIZED" else "")
            cats[k] = cats.get(k, 0) + 1
        print(f"verified matches: {n_ok}/{len(results)}  {cats}")
        for x in results:
            if not x["counts_as_match"]:
                print(f"  not matched {x['module']}@{x['function']}: {x['category']} {x['reasons'][:2]}")
        if a.record:
            if not a.out:
                print("--record needs --out (the generated source must be kept)")
                return 2
            cexe = mf.compiler_dir(a.compiler) / "mwccps2.exe"
            ev = {"template": a.template.as_posix(), "template_sha256": mwmatch.sha256(a.template.read_bytes()),
                  "generated_source": str(out_src.resolve().relative_to(REPO)),
                  "generated_source_sha256": mwmatch.sha256(out_src.read_bytes()),
                  "compiler": a.compiler, "compiler_sha256": mwmatch.sha256(cexe.read_bytes()), "flags": a.flags,
                  "separate_tu": a.separate,
                  "family_seed": f"{a.module}@{a.addr}", "members_in_group": len(members),
                  "members_source": str(a.members) if a.members else "masked duplicate group",
                  "skipped": [{"module": s[0], "function": f"0x{s[1]:08X}", "category": s[2], "reason": s[3]}
                              for s in skipped],
                  "results": results, "date": dt.date.today().isoformat(),
                  "tool": "tools/scripts/match_family.py (mwmatch rules R1-R6)"}
            evp = REPO / "analysis" / "matches" / f"family_{a.template.stem}.json"
            evp.write_text(json.dumps(ev, indent=1) + "\n")
            print(f"evidence: {evp.relative_to(REPO)}")
    return 0 if results and n_ok == len(results) else 1


if __name__ == "__main__":
    sys.exit(main())
