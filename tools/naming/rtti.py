#!/usr/bin/env python3
"""Resolve MW RTTI class names for vtables used in the sources (deterministic).
MW layout: vtable word 0 -> type_info; type_info word 0 -> NUL-terminated class name. Vtables live in main-ELF data;
for overlay classes the type_info and name live in the overlay image, so each `C_<VTABLE>` token is resolved in the
module(s) whose sources use it (src/overlays/... files, attributed through their match evidence). A vtable that
resolves to different names in different modules is reported as a conflict and omitted.
Output: analysis/naming/rtti_classes.tsv (vtable, class_name, type_info, module).
"""
import glob, json, re, sys
from collections import defaultdict
from pathlib import Path

R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / 'tools/scripts'))
import mwmatch  # noqa: E402

ORIG = R / 'orig'


def rd(mod, va, n):
    try:
        return mwmatch.read_image(ORIG / mod, va, n)
    except Exception:          # noqa: BLE001  (address outside every image)
        return None


def word(mod, va):
    b = rd(mod, va, 4)
    return int.from_bytes(b, 'little') if b and len(b) == 4 else None


def name_at(mod, va):
    b = rd(mod, va, 128)
    if not b:
        return None
    s = b.split(b'\0')[0]
    return s.decode() if re.fullmatch(rb'[A-Za-z_][A-Za-z0-9_:<>, *]{1,126}', s or b'-') else None


src_mod = {}
for p in glob.glob(str(R / 'analysis/matches/*.json')):
    e = json.load(open(p))
    for it in e.get('results', [e]):
        s = (it.get('inputs') or e.get('inputs') or {}).get('source') or e.get('generated_source')
        if s:
            src_mod.setdefault(s, set()).add(it.get('module', 'SLUS_218.46'))
uses = defaultdict(set)                       # vtable -> modules
for p in (R / 'src').rglob('*.c*'):
    rel = str(p.relative_to(R))
    mods = src_mod.get(rel) or {'SLUS_218.46'}
    for x in set(re.findall(r'\bC_([0-9A-F]{8})\b', p.read_text(errors='replace'))):
        uses[int(x, 16)] |= mods
cm = R / 'analysis/naming/class_map.tsv'          # classes already renamed no longer appear as C_<VTABLE>
if cm.exists():
    for r in list(__import__('csv').DictReader(open(cm), delimiter='\t')):
        uses[int(r['vtable'], 16)].add('SLUS_218.46')
out, conflicts = [], 0
for vt in sorted(uses):
    got = {}
    for mod in sorted(uses[vt] | {'SLUS_218.46'}):
        ti = word(mod, vt)
        np_ = word(mod, ti) if ti else None
        n = name_at(mod, np_) if np_ else None
        if n:
            got.setdefault(n, (ti, mod))
    if len(got) == 1:
        n, (ti, mod) = next(iter(got.items()))
        out.append('0x%08X\t%s\t0x%08X\t%s\n' % (vt, n, ti, mod))
    elif len(got) > 1:
        conflicts += 1
(R / 'analysis/naming/rtti_classes.tsv').write_text('vtable\tclass_name\ttype_info\tmodule\n' + ''.join(out))
print('rtti classes %d of %d vtables (%d conflicting)' % (len(out), len(uses), conflicts))
