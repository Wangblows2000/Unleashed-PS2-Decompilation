#!/usr/bin/env python3
"""RTTI name propagation for overlay functions (deterministic); same rules R1-R3 as tools/naming/rtti_funcs.py,
evaluated per overlay module. Vtables may sit in main-ELF data or in the overlay; their type_info and entries are
resolved in the overlay image (main ELF as fallback). Writes analysis/naming/rtti_overlay_names.csv with
module = overlay file stem (ENM_DAY, ...). Names are made unique across modules by suffixing the module stem when
the same name is proposed in several modules (e.g. CEnemy_Construct_ENM_DAY).
"""
import csv, json, re, sys
from collections import defaultdict
from pathlib import Path

R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / 'tools/scripts'))
import mwmatch  # noqa: E402

DELETE, A0, V0, ZERO = 0x000D6BF0, 4, 2, 0
ident = lambda c: re.sub(r'_+', '_', re.sub(r'[^A-Za-z0-9_]+', '_', c.replace('::', '_')).strip('_'))
ex = json.load(open(R / 'config/executables.json'))
main_img = (R / 'orig/SLUS_218.46').read_bytes()


def blob(mod):
    """Whole overlay image as {va: bytes} via mwmatch (chunked; gaps skipped)."""
    o = next(x for x in ex['overlays'] if x['filename'] == mod)
    load, n = int(o['load_addr'], 16), o['size']
    data = bytearray()
    for a in range(load, load + n, 0x1000):
        try:
            data += mwmatch.original_bytes(R / 'orig' / mod, a, min(0x1000, load + n - a))
        except Exception:          # noqa: BLE001
            break
    return load, bytes(data)


def main_segs():
    ph = struct.unpack_from('<I', main_img, 0x1C)[0]
    out = []
    for i in range(struct.unpack_from('<H', main_img, 0x2C)[0]):
        t, off, va, _, fs = struct.unpack_from('<IIIII', main_img, ph + 32 * i)
        if t == 1 and fs:
            out.append((va, off, fs))
    return out


import struct  # noqa: E402
MSEG = main_segs()

rows_all = []
inv = defaultdict(dict)
for f in list(csv.reader(open(R / 'analysis/exports/functions_with_overlays.tsv'), delimiter='\t'))[1:]:
    if '::' in f[0]:
        stem = f[0].split('::')[0].split('_', 1)[1]
        inv[stem][int(f[0].split('::')[1], 16)] = int(f[1])
for o in ex['overlays']:
    mod = o['filename']
    stem = Path(mod).stem
    funcs = inv.get(stem, {})
    if not funcs:
        continue
    load, img = blob(mod)
    tend = load + int(o['text_size'], 16) + 0x80
    incode = lambda x: x is not None and load + 0x80 <= x < tend and x % 4 == 0

    def word(va):
        if load <= va < load + len(img) - 3:
            return struct.unpack_from('<I', img, va - load)[0]
        for v, off, fs in MSEG:
            if v <= va < v + fs - 3:
                return struct.unpack_from('<I', main_img, off + va - v)[0]
        return None

    def cstr(va):
        if load <= va < load + len(img):
            b = img[va - load: va - load + 160]
        else:
            b = b''
            for v, off, fs in MSEG:
                if v <= va < v + fs:
                    b = main_img[off + va - v: off + va - v + 160]
        s = b.split(b'\0')[0]
        return s.decode() if s and re.fullmatch(rb'[A-Za-z_][A-Za-z0-9_:<>, *]{1,150}', s) else None

    classes = {}
    regions = [(load, len(img))] + [(max(v, 0x700000), v + fs - max(v, 0x700000)) for v, off, fs in MSEG if v + fs > 0x700000]
    for base, n in regions:
        for va in range(base, base + n - 12, 4):
            ti = word(va)
            if not ti or not (0x00700000 <= ti < 0x00A00000):
                continue
            if not incode(word(va + 8)):
                continue
            nm = word(ti)
            name = cstr(nm) if nm else None
            if name:
                classes[va] = name
    slots = defaultdict(list)
    for vt, cls in classes.items():
        k = 0
        while incode(word(vt + 8 + 4 * k)):
            slots[word(vt + 8 + 4 * k)].append((vt, cls, k))
            k += 1
    props = defaultdict(list)
    for fa, lst in slots.items():
        if len(lst) == 1:
            vt, cls, k = lst[0]
            props[fa].append(('%s_vfunc%02d' % (ident(cls), k), 'R1', 'R1 entry %d of vtable 0x%08X; RTTI class "%s"' % (k, vt, cls)))
    for fa, size in funcs.items():
        val, this, stores, nulltest, dele, ret = {}, {A0}, [], False, False, False
        for i in range(0, size - size % 4, 4):
            w = word(fa + i)
            if w is None:
                break
            op, rs, rt, rd, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 0xFFFF
            simm = imm - 0x10000 if imm & 0x8000 else imm
            if op == 0x0F:
                val[rt] = imm << 16
            elif op == 0x09:
                if rs in val:
                    val[rt] = (val[rs] + simm) & 0xFFFFFFFF
                else:
                    val.pop(rt, None)
            elif op == 0 and (w & 0x3F) in (0x2D, 0x21, 0x25) and (rt == ZERO or rs == ZERO):
                src = rs if rt == ZERO else rt
                if src in this:
                    this.add(rd)
                    ret = ret or rd == V0
                elif rd in this and rd != A0:
                    this.discard(rd)
            elif op == 0x2B and rs in this and rt in val and val[rt] in classes:
                stores.append((simm, val[rt]))
            elif op in (0x04, 0x14) and rs == A0 and rt == ZERO and i < 16:
                nulltest = True
            elif op in (0x02, 0x03) and ((w & 0x3FFFFFF) << 2) == DELETE:
                dele = True
        if not stores:
            continue
        lo = min(s[0] for s in stores)
        vt = [s for s in stores if s[0] == lo][-1][1]
        cls = classes[vt]
        if dele or nulltest:
            props[fa].append(('%s_Destruct' % ident(cls), 'R2', 'R2 stores vtable 0x%08X (RTTI "%s") to this; %s' % (vt, cls, 'calls operator delete' if dele else 'beqz a0 null test')))
        elif ret:
            props[fa].append(('%s_Construct' % ident(cls), 'R3', 'R3 stores vtable 0x%08X (RTTI "%s") to this, returns this' % (vt, cls)))
    count = defaultdict(int)
    for fa in sorted(props):
        ps = props[fa]
        if len(ps) > 1 and len({p[1] for p in ps} - {'R1'}) == 1:
            ps = [p for p in ps if p[1] != 'R1']
        if len(ps) > 1:
            continue
        base, rule, ev = ps[0]
        if rule != 'R1':
            count[base] += 1
            if count[base] > 1:
                base = '%s%d' % (base, count[base])
        rows_all.append([stem, fa, base, ev + ' (module %s)' % mod])
seen = defaultdict(set)
for r in rows_all:
    seen[r[2]].add(r[0])
with open(R / 'analysis/naming/rtti_overlay_names.csv', 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['module', 'addr', 'proposed_name', 'evidence', 'confidence', 'source'])
    for stem, fa, n, ev in rows_all:
        n = '%s_%s' % (n, stem)        # overlay copies: always module-qualified (unique, never shadows a main name)
        w.writerow([stem, '0x%08X' % fa, n, ev, 'STRONG HYPOTHESIS', 'rtti'])
print('overlay rtti proposals %d' % len(rows_all))
