#!/usr/bin/env python3
"""Class 7: decomp objects that DEFINE data the original program keeps at a fixed address (split state: original /
translated code uses the absolute object, the decomp unit its own copy). Every data definition in every linked decomp
object (build-abi/objs.list + nmcache snapshot) is classified (classify(); tests/audit/dshadow_link exercises it on a
real two-TU link):
  ok-overridden    plain global _D_XXXXXXXX (gamelink weakens it, syms.ld assigns the absolute address): the final ELF
                   value must equal the address
  BUG private      D_XXXXXXXX inside a local / mangled name (static D_X, function-local, class static, namespace member):
                   syms.ld cannot override it
  BUG named        a data symbol config/symbols.txt places in the original data/bss (>= 0x600000), defined by decomp
  BUG gcc-vtable   GCC vtable / VTT / construction vtable (_ZTV/_ZTT/_ZTC): the unit's ctors/dtors store a GCC-layout
                   table into objects whose vptr must point at the MW original table
  REVIEW static    function-local static (_ZZ) or its guard (_ZGVZ): the original keeps it at a fixed bss address; split
                   unless every access goes through one shared pointer. The original function's other data references
                   (not named by the unit) and their xrefs from other original functions are listed
  ok-singleton     function-local static behind a shared D_ pointer (`if (!D_p) { static T obj; D_p = &obj; }`): the
                   original stores D_p only at its own guard sites (store count == guard store count) and never resets
                   it, so whichever copy is constructed first is the one every caller uses
  info             compiler / unit-private constants (CSWTCH tables, file-local read-only tables), weak functions (nm W:
                   operator new/delete), keep-alive function pointers (w12_ref_X / keep_X)
Section-relative relocations onto D_ storage (bypassing the override) are checked too.
Output: build-abi/dshadow.tsv (object, symbol, type, final, verdict, detail); summary on stdout; exit 1 on a D_ BUG.
usage: python3 tools/audit/dshadow.py [ELF]   (default: the build-abi/elf.nm snapshot of build/unleashed.elf; needs . ./env.sh)"""
import os, re, sys, struct, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)

DRX = re.compile(r'D_([0-9A-F]{8})')                       # in source text
DSYM = re.compile(r'(?:^|(?<=10))D_([0-9A-F]{8})')         # in a symbol: whole name or mangled component (length 10);
                                                           # not class names such as CD_000D02D0 (`11CD_...`)
KEEP = re.compile(r'(?:^|_)(?:ref|keep)_[0-9A-F]{8}$')     # matching-build keep-alive pointers (w12_ref_X = func_X)
DATA_LO = 0x600000
DATA_TYPES = 'VWDBRCGSvdbrgs'


def load_named(path):
    """config/symbols.txt -> {name: addr} for data/bss addresses"""
    out = {}
    if os.path.exists(path):
        for l in open(path):
            m = re.match(r'\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
            if m and int(m.group(2), 16) >= DATA_LO: out[m.group(1)] = int(m.group(2), 16)
    return out


def classify(sym, t, final, named):
    """nm symbol (with leading _), nm type, final ELF value (or None), named-data map -> (verdict, address or None)"""
    n = sym[1:] if sym.startswith('_') else sym
    m = DSYM.search(n)
    if m:
        a = int(m.group(1), 16)
        if re.fullmatch(r'D_[0-9A-F]{8}', n) and t in 'VWDBRCGS':
            return ('ok-overridden' if final == a else f'BUG final {final:#x}' if final is not None else 'BUG not in ELF'), a
        return 'BUG private (local/mangled D_)', a
    if n in named:
        return ('ok-overridden' if final == named[n] else 'BUG named data defined by decomp'), named[n]
    if re.match(r'_ZT[VTC]', n): return 'BUG gcc-vtable', None
    if re.match(r'_ZG?VZ|_ZZ', n): return 'REVIEW static (function-local)', None
    if t in 'Ww': return 'info (weak function: operator new/delete, inline copy)', None
    if KEEP.search(n): return 'info (keep-alive function pointer)', None
    if n.startswith('CSWTCH.') or n.startswith('.L') or t == 'r': return 'info (unit-private constant)', None
    return 'REVIEW unit-private writable data', None


# -- original-binary data references (lui/addiu, lui + load/store, gp-relative) -------------------------------------------
_ELF = None
def _w(a):
    global _ELF
    if _ELF is None: import abi_link as L; _ELF = L.ELF
    return struct.unpack_from('<I', _ELF, 0x200 + a - 0xD0000)[0]

GP = 0x00877F70   # tools/mips2c.py GP
STORES = {0x28, 0x29, 0x2B, 0x3F, 0x1F, 0x39, 0x3E, 0x2C, 0x2D}
MEMOPS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x37, 0x3F, 0x1E, 0x1F, 0x31, 0x39, 0x36, 0x3E, 0x1A, 0x1B, 0x2C, 0x2D}


def data_refs(lo, hi):
    """{data address: [pc]} referenced by the original code in [lo, hi) (lui pairs within the range, gp-relative)"""
    out = collections.defaultdict(list); base = {}
    for pc in range(lo, hi, 4):
        w = _w(pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF; s = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F: base[rt] = imm << 16; continue                     # lui
        b = GP if rs == 28 else base.get(rs)
        if b is not None and (op == 0x09 or op in MEMOPS):
            a = (b + s) & 0xFFFFFFFF
            if a >= DATA_LO: out[a].append(pc)
            if op == 0x09: base[rt] = a; continue
        if op in MEMOPS and op not in STORES: base.pop(rt, None)              # a load overwrites rt
        elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x19): base.pop(rt, None)  # immediate ALU ops write rt
        elif op == 0: base.pop((w >> 11) & 31, None)                           # SPECIAL ops write rd
    return out


def xrefs(addrs, funcs, skip):
    """original functions (start addresses) that reference any of addrs, excluding skip"""
    import bisect
    hits = collections.defaultdict(set)
    for i, f in enumerate(funcs):
        if f == skip: continue
        e = funcs[i + 1] if i + 1 < len(funcs) else f + 4
        if e - f > 0x20000: continue
        for a in data_refs(f, e):
            if a in addrs: hits[a].add(f)
    return hits


def stores(addrs, funcs):
    """{addr: number of original store instructions to addr} over every original function"""
    out = collections.Counter(); want = set(addrs)
    for i, f in enumerate(funcs):
        e = funcs[i + 1] if i + 1 < len(funcs) else f + 4
        if e - f > 0x20000: continue
        for a, pcs in data_refs(f, e).items():
            if a in want: out[a] += sum(1 for p in pcs if _w(p) >> 26 in STORES)
    return out


def main():
    import abi_link as L
    lk = L.Link(); named = load_named(os.path.join(L.REPO, 'config', 'symbols.txt'))
    snap = os.path.join(L.ABI, 'elf.nm')
    nmtxt = (subprocess.run(['sh-elf-nm', sys.argv[1]], capture_output=True, text=True).stdout if len(sys.argv) > 1 else
             open(snap).read() if os.path.exists(snap) else
             subprocess.run(['sh-elf-nm', os.path.join(L.PORT, 'build', 'unleashed.elf')], capture_output=True, text=True).stdout)
    final = {}
    for l in nmtxt.splitlines():
        p = l.split()
        if len(p) == 3: final.setdefault(p[2], int(p[0], 16))
    refs = collections.defaultdict(list)   # global symbol -> objects referencing it (decomp side)
    for o in lk.objs:
        e = lk.nmc.get(o)
        if e:
            for t, n in e[1]:
                if t == 'U': refs[n].append(o)
    rows = []; cnt = collections.Counter(); defobjs = set(); review = []
    for o in lk.objs:
        e = lk.nmc.get(o)
        if not e or not o.startswith(L.OBJROOT) or lk.kind(o) != 'decomp': continue
        for t, n in e[1]:
            if t not in DATA_TYPES: continue
            v = final.get(n) if t.isupper() else None
            verdict, a = classify(n, t, v, named)
            cnt[verdict.split(' (')[0].split(' final')[0]] += 1
            if DSYM.search(n.lstrip('_')): defobjs.add(o)
            detail = ''
            if verdict.startswith(('BUG', 'REVIEW')):
                users = sorted({os.path.relpath(x, L.OBJROOT) for x in refs.get(n, [])}) if t.isupper() else []
                detail = f'unit addrs {",".join(f"{x:08X}" for x in lk.unit_addrs(o)) or "-"}; decomp users {len(users)}'
                if verdict.startswith('REVIEW static'): review.append((o, n, len(rows)))
            rows.append([os.path.relpath(o, L.OBJROOT), n, t, f'{v:#010x}' if v is not None else '-', verdict, detail])
    # function-local statics: original storage = data the unit's original function references that its text does not name
    funcs = sorted(int(l.split()[0], 16) for l in open(os.path.join(L.ABI, 'funcaddrs.txt')) if l.strip())
    import bisect
    for o, n, ri in review:
        if n.startswith('__ZGV'): continue
        for f in lk.unit_addrs(o):
            i = bisect.bisect_right(funcs, f); e = funcs[i] if i < len(funcs) else f + 0x1000
            src = lk.units.get(o, ('',))[0]
            try: named_here = {int(x, 16) for x in DRX.findall(open(src, errors='replace').read())}
            except OSError: named_here = set()
            own = data_refs(f, e)
            cand = {a for a in own if a not in named_here and a < 0x00A00000}
            hits = xrefs(cand, funcs, f) if cand else {}
            rows[ri][5] += '; original unnamed data refs ' + (','.join(f'{a:08X}(xref {len(hits.get(a, ()))})' for a in sorted(cand)) or 'none')
            # singleton idiom: a guard byte (lb + sb in this function) and named D_ pointers this function stores
            guard = [a for a in cand if {_w(p) >> 26 for p in own[a]} >= {0x28} and {_w(p) >> 26 for p in own[a]} & {0x20, 0x24}]
            ptrs = [a for a in own if a in named_here and any(_w(p) >> 26 == 0x2B for p in own[a])]
            if len(guard) == 1 and ptrs:
                st = stores([guard[0]] + ptrs, funcs)
                ok = all(st[p] == st[guard[0]] for p in ptrs) and st[guard[0]] > 0
                rows[ri][5] += (f'; singleton: guard {guard[0]:08X} stored {st[guard[0]]}x, pointer '
                                + ','.join(f'D_{p:08X} stored {st[p]}x' for p in ptrs))
                if ok:
                    for rj in range(len(rows)):
                        if rows[rj][0] == rows[ri][0] and rows[rj][4].startswith('REVIEW static'):
                            rows[rj][4] = 'ok-singleton (shared pointer, never reset)'
                            cnt['REVIEW static'] -= 1; cnt['ok-singleton'] += 1
    # GCC vtables: writers on the decomp side (functions of the unit with a relocation to the table), the MW original
    # table of the same class (src/game/mw_vtables.csv) and its original users, original direct calls of the unit address
    vrows = [i for i, r in enumerate(rows) if r[4] == 'BUG gcc-vtable']
    if vrows:
        mwvt = {}
        for l in open(os.path.join(L.PORT, 'src', 'game', 'mw_vtables.csv')):
            p = l.strip().split(',')
            if len(p) == 2 and p[0].startswith('__vt__'): mwvt[p[0][6:]] = int(p[1], 16)
        want = {}
        for i in vrows:
            m = re.match(r'__ZT[VT](\d+\w+)$', rows[i][1])
            if m and m.group(1) in mwvt: want[i] = mwvt[m.group(1)]
        users = xrefs(set(want.values()), funcs, None) if want else {}
        uaddr = {int(x, 16) for i in vrows for x in re.findall(r'unit addrs ([0-9A-F]{8})', rows[i][5])}
        calls = collections.defaultdict(list)
        for pc in range(0xD0000, 0x6FF1E4, 4):
            w = _w(pc)
            if w >> 26 in (2, 3) and (w & 0x3FFFFFF) << 2 in uaddr: calls[(w & 0x3FFFFFF) << 2].append(pc)
        dis = {}
        for i in vrows:
            o = os.path.join(L.OBJROOT, rows[i][0])
            if o not in dis: dis[o] = subprocess.run(['sh-elf-objdump', '-dr', o], capture_output=True, text=True).stdout
            wr = sorted({f for f, body in re.findall(r'<(\S+)>:\n(.*?)(?=\n\n|\Z)', dis[o], re.S) if rows[i][1] in body})
            ua = int(re.search(r'unit addrs ([0-9A-F]{8})', rows[i][5]).group(1), 16)
            rows[i][5] += (f'; decomp writers {",".join(x.lstrip("_") for x in wr) or "-"}'
                           + (f'; MW table {want[i]:08X} used by {len(users.get(want[i], ()))} original functions' if i in want else '')
                           + f'; original direct calls of {ua:08X}: {len(calls[ua])}'
                           + (f' in {",".join(f"{funcs[bisect.bisect_right(funcs, pc) - 1]:08X}" for pc in calls[ua])}' if calls[ua] else ''))
    # relocations against section symbols that land on a D_ definition's storage would bypass the override
    secrel = 0
    for o in sorted(defobjs):
        r = subprocess.run(['sh-elf-objdump', '-r', '-t', o], capture_output=True, text=True).stdout
        dsec = {}
        for l in r.splitlines():
            m = re.match(r'^([0-9a-f]{8}) .{7} (\S+)\s+([0-9a-f]{8}) (_D_[0-9A-F]{8})$', l)
            if m: dsec.setdefault(m.group(2), []).append((int(m.group(1), 16), int(m.group(3), 16)))
        for l in r.splitlines():
            m = re.match(r'^[0-9a-f]{8} R_SH_DIR32\s+(\.\S+)(?:\+0x([0-9a-f]+))?$', l)
            if m and m.group(1) in dsec:
                off = int(m.group(2) or '0', 16)
                if any(v <= off < v + max(s, 1) for v, s in dsec[m.group(1)]):
                    secrel += 1; rows.append([os.path.relpath(o, L.OBJROOT), m.group(0), 'reloc', '-', 'BUG section-relative reference', ''])
    with open(os.path.join(L.ABI, 'dshadow.tsv'), 'w') as f:
        f.write('object\tsymbol\ttype\tfinal\tverdict\tdetail\n')
        for r in rows: f.write('\t'.join(r) + '\n')
    print(f'dshadow: {len(rows)} data definitions in decomp objects ({len(defobjs)} define D_): '
          + ', '.join(f'{k} {v}' for k, v in cnt.most_common()) + f'; section-relative references to D_ storage {secrel}')
    return 1 if any(r[4].startswith('BUG') and (DSYM.search(r[1].lstrip('_')) or r[2] == 'reloc') for r in rows) else 0


if __name__ == '__main__':
    sys.exit(main())
