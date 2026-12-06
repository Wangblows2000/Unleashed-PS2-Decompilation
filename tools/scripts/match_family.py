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
import struct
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


NDUMMY = {k: 0x6A40 + 0x100 * k for k in range(20)}  # multiples of 16 survive alignment   # integer-placeholder probe values (16-bit immediates)
_IMG: dict[str, bytes] = {}


def orig_bytes(mod: str, addr: int, size: int) -> bytes:
    """Cached mwmatch.original_bytes (the scan reads thousands of functions)."""
    if mod not in _IMG:
        _IMG[mod] = (REPO / "orig" / mod).read_bytes()
    d = _IMG[mod]
    if d[:4] == b"MWo3":
        load = struct.unpack_from("<I", d, 8)[0]
        return d[addr - load: addr - load + size]
    return mwmatch.original_bytes(REPO / "orig" / mod, addr, size)


_NAMES: dict[str, str] | None = None


def applied_names() -> dict[str, str]:
    """func_<ADDR> -> evidence-backed name, from config/symbols.txt entries written by tools/naming/apply.py.
    The matcher verifies those names at their addresses through the same file, so renaming does not weaken R6."""
    global _NAMES
    names = _NAMES
    if names is None:
        names = {}
        for line in (REPO / "config" / "symbols.txt").read_text().splitlines():
            m = re.match(r"\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]{8});.*tools/naming", line)
            if m:
                names[f"func_{m.group(2).upper()}"] = m.group(1)
        _NAMES = names              # assign only when complete (thread-safe for readers)
    return names


_CLASSES: dict[str, str] | None = None


def class_map() -> dict[str, str]:
    """C_<VTABLE> -> RTTI class identifier (analysis/naming/class_map.tsv, written by tools/naming/classes.py)."""
    global _CLASSES
    cm = _CLASSES
    if cm is None:
        cm = {}
        p = REPO / "analysis" / "naming" / "class_map.tsv"
        if p.exists():
            for r in csv.DictReader(p.open(), delimiter="\t"):
                cm[r["vtable"][2:].upper()] = r["identifier"]
        _CLASSES = cm
    return cm


_CDCC: dict[str, str] | None = None


def cdcc_map() -> dict[str, str]:
    """CD_/CC_<ADDR> -> identifier (analysis/naming/cdcc_map.tsv, written by tools/naming/cdcc.py)."""
    global _CDCC
    m = _CDCC
    if m is None:
        m = {}
        p = REPO / "analysis" / "naming" / "cdcc_map.tsv"
        if p.exists():
            for r in csv.DictReader(p.open(), delimiter="\t"):
                m[r["address_class"]] = r["identifier"]
        _CDCC = m
    return m


def apply_names(s: str) -> str:
    dm = cdcc_map()
    if dm:
        s = re.sub(r"(?<![0-9])11(C[DC]_[0-9A-F]{8})",
                   lambda x: f"{len(dm[x.group(1)])}{dm[x.group(1)]}" if x.group(1) in dm else x.group(0), s)
        s = re.sub(r"\b(C[DC]_[0-9A-F]{8})\b", lambda x: dm.get(x.group(1), x.group(0)), s)
    names = applied_names()
    if names:
        s = re.sub(r"\bfunc_[0-9A-F]{8}\b", lambda m: names.get(m.group(0), m.group(0)), s)
    cm = class_map()
    if cm:
        s = re.sub(r"(?<![0-9])10C_([0-9A-F]{8})()",
                   lambda m: (lambda v: f"{len(cm[v])}{cm[v]}" if v in cm else m.group(0))(m.group(1) or m.group(2)), s)
        s = re.sub(r"\bC_([0-9A-F]{8})\b", lambda m: cm.get(m.group(1), m.group(0)), s)
    return s


_OVL: dict[tuple[str, str], str] | None = None


def overlay_names() -> dict[tuple[str, str], str]:
    """(module stem, func_<ADDR>) -> name, from config/symbols.txt lines written by tools/naming/apply_overlays.py."""
    global _OVL
    m = _OVL
    if m is None:
        m = {}
        for line in (REPO / "config" / "symbols.txt").read_text().splitlines():
            x = re.match(r"\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]{8});.*overlay naming \((\w+)\)", line)
            if x:
                m[(x.group(3), f"func_{x.group(2).upper()}")] = x.group(1)
        _OVL = m
    return m


def apply_module_names(s: str, module: str) -> str:
    """Overlay function names are module-scoped (overlay addresses are reused by other overlays)."""
    if module == "SLUS_218.46":
        return s
    stem, om = Path(module).stem, overlay_names()
    return re.sub(r"\bfunc_[0-9A-F]{8}\b", lambda x: om.get((stem, x.group(0)), x.group(0)), s) if om else s


def render(tpl: str, self_addr: str, values: dict[int, str], ints: dict[int, int] | None = None) -> str:
    s = tpl.replace("@SELF@", self_addr)
    s = re.sub(r"@A(\d+)@", lambda m: values[int(m.group(1))], s)
    s = re.sub(r"@N(\d+)@", lambda m: str((ints or NDUMMY)[int(m.group(1))]), s)
    return apply_names(s)       # per-instance name mapping (address names stay where no name is applied)


def symbol_line(tpl: str) -> str:
    m = re.search(r"^//\s*SYMBOL:\s*(\S+)", tpl, re.M)
    if not m:
        raise SystemExit("template needs a '// SYMBOL: <name>' line")
    return m.group(1)


def claimed_functions() -> set[tuple[str, str]]:
    """(module, "0xADDR") of every function already matched by any evidence file (read live, so parallel
    workers do not re-match each other's functions before the inventory is rebuilt)."""
    out = set()
    for p in (REPO / "analysis" / "matches").glob("*.json"):
        try:
            e = json.loads(p.read_text())
        except ValueError:                      # being written by another process
            continue
        for it in e.get("results", [e]):
            if it.get("counts_as_match"):
                out.add((it.get("module", "SLUS_218.46"), it["function"]))
    return out


def sym_or_only(name: str) -> str | None:
    """`// SYMBOL: *` selects the object's only function (compiler-named functions such as __sinit_<file>;
    requires --separate)."""
    return None if name == "*" else name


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
    ap.add_argument("--scan", action="store_true", help="members = every unmatched single-range inventory "
                    "function (any module) with the probe's size whose fixed words equal the probe's")
    a = ap.parse_args()
    tpl = a.template.read_text()
    sym_tpl = symbol_line(tpl)
    nph = len(set(re.findall(r"@A(\d+)@", tpl)))
    nint = sorted({int(x) for x in re.findall(r"@N(\d+)@", tpl)})
    members = [] if a.scan else (members_from_file(a.members) if a.members else family_of(a.module, int(a.addr, 0)))
    if a.limit:
        members = members[: a.limit]
    print(f"family of {a.module}@{a.addr}: {len(members)} members, {nph} placeholders")
    symmap = mwmatch.load_symbol_map(mf.SYMBOLS)

    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        # 2. probe
        probe_src = td / ("probe" + a.template.suffix)
        dummy = {k: f"PH{k:02d}ZZZZ" for k in range(20)}
        probe_src.write_text(render(tpl, "ZZSELFZZ", dummy))
        ok, log = mf.compile_to_object(probe_src, a.compiler, a.flags, td / "probe.o")
        if not ok:
            print("probe compile failed:\n" + log)
            return 2
        probe = mwmatch.read_object(td / "probe.o", sym_or_only(render(sym_tpl, "ZZSELFZZ", dummy)))
        pw = list(struct.unpack(f"<{len(probe.code) // 4}I", probe.code))
        reloc_off = {r.offset: r for r in probe.relocs}
        # integer placeholders: words (not relocated) whose 16-bit immediate equals a dummy value
        int_pos: dict[int, list[int]] = {k: [i for i, w in enumerate(pw) if i * 4 not in reloc_off
                                             and (w >> 26) >= 8 and (w & 0xFFFF) == NDUMMY[k]] for k in nint}
        for k, pos in int_pos.items():
            if not pos:
                print(f"integer placeholder @N{k}@ not found as an immediate in the probe")
                return 2
        int_words = {i for pos in int_pos.values() for i in pos}

        def fixed_equal(ow: list[int]) -> bool:
            for i, (o, c) in enumerate(zip(ow, pw)):
                r = reloc_off.get(i * 4)
                if r is not None and r.rtype in mwmatch.FIELD_MASK:
                    if (o & ~mwmatch.FIELD_MASK[r.rtype]) & 0xFFFFFFFF != (c & ~mwmatch.FIELD_MASK[r.rtype]) & 0xFFFFFFFF:
                        return False
                elif i in int_words:
                    if (o & 0xFFFF0000) != (c & 0xFFFF0000):
                        return False
                elif o != c:
                    return False
            return True

        if a.scan:
            n = len(probe.code)
            claimed = claimed_functions()
            with (REPO / "analysis" / "functions" / "inventory.tsv").open() as f:
                for r in csv.DictReader(f, delimiter="\t"):
                    if r["status"] == "MATCHED" or r["ranges"] != "1" or int(r["size"]) != n \
                            or (r["module"], r["address"]) in claimed:
                        continue
                    b = orig_bytes(r["module"], int(r["address"], 16), n)
                    if len(b) == n and fixed_equal(list(struct.unpack(f"<{n // 4}I", b))):
                        members.append((r["module"], int(r["address"], 16), n))
            if a.limit:
                members = members[: a.limit]
            print(f"scan: {len(members)} structural candidates of {n} bytes")

        # 3. resolve each member
        cands, skipped = [], []
        for mod, addr, size in members:
            orig = orig_bytes(mod, addr, size)
            ints: dict[int, int] = {}
            pr = probe
            if nint:
                ow = list(struct.unpack(f"<{len(orig) // 4}I", orig[: len(orig) // 4 * 4]))
                if len(ow) != len(pw):
                    skipped.append((mod, addr, "MISMATCH", "size differs"))
                    continue
                okv = True
                for k, pos in int_pos.items():
                    v = {ow[i] & 0xFFFF for i in pos}
                    if len(v) != 1:
                        okv = False
                        break
                    ints[k] = v.pop()
                if not okv:
                    skipped.append((mod, addr, "UNRESOLVED", "integer placeholder differs between its uses"))
                    continue
                cw = list(pw)
                for k, pos in int_pos.items():
                    for i in pos:
                        cw[i] = (cw[i] & 0xFFFF0000) | ints[k]
                pr = mwmatch.CompiledFunction(probe.name, struct.pack(f"<{len(cw)}I", *cw), probe.relocs,
                                              probe.func_offset, probe.text_symbol, probe.local_sections)
            r = mwmatch.compare(orig, pr, addr, {})
            if r.category not in (mwmatch.EXACT, mwmatch.NORMALIZED):
                skipped.append((mod, addr, r.category, (r.reasons or [""])[0]))
                continue
            vals: dict[int, str] = {}
            bad = False
            for sym, v in r.symbols.items():
                toks = PH_RE.findall(sym)
                if not toks:
                    continue          # fixed reference (e.g. __dl__FPv); verified in step 5
                k = int(toks[0])
                if len(set(toks)) > 1:  # e.g. CO_<ctor>_<dtor>: ask the naming convention which token carries the address
                    marked = PH_RE.sub(lambda mm: f"{0xA0000000 + int(mm.group(1)):08X}", sym)
                    e = mwmatch.expected_address(marked, {})
                    if e is not None and 0xA0000000 <= e < 0xA0000000 + 100:
                        k = e - 0xA0000000
                if k in vals and vals[k] != f"{v:08X}":
                    bad = True
                    break
                vals[k] = f"{v:08X}"
            if bad or len(vals) != nph:
                skipped.append((mod, addr, "UNRESOLVED", f"placeholders resolved: {sorted(vals)}"))
                continue
            cands.append((mod, addr, len(orig), vals, ints))
        print(f"structurally identical: {len(cands)}; skipped: {len(skipped)}")
        for s in skipped[:10]:
            print(f"  skip {s[0]}@0x{s[1]:08X}: {s[2]} {s[3]}")

        # 4. instantiate + compile once
        header = f"/* GENERATED by tools/scripts/match_family.py from {a.template.as_posix()} -- do not edit.\n" \
                 f" * {len(cands)} instances; compiler {a.compiler} {a.flags}. */\n"
        parts = [header]
        for k, (mod, addr, size, vals, ints) in enumerate(cands):
            body = apply_module_names(render(tpl, f"{addr:08X}", vals, ints), mod)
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
        for k, (mod, addr, size, vals, ints) in enumerate(cands):
            sym = sym_or_only(apply_module_names(render(sym_tpl, f"{addr:08X}", vals, ints), mod))
            if sym is None and not a.separate:
                raise SystemExit("// SYMBOL: * needs --separate")
            obj = td / "family.o"
            if a.separate:
                obj = td / "inst.o"
                ok, log = mf.compile_to_object(out_src.resolve(), a.compiler, f"{a.flags} -DFAMILY_INSTANCE={k}", obj)
                if not ok:
                    print(f"instance {k} compile failed:\n" + log[:2000])
                    return 2
            comp = mwmatch.read_object(obj, sym)
            orig = orig_bytes(mod, addr, size)
            r = mwmatch.compare(orig, comp, addr, symmap,
                                read_mem=lambda x, n, m=mod: mwmatch.read_image(REPO / "orig" / m, x, n))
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
                  "members_source": "structural scan of the inventory" if a.scan else
                  (str(a.members) if a.members else "masked duplicate group"),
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
