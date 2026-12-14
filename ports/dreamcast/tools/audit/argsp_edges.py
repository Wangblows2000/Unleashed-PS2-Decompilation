#!/usr/bin/env python3
"""GCC-compiled -> translated call edges whose translated callee reads its EE stack arguments (args 9+) through
dc_mips_argsp (docs/ABI_AUDIT.md sections 26 / 36; b56 boot crash: decomp sinit func_0083E5D0 -> 13-argument constructor
func_00553B30 via a syms.ld C++ alias, no xargs bridge).

A translated function that reads or writes at/above its own frame (stack args 9+, varargs spill) copies its incoming
area at entry: memcpy(frame + k, *dc_mips_argsp, >= 64) (mips2c `uses_inargs`). A translated caller publishes
dc_mips_argsp before the call; a GCC caller passes args 9+ on the SH-4 stack and publishes nothing, so the callee reads
whatever dc_mips_argsp last held (a stale translated caller's area = garbage args; 0 before any publish = a NULL read,
the b56 crash). Bridged edges go through a GCC-ABI entry NAME__gcc (src/platform/dc_xargs.c, src/game/include/
xargs.h, gamelink's syms.ld alias redirect) that rebuilds the slot area from the SH-4 stack words.

Callee sets (build/game/mips2c/*.cpp, the translation of the linked build):
  R0   functions with the entry copy (`/* incoming stack args */`);
  FWD  functions that forward their entry dc_mips_argsp at a tail call (B56-S `argsp_in_`); a FWD function whose
       direct tail callee is in R joins R (fixpoint); one with an indirect forwarding tail call is listed as R? .
Edges, every one checked against the xargs bridge:
  decomp  every call row of the linked GCC decomp units (abidump C rows, build-abi/dump/**.txt: callee name, argument
          classes; decomp asm fallbacks are translated code, not callers); the callee name resolves through syms.ld
          aliases (C++ names) to the linked symbol; indirect rows ('*') with more than 8 GPR or FPR slots are IND rows;
  native  undefined references of the platform objects (build/obj/**.o, sh-elf-nm -u) and of decomp units without
          abidump rows to R names;
  addr    R functions whose address is taken: data-window words of the original image (vtables, tables), &NAME in
          translated code, decomp references without a call row: callbacks an indirect caller may reach.
MIPS EABI slot count per call: GPR = int/pointer/8-byte int/aggregate/double (soft-float) args + hidden aggregate
return pointer, FPR = float args; more than 8 of either = stack args.
Classes (exit status 1 when LOST, FWD or IND rows exist; lower case = informational, listed with --all):
  LOST    GCC caller passes stack args to an R callee without the bridge: the callee runs with garbage args 9+
  FWD     the same into an R? callee (its indirect tail callee may read them)
  IND     GCC indirect call with stack args (target set unknown here: check it is no translated R function)
  NATIVE  platform object referencing an R / R? function by name (calls pass <= 8 slots: check each)
  READ    GCC caller with <= 8 slots, callee in R, no bridge: the entry copy reads *dc_mips_argsp (NULL before the
          first publish: crash; else stale memory, used only when the callee really reads args 9+: a short prototype)
  PTR     address-taken R function (data window): an indirect GCC / native caller would be a READ or LOST edge
  fwd/ptr the same for R? callees
  bridged edges (NAME__gcc: xargs.h renames, gamelink's C++ alias redirect) and callees outside R / R? are not rows
usage: python3 tools/audit/argsp_edges.py [--dump DIR]... [--ptr] [--all]   (needs sh-elf-nm; dumps: tools/audit/abi_sweep.py)
Output: build-abi/argsp_edges.tsv (class, kind, caller unit, caller, callee, resolved, gpr, fpr, note); summary on
stdout."""
import os, re, sys, glob, subprocess
from collections import defaultdict, Counter
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
A = sys.argv
DUMPS = [A[i + 1] for i, x in enumerate(A) if x == '--dump'] or [os.path.join(PORT, 'build-abi', 'dump')]   # later wins
SLUS = os.path.join(os.path.dirname(os.path.dirname(PORT)), 'orig', 'SLUS_218.46')
GAME = os.path.realpath(os.path.join(PORT, 'build', 'game'))
NM = next((p for p in ('sh-elf-nm', '/opt/toolchains/dc/sh-elf/bin/sh-elf-nm')
           if subprocess.run(['which', p], capture_output=True).returncode == 0 or os.path.exists(p)), 'sh-elf-nm')
HDR = re.compile(r'^extern "C" [\w ]+?\b(\w+)\((?:u32|f32|volatile|void)[^;]*\{\s*$')
TAIL_FWD = re.compile(r'dc_mips_argsp = \(u32\)r_sp == sp0_ \? argsp_in_ : \(u32\)r_sp; (.*)$')
CALLEE = re.compile(r'\b((?:func|lbl)_[0-9A-F]{8}|[A-Za-z_]\w*)\s*\(')


def translated():
    """name -> (reads entry area, forwards argsp, direct forwarding tail callees, indirect forwarding)"""
    fn = {}
    for p in glob.glob(os.path.join(GAME, 'mips2c', '*.cpp')):
        cur = None
        for l in open(p, errors='replace'):
            m = HDR.match(l)
            if m:
                cur = fn.setdefault(m.group(1), [False, False, set(), False, p]); continue
            if cur is None: continue
            if '/* incoming stack args */' in l: cur[0] = True
            if 'argsp_in_ = dc_mips_argsp' in l: cur[1] = True
            t = TAIL_FWD.search(l)
            if t:
                rest = t.group(1)
                if 'mips_resolve' in rest or 'MIPS_FN' in rest: cur[3] = True
                else:
                    c = [x for x in CALLEE.findall(rest) if not x.startswith(('u', 's', 'f3', 'MIPS')) and x not in ('uintptr_t',)]
                    if c: cur[2].add(c[0])
    return fn


def aliases():
    al = {}
    for l in open(os.path.join(GAME, 'syms.ld')):
        m = re.match(r'^_(\w+) = _(\w+);', l)
        if m: al[m.group(1)] = m.group(2)
    return al


def xargs():
    xh = os.path.join(PORT, 'src', 'game', 'include', 'xargs.h')
    return dict(re.findall(r'^#define (\w+) (\w+__gcc)\b', open(xh).read(), re.M))


def slots(ret, args):
    g = f = 0
    for c in ('' if args == '-' else args):
        if c == 'f': f += 1
        else: g += 1
    return g + (ret == 'S'), f


def main():
    fn = translated(); al = aliases(); xm = xargs()
    R = {n for n, v in fn.items() if v[0]}
    while True:   # forwarding closure
        add = {n for n, v in fn.items() if v[1] and n not in R and any(al.get(c, c) in R for c in v[2])}
        if not add: break
        R |= add
    Rq = {n for n, v in fn.items() if v[1] and v[3] and n not in R}
    rows = []
    def res(name):   # decomp callee name -> linked symbol (alias chain), bridged?
        seen = 0
        while name in al and seen < 4: name = al[name]; seen += 1
        return name
    # decomp call rows of the LINKED decomp units (objs.list: obj/<dir>/<unit>.cpp[.N].o <-> dump <dir>/<unit>.cpp[.N].txt)
    objroot = os.path.join(GAME, 'obj') + os.sep
    linked = {l.strip()[len(objroot):-2] for l in open(os.path.join(GAME, 'objs.list')) if l.strip().startswith(objroot)}
    m2c = {os.path.basename(q)[:-4] for q in glob.glob(os.path.join(GAME, 'mips2c', '*.cpp'))}
    decomp = {u for u in linked if not u.startswith(('bin2asm/', 'asm/'))
              and os.path.basename(u).split('.cpp')[0] not in m2c}   # decomp asm fallbacks are translated code
    ind_wide = []; dumped = {}; called = defaultdict(set)
    for d in DUMPS:
        for p in glob.glob(os.path.join(d, '**', '*.txt'), recursive=True):
            unit = os.path.relpath(p, d)[:-4]
            if unit in decomp: dumped[unit] = p
    for unit, p in dumped.items():
        for l in open(p, errors='replace'):
            if not l.startswith('C\t'): continue
            q = l.rstrip('\n').split('\t')
            if len(q) < 6: continue
            caller, callee, ret, args = q[1], q[2], q[3], q[4]
            g, f = slots(ret, args); called[unit].add(callee)
            if callee == '*':
                if g > 8 or f > 8: ind_wide.append((unit, caller, g, f))
                continue
            if callee.endswith('__gcc') or callee in xm: continue   # renamed by xargs.h (gamelink -include)
            t = res(callee)
            if t.endswith('__gcc') or callee.startswith('_Z') and t in xm: continue   # gamelink alias redirect
            wide = g > 8 or f > 8
            if t in R:
                rows.append(('LOST' if wide else 'READ', 'decomp', unit, caller, callee, t, g, f, ''))
            elif t in Rq:   # forwards its entry dc_mips_argsp to an indirect tail callee: matters with stack args
                rows.append(('FWD' if wide else 'fwd', 'decomp', unit, caller, callee, t, g, f, 'indirect forwarding'))
    # native objects, and decomp units without abidump rows: undefined references to R names
    objs = [o for o in glob.glob(os.path.join(PORT, 'build', 'obj', '**', '*.o'), recursive=True)]
    objs += [os.path.join(objroot, u + '.o') for u in sorted(decomp - set(dumped))]
    for i in range(0, len(objs), 200):
        out = subprocess.run([NM, '-u', '-A'] + objs[i:i + 200], capture_output=True, text=True).stdout
        for l in out.splitlines():
            m = re.match(r'^(.*?):\s+U _(\w+)$', l)
            if not m: continue
            o, s = m.groups()
            if s.endswith('__gcc') or s.startswith('__real_') or o.endswith('/dc_xargs.o'): continue   # the bridge itself
            t = res(s)
            if t in R or t in Rq:
                rows.append(('NATIVE', 'native', os.path.relpath(o, PORT), '-', s, t, 0, 0,
                             'native reference: a call passes <= 8 slots unless through a 9+ argument prototype'))
    # address-taken R functions: callbacks / vtable slots an indirect caller may reach. Translated jalr sites publish
    # dc_mips_argsp; a GCC indirect call with stack args would be an IND row; native callers pass <= 8 slots.
    def addr(n):
        m = re.fullmatch(r'(?:func|lbl)_([0-9A-F]{8})', n) or re.search(r'_([0-9A-F]{8})\.cpp$', fn[n][4])
        return int(m.group(1), 16) if m else None
    ra = {addr(n): n for n in R | Rq if addr(n) is not None}
    why = defaultdict(list)
    if os.path.exists(SLUS):   # data-window words (vtables, callback tables) of the original image
        img = open(SLUS, 'rb').read()
        for o in range(0x200 + 0x6FF200 - 0xD0000, 0x200 + 0x7A2C00, 4):
            w = int.from_bytes(img[o:o + 4], 'little')
            if w in ra: why[ra[w]].append('data %06X' % (o - 0x200 + 0xD0000))
    amp = re.compile(r'&(\w+)\b')
    for p in glob.glob(os.path.join(GAME, 'mips2c', '*.cpp')):   # translated code building the address
        t = open(p, errors='replace').read()
        if '&' not in t: continue
        for n in set(amp.findall(t)) & (R | Rq): why[n].append('code ' + os.path.basename(p)[:-4])
    dobj = [os.path.join(objroot, u + '.o') for u in sorted(decomp)]
    for i in range(0, len(dobj), 400):   # decomp units referencing an R name they do not call: GCC-taken address
        out = subprocess.run([NM, '-u', '-A'] + dobj[i:i + 400], capture_output=True, text=True).stdout
        for l in out.splitlines():
            m = re.match(r'^(.*?):\s+U _(\w+)$', l)
            if not m: continue
            u = m.group(1)[len(objroot):-2]; t = res(m.group(2))
            if (t in R or t in Rq) and m.group(2) not in called.get(u, ()) and t not in called.get(u, ()):
                why[t].append('decomp ' + u)
    for n in sorted(why):
        v = why[n]
        rows.append(('PTR' if n in R else 'ptr', 'addr', v[0].split()[-1], '-', n, n, 0, 0,
                     f'{len(v)} refs: ' + ', '.join(v[:4])))
    for unit, caller, g, f in ind_wide:
        rows.append(('IND', 'decomp', unit, caller, '*', '*', g, f, 'indirect call with stack args from GCC code'))
    os.makedirs(os.path.join(PORT, 'build-abi'), exist_ok=True)
    with open(os.path.join(PORT, 'build-abi', 'argsp_edges.tsv'), 'w') as fo:
        fo.write('class\tkind\tunit\tcaller\tcallee\tresolved\tgpr\tfpr\tnote\n')
        for r in sorted(rows): fo.write('\t'.join(map(str, r)) + '\n')
    c = Counter(r[0] for r in rows)
    print(f'argsp_edges: translated {len(fn)} functions, R {len(R)} (entry copy {sum(1 for v in fn.values() if v[0])}, '
          f'forwarding closure {len(R) - sum(1 for v in fn.values() if v[0])}), R? {len(Rq)}; bridged names {len(xm)}; '
          f'decomp units linked {len(decomp)}, dumped {len(dumped)}; edges: ' + ', '.join(f'{k} {v}' for k, v in sorted(c.items())))
    if decomp - set(dumped):
        print(f'  not dumped (no abidump rows: checked by symbol references, NATIVE rows; tools/audit/abi_sweep.py '
              f'dumps them): {len(decomp - set(dumped))}, e.g. ' + ' '.join(sorted(decomp - set(dumped))[:3]))
    agg = defaultdict(lambda: [0, set(), 0, 0, ''])   # (class, resolved callee) -> sites, units, max gpr, max fpr, note
    for r in rows:
        a = agg[(r[0], r[5])]; a[0] += 1; a[1].add(r[2]); a[2] = max(a[2], r[6]); a[3] = max(a[3], r[7]); a[4] = r[8]
    order = ('LOST', 'FWD', 'IND', 'NATIVE', 'READ', 'PTR', 'fwd', 'ptr')   # lower case: listed with --all only
    for (k, t), a in sorted(agg.items(), key=lambda kv: (order.index(kv[0][0]), kv[0][1])):
        if k in ('PTR', 'ptr') and ('--all' in A or k == 'PTR' and '--ptr' in A):
            print(f'  {k:5} {t:44} {a[4]}')
        elif k.isupper() and k != 'PTR' or k in ('fwd',) and '--all' in A:
            print(f'  {k:5} {t:44} sites {a[0]:4} units {len(a[1]):4} max gpr {a[2]:2} fpr {a[3]:2}  e.g. {sorted(a[1])[0]}')
    return 1 if c['LOST'] or c['FWD'] or c['IND'] else 0


if __name__ == '__main__':
    sys.exit(main())
