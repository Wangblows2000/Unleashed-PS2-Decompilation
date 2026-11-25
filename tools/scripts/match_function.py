#!/usr/bin/env python3
"""Compile one C/C++ file with a Metrowerks PS2 compiler and byte-compare a function against the original.

Usage:
    python3 tools/scripts/match_function.py SRC ADDR SIZE [--compiler mwcps2-3.0.3-020716] [--flags=-O4,p]
            [--sweep]

* SRC must define exactly the one function under test (first .text section of the object is compared).
* ADDR/SIZE: original function entry and byte size (hex or decimal), read from orig/SLUS_218.46.
* --sweep: try every installed mwcps2 build x a fixed set of flags and print one line per combination.

Limitations (deliberate, first version): no relocation handling -- functions that reference symbols
(jal, lui/addiu pairs) will differ in those fields. Use only on relocation-free functions until the
splat/objdiff pipeline exists. Exit status 0 iff the (last) comparison matched.
"""
from __future__ import annotations

import argparse
import os
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
ELF = REPO / "orig" / "SLUS_218.46"
LOCAL = REPO / "tools" / "local"
SWEEP_FLAGS = ["-O2,p", "-O3,p", "-O4,p", "-O4,s"]


def orig_bytes(addr: int, size: int) -> bytes:
    d = ELF.read_bytes()
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    for i in range(phnum):
        _t, off, vaddr, _p, filesz, _m, _f, _a = struct.unpack_from("<8I", d, phoff + i * phentsize)
        if vaddr <= addr and addr + size <= vaddr + filesz:
            return d[off + addr - vaddr: off + addr - vaddr + size]
    raise SystemExit(f"0x{addr:x}+{size} is not inside a file-backed segment of {ELF.name}")


def text_bytes(obj: Path) -> bytes:
    d = obj.read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    secs = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
    stro = secs[shstrndx][4]
    for s in secs:
        name = d[stro + s[0]: d.index(b"\0", stro + s[0])]
        if name.startswith(b".text") and s[5]:
            return d[s[4]: s[4] + s[5]]
    return b""


def compile_one(src: Path, compiler: str, flags: str) -> bytes | None:
    cdir = LOCAL / "mwcps2" / compiler
    if not cdir.is_dir():
        cdir = LOCAL / "mwcps2" / "ps2_compilers" / compiler
    if not cdir.is_dir():
        raise SystemExit(f"compiler {compiler} not installed (run tools/scripts/fetch_mw_compilers.sh)")
    with tempfile.TemporaryDirectory() as td:
        t = Path(td)
        for f in cdir.iterdir():
            shutil.copy(f, t / f.name)
        shutil.copy(src, t / src.name)
        env = dict(os.environ, MWCIncludes=str(src.parent))
        r = subprocess.run([str(LOCAL / "wibo"), "./mwccps2.exe", *flags.split(), "-c", src.name, "-o", "out.o"],
                           cwd=t, env=env, capture_output=True, text=True, timeout=120)
        out = t / "out.o"
        if r.returncode != 0 or not out.exists():
            sys.stderr.write(r.stdout + r.stderr)
            return None
        return text_bytes(out)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("src", type=Path)
    ap.add_argument("addr")
    ap.add_argument("size")
    ap.add_argument("--compiler", default="mwcps2-3.0.3-020716")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--sweep", action="store_true")
    a = ap.parse_args()
    addr, size = int(a.addr, 0), int(a.size, 0)
    want = orig_bytes(addr, size)
    combos = [(a.compiler, a.flags)]
    if a.sweep:
        names = sorted(p.name for p in (LOCAL / "mwcps2").glob("mwcps2-*") if p.is_dir())
        names += sorted(p.name for p in (LOCAL / "mwcps2" / "ps2_compilers").glob("mwcps2-*") if p.is_dir())
        combos = [(n, f) for n in names for f in SWEEP_FLAGS]
    ok = False
    for comp, flags in combos:
        got = compile_one(a.src.resolve(), comp, flags)
        if got is None:
            print(f"ERROR    {comp:28} {flags:7} compile failed")
            ok = False
            continue
        ok = got == want
        same = sum(1 for i in range(0, min(len(got), len(want)), 4) if got[i:i + 4] == want[i:i + 4])
        print(f"{'MATCH' if ok else 'DIFF':8} {comp:28} {flags:7} words {same}/{len(want) // 4}"
              f"{'' if len(got) == len(want) else f' (size {len(got)} vs {len(want)})'}")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
