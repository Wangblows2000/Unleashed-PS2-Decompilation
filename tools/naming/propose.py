#!/usr/bin/env python3
"""Propose function names from evidence only; writes analysis/naming/names.csv (deterministic, rerunnable).

Sources of evidence (nothing else is used; no model guesses):
  S1 symbols   config/symbols.txt entries (each already carries its own evidence and confidence).
  S2 prefix    a string referenced by the function starts with `Ident:` (SDK/middleware convention: the
               function prints its own name, e.g. "sceGsSyncPath: DMA Ch.2 does not terminate").
  S3 suffix    a string ends with `(Ident)` (CRI middleware convention, e.g. "...(adxf_GetPtStat)").
  S4 qualified a string that is exactly `Class::Method` (TENTATIVE only: may be a table entry, not the function).
  S5 thunk     a function whose whole body is `j X; nop` (X_thunk) or a this-adjusting `addiu a0,a0,K` + `j X`
               (X_thunk_thisp<K>/thism<K>), where X has a CONFIRMED/STRONG name from any other source.
  S5b wrapper  straight-line body (<=12 instructions) whose only call is to named X -> X_Wrapper[n].
  S7 rtti      RTTI propagation (tools/naming/rtti_funcs.py): vtable entries, constructors, destructors.
  S8 template  reviewed per-template naming patterns applied to family instances (tools/naming/template_names.py).
  S6 model     Phase 3 worker proposals (analysis/naming/model_names.csv), each with cited evidence; never
               overrides S1-S5 and is never CONFIRMED.
RTTI/vtable names: vtable word 0 -> type_info -> class name (tools/naming/rtti.py writes
analysis/naming/rtti_classes.tsv). Class names are used as evidence by Phase 3 reviews; method names are not derivable.
Sony SDK byte signatures: no signature database exists in this repo, so only S2/S3 string conventions are used.

Confidence rules:
  STRONG HYPOTHESIS  S2/S3 name claimed by exactly one function, and every S2/S3 string in that function names
                     the same identifier; S1 names keep their recorded confidence; S5 inherits its target's.
  TENTATIVE          conflicts (one name claimed by several functions, or one function claiming several names),
                     S4, overlay functions claimed only by strings shared with the main ELF.
  CONFIRMED          two independent kinds of evidence agree (S7 RTTI propagation and an S6 model review).
"""
import csv, re, struct, sys
from collections import defaultdict
from pathlib import Path

R = Path(__file__).resolve().parents[2]
IDENT = r'[A-Za-z_][A-Za-z0-9_]*'
TAG = re.compile(r'^[A-Z0-9_]+$')            # all-caps tags such as ADXM, DVCI, E0040301 are module tags, not names
PREFIX = re.compile(r'^(%s)(?:\(\))?:(?!:)' % IDENT)   # no space before ':' ("CStageDisplay : parent" names a class)
SUFFIX = re.compile(r'\((%s)\)\s*(?:\\[rn])*\s*$' % IDENT)
QUAL = re.compile(r'^(%s(?:::~?%s)+)$' % (IDENT, IDENT))


def plausible(name):
    if TAG.match(name) or len(name) < 5:
        return False
    return bool(re.search(r'[a-z]', name)) and (('_' in name) or re.search(r'[a-z][A-Z]', name) is not None)


def module_of(entry):
    return ('MAIN', int(entry, 16)) if '::' not in entry else (entry.split('::')[0], int(entry.split('::')[1], 16))


def main():
    rows = []                                   # (module, addr, name, evidence, confidence)
    # S1
    for l in open(R / 'config/symbols.txt'):
        m = re.match(r'\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+);\s*//\s*(.*)', l)
        if m and 'tools/naming' not in m.group(3) and 'RTTI class map' not in m.group(3) and 'overlay naming' not in m.group(3):   # apply.py / classes.py output is not new evidence
            conf = 'STRONG HYPOTHESIS' if 'STRONG HYPOTHESIS' in m.group(3) else ('CONFIRMED' if 'CONFIRMED' in m.group(3) else 'TENTATIVE')
            rows.append(('MAIN', int(m.group(2), 16), m.group(1), 'S1 config/symbols.txt: ' + m.group(3)[:160], conf, 'symbols'))
    # S2-S4
    claims = defaultdict(set)                   # (mod, addr) -> {(name, kind, string)}
    for r in csv.DictReader(open(R / 'analysis/exports/string_refs.tsv'), delimiter='\t'):
        s = r['string']
        key = module_of(r['function_entry'])
        for kind, rx in (('S2', PREFIX), ('S3', SUFFIX)):
            m = rx.search(s)
            if m and plausible(m.group(1)):
                claims[key].add((m.group(1), kind, s.strip()[:80], r['string_address'].split('::')[-1]))
        m = QUAL.match(s.strip())
        if m:
            claims[key].add((m.group(1).replace('::', '__'), 'S4', s.strip(), r['string_address'].split('::')[-1]))
    owners = defaultdict(set)
    for key, cs in claims.items():
        for name, kind, _, _ in cs:
            if kind != 'S4':
                owners[name].add(key)
    taken = {(r[0], r[1]) for r in rows}
    for key in sorted(claims):
        cs = sorted(claims[key])
        strong = {c[0] for c in cs if c[1] != 'S4'}
        for name in sorted({c[0] for c in cs}):
            ev = '; '.join('%s string 0x%s "%s"' % (k, a, s.replace('"', "'")) for n, k, s, a in cs if n == name)
            kinds = {k for n, k, _, _ in cs if n == name}
            if kinds == {'S4'}:
                conf, note = 'TENTATIVE', 'qualified-name string only'
            elif len(owners[name]) > 1:
                conf, note = 'TENTATIVE', 'CONFLICT: also claimed by ' + ', '.join(
                    '%s:0x%08X' % k for k in sorted(owners[name]) if k != key)
            elif len(strong) > 1:
                conf, note = 'TENTATIVE', 'CONFLICT: function also claims ' + ', '.join(sorted(strong - {name}))
            elif key in taken:
                conf, note = 'TENTATIVE', 'CONFLICT: address already named in config/symbols.txt'
            else:
                conf, note = 'STRONG HYPOTHESIS', ''
            rows.append((key[0], key[1], name, ev + ((' | ' + note) if note else ''), conf, 'strings'))
    # S7 RTTI propagation (tools/naming/rtti_funcs.py -> analysis/naming/rtti_names.csv): scripted, below S1-S5.
    rp = R / 'analysis/naming/rtti_names.csv'
    if rp.exists():
        have_addr = {(r[0], r[1]) for r in rows if r[4] != 'TENTATIVE'}
        have_name = {r[2] for r in rows if r[4] != 'TENTATIVE'}
        for m in csv.DictReader(open(rp)):
            a = int(m['addr'], 16); conf = m['confidence']; ev = m['evidence']
            if conf != 'TENTATIVE' and (('MAIN', a) in have_addr or m['proposed_name'] in have_name):
                conf, ev = 'TENTATIVE', ev + ' | CONFLICT: address or name already named by S1-S5 evidence'
            rows.append(('MAIN', a, m['proposed_name'], 'S7 ' + ev, conf, 'rtti'))
    # S8 family-template patterns (tools/naming/template_names.py): below S1-S5 and S7, above S6.
    tp = R / 'analysis/naming/template_names.csv'
    if tp.exists():
        have_addr = {(r[0], r[1]) for r in rows if r[4] != 'TENTATIVE'}
        have_name = {r[2] for r in rows if r[4] != 'TENTATIVE'}
        for m in csv.DictReader(open(tp)):
            a = int(m['addr'], 16); conf = m['confidence']; ev = m['evidence']
            if conf != 'TENTATIVE' and ((m['module'], a) in have_addr or m['proposed_name'] in have_name):
                conf, ev = 'TENTATIVE', ev + ' | CONFLICT: already named by S1-S7 evidence'
            rows.append((m['module'], a, m['proposed_name'], ev, conf, 'template'))
    # S7 for overlays (tools/naming/rtti_overlays.py; module-qualified names, applied by apply_overlays.py)
    op = R / 'analysis/naming/rtti_overlay_names.csv'
    if op.exists():
        for m in csv.DictReader(open(op)):
            rows.append((m['module'], int(m['addr'], 16), m['proposed_name'], 'S7 ' + m['evidence'], m['confidence'], 'rtti'))
    # S6 model-assisted proposals (Phase 3): analysis/naming/model_names.csv, same columns. They never override a
    # script name: an address or name already claimed by S1-S5 demotes the model row to TENTATIVE.
    mp = R / 'analysis/naming/model_names.csv'
    if mp.exists():
        have_addr = {(r[0], r[1]) for r in rows if r[4] != 'TENTATIVE'}
        have_name = {r[2] for r in rows if r[4] != 'TENTATIVE'}
        seen = defaultdict(list)
        mrows = [m for m in csv.DictReader(open(mp)) if m.get('addr')]
        # one spelling per concept across worker rounds (Squirrel/SqPlus binding glue)
        for m in mrows:
            n = m['proposed_name']
            n = re.sub(r'_(?:RegisterSqClass|RegisterScriptClass)$', '_SqRegisterClass', n)
            n = re.sub(r'_(?:SqConstructor|SqConstruct)$', '_SqCtor', n)
            m['proposed_name'] = n
        for m in mrows:
            seen[m['proposed_name']].append(m['addr'])
        rtti_at = {r[1]: i for i, r in enumerate(rows) if r[5] == 'rtti' and r[4] == 'STRONG HYPOTHESIS'}
        for m in mrows:
            a = int(m['addr'], 16); conf = m['confidence'].strip(); ev = m['evidence']
            i = rtti_at.get(a)
            if i is not None and rows[i][2] == m['proposed_name']:
                r = rows[i]
                rows[i] = (r[0], r[1], r[2], r[3] + ' | S6 independent model review agrees: ' + ev, 'CONFIRMED', 'rtti+model')
                continue
            if conf not in ('CONFIRMED', 'STRONG HYPOTHESIS', 'TENTATIVE'):
                conf = 'TENTATIVE'
            if conf != 'TENTATIVE' and (('MAIN', a) in have_addr or m['proposed_name'] in have_name):
                conf, ev = 'TENTATIVE', ev + ' | CONFLICT: address or name already named by script evidence'
            elif conf != 'TENTATIVE' and len(set(seen[m['proposed_name']])) > 1:
                conf, ev = 'TENTATIVE', ev + ' | CONFLICT: same name proposed for ' + ', '.join(sorted(set(seen[m['proposed_name']])))
            if conf == 'CONFIRMED':
                conf = 'STRONG HYPOTHESIS'      # model review alone never yields CONFIRMED
            rows.append(('MAIN', a, m['proposed_name'], 'S6 model review: ' + ev, conf, 'model'))
    # S5 thunks / this-adjusting thunks of named functions (main ELF only; after S6/S7 so their names count)
    elf = (R / 'orig/SLUS_218.46').read_bytes()
    funcs = [l.rstrip('\n').split('\t') for l in open(R / 'analysis/exports/functions_SLUS_218.46.tsv')][1:]
    named = {r[1]: r for r in rows if r[0] == 'MAIN' and r[4] in ('CONFIRMED', 'STRONG HYPOTHESIS')}
    named_names = {r[2] for r in named.values()}
    phdr = struct.unpack_from('<I', elf, 0x1C)[0]
    segs = []
    for i in range(struct.unpack_from('<H', elf, 0x2C)[0]):
        t, off, va, _, fs = struct.unpack_from('<IIIII', elf, phdr + 32 * i)
        if t == 1:
            segs.append((va, off, fs))

    def word(va):
        for v, o, n in segs:
            if v <= va < v + n:
                return struct.unpack_from('<I', elf, o + va - v)[0]
        return None
    for f in funcs:
        a, size = int(f[0], 16), int(f[1])
        if size not in (8, 12) or a in named:
            continue
        ws = [word(a + 4 * i) for i in range(size // 4)]
        if None in ws:
            continue
        adj = None
        if size == 8 and ws[0] >> 26 == 2:
            j, d = ws[0], ws[1]
            if d == 0:
                adj = 0
            elif d >> 16 == 0x2484:                      # addiu a0, a0, K in the delay slot
                adj = d & 0xFFFF
        elif size == 12 and ws[0] >> 16 == 0x2484 and ws[1] >> 26 == 2 and ws[2] == 0:
            j, adj = ws[1], ws[0] & 0xFFFF
        if adj is None:
            continue
        t = (a & 0xF0000000) | ((j & 0x3FFFFFF) << 2)
        if t in named:
            n = named[t]
            k = adj - 0x10000 if adj & 0x8000 else adj
            nm = n[2] + ('_thunk' if k == 0 else ('_thunk_this%s%X' % ('m' if k < 0 else 'p', abs(k))))
            if nm in named_names:
                continue
            rows.append(('MAIN', a, nm, 'S5 body is %s`j 0x%08X` (%s)' % (
                'this += %d; ' % k if k else '', t, n[2]), n[4], 'thunk'))
    # S5b single-call wrappers of named functions: straight-line body (no branches), exactly one `jal X`, no other
    # call or jump except `jr ra`, at most 12 instructions -> X_Wrapper (inherits X's confidence)
    named = {r[1]: r for r in rows if r[0] == 'MAIN' and r[4] in ('CONFIRMED', 'STRONG HYPOTHESIS')}
    named_names = {r[2] for r in rows}
    wcount = defaultdict(int)
    for f in funcs:
        a, size = int(f[0], 16), int(f[1])
        if a in named or size > 48 or size < 12:
            continue
        ws = [word(a + 4 * i) for i in range(size // 4)]
        if None in ws:
            continue
        jals = [w for w in ws if w >> 26 == 3]
        other = [w for w in ws if (w >> 26 in (1, 2, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17)) or
                 (w >> 26 == 0 and (w & 0x3F) == 9) or (w >> 26 == 0 and (w & 0x3F) == 8 and w != 0x03E00008)]
        if len(jals) != 1 or other or 0x03E00008 not in ws:
            continue
        t = (jals[0] & 0x3FFFFFF) << 2
        if t not in named:
            continue
        n = named[t]
        base = n[2] + '_Wrapper'
        wcount[base] += 1
        nm = base if wcount[base] == 1 else '%s%d' % (base, wcount[base])
        if nm in named_names:
            continue
        rows.append(('MAIN', a, nm, 'S5b straight-line body whose only call is `jal 0x%08X` (%s)' % (t, n[2]), n[4], 'thunk'))
    rows.sort(key=lambda r: (r[0] != 'MAIN', r[0], r[1], r[2]))
    out = R / 'analysis/naming/names.csv'
    with open(out, 'w', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['module', 'addr', 'proposed_name', 'evidence', 'confidence', 'source'])
        for m, a, n, e, c, s in rows:
            w.writerow([m, '0x%08X' % a, n, e, c, s])
    tally = defaultdict(int)
    for r in rows:
        tally[r[4]] += 1
    print('names.csv rows %d: %s' % (len(rows), dict(sorted(tally.items()))))


if __name__ == '__main__':
    sys.exit(main())
