#!/usr/bin/env python3
"""Game functions the native code calls by name: closure roots for tools/gamelink.py (Makefile GAME_ROOTS).

The link closure follows references between translated units only. A function the port's own sources (src/ outside
src/game: platform, pvr, mem, aica, vmu, ...) call as func_XXXXXXXX is in the closure only while some translated unit
still calls it; when the last such caller is replaced natively, or inlines it (gamelink inlines tiny leaves and
tail-call thunks into their translated callers, mips2c B56-L), the native reference is left undefined at link
(tex-b57: func_005363B0, a gp-load thunk called by dc_nnmat.c). Prints every func_XXXXXXXX token in code (comments
and string literals stripped; __wrap_/__real_ names are not tokens), minus the functions those sources define."""
import glob, os, re, sys
PORT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOK = re.compile(r'(?<![A-Za-z0-9_])func_[0-9A-F]{8}(?![A-Za-z0-9_])')
DEF = re.compile(r'(?<![A-Za-z0-9_])(func_[0-9A-F]{8})\s*\([^;{}]*\)\s*(?:__attribute__\s*\(\([^;{}]*\)\)\s*)?\{')
refs, defs = set(), set()
for f in sorted(glob.glob(os.path.join(PORT, 'src', '**', '*.[chS]'), recursive=True)):
    if os.path.relpath(f, PORT).startswith(os.path.join('src', 'game') + os.sep): continue
    s = open(f, errors='replace').read()
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S); s = re.sub(r'//[^\n]*', ' ', s)
    s = re.sub(r'"(?:\\.|[^"\\\n])*"', '""', s); s = re.sub(r"'(?:\\.|[^'\\\n])+'", "''", s)
    if f.endswith('.S'): s = re.sub(r'![^\n]*', ' ', s)
    refs.update(TOK.findall(s)); defs.update(DEF.findall(s))
sys.stdout.write(' '.join(sorted(refs - defs)) + '\n')
