#!/usr/bin/env python3
"""Record-layout equivalence, mwccps2 vs GCC, per linked decomp unit (docs/ABI_AUDIT.md section 14).
GCC: the unit's generated text exactly as gamelink feeds the compiler (build-abi/msrc from layout_sweep.py: mwabi
`__mwvp`, W64, long64, hw rewrites) plus the b9 tailpad rewrite, compiled with the decomp command + `-g
-fno-eliminate-unused-debug-types`; layouts from DWARF (sh-elf-readelf). MW: the ORIGINAL decomp text compiled by
mwccps2 (wibo, config/compiler.json flags) with `-g` and one `T* __mw_rp_i;` per GCC record name appended, so MW
describes every type GCC saw; layouts from its DWARF 1 (tools/audit/dwarf1.py). Both sides: sizeof, every base and
field offset, bit-field bit positions (absolute, LSB-first). Snapshot only: never writes build/.
usage: ~/src/venv/bin/python tools/audit/recdiff.py [-j 2] [--only SUBSTR] [--align] [--proposed [--all]] | --report   (needs . ./env.sh)
Output: build-abi/recdiff.tsv (unit, type, what, member, mw, gcc, member type), build-abi/recdiff_units.tsv (status);
--align: build-abi/recdiff_align.tsv, recdiff_align_units.tsv (alignof of every record of units with explicit alignment controls)."""
import os, re, sys, json, hashlib, subprocess, shutil, tempfile, threading, time
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(PORT))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(PORT, 'tools'))
import abi_sweep as W
import dwarf1, tailpad as TP, reclayout as RL
G = W.G
ABI = os.path.join(PORT, 'build-abi'); CACHE = os.path.join(ABI, 'recdiff')
VERSION = '6'
CFG = json.load(open(os.path.join(REPO, 'config', 'compiler.json')))
CDIR = os.path.join(REPO, 'tools', 'local', 'mwcps2', CFG['default_compiler']); WIBO = os.path.join(REPO, 'tools', 'local', 'wibo')
_TL = threading.local()


# ------------------------------------------------------------------ GCC side (DWARF 5 via readelf)
DIE_RX = re.compile(r'^\s*<(\d+)><([0-9a-f]+)>: Abbrev Number: \d+ \((DW_TAG_\w+)\)')
AT_RX = re.compile(r'^\s*<[0-9a-f]+>\s+(DW_AT_\w+)\s*:\s*(.*)$')


def at_val(v):
    v = v.strip()
    m = re.match(r'^\((?:indirect (?:line )?string|indexed string)[^)]*\):\s*(.*)$', v)
    if m: return m.group(1)
    return v


def gcc_records(obj):
    out = subprocess.run(['sh-elf-readelf', '--debug-dump=info', obj], capture_output=True, text=True).stdout
    dies = []; cur = None
    for l in out.splitlines():
        m = DIE_RX.match(l)
        if m:
            cur = [int(m.group(1)), int(m.group(2), 16), m.group(3)[7:], {}]; dies.append(cur); continue
        m = AT_RX.match(l)
        if m and cur is not None: cur[3][m.group(1)[6:]] = at_val(m.group(2))
    by = {d[1]: d for d in dies}
    def ref(v):
        m = re.match(r'<0x([0-9a-f]+)>', v or '')
        return by.get(int(m.group(1), 16)) if m else None
    def tname(d, depth=0):
        if d is None: return 'void'
        tag, a = d[2], d[3]
        if depth > 8: return '?'
        if tag == 'base_type': return a.get('name', '?')
        if tag in ('const_type', 'volatile_type'): return tname(ref(a.get('type')), depth + 1)
        if tag == 'typedef':
            u = tname(ref(a.get('type')), depth + 1)
            return a.get('name', '?') + ('=' + u if u != a.get('name') else '')
        if tag == 'enumeration_type': return 'enum ' + a.get('name', '') + ('/' + tname(ref(a.get('type')), depth + 1) if 'type' in a else '')
        if tag in ('pointer_type', 'reference_type', 'rvalue_reference_type', 'ptr_to_member_type'): return 'pointer'
        if tag == 'array_type': return tname(ref(a.get('type')), depth + 1) + '[]'
        return a.get('name', tag)
    recs = {}; stack = []; byoff = {}   # stack: (depth, name or None for function scope / '' for transparent)
    for d in dies:
        dep, off, tag, a = d
        while stack and stack[-1][0] >= dep: stack.pop()
        ctx = [s[1] for s in stack]
        if tag in ('structure_type', 'class_type', 'union_type'):
            nm = a.get('name') or f'<anon@{off:x}>'
            local = None in ctx
            full = '::'.join([c for c in ctx if c] + [nm])
            if 'declaration' in a or local: stack.append((dep, None)); continue   # members of local / declared types: not recorded
            stack.append((dep, nm))
            if full in recs: recs[full]['dup'] = True; stack[-1] = (dep, None); continue   # same name twice (e.g. a local type GCC emits at CU level): ambiguous
            recs[full] = {'kind': tag.split('_')[0], 'size': int(a.get('byte_size', '0'), 0), 'members': [], 'bases': [], 'off': off}
            byoff[off] = full
        elif tag == 'namespace':
            stack.append((dep, a.get('name', '')))
        elif tag in ('subprogram', 'lexical_block', 'inlined_subroutine'):
            stack.append((dep, None))
        elif tag in ('member', 'inheritance') and stack and stack[-1][1] is not None:
            owner = '::'.join([c for c in ctx if c])
            r = recs.get(owner)
            if r is None: continue
            loc = a.get('data_member_location', '0')
            try: loc = int(loc.split()[0], 0)
            except ValueError: loc = 0
            t = ref(a.get('type'))
            if tag == 'member':
                if 'external' in a or 'declaration' in a: continue   # static data member
                bo = a.get('data_bit_offset'); bs = a.get('bit_size')
                tt = t
                while tt is not None and tt[2] in ('const_type', 'volatile_type'): tt = ref(tt[3].get('type'))
                r['members'].append((a.get('name'), loc, int(bo, 0) if bo else None, int(bs, 0) if bs else None, tname(t),
                                     tt[1] if tt is not None and tt[2] in ('structure_type', 'class_type', 'union_type') else None))
            else:
                r['bases'].append((tname(t), loc, 'virtuality' in a))
    def flat(ms, depth=0):   # anonymous union / struct members are the owner's members (MW DWARF flattens them)
        out = []
        for x in ms:
            sub = recs.get(byoff.get(x[5])) if x[0] is None and x[5] is not None else None
            if sub is not None and depth < 6 and '<anon@' in byoff.get(x[5], ''):
                for y in flat(sub['members'], depth + 1):
                    out.append((y[0], y[1] + x[1], None if y[2] is None else y[2] + 8 * x[1]) + tuple(y[3:]))
            else: out.append(x)
        return out
    for r in recs.values(): r['members'] = flat(r['members'])
    return {k: v for k, v in recs.items() if not v.get('dup') and (not k.split('::')[-1].startswith('__mw') or k.startswith('__mwal_'))}


# ------------------------------------------------------------------ MW side
def mw_dir():
    if not getattr(_TL, 'd', None):
        d = tempfile.mkdtemp(prefix='recdiff_mw_')
        for f in os.listdir(CDIR): shutil.copy(os.path.join(CDIR, f), d)
        _TL.d = d
    return _TL.d


def mw_compile(text, ext, srcdir, inst, families):
    d = mw_dir(); p = os.path.join(d, 'unit' + ext); open(p, 'w', errors='surrogateescape').write(text)
    o = os.path.join(d, 'unit.o')
    if os.path.exists(o): os.remove(o)
    defs = [f'-DFAMILY_INSTANCE={inst}'] if inst is not None else (['-DFAMILY_INSTANCE=-1'] if families else [])
    r = subprocess.run([WIBO, './mwccps2.exe', *CFG['default_flags'].split(), '-g', '-I' + srcdir, *defs, '-c', p, '-o', o],
                       cwd=d, env=dict(os.environ, MWCIncludes=os.path.join(REPO, 'include')), capture_output=True, text=True, timeout=300)
    if r.returncode or not os.path.exists(o):
        e = [l for l in (r.stdout + r.stderr).splitlines() if 'rror' in l or l.startswith('#   ')]
        return None, ' | '.join(e[:4])[:300]
    return open(o, 'rb').read(), ''


def probeable(n):
    return '<anon' not in n and '(' not in n and '{' not in n and 'lambda' not in n and not n.startswith('__')


# ------------------------------------------------------------------ compare
def mw_bits(m):
    """MW member -> absolute bit position (bit-fields: storage-unit byte offset * 8 + LSB-relative bit offset)"""
    name, off, bo, bs, t = m[:5]
    return off * 8 + (bo or 0) if bs is not None else off * 8


def gcc_bits(m):
    name, off, bo, bs = m[:4]
    return bo if bo is not None else off * 8


SKIP_MEMBERS = {'__mwvp', '__mw_z'}   # port-inserted members (mwabi vptr, reclayout zero-size byte)


def mw_match(g, m):
    """GCC record name -> MW record. MW DWARF names a template instance without its arguments (`UnkScopedPtr`), and
    dwarf1 keeps further same-named definitions as `name#2`, ... One candidate: matched when the GCC name is not a
    template or the unit has one instance of it. Several: the candidate with the same size and member offsets (equal),
    else the only one with the same member names (compared, differences reported), else unmatched.
    Port-generated records (__mw*) and anonymous ones skipped."""
    base = {}
    for t in g:
        if '<' in t: base.setdefault(re.sub(r'<.*$', '', t), []).append(t)
    alts = {}
    for x in m:
        alts.setdefault(x.split('#')[0], []).append(x)
    def sig(r, offs=True):
        return [(x[0], x[1], x[2], x[3]) if offs else x[0] for x in r['members'] if x[0] and x[0] not in SKIP_MEMBERS]
    out = {}
    for t in g:
        if '__mw' in t or '<anon@' in t: continue
        k = re.sub(r'<.*$', '', t) if '<' in t and t not in m else t
        if k not in alts and '::' in k and '<' not in k: k = k.split('::')[-1]   # MW names some nested records unqualified
        c = alts.get(k, [])
        if not c: continue
        if len(c) == 1 and (k == t or len(base.get(k, [])) == 1): out[t] = m[c[0]]; continue
        gs = [(x[0], x[1], x[2], x[3]) for x in g[t]['members'] if x[0] and x[0] not in SKIP_MEMBERS]
        same = [x for x in c if m[x]['size'] == g[t]['size'] and [(y[0], y[1]) for y in sig(m[x])] == [(y[0], y[1]) for y in gs]]
        if same: out[t] = m[same[0]]; continue
        names = [x for x in c if sig(m[x], False) == [y[0] for y in gs]]
        if len(names) > 1:   # same member names: the instance whose member types are the same kinds
            gt = [tkind(x[4]) for x in g[t]['members'] if x[0] and x[0] not in SKIP_MEMBERS]
            names = [x for x in names if [tkind(y[4]) for y in m[x]['members'] if y[0] and y[0] not in SKIP_MEMBERS] == gt]
        if len(names) == 1: out[t] = m[names[0]]
    return out


def tkind(t):
    """member type name (GCC `typedef=base`, MW fundamental names) -> a compiler-neutral kind"""
    t = (t or '').split('=')[-1].strip()
    if '[' in t: return tkind(t[:t.index('[')]) + '[]'
    if t.startswith('enum'): return 'enum'
    if t == 'pointer' or t.endswith('*'): return 'ptr'
    w = t.split()
    if 'double' in w: return 'f64'
    if 'float' in w: return 'f32'
    if w.count('long') == 2 or 'long' in w and 'int' not in w and len(w) <= 2: return 'i64'   # MW long = 8 bytes
    if 'short' in w: return 'i16'
    if 'char' in w: return 'i8'
    if 'bool' in w: return 'b'
    if 'int' in w or w in (['signed'], ['unsigned']) or 'long' in w: return 'i32' if 'long' not in w else 'i64'
    return re.sub(r'<.*', '', t).split('::')[-1]


def compare(g, m):
    rows = []
    mm_ = mw_match(g, m)
    for t, gr in g.items():
        mr = mm_.get(t)
        if mr is None: continue
        if mr['size'] is not None and gr['size'] != mr['size']:
            rows.append((t, 'size', '', mr['size'], gr['size'], ''))
        gb = {b[0].split('=')[0]: b for b in gr['bases']}; mb = {b[0]: b for b in mr['bases']}
        for bn, b in gb.items():
            if bn in mb and mb[bn][1] != b[1]: rows.append((t, 'base', bn, mb[bn][1], b[1], 'virtual' if b[2] or mb[bn][2] else ''))
        gm = {x[0]: x for x in gr['members'] if x[0] and x[0] not in SKIP_MEMBERS}
        mm = {x[0]: x for x in mr['members'] if x[0]}
        for n, x in gm.items():
            y = mm.get(n)
            if y is None: rows.append((t, 'gcc-only', n, '-', x[1], x[4])); continue
            if (x[3] is not None) != (y[3] is not None) or (x[3] is not None and (gcc_bits(x) != mw_bits(y) or x[3] != y[3])):
                rows.append((t, 'bitfield', n, f'{mw_bits(y)}:{y[3]}', f'{gcc_bits(x)}:{x[3]}', x[4]))
            elif x[3] is None and x[1] != y[1]:
                rows.append((t, 'member', n, y[1], x[1], x[4]))
        for n, y in mm.items():
            if n not in gm and n not in SKIP_MEMBERS: rows.append((t, 'mw-only', n, y[1], '-', y[4]))
    return rows


PROPOSED = '--proposed' in sys.argv   # also the section-14 rewrite (reclayout.py, mw_reclayout.patch) on the GCC side
def gcc_text(txt, ext):
    """build-abi/msrc text (layout_sweep, may predate the b9 integration) -> the b9 compiler input (+ the proposal)"""
    if ext == '.cpp' and '__mw_tpt' not in txt: txt = TP.tailpad(txt)[0]
    if (PROPOSED or hasattr(G, 'reclayout')) and '__mw_z' not in txt and '__mw_rl' not in txt: txt = RL.reclayout(txt)[0]
    return txt


def unit(obj):
    src, inst, rel = W.unit_of(obj)
    ext = '.c' if src.endswith('.c') else '.cpp'
    gsrc = os.path.join(ABI, 'msrc', rel + ext)
    if not os.path.exists(gsrc) or not os.path.exists(src): return obj, 'nosrc', [], {}
    gtxt = gcc_text(open(gsrc, errors='replace').read(), ext)
    mtxt0 = open(src, errors='surrogateescape').read()
    flags = [f for f in G.FLAGS]
    abi = ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS
    xinc = ['-include', G.XARGS_H] if any(n in gtxt for n in G.XARGS_NAMES) else []
    defs = [] if inst is None else [f'-DFAMILY_INSTANCE={inst}']
    if inst is None and '/families/' in src: defs = ['-DFAMILY_INSTANCE=-1']
    lang = ['-x', 'c'] if ext == '.c' else []
    key = hashlib.sha1('\0'.join([VERSION, gtxt, mtxt0, repr(flags + abi + xinc + defs + lang), CFG['default_flags']]).encode(errors='surrogateescape')).hexdigest()
    cp = os.path.join(CACHE + ('_proposed' if PROPOSED else ''), rel + '.json')
    if os.path.exists(cp):
        try:
            c = json.load(open(cp))
            if c.get('key') == key: return obj, c['status'], c['rows'], c.get('stats', {})
        except Exception: pass
    td = tempfile.mkdtemp(prefix='recdiff_g_')
    try:
        p = os.path.join(td, os.path.basename(gsrc)); open(p, 'w').write(gtxt); o = os.path.join(td, 'g.o')
        cmd = [G.CXX] + flags + abi + xinc + defs + lang + ['-g', '-fno-eliminate-unused-debug-types', '-iquote', os.path.dirname(src), p, '-o', o]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode: return obj, 'gcc-fail', [], {}
        g = gcc_records(o)
    finally:
        shutil.rmtree(td, ignore_errors=True)
    names = [n for n in g if probeable(n)]
    status = 'ok'; m = None
    for sel in (names, [n for n in names if '::' not in n], [n for n in names if '::' not in n and '<' not in n], []):
        probe = ''.join(f'{n}* __mw_rp_{i};\n' if ext == '.cpp' else f'struct {n}* __mw_rp_{i};\n' for i, n in enumerate(sel))
        data, err = mw_compile(mtxt0 + '\n' + probe, ext, os.path.dirname(src), inst, '/families/' in src)
        if data is not None:
            m = dwarf1.records(data)
            if sel is not names: status = 'ok-partial'
            break
        if not sel: status = 'mw-fail: ' + err; break
    rows = compare(g, m) if m is not None else []
    stats = {'gcc': len([t for t in g if '__mw' not in t and '<anon@' not in t]), 'mw': len(m or {}), 'both': len(mw_match(g, m or {}))}
    os.makedirs(os.path.dirname(cp), exist_ok=True)
    json.dump({'key': key, 'status': status, 'rows': rows, 'stats': stats}, open(cp, 'w'))
    return obj, status, rows, stats


AL_RE = re.compile(r'aligned|packed|pragma\s+pack|__declspec|mode\s*\(\s*TI'
                   r'|<\s*(?:const\s+)?(?:[su]64|f64|double|long|(?:unsigned\s+|signed\s+)?long(?:\s+long)?)\s*[,>]')   # + 64-bit template arguments
def al_probe(names, g, ext, mw):
    """alignof probes: `struct __mwal_i { char a[__alignof__(T)]; };` (record size = alignof T, both compilers); the MW
    side also gets a pointer so mwccps2 describes it"""
    out = []
    for i, n in enumerate(names):
        t = n if ext == '.cpp' else {'union': 'union '}.get(g[n]['kind'], 'struct ') + n
        out.append(f'struct __mwal_{i} {{ char a[__alignof__({t})]; }};' + (f' struct __mwal_{i}* __mw_ap_{i};' if mw else '') + '\n')
    return ''.join(out)


def align_unit(obj):
    """alignof of every complete record of a unit whose original text has explicit alignment controls (aligned / packed /
    pack / mode(TI)) or a 64-bit template argument (GCC drops the typedef's aligned(8) there). Elsewhere a record's alignment is the max of its members' (both compilers), and every base type's
    alignment is in the rule probe (tests/audit/recdiff/probe_classes.cpp). -> (obj, status, rows [(type, 'align', '', mw, gcc, '')], n)"""
    src, inst, rel = W.unit_of(obj)
    ext = '.c' if src.endswith('.c') else '.cpp'
    gsrc = os.path.join(ABI, 'msrc', rel + ext)
    if not os.path.exists(gsrc) or not os.path.exists(src): return obj, 'nosrc', [], 0
    mtxt0 = open(src, errors='surrogateescape').read()
    if not AL_RE.search(RL.RL_STRIP.sub(' ', mtxt0)): return obj, 'none', [], 0
    gtxt = gcc_text(open(gsrc, errors='replace').read(), ext)
    flags = list(G.FLAGS); abi = ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS
    xinc = ['-include', G.XARGS_H] if any(n in gtxt for n in G.XARGS_NAMES) else []
    defs = [f'-DFAMILY_INSTANCE={inst}'] if inst is not None else (['-DFAMILY_INSTANCE=-1'] if '/families/' in src else [])
    lang = ['-x', 'c'] if ext == '.c' else []
    key = hashlib.sha1('\0'.join(['al' + VERSION, gtxt, mtxt0, repr(flags + abi + xinc + defs + lang), CFG['default_flags']]).encode(errors='surrogateescape')).hexdigest()
    cp = os.path.join(CACHE + '_al' + ('_proposed' if PROPOSED else ''), rel + '.json')
    if os.path.exists(cp):
        try:
            c = json.load(open(cp))
            if c.get('key') == key: return obj, c['status'], c['rows'], c.get('n', 0)
        except Exception: pass
    td = tempfile.mkdtemp(prefix='recdiff_a_')
    def gcc(txt):
        p = os.path.join(td, os.path.basename(gsrc)); open(p, 'w').write(txt); o = os.path.join(td, 'g.o')
        if os.path.exists(o): os.remove(o)
        r = subprocess.run([G.CXX] + flags + abi + xinc + defs + lang + ['-g', '-fno-eliminate-unused-debug-types', '-iquote', os.path.dirname(src), p, '-o', o],
                           capture_output=True, text=True)
        return None if r.returncode else gcc_records(o)
    try:
        g = gcc(gtxt)
        if g is None: return obj, 'gcc-fail', [], 0
        names = [n for n in g if probeable(n) and '__mw' not in n and g[n]['size'] is not None and (ext == '.cpp' or '::' not in n)]
        status = 'ok'; rows = []; done = None
        for sel in (names, [n for n in names if '::' not in n], [n for n in names if '::' not in n and '<' not in n]):
            g2 = gcc(gtxt + '\n' + al_probe(sel, g, ext, False))
            data, err = mw_compile(mtxt0 + '\n' + al_probe(sel, g, ext, True), ext, os.path.dirname(src), inst, '/families/' in src)
            if g2 is not None and data is not None: done = sel; break
            status = 'ok-partial'
        if done is None: status = 'fail'
        else:
            m = dwarf1.records(data)
            for i, n in enumerate(done):
                ga = g2.get(f'__mwal_{i}', {}).get('size'); ma = m.get(f'__mwal_{i}', {}).get('size')
                if ga is None or ma is None: continue
                if ga != ma: rows.append((n, 'align', '', ma, ga, ''))
    finally:
        shutil.rmtree(td, ignore_errors=True)
    n = len(done or [])
    os.makedirs(os.path.dirname(cp), exist_ok=True)
    json.dump({'key': key, 'status': status, 'rows': rows, 'n': n}, open(cp, 'w'))
    return obj, status, rows, n


def gen_gcc_text(txt, path, proposed=False):
    """synthetic source -> the text gamelink would compile (mwabi when polymorphic, hw / W64 / long64 / sync, tailpad)"""
    if 'virtual' in txt or G.PMF_RE.search(txt):
        o = path + '.mwabi.cpp'
        r = subprocess.run([os.path.expanduser('~/src/venv/bin/python'), os.path.join(PORT, 'tools', 'mwabi.py'), path, o], capture_output=True, text=True)
        if r.returncode: raise RuntimeError('mwabi: ' + r.stderr[-300:])
        txt = open(o).read()
    t2, n = G.hw_rewrite(txt)
    if re.search(r'#\s*include\s*[<"]common\.h[">]', t2):
        for rx, ty in G.W64: t2, k = rx.subn(ty, t2); n += k
        t2, k = G.long64(t2); n += k
    t2 = re.sub(G.SYNC_RE, '__sync_synchronize();', t2)
    if 'mode(TI)' in t2:
        t2 = re.sub(r'typedef\s+(?:unsigned\s+)?int\s+(\w+)\s+__attribute__\(\(mode\(TI\)\)\);',
                    lambda m: (f'struct __attribute__((aligned(16))) {m.group(1)} {{ unsigned long long lo, hi; '
                               f'{m.group(1)}() {{}} {m.group(1)}(long long v) : lo(v), hi(v < 0 ? ~0ull : 0) {{}} }};'), t2)
    t2 = (getattr(G, 'tailpad', None) or TP.tailpad)(t2)[0]
    # probes only: the baseline is the pre-reclayout rule set even once gamelink has integrated reclayout (b12), so the
    # rule classes stay visible; proposed=True (or --proposed) adds the rewrite
    return RL.reclayout(t2)[0] if proposed or PROPOSED else t2


def probe_pair(txt, td, proposed=False):
    """synthetic C++ -> (gcc records, mw records, rows) with the per-unit rules (MW: original text + pointer probes)"""
    p = os.path.join(td, 'probe.cpp'); open(p, 'w').write(txt)
    gt = gen_gcc_text(txt, p, proposed); gp = os.path.join(td, 'probe_g.cpp'); open(gp, 'w').write(gt); o = os.path.join(td, 'probe_g.o')
    cmd = [G.CXX] + G.FLAGS + ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS + ['-g', '-fno-eliminate-unused-debug-types', gp, '-o', o]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode: raise RuntimeError('gcc: ' + r.stderr[-400:])
    g = gcc_records(o)
    probe = ''.join(f'{n}* __mw_rp_{i};\n' for i, n in enumerate(n for n in g if probeable(n)))
    data, err = mw_compile(txt + '\n' + probe, '.cpp', td, None, False)
    if data is None: raise RuntimeError('mw: ' + err)
    m = dwarf1.records(data)
    return g, m, compare(g, m)



def probe_align(txt, td, names, proposed=False):
    """synthetic C++ + alignof probes for `names` -> {name: (mw alignof, gcc alignof)}"""
    p = os.path.join(td, 'probe.cpp'); open(p, 'w').write(txt)
    gt = gen_gcc_text(txt, p, proposed); g0 = {n: {'kind': 'structure'} for n in names}
    gp = os.path.join(td, 'probe_ga.cpp'); open(gp, 'w').write(gt + '\n' + al_probe(names, g0, '.cpp', False)); o = os.path.join(td, 'probe_ga.o')
    r = subprocess.run([G.CXX] + G.FLAGS + ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS + ['-g', '-fno-eliminate-unused-debug-types', gp, '-o', o],
                       capture_output=True, text=True)
    if r.returncode: raise RuntimeError('gcc: ' + r.stderr[-400:])
    g = gcc_records(o)
    data, err = mw_compile(txt + '\n' + al_probe(names, g0, '.cpp', True), '.cpp', td, None, False)
    if data is None: raise RuntimeError('mw: ' + err)
    m = dwarf1.records(data)
    return {n: (m.get(f'__mwal_{i}', {}).get('size'), g.get(f'__mwal_{i}', {}).get('size')) for i, n in enumerate(names)}


def detail(obj):
    """recompile one unit (both sides, no cache) -> (gcc records, mw records, unit text)"""
    src, inst, rel = W.unit_of(obj)
    ext = '.c' if src.endswith('.c') else '.cpp'
    gtxt = gcc_text(open(os.path.join(ABI, 'msrc', rel + ext), errors='replace').read(), ext)
    mtxt0 = open(src, errors='surrogateescape').read()
    defs = [f'-DFAMILY_INSTANCE={inst}'] if inst is not None else (['-DFAMILY_INSTANCE=-1'] if '/families/' in src else [])
    td = tempfile.mkdtemp(prefix='recdiff_d_')
    try:
        p = os.path.join(td, os.path.basename(src) + ext); open(p, 'w').write(gtxt); o = os.path.join(td, 'g.o')
        xinc = ['-include', G.XARGS_H] if any(n in gtxt for n in G.XARGS_NAMES) else []
        cmd = [G.CXX] + G.FLAGS + ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS + xinc + defs + (['-x', 'c'] if ext == '.c' else []) \
            + ['-g', '-fno-eliminate-unused-debug-types', '-iquote', os.path.dirname(src), p, '-o', o]
        subprocess.run(cmd, capture_output=True)
        g = gcc_records(o)
    finally:
        shutil.rmtree(td, ignore_errors=True)
    names = [n for n in g if probeable(n)]
    for sel in (names, [n for n in names if '::' not in n], [n for n in names if '::' not in n and '<' not in n], []):
        probe = ''.join(f'{n}* __mw_rp_{i};\n' if ext == '.cpp' else f'struct {n}* __mw_rp_{i};\n' for i, n in enumerate(sel))
        data, err = mw_compile(mtxt0 + '\n' + probe, ext, os.path.dirname(src), inst, '/families/' in src)
        if data is not None: return g, dwarf1.records(data), mtxt0
    return g, {}, mtxt0


W64T = ('long long', 's64', 'u64', 'f64', 'double', 'long int', 'long unsigned')
def classify(t, rows, g, m, txt, diffty):
    """one differing record -> (class, root description). rows: this type's diff rows; diffty: types that differ in the unit"""
    gr = g.get(t, {}); mr = m.get(t, {})
    if re.search(r'pragma\s+pack|__attribute__\s*\(\(\s*packed', txt) and ('pack' in txt):
        if any(r[1] in ('member', 'size') for r in rows) and re.search(r'\b' + re.escape(t.split('::')[-1]) + r'\b[^;{]*\{[^}]*\}[^;]*packed|pragma\s+pack', txt): return 'pack', ''
    roots = sorted((r for r in rows if r[1] in ('member', 'base', 'bitfield')), key=lambda r: (int(str(r[3]).split(':')[0]) if r[1] == 'bitfield' else int(r[3]) * 8) if str(r[3]).lstrip('-').split(':')[0].isdigit() else 1 << 30)
    if not roots:
        if any(r[1] in ('gcc-only', 'mw-only') for r in rows) and not any(r[1] == 'size' for r in rows): return 'naming', ''
        return 'size', f'MW {mr.get("size")} GCC {gr.get("size")}'
    r = roots[0]
    if r[1] == 'bitfield': return ('bitfield64' if any(w in r[6] for w in W64T) else 'bitfield'), f'{r[2]} MW bit {r[3]} GCC bit {r[4]}'
    bases = gr.get('bases', [])
    def empty(bn):
        b = g.get(bn.split('=')[0]); return b is not None and not b['members'] and all(empty(x[0]) for x in b['bases']) and b['size'] <= 1
    if r[1] == 'base':
        if r[5] == 'virtual': return 'virtual-base', r[2]
        if empty(r[2]): return 'empty-base', f'{r[2]} MW +{r[3]} GCC +{r[4]}'
        if len([b for b in bases if not empty(b[0])]) >= 2: return 'multi-base', f'{r[2]} MW +{r[3]} GCC +{r[4]}'
        return 'base', f'{r[2]} MW +{r[3]} GCC +{r[4]}'
    # member root
    ms = sorted(gr.get('members', []), key=lambda x: x[1]); prev = [x for x in ms if x[1] < int(r[4])] if str(r[4]).isdigit() else []
    if prev and prev[-1][4].split('=')[0].split('[')[0] in diffty: return 'nested', f'{r[2]} after {prev[-1][0]} ({prev[-1][4]})'
    mt = r[6]
    if 'wchar' in mt: return 'wchar_t', r[2]
    if 'long double' in mt: return 'long double', r[2]
    if mt.startswith('enum') or '=enum' in mt: return 'enum', r[2]
    if 'q128' in mt or 'dc_q128' in mt or '__int128' in mt: return 'align128', r[2]
    if any(w in mt for w in W64T): return 'align64', f'{r[2]} ({mt})'
    if mt.split('=')[0].split('[')[0] in diffty: return 'nested', f'{r[2]} ({mt})'
    if bases and any(empty(b[0]) for b in bases) and mt.split('=')[0] in [b[0] for b in bases]: return 'empty-base', f'member {r[2]} of the empty base type'
    if bases and (not prev or all(x[0] in SKIP_MEMBERS for x in prev)): return 'tailpad', f'{r[2]} MW +{r[3]} GCC +{r[4]}'
    return 'other', f'{r[2]} MW +{r[3]} GCC +{r[4]} ({mt})'


def report():
    """build-abi/recdiff.tsv + field accesses (memdump T/U records of the same units) -> build-abi/recdiff_class.tsv"""
    from collections import defaultdict, Counter
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ABI, 'recdiff.tsv'))][1:]
    by = defaultdict(lambda: defaultdict(list))
    for r in rows: by[r[0]][r[1]].append(r[1:])
    mdump = {l.split('\t')[0].split('/obj/', 1)[-1]: l.split('\t')[3] for l in open(os.path.join(ABI, 'mdump.tsv'))}
    out = []
    for u, types in sorted(by.items()):
        g, m, txt = detail(W.OBJROOT + u)
        m = {**m, **mw_match(g, m)}
        diffty = set(types)
        acc = defaultdict(set); whole = set(); fns = set()
        dp = mdump.get(u, '')
        if dp and os.path.exists(dp):
            for l in open(dp):
                q = l.rstrip('\n').split('\t')
                if q[0] == 'T': acc[q[2]].add(q[3]); fns.add(q[1])
                elif q[0] == 'U': whole.add(q[2])
        for t, rs in sorted(types.items()):
            cl, why = classify(t, [tuple(x) for x in rs], g, m, txt, diffty)
            gr = g.get(t, {}); mr = m.get(t, {})
            moffs = {x[0]: x[1] for x in mr.get('members', [])}
            first = min([int(x[3]) for x in rs if x[1] == 'member' and str(x[3]).isdigit()] + [int(str(x[3]).split(':')[0]) // 8 for x in rs if x[1] == 'bitfield']
                        + [int(x[3]) for x in rs if x[1] == 'base' and str(x[3]).isdigit()] + [1 << 30])
            moved = {x[0] for x in gr.get('members', []) if x[0] and moved_member(x, mr)}
            touched = sorted(acc.get(t, set()) & moved)
            if cl == 'naming': harm = 'n/a'
            elif touched or t in whole: harm = 'touched'
            elif any(r[1] == 'size' for r in rs) and (acc.get(t) or t in whole): harm = 'touched'
            else: harm = 'untouched'
            out.append((u, t, cl, harm, why, ','.join(touched) + ('' if t not in whole else (',' if touched else '') + '<whole>'),
                        ';'.join(f'{x[1]}:{x[2]}:{x[3]}/{x[4]}' for x in rs)))
    ap = os.path.join(ABI, 'recdiff_align.tsv')   # alignof-only rows (--align): GCC's packing kept by reclayout = invisible
    for r in ([l.rstrip('\n').split('\t') for l in open(ap)][1:] if os.path.exists(ap) else []):
        src, inst, rel = W.unit_of(W.OBJROOT + r[0]); ext = '.c' if src.endswith('.c') else '.cpp'
        gtxt = open(os.path.join(ABI, 'msrc', rel + ext), errors='replace').read()
        t2 = RL.reclayout(gtxt)[0]
        kept = len(RL.RL_PACKED.findall(t2)) == len(RL.RL_PACKED.findall(gtxt)) and len(RL.RL_PRAGMA.findall(t2)) == len(RL.RL_PRAGMA.findall(gtxt))
        out.append((r[0], r[1], 'align', 'pointer-only' if kept else 'touched', f'alignof MW {r[4]} GCC {r[5]}' + (' (packing invisible: offsets equal, pointer use only)' if kept else ''),
                    '', f'align::{r[4]}/{r[5]}'))
    with open(os.path.join(ABI, 'recdiff_class.tsv'), 'w') as f:
        f.write('unit\ttype\tclass\tcode\troot\ttouched\tdiffs\n')
        for o in out: f.write('\t'.join(map(str, o)) + '\n')
    c = Counter((o[2], o[3]) for o in out)
    print('recdiff report: ' + ', '.join(f'{k[0]}/{k[1]} {v}' for k, v in sorted(c.items())))


def moved_member(x, mr):
    """GCC member x at a different place in the MW record mr"""
    for y in mr.get('members', []):
        if y[0] == x[0]:
            if x[3] is not None or y[3] is not None: return gcc_bits(x) != mw_bits(y) or x[3] != y[3]
            return x[1] != y[1]
    return False


def main():
    if '--report' in sys.argv: return report()
    a = sys.argv; jobs = int(a[a.index('-j') + 1]) if '-j' in a else 2
    objs = [l.split('\t')[0] for l in open(os.path.join(ABI, 'mdump.tsv')) if l.split('\t')[4].strip() in ('ok', 'cached')]
    if '--only' in a: objs = [o for o in objs if a[a.index('--only') + 1] in o]
    if PROPOSED and '--all' not in a:   # units the rewrite changes + units that differ without it (others: same text, same result)
        dif = {l.split('\t')[0] for f in ('recdiff.tsv', 'recdiff_align.tsv') if os.path.exists(os.path.join(ABI, f)) for l in open(os.path.join(ABI, f))}
        def rl_changed(o):
            src, inst, rel = W.unit_of(o); gsrc = os.path.join(ABI, 'msrc', rel + ('.c' if src.endswith('.c') else '.cpp'))
            return os.path.exists(gsrc) and RL.reclayout(open(gsrc, errors='replace').read())[1] > 0
        objs = [o for o in objs if o.split('/obj/', 1)[-1] in dif or rl_changed(o)]
        print(f'recdiff --proposed: {len(objs)} units (rewritten by reclayout or differing)', flush=True)
    if '--align' in a: return align_main(objs, jobs)
    t = time.time(); res = []
    from collections import Counter
    with ThreadPoolExecutor(jobs) as ex:
        for k, r in enumerate(ex.map(unit, objs)):
            res.append(r)
            if (k + 1) % 1000 == 0: print(f'{k + 1}/{len(objs)} {time.time() - t:.0f}s', flush=True)
    suf = ('' if '--only' not in a else '_only') + ('_proposed' if PROPOSED else '')
    with open(os.path.join(ABI, f'recdiff{suf}.tsv'), 'w') as f:
        f.write('unit\ttype\twhat\tmember\tmw\tgcc\tmember_type\n')
        for obj, st, rows, _ in res:
            for r in rows: f.write(obj.split('/obj/', 1)[-1] + '\t' + '\t'.join(map(str, r)) + '\n')
    with open(os.path.join(ABI, f'recdiff_units{suf}.tsv'), 'w') as f:
        for obj, st, rows, s in res: f.write(f'{obj}\t{st}\t{len(rows)}\t{s.get("gcc", 0)}\t{s.get("mw", 0)}\t{s.get("both", 0)}\n')
    st = Counter(r[1].split(':')[0] for r in res); wc = Counter(x[1] for r in res for x in r[2])
    print(f'recdiff: {len(res)} units {dict(st)}; types gcc {sum(r[3].get("gcc", 0) for r in res)}, compared {sum(r[3].get("both", 0) for r in res)}; '
          f'diff rows {dict(wc)} ({time.time() - t:.0f}s)')



def align_main(objs, jobs):
    from collections import Counter
    t = time.time(); res = []
    with ThreadPoolExecutor(jobs) as ex:
        for k, r in enumerate(ex.map(align_unit, objs)):
            res.append(r)
            if (k + 1) % 2000 == 0: print(f'{k + 1}/{len(objs)} {time.time() - t:.0f}s', flush=True)
    suf = ('' if '--only' not in sys.argv else '_only') + ('_proposed' if PROPOSED else '')
    with open(os.path.join(ABI, f'recdiff_align{suf}.tsv'), 'w') as f:
        f.write('unit\ttype\twhat\tmember\tmw\tgcc\tmember_type\n')
        for obj, st, rows, n in res:
            for r in rows: f.write(obj.split('/obj/', 1)[-1] + '\t' + '\t'.join(map(str, r)) + '\n')
    with open(os.path.join(ABI, f'recdiff_align_units{suf}.tsv'), 'w') as f:
        for obj, st, rows, n in res:
            if st != 'none': f.write(f'{obj}\t{st}\t{len(rows)}\t{n}\n')
    st = Counter(r[1] for r in res)
    print(f'recdiff --align: {len(res)} units {dict(st)}; records {sum(r[3] for r in res)}; align diffs {sum(len(r[2]) for r in res)} ({time.time() - t:.0f}s)')


if __name__ == '__main__':
    main()
