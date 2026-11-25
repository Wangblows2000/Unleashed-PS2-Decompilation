#!/usr/bin/env python3
"""Compile one source file with a Metrowerks PS2 compiler and compare one function against SLUS_218.46.

Usage:
    python3 tools/scripts/match_function.py SRC ADDR SIZE [--symbol NAME] [--compiler BUILD] [--flags=FLAGS]
                                            [--sweep] [--record] [-v]

  SRC        C or C++ file (extension selects the language). It may contain several functions.
  ADDR SIZE  original entry address and byte size (hex or decimal).
  --module   SLUS_218.46 (default) or an overlay, e.g. PS2ROOT/BIN/ENM_DAY.BIN (path under orig/).
  --symbol   FUNC symbol to compare (default: func_<ADDR> if present, else the only function).
  --compiler mwcps2 build directory name (default from config/compiler.json).
  --flags    compiler flags, e.g. --flags="-O4,p -sdatathreshold 8" (default from config/compiler.json).
  --sweep    every installed build x config sweep flags; one line each.
  --record   write evidence JSON to analysis/matches/<ADDR>.json (single comparison only).

Comparison semantics, categories and every normalisation rule: tools/scripts/mwmatch.py docstring and
docs/MATCHING_WORKFLOW.md. Exit status 0 iff the result counts as a match (EXACT, or NORMALIZED with all
symbol addresses verified).
"""
from __future__ import annotations

import argparse
import datetime as dt
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mwmatch  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
LOCAL = REPO / "tools" / "local"
CONFIG = json.loads((REPO / "config" / "compiler.json").read_text())
SYMBOLS = REPO / "config" / "symbols.txt"
SIDE_BY_SIDE = False


def compiler_dir(build: str) -> Path:
    for d in (LOCAL / "mwcps2" / build, LOCAL / "mwcps2" / "ps2_compilers" / build):
        if (d / "mwccps2.exe").exists():
            return d
    raise SystemExit(f"compiler {build} not installed (run tools/scripts/fetch_mw_compilers.sh)")


def compile_to_object(src: Path, build: str, flags: str, out_obj: Path) -> tuple[bool, str]:
    cdir = compiler_dir(build)
    with tempfile.TemporaryDirectory() as td:
        t = Path(td)
        for f in cdir.iterdir():
            shutil.copy(f, t / f.name)
        env = dict(os.environ, MWCIncludes=str(REPO / "include"))
        r = subprocess.run([str(LOCAL / "wibo"), "./mwccps2.exe", *flags.split(), "-c", str(src), "-o", "out.o"],
                           cwd=t, env=env, capture_output=True, text=True, timeout=300)
        log = (r.stdout + r.stderr).strip()
        if r.returncode != 0 or not (t / "out.o").exists():
            return False, log
        shutil.copy(t / "out.o", out_obj)
        return True, log


def pick_symbol(obj: Path, addr: int, symbol: str | None) -> str | None:
    if symbol:
        return symbol
    want = f"func_{addr:08X}"
    try:
        return mwmatch.read_object(obj, want).name
    except ValueError:
        return None


def run_one(src: Path, addr: int, size: int, build: str, flags: str, symbol: str | None, verbose: bool,
            record: bool, module: str = "SLUS_218.46") -> mwmatch.CompareResult | None:
    image = REPO / "orig" / module
    orig = mwmatch.original_bytes(image, addr, size)
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / "out.o"
        ok, log = compile_to_object(src.resolve(), build, flags, obj)
        if not ok:
            print(f"COMPILE_ERROR {build} {flags}\n{log}")
            return None
        comp = mwmatch.read_object(obj, pick_symbol(obj, addr, symbol))
        res = mwmatch.compare(orig, comp, addr, mwmatch.load_symbol_map(SYMBOLS),
                              read_mem=lambda a, n: mwmatch.read_image(image, a, n))
        print(f"{build:28} {flags:24} " + mwmatch.format_report(res, addr, verbose))
        if SIDE_BY_SIDE:
            print(mwmatch.side_by_side(orig, comp.code, addr))
        if record:
            cexe = compiler_dir(build) / "mwccps2.exe"
            ev = {
                "function": f"0x{addr:08X}", "module": module, "size": size, "symbol": comp.name,
                "category": res.category, "symbols_verified": res.symbols_verified,
                "counts_as_match": res.is_match, "words_equal": res.words_equal, "words_total": res.words_total,
                "reasons": res.reasons,
                "symbols": {k: f"0x{v:08X}" for k, v in sorted(res.symbols.items())},
                "relocations": [{"offset": f"0x{r.offset:x}", "type": r.type_name, "symbol": r.symbol}
                                for r in comp.relocs],
                "word_diffs": [{"offset": f"0x{w.offset:x}", "reloc": w.reloc, "verdict": w.verdict}
                               for w in res.word_diffs],
                "inputs": {
                    "executable": module, "executable_sha256": mwmatch.sha256(image.read_bytes()),
                    "original_bytes_sha256": mwmatch.sha256(orig),
                    "source": str(src.resolve().relative_to(REPO)), "source_sha256": mwmatch.sha256(src.read_bytes()),
                    "compiler": build, "compiler_sha256": mwmatch.sha256(cexe.read_bytes()), "flags": flags,
                    "object_sha256": mwmatch.sha256(obj.read_bytes()),
                    "compiled_function_sha256": mwmatch.sha256(comp.code),
                },
                "tool": "tools/scripts/match_function.py (mwmatch rules R1-R6)",
                "date": dt.date.today().isoformat(),
            }
            tag = "" if module == "SLUS_218.46" else Path(module).stem + "_"
            out = REPO / "analysis" / "matches" / f"{tag}0x{addr:08X}.json"
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(json.dumps(ev, indent=2) + "\n")
            print(f"evidence: {out.relative_to(REPO)}")
        return res


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("src", type=Path)
    ap.add_argument("addr")
    ap.add_argument("size")
    ap.add_argument("--symbol")
    ap.add_argument("--module", default="SLUS_218.46")
    ap.add_argument("--compiler", default=CONFIG["default_compiler"])
    ap.add_argument("--flags", default=CONFIG["default_flags"])
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--record", action="store_true")
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--side", action="store_true", help="print full original and compiled listings side by side")
    a = ap.parse_args()
    global SIDE_BY_SIDE
    SIDE_BY_SIDE = a.side
    addr, size = int(a.addr, 0), int(a.size, 0)
    combos = [(a.compiler, a.flags)]
    if a.sweep:
        names = sorted(p.parent.name for p in (LOCAL / "mwcps2").glob("mwcps2-*/mwccps2.exe"))
        names += sorted(p.parent.name for p in (LOCAL / "mwcps2" / "ps2_compilers").glob("mwcps2-*/mwccps2.exe"))
        combos = [(n, f) for n in names for f in CONFIG["sweep_flags"]]
    last = None
    for build, flags in combos:
        last = run_one(a.src, addr, size, build, flags, a.symbol, a.verbose, a.record and not a.sweep, a.module)
    return 0 if last is not None and last.is_match else 1


if __name__ == "__main__":
    sys.exit(main())
