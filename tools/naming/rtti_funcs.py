#!/usr/bin/env python3
"""Propagate MW RTTI class names to functions (deterministic). Writes analysis/naming/rtti_names.csv.

RTTI: vtable word 0 -> type_info, type_info word 0 -> class name (tools/naming/rtti.py). Every vtable in the
main ELF is found by scanning the data segments for words that point at a type_info whose name is an identifier.
Relationships established from the original bytes only:
  R1 virtual method  function F is entry k of exactly one named class's vtable (words from vtable+8; slot
                     k = index from 0) and of no other vtable -> <Class>_vfunc<kk>.  STRONG HYPOTHESIS.
  R1b inherited      F is entry k of several vtables and exactly one of those classes is an ancestor of all the
                     others (type_info word 1 -> flattened base list) -> <ancestor>_vfunc<kk>.  STRONG HYPOTHESIS.
  R1c shared         F is entry k of several vtables with no root among them, and their classes have a unique most
                     derived common RTTI ancestor -> <ancestor>_vfunc<kk>.  STRONG HYPOTHESIS.
  R2 destructor      F stores vtable V to 0(this) (this = $a0 or a copy of it) and calls operator delete
                     (0x000D6BF0) or starts with the MW dtor null test (`beqz a0` in the first 4 instructions)
                     -> <Class(V)>_Destruct (V = last vtable stored at the lowest offset).  STRONG HYPOTHESIS.
  R3 constructor     F stores vtable V to 0(this), does not test this for null, and returns this
                     (`daddu/move v0, a0 or its copy`) -> <Class(V)>_Construct.  STRONG HYPOTHESIS.
  Several constructors/destructors of one class are numbered by address (_Construct, _Construct2, ...).
  A function claimed by more than one rule or class is TENTATIVE (listed, not applied).
"""
import csv, re, struct
from collections import defaultdict
from pathlib import Path

R = Path(__file__).resolve().parents[2]
elf = (R / 'orig/SLUS_218.46').read_bytes()
ph = struct.unpack_from('<I', elf, 0x1C)[0]
segs = [struct.unpack_from('<IIIIII', elf, ph + 32 * i) for i in range(struct.unpack_from('<H', elf, 0x2C)[0])]
segs = [(va, off, fs, fl) for t, off, va, _, fs, _m in segs if t == 1 for fl in [0]]
DELETE = 0x000D6BF0
RA, A0, A1, V0, ZERO = 31, 4, 5, 2, 0


def off(va):
    for v, o, n, _ in segs:
        if v <= va < v + n:
            return o + va - v
    return None


def word(va):
    o = off(va)
    return struct.unpack_from('<I', elf, o)[0] if o is not None and o + 4 <= len(elf) else None


def cstr(va):
    o = off(va)
    if o is None:
        return None
    s = elf[o:o + 160].split(b'\0')[0]
    return s.decode() if re.fullmatch(rb'[A-Za-z_][A-Za-z0-9_:<>, *]{1,150}', s or b'-') else None


def ident(cls):
    s = re.sub(r'[^A-Za-z0-9_]+', '_', cls.replace('::', '_')).strip('_')
    return re.sub(r'_+', '_', s)


funcs = {}
for f in list(csv.reader(open(R / 'analysis/exports/functions_SLUS_218.46.tsv'), delimiter='\t'))[1:]:
    funcs[int(f[0], 16)] = int(f[1])
lo, hi = min(funcs), max(funcs)

# all vtables: word aligned addresses whose word 0 -> type_info -> identifier name, followed by function pointers
classes = {}
for v, o, n, _ in segs:
    for i in range(0, n - 8, 4):
        ti = struct.unpack_from('<I', elf, o + i)[0]
        if not (0x00700000 <= ti < 0x00900000):
            continue
        nxt = struct.unpack_from('<I', elf, o + i + 8)[0] if i + 12 <= n else 0
        if nxt not in funcs:
            continue
        name = cstr(word(ti) or 0) if word(ti) else None
        if name:
            classes[v + i] = name
slots = defaultdict(list)          # func -> [(vtable, class, slot)]
for vt, cls in classes.items():
    k = 0
    while True:
        w = word(vt + 8 + 4 * k)
        if w not in funcs:
            break
        slots[w].append((vt, cls, k))
        k += 1


def decode(addr, size):
    """Tiny MIPS scan: vtable stores to this, null test of this, delete call, return of this."""
    val, this = {}, {A0}
    stores, nulltest, calls_delete, ret_this, ins = [], False, False, False, []
    for i in range(0, size - size % 4, 4):
        w = word(addr + i)
        if w is None:
            break
        op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        imm = w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F:                                   # lui
            val[rt] = imm << 16
        elif op == 0x09:                                 # addiu
            val[rt] = (val[rs] + simm) & 0xFFFFFFFF if rs in val else None
            if val[rt] is None:
                del val[rt]
        elif op == 0x0D and rs in val:                   # ori
            val[rt] = val[rs] | imm
        elif op == 0 and (w & 0x3F) in (0x2D, 0x21, 0x25) and (rt == ZERO or rs == ZERO):   # move
            src = rs if rt == ZERO else rt
            if src in this:
                this.add(rd)
                if rd == V0:
                    ret_this = True
            elif rd in this and rd != A0:
                this.discard(rd)
        elif op == 0x2B and rs in this and rt in val and val[rt] in classes:   # sw vtable, off(this)
            stores.append((simm, val[rt]))
        elif op == 0x04 and rs == A0 and rt == ZERO and i < 16:               # beqz a0 (beq a0, zero)
            nulltest = True
        elif op == 0x14 and rs == A0 and rt == ZERO and i < 16:               # beql a0, zero
            nulltest = True
        elif op == 0x03 and ((w & 0x3FFFFFF) << 2) == DELETE:
            calls_delete = True
        elif op == 0x02 and ((w & 0x3FFFFFF) << 2) == DELETE:                 # tail call
            calls_delete = True
        ins.append(w)
    return stores, nulltest, calls_delete, ret_this


def ancestors(ti):
    """MW type_info: word 0 name, word 1 -> flattened base list of (type_info, offset) pairs ending with 0."""
    out, b = set(), word(ti + 4) if ti else None
    for i in range(64):
        if not b:
            break
        t = word(b + 8 * i)
        if not t:
            break
        out.add(t)
    return out


props = defaultdict(list)           # func -> [(name_base, rule, evidence)]
for f, lst in slots.items():
    tis = {word(vt): (vt, cls, k) for vt, cls, k in lst}
    if len(lst) == 1:
        vt, cls, k = lst[0]
        props[f].append(('%s_vfunc%02d' % (ident(cls), k), 'R1',
                         'R1 entry %d of vtable 0x%08X; RTTI class "%s" (type_info 0x%08X)' % (k, vt, cls, word(vt))))
        continue
    # R1b inherited virtual: the one class in the set that is an ancestor (RTTI base list) of every other class,
    # with the same slot everywhere -> the defining class
    if len(tis) != len(lst) or len({x[2] for x in lst}) != 1:
        continue
    anc = {t: ancestors(t) for t in tis}
    roots = [t for t in tis if all(t in anc[o] for o in tis if o != t)]
    if not roots and len({x[2] for x in lst}) == 1:
        # R1c: no class in the set is an ancestor of the others, but they share RTTI ancestors: the most derived
        # common ancestor (largest own ancestor set) is the class whose (possibly unemitted) vtable defines F
        common = set.intersection(*anc.values()) if anc else set()
        if common:
            best = sorted(common, key=lambda t: (-len(ancestors(t)), t))
            if len(best) == 1 or len(ancestors(best[0])) > len(ancestors(best[1])):
                nm = cstr(word(best[0]) or 0)
                if nm:
                    k = lst[0][2]
                    props[f].append(('%s_vfunc%02d' % (ident(nm), k), 'R1',
                                     'R1c entry %d of %d vtables whose classes all derive from RTTI "%s" (type_info 0x%08X), '
                                     'the most derived common ancestor' % (k, len(lst), nm, best[0])))
        continue
    if len(roots) == 1:
        vt, cls, k = tis[roots[0]]
        props[f].append(('%s_vfunc%02d' % (ident(cls), k), 'R1',
                         'R1b entry %d of vtable 0x%08X (RTTI "%s"), inherited unchanged by %d derived classes (RTTI base lists)'
                         % (k, vt, cls, len(lst) - 1)))
for f, size in funcs.items():
    stores, nulltest, dele, ret = decode(f, size)
    st0 = [s for s in stores if s[0] == min(x[0] for x in stores)] if stores else []
    if not st0:
        continue
    vt = st0[-1][1]
    cls = classes[vt]
    if dele or nulltest:
        props[f].append(('%s_Destruct' % ident(cls), 'R2', 'R2 stores vtable 0x%08X (RTTI "%s") to %d(this); %s'
                         % (vt, cls, st0[-1][0], 'calls operator delete 0x000D6BF0' if dele else 'beqz a0 null test')))
    elif ret:
        props[f].append(('%s_Construct' % ident(cls), 'R3', 'R3 stores vtable 0x%08X (RTTI "%s") to %d(this), returns this'
                         % (vt, cls, st0[-1][0])))

rows, count = [], defaultdict(int)
for f in sorted(props):
    ps = props[f]
    rules = {p[1] for p in ps}
    # a ctor/dtor rule beats R1 (dtors are vtable slot entries too) when they agree on the class
    if len(ps) > 1 and len(rules - {'R1'}) == 1:
        ps = [p for p in ps if p[1] != 'R1']
    if len(ps) > 1:
        for base, rule, ev in ps:
            rows.append((f, base, ev + ' | CONFLICT: several rules or classes claim this function', 'TENTATIVE'))
        continue
    base, rule, ev = ps[0]
    if rule in ('R2', 'R3'):
        count[base] += 1
        if count[base] > 1:
            base = '%s%d' % (base, count[base])
    rows.append((f, base, ev, 'STRONG HYPOTHESIS'))
with open(R / 'analysis/naming/rtti_names.csv', 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['module', 'addr', 'proposed_name', 'evidence', 'confidence', 'source'])
    for f, n, e, c in rows:
        w.writerow(['MAIN', '0x%08X' % f, n, e, c, 'rtti'])
print('rtti vtables %d; proposals %d (strong %d)' % (len(classes), len(rows), sum(r[3] != 'TENTATIVE' for r in rows)))
