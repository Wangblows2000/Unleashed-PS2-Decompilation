#!/usr/bin/env python3
"""Focused test for the record-layout equivalence audit (docs/ABI_AUDIT.md section 14): tools/audit/dwarf1.py,
tools/audit/recdiff.py, the memdump T/U records and the proposed rewrite (tools/audit/patches/mw_reclayout.patch).
  * DWARF 1 reader on an mwccps2 object: class sizes, member offsets, base offsets, LSB-first bit-fields, cross-section
    type references; the GCC DWARF 5 reader: anonymous unions flattened, local types skipped;
  * detection: without the tailpad rewrite boost sp_counted_impl_p differs (size 32/24, px_ 24/20); with it, equal;
  * rule probe tests/audit/recdiff/probe_classes.cpp (one record per layout class) through both compilers: the
    expected differences (EXPECT, ALIGN_EXPECT for alignof) and nothing else; with mw_reclayout only the classes that
    have no linked instance remain (BF7, DE2, DE3, MD, ME, 64-bit template arguments TPA / TPU);
  * build-abi/recdiff_class.tsv: every differing record has a class and a hand verdict (build-abi/recdiff_confirmed.tsv);
  * memdump T/U records: fields under their owner (anonymous unions), nested names, whole-record copies.
usage: . ./env.sh; tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/recdiff/run.py"""
import os, re, sys, subprocess, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import recdiff as R
import dwarf1
G = R.G
ABI = os.path.join(PORT, 'build-abi')
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + ('' if ok or not detail else '  -- ' + str(detail)[:400]))
    if not ok: FAILS.append(name)


# (type, what, member) -> (mw, gcc): the MW-vs-GCC differences of probe_classes.cpp after the b9 rewrites (tailpad)
EXPECT = {
    ('BF7', 'bitfield', 'b'): ('64:30', '96:30'),        # 64-bit bit-field container straddle
    ('DE2', 'size', ''): (8, 4), ('DE2', 'base', 'Emp2'): (1, 0), ('DE2', 'member', 'x'): (4, 0),   # 2nd empty base gets a byte in MW
    ('DE3', 'member', 'e'): (0, 1),                      # empty member of the empty base's type: MW overlaps it
    ('MD', 'base', 'MB'): (8, 6), ('MD', 'member', 'd'): (10, 8),   # 2nd base in the 1st base's tail padding (GCC)
    ('ME', 'base', 'MC'): (8, 5), ('ME', 'member', 'd'): (9, 8),
    ('PK1', 'size', ''): (12, 7), ('PK1', 'member', 'i'): (4, 1), ('PK1', 'member', 's'): (8, 5),   # MW ignores #pragma pack(push, 1)
    ('PK2', 'size', ''): (8, 5), ('PK2', 'member', 'i'): (4, 1),     # ... and a struct-level __attribute__((packed))
    ('PK3', 'size', ''): (16, 12), ('PK3', 'member', 'p'): (4, 1), ('PK3', 'member', 'j'): (12, 8),
    ('PK7', 'size', ''): (16, 9), ('PK7', 'member', 'x'): (8, 1),     # pack(1) record (MW: natural alignment) as a member
    ('PK8', 'size', ''): (16, 13), ('PK8', 'member', 'y'): (4, 1),    # struct-level packed record as a member
    ('PC', 'size', ''): (8, 5), ('PC', 'member', 'i'): (4, 1),        # __packed__ spelling, record level: ignored by MW
    ('ZL', 'size', ''): (1, 0), ('ZM', 'size', ''): (8, 4), ('ZM', 'member', 'k'): (4, 0),   # a record of only char[0]: MW 1 byte, GCC 0
    ('ALD', 'size', ''): (16, 12), ('ALD', 'member', 'x'): (8, 4),   # long double: 8 bytes both, MW 8-aligned, GCC SH-4 4-aligned
    ('AES', 'size', ''): (3, 12), ('AES', 'member', 'x'): (1, 4), ('AES', 'member', 'd'): (2, 8),   # #pragma enumsalwaysint off: MW 1-byte enum
    # a 64-bit template argument loses the aligned(8) of the s64 / f64 typedef in GCC (T = long long / double, 4-aligned)
    ('TPA<long long int>', 'size', ''): (16, 12), ('TPA<long long int>', 'member', 'a'): (8, 4),
    ('TPA<double>', 'size', ''): (16, 12), ('TPA<double>', 'member', 'a'): (8, 4),
    ('TPU', 'size', ''): (40, 32), ('TPU', 'member', 'y'): (16, 12), ('TPU', 'member', 'z'): (32, 24),
}
# alignof (record of char[__alignof__(T)]) -> (mw, gcc); every other probe record has equal alignment
ALIGN_EXPECT = {'AES': (1, 4), 'ALD': (8, 4), 'ALDS': (8, 4), 'PC': (4, 1), 'PK1': (4, 1), 'PK2': (4, 1), 'PK5': (4, 1), 'PK6': (8, 1),
                'PK7': (8, 1), 'PK8': (4, 1), 'TPA<long long int>': (8, 4), 'TPA<double>': (8, 4), 'TPU': (8, 4)}
FIXED = ('PK', 'PC', 'ZL', 'ZM', 'ALD', 'AES')
TPCLASS = {'TPA<long long int>', 'TPA<double>', 'TPU'}   # 64-bit template arguments: no rewrite (0 linked instances)   # classes the mw_reclayout rewrite removes
EQUAL = ['BF1', 'BF2', 'BF3', 'BF4', 'BF5', 'BF6', 'BF8', 'BF9', 'BF10', 'BF11', 'BF12', 'BF13', 'SE', 'DE', 'DE4', 'MA', 'MB',
         'V1', 'V2', 'V3', 'V4', 'W1', 'W2', 'W3', 'W4', 'W5', 'Q1', 'Q2', 'ZT', 'PK4', 'PK5', 'PK6', 'PA', 'PB',
         'S1', 'AB', 'AS', 'AI', 'AL', 'ALL', 'AF', 'AD', 'ALDS', 'AE', 'AP', 'APM', 'APD', 'AQ', 'AS1', 'AEm', 'ABF', 'AV', 'AWX']


def main():
    td = tempfile.mkdtemp()
    try:
        # DWARF 1 reader + detection on the sp_counted case
        src = r'''
struct boost_detail_sp_counted_base { long use_count_; long weak_count_; boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {} };
struct Impl : boost_detail_sp_counted_base { void* px_; unsigned a : 3; unsigned b : 7; Impl(void* p) : px_(p) {} };
struct U { int a; union { int u; float f; }; struct { short s; } in; };
Impl* mk(void* p) { return new Impl(p); }
'''
        g, m, rows = R.probe_pair('#include "common.h"\n' + src, td)
        mi = m.get('Impl', {})
        check('dwarf1: MW Impl size 32, base at 0, px_ @24, bit-fields a 0:3 / b 3:7 in the unit at 28 (LSB-first)',
              mi.get('size') == 32 and mi.get('bases') == [('boost_detail_sp_counted_base', 0, False)]
              and [(x[0], x[1], x[2], x[3]) for x in mi.get('members', [])] == [('px_', 24, None, None), ('a', 28, 0, 3), ('b', 28, 3, 7)], mi)
        check('dwarf1: MW base class: s64 counts @0 / @8, size 24 (vptr not described)',
              m.get('boost_detail_sp_counted_base', {}).get('size') == 24
              and [(x[0], x[1]) for x in m['boost_detail_sp_counted_base']['members']] == [('use_count_', 0), ('weak_count_', 8)], m.get('boost_detail_sp_counted_base'))
        gu = g.get('U', {})
        check('GCC reader: anonymous union members flattened under their owner (u, f @4), named anonymous-type member kept',
              [(x[0], x[1]) for x in gu.get('members', [])] == [('a', 0), ('u', 4), ('f', 4), ('in', 8)], gu)
        check('with the tailpad rewrite the sp_counted records are equal on both compilers', not rows, rows)
        tp = R.TP.tailpad; R.TP.tailpad = lambda t: (t, 0); keep = getattr(G, 'tailpad', None)
        if keep: G.tailpad = lambda t: (t, 0)
        try: g0, m0, rows0 = R.probe_pair('#include "common.h"\n' + src, td)
        finally:
            R.TP.tailpad = tp
            if keep: G.tailpad = keep
        check('without tailpad (b5): Impl differs (px_ 24/20, bit-fields 224/192) -- the detector sees the known class',
              any(r[:5] == ('Impl', 'member', 'px_', 24, 20) for r in rows0) and any(r[:5] == ('Impl', 'bitfield', 'a', '224:3', '192:3') for r in rows0), rows0)

        # template instances: MW names them without arguments; dwarf1 keeps each definition (P, P#2), matched by layout
        tsrc = '#include "common.h"\ntemplate<class T> struct P { T a; char c; };\ntemplate<class T> struct Q { char c; T a; };\nP<int> pi; P<short> ps; Q<short> qs; Q<char> qc; struct QQ { Q<int> a; Q<u8> b; };\n'
        g4, m4, rows4 = R.probe_pair(tsrc, td)
        mt = R.mw_match(g4, m4); tn = [t for t in g4 if '<' in t]
        check(f'template instances: every one ({len(tn)}) matched to its MW definition by layout, all equal',
              len(tn) == 6 and all(t in mt and mt[t]['size'] == g4[t]['size'] for t in tn) and not rows4, (tn, sorted(mt), rows4))

        # rule probe: one record per class
        txt = open(os.path.join(HERE, 'probe_classes.cpp')).read()
        g, m, rows = R.probe_pair(txt, td)
        got = {(r[0], r[1], r[2]): (r[3], r[4]) for r in rows}
        check('probe: every expected MW/GCC difference is found with the expected values', all(got.get(k) == v for k, v in EXPECT.items()),
              {k: (got.get(k), v) for k, v in EXPECT.items() if got.get(k) != v})
        check('probe: no other difference', set(got) <= set(EXPECT), sorted(set(got) - set(EXPECT)))
        g2, m2, rows2 = R.probe_pair(txt, td, proposed=True)
        left = {(r[0], r[1], r[2]) for r in rows2}
        fixed = {k for k in EXPECT if k[0].startswith(FIXED)}
        check('with mw_reclayout (pack(push) / record packed dropped, zero-size records 1 byte, long double 8-aligned, enumsalwaysint '
              'off enums packed) the PK*, PC, ZL, ZM, ALD, AES differences are gone and nothing new appears',
              not (left & fixed) and left <= set(EXPECT) - fixed, (sorted(left & fixed), sorted(left - set(EXPECT))))
        # invisible packing stays (offsets equal packed / natural, pointer use only); any other use is rewritten
        RL = R.RL
        keep = {'h6 #pragma pack(push, 1) {s64}': '#include "common.h"\n#pragma pack(push, 1)\nstruct H6Pk {\n    s64 v;\n};\n#pragma pack(pop)\n'
                                                   'extern "C" s64 f(u8* self) { return ((H6Pk*)(self + 4))->v; }\n',
                'Squirrel U {int; u64 packed} packed': 'struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));\nextern "C" int g(U* x) { return x->p; }\n'}
        rewr = {'pack(1) record with padding': '#pragma pack(push, 1)\nstruct PK1 { char c; int i; short s; };\n#pragma pack(pop)\nint h(PK1* p) { return p->i; }\n',
                'record packed with padding': 'struct PK2 { char c; int i; } __attribute__((packed));\n',
                'neutral pack(1) record embedded': '#pragma pack(push, 1)\nstruct PK6 { s64 v; };\n#pragma pack(pop)\nstruct PK7 { char c; PK6 x; };\n',
                'neutral packed record instantiated': 'struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));\nU g_u;\n',
                'packed record with tail padding': 'struct V { int p; char c __attribute__((packed)); } __attribute__((packed));\nint k(V* v) { return v->p; }\n',
                'packed after the keyword': 'struct __attribute__((packed)) PQ { char c; int i; };\n'}
        check('reclayout keeps invisible packing (the linked h6 / Squirrel forms) and rewrites every visible one',
              all(RL.reclayout(t)[0] == t for t in keep.values()) and all(RL.reclayout(t)[1] > 0 for t in rewr.values()),
              [k for k, t in keep.items() if RL.reclayout(t)[0] != t] + [k for k, t in rewr.items() if not RL.reclayout(t)[1]])
        ld = 'struct XL { char c; long double d; };\n'
        g3, m3, rows3 = R.probe_pair(ld, td, proposed=True)
        check('long double without common.h: 8-aligned double after reclayout (XL d @8, size 16 on both)',
              not rows3 and m3.get('XL', {}).get('size') == 16, rows3)
        # the patch: applies to gamelink.py (after mw_tailpad), its block is reclayout.py's, it runs after tailpad, in the stamp
        gl = open(os.path.join(PORT, 'tools', 'gamelink.py')).read()
        if 'def reclayout(' not in gl:
            pt = os.path.join(td, 'w', 'ports', 'dreamcast', 'tools'); os.makedirs(pt)
            open(os.path.join(pt, 'gamelink.py'), 'w').write(gl)
            r = subprocess.run(['git', 'apply', os.path.join(PORT, 'tools', 'audit', 'patches', 'mw_reclayout.patch')], cwd=os.path.join(td, 'w'), capture_output=True, text=True)
            check('mw_reclayout.patch applies to the current gamelink.py', r.returncode == 0, r.stderr[-300:])
            gl = open(os.path.join(pt, 'gamelink.py')).read()
        ns = {'re': re}
        exec(gl[gl.index('RL_STRIP = '):gl.index("SYNC_RE = r'")], ns)
        samples = list(keep.values()) + list(rewr.values()) + [txt, ld, '#pragma enumsalwaysint off\nenum ESM { A, B };\n#pragma enumsalwaysint reset\n']
        check('patched gamelink reclayout() is tools/audit/reclayout.py (same output on every sample), runs right after tailpad, in the rewrite stamp',
              all(ns['reclayout'](t) == RL.reclayout(t) for t in samples)
              and re.search(r'txt2, ntp = tailpad\(txt2\); nhw \+= ntp\n\s+txt2, nrl = reclayout\(txt2\)', gl) is not None
              and 'inspect.getsource(reclayout)' in gl)
        names = [n for n in g if R.probeable(n) and '__mw' not in n]
        al = R.probe_align(txt, td, names)
        ald = {n: v for n, v in al.items() if v[0] != v[1]}
        check(f'probe alignof ({len(names)} records): exactly the expected differences (pack / packed / long double / enumsalwaysint)',
              ald == ALIGN_EXPECT and all(v[0] is not None for v in al.values()), {k: (ald.get(k), ALIGN_EXPECT.get(k)) for k in set(ald) | set(ALIGN_EXPECT) if ald.get(k) != ALIGN_EXPECT.get(k)})
        al2 = R.probe_align(txt, td, names, proposed=True)
        check('probe alignof with mw_reclayout: every record equal except the 64-bit template-argument class (no rewrite)',
              all((v[0] == v[1]) == (n not in TPCLASS) and v[0] is not None for n, v in al2.items()),
              {n: v for n, v in al2.items() if (v[0] != v[1]) != (n in TPCLASS)})
        check('probe: the equal classes are compared on both sides (bit-fields, enums, empty base + member, vptr, 64/128-bit, long)',
              all(t in g and t in m for t in EQUAL), [t for t in EQUAL if t not in g or t not in m])

        # memdump T / U records
        so = os.path.join(ABI, 'memdump.so')
        if os.path.exists(so):
            p = os.path.join(td, 'tf.cpp')
            open(p, 'w').write('namespace ns { struct In { short s; }; }\nstruct O { int a; union { int u; float f; }; ns::In in; struct N { char q; } n; };\n'
                               'O g2;\nextern "C" int f(O* o, O* p) { *p = g2; return o->a + o->u + o->in.s + o->n.q; }\n')
            out = os.path.join(td, 'tf.txt')
            subprocess.run([G.CXX, '-Os', '-S', '-o', '/dev/null', '-fplugin=' + so, '-fplugin-arg-memdump-out=' + out, p], capture_output=True)
            recs = {tuple(l.rstrip('\n').split('\t')) for l in open(out) if l[:2] in ('T\t', 'U\t')} if os.path.exists(out) else set()
            want = {('U', 'f', 'O'), ('T', 'f', 'O', 'a'), ('T', 'f', 'O', 'u'), ('T', 'f', 'ns::In', 's'), ('T', 'f', 'O', 'in'), ('T', 'f', 'O::N', 'q'), ('T', 'f', 'O', 'n')}
            check('memdump T/U: fields under their owner (anonymous union), nested and namespaced records, whole-record copy', recs == want, sorted(recs ^ want))

        # classification + verdicts
        cl = os.path.join(ABI, 'recdiff_class.tsv'); cf = os.path.join(ABI, 'recdiff_confirmed.tsv')
        if os.path.exists(cl):
            rows = [l.rstrip('\n').split('\t') for l in open(cl)][1:]
            ver = {}
            if os.path.exists(cf):
                for l in open(cf):
                    q = l.rstrip('\n').split('\t')
                    if len(q) >= 4 and not l.startswith('#'): ver[(q[0], q[1])] = q[2]
            check(f'recdiff_class.tsv: every differing record ({len(rows)}) has a class', all(r[2] for r in rows))
            miss = [(r[0], r[1]) for r in rows if (r[0], r[1]) not in ver]
            check(f'every differing record ({len(rows)}) has a hand verdict (build-abi/recdiff_confirmed.tsv)', not miss, miss[:8])
            bad = [(r[0], r[1]) for r in rows if r[2] == 'align' and r[3] != 'pointer-only']
            check('alignof-only differences: all are invisible packing (offsets equal, pointer use only)', not bad, bad[:8])
    finally:
        shutil.rmtree(td, ignore_errors=True)


main()
print(f'recdiff: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
