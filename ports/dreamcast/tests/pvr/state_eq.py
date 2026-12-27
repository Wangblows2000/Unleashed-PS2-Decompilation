"""Host test: gs_pvr.c build_state (what the last build made of its registers is kept, a texture aside) against a version without that.
usage: python3 tests/pvr/state_eq.py [OLD_GS_PVR.C] [STEPS [c]] (c: the controls); default: `git show c65aaa63d:ports/dreamcast/src/pvr/gs_pvr.c`
(state_eq.c has one pass a scene, as the game since a6d2932f4: a version from before that differs in late_tr).  Every build's list, blend, header words, alpha
rules, vertex constants, alpha table and counters must be equal (the old version builds in full each time: its replay of the last build after
a PRIM type write left the culling bits of a strip run in the header, which every run sets again before it opens a batch); broken copies, each with one input of the comparison left out, must differ."""
import os, re, shutil, subprocess, sys, tempfile
P = os.path.realpath(os.path.dirname(os.path.abspath(__file__)) + '/../..'); os.chdir(P)
new = open('src/pvr/gs_pvr.c').read()
old = open(sys.argv[1]).read() if len(sys.argv) > 1 and sys.argv[1] != '-' else subprocess.run(['git', 'show', 'c65aaa63d:ports/dreamcast/src/pvr/gs_pvr.c'], capture_output=True, text=True, check=True).stdout
N = sys.argv[2] if len(sys.argv) > 2 else '400000'
KOS = os.environ.get('KOS_BASE', '/opt/toolchains/kos')
def fn(s, head):                          # a definition from its first line to the closing brace in column 0 (or its one line)
    m = re.search(r'^' + re.escape(head.rstrip(' {')) + r'[^\n;]*\{', s, re.M)
    if not m: raise SystemExit('state_eq: not found: ' + head)
    i = m.start(); l = s[i:s.index('\n', i)]
    if l.count('{') == l.count('}'): return l + '\n'
    return s[i:s.index('\n}', i) + 2] + ('' if s[s.index('\n}', i) + 2] == '\n' else s[s.index('\n}', i) + 2:s.index('\n', s.index('\n}', i) + 2)]) + '\n'
def st(s, end):                           # static struct { ... } NAME
    j = s.index(end); i = s.rindex('\nstatic struct', 0, j) if end[0] != '}' or '\n' + end in s else 0
    return s[i:s.index('\n', j + 1)] + '\n'
def cut(s):
    o = ''
    if ' c[2];' in s: o += '#define GS_BY_CTX\n'
    HOT = '} gs_pvr_hot __attribute__' in s   # the scalars in one struct (their old names are macros), view_t.kb / ns / sz
    if HOT:
        i = s.index('static struct {\n    union { struct { uint8_t tgr_chg_'); j = s.index('#define park_tick', i)
        o += '#define HOT 1\n' + s[i:s.index('\n', j)] + '\n'
    j = s.index('\n} gs'); o += s[s.rindex('\nstatic struct {', 0, j):s.index('\n', j + 1)] + '\n'
    j = re.search(r'\n\} cur( __attribute__\(\(aligned\(32\)\)\))?;', s); o += s[s.rindex('\nstatic struct {', 0, j.start()):j.end()] + '\n'
    j = s.index('\n} fk_t;'); o += s[s.rindex('\ntypedef struct {', 0, j):j + 9] + 'static fk_t fk;\nstatic int pt_lock;\n' + ('' if HOT else 'static uint32_t serial_ctr = 1;\n')
    o += re.search(r'^#define D_ALL 1u\n(#define D_.*\n)*(static uint32_t dirty.*\n)?', s, re.M)[0] if '#define D_ALL' in s else 'static int dirty = 1;\n#define D_UPL 1\n'
    m = re.search(r'^#define SETR.*\n', s, re.M)
    # (gw_set takes a bit back at the last build's value: gp_rec.sh; here every write asks for a build)
    o += '#define SETR(R, V) do { uint64_t v_ = (V); if ((uint64_t)(R) != v_) { (R) = v_; dirty |= 2u << (&(R) - (uint64_t *)&gs); pt_lock = 0; } } while (0)\n' if 'gw_set' in m[0] else m[0]
    old_ = 'static void build_full(void);' in s
    if old_: o += re.search(r'^static struct \{ uint32_t epoch.*\} bm;\n', s, re.M)[0] + re.search(r'^static struct \{ unsigned hits.*\} bm_n;', s, re.M)[0] + '\n'
    elif HOT:
        i = s.index('#define KST_S'); o += s[i:s.index('\n', s.index('static kst_t kt[', i))] + '\nstatic struct { unsigned kt; } rc_s;\n#define HAVE_KB\n'
    else: o += re.search(r'^typedef struct \{ uint32_t k, te.*\} kst_t;.*\n#define KT_LG.*\n.*\n.*kl PVR_HOT.*\n', s, re.M)[0] + 'static struct { unsigned kt; } rc_s;\n#define HAVE_KB\n'
    o += re.search(r'^static struct \{ uint64_t fr, sc.*\} geo;', s, re.M)[0] + '\n'
    # policy and render-target textures: stand-ins with the same effects
    o += '''static int gfx_class(tgt_t *T, int tme, uint64_t t0, unsigned ty) { %s const uint32_t r = h32((uint32_t)(T - tg) * 131 + ((uint32_t)t0 & 0x3FFF)); return r %% 11 < 7 ? GK_KEEP : r %% 11 == 7 ? GK_DROP_SHADOW : r %% 11 == 8 ? GK_DROP_POSTFX : tme ? GK_BLOB : GK_KEEP; }
static void fk_build(void); static void fk_z(void);
''' % ('cur.nomemo = 0;' if old_ else '')
    o += fn(s, 'static int map_k(') + fn(s, 'static __attribute__((noinline)) void blend_solve(') + fn(s, 'static inline uint32_t blend_sel(')
    o += fn(s, 'static int tr_before(') + 'static uint8_t bl_t[256];\n' + fn(s, 'static inline uint32_t blend_of(')
    o += re.search(r'^typedef struct \{ uint32_t list, src, dst, zcmp.*\n', s, re.M)[0] + fn(s, 'static inline __attribute__((always_inline)) uint32_t lg8(') + fn(s, 'static inline __attribute__((always_inline)) void hdr_words(')
    o += fn(s, 'static __attribute__((noinline)) int geo_build(')
    o += '''static int tex_target(tgt_t *T, const int gk, const int si, const uint64_t t0, const uint32_t ox, const uint32_t oy, hdr_in_t *H) {
    const uint32_t r = h32((uint32_t)t0 ^ ox ^ oy << 4); fk.uf = 0.125f; fk.vf = 0.5f;
    if (gk == GK_BLOB) { H->ptr = (void *)0xA4000100; H->w = H->h = 64; H->fmt = 7u << 27; fk.ua = 2.0f; fk.ub = 3.0f; fk.va = 4.0f; fk.vb = 5.0f; dc_gfx_stats.shadow_blob++; return 1; }
    cur.rtt = 1; if (r % 5 == 0) return 0;
    cur.reads = 1u << (si & 3); H->ptr = (void *)(uintptr_t)(0xA4000000u + (r & 0xFFE0)); H->w = 512; H->h = 256; H->fmt = 1u << 27; fk.ua = (float)ox; fk.ub = 1.5f; fk.va = (float)oy; fk.vb = 2.5f; return 1; }
'''
    o += 'static void fk_alut(void); static uint8_t alut_k[256]; static int alut_kv = -1; static uint8_t alut_p[256]; static int alut_pv = -1;\n' + fn(s, 'static uint32_t fix_a(')
    if old_: o += 'static void build_full(void);\n' + 'static void build_state(void) { build_full(); }\n' + fn(s, 'static void build_full(void) {')
    else: o += fn(s, 'static inline __attribute__((always_inline)) void cur_new(') + ('#define HIDE(p) __asm__("" : "+r"(p))\n' if HOT else '') + fn(s, 'static __attribute__((noinline)) void state_off(') + fn(s, 'static __attribute__((noinline)) void state_make(') + (TV.replace('(const uint64_t t0)', '(const uint64_t t0, const int any)') if HOT else TV) + ''.join(fn(s, x) for x in (['static inline __attribute__((always_inline)) void state_words('] + (['static inline __attribute__((always_inline)) void state_again('] if 'void state_again(' in s else []) + ['static __attribute__((noinline)) int view_pal(', 'static inline __attribute__((always_inline)) view_t *state_view(']
        + (['static __attribute__((noinline)) uint32_t ord_bits(', 'static __attribute__((noinline)) void state_first('] if HOT else ['static inline __attribute__((always_inline)) uint32_t ord_bits(']) + ['static __attribute__((noinline)) void state_key(']
        + (['static __attribute__((noinline)) int look_ok('] if HOT else []) + (['static inline __attribute__((always_inline)) int geo_zmsk('] if ' geo_zmsk(' in s else []) + ['static __attribute__((noinline)) void state_full(', 'static void build_state(void) {']))
    o += fn(s, 'static void fk_z(void) {') + fn(s, 'static __attribute__((noinline)) void fk_alut(') + fn(s, 'static void fk_build(void) {')
    o += fn(s, 'static __attribute__((noinline)) void gs_prim(') + fn(s, 'void gs_pvr_vu_cull(') + fn(s, 'static int late_ok(') + fn(s, 'static void late_tr(') + (fn(s, 'static __attribute__((noinline)) void late_off(') if 'void late_off(' in s else '') + fn(s, 'static void late_end(')
    return o
TV = '''static view_t *tex_view(const uint64_t t0) {    /* the look-ups of the version before tex_view */
    const unsigned tbp0 = t0 & 0x3FFF, psm = (t0 >> 20) & 0x3F, tw = (t0 >> 26) & 15, th = (t0 >> 30) & 15, cbp = (t0 >> 37) & 0x3FFF, cpsm = (t0 >> 51) & 15, csa = (t0 >> 56) & 31;
    view_t *V; int ci;
    if ((psm == 0x13 || psm == 0x14) && ((t0 >> 55) & 1)) return NULL;
    if (psm == 0x13) { ci = clut_upl(cbp, cpsm); V = ci < 0 ? NULL : view_get(tbp0, psm, tw, th, 1, cbp, csa, cpsm, upl[ci].seq); }
    else { V = view_get(tbp0, psm, tw, th, 0, 0, 0, 0, 0); if (!V && t4b()) { ci = clut_upl(cbp, cpsm); V = ci < 0 ? NULL : view_get(tbp0, psm, tw, th, 1, cbp, csa, cpsm, upl[ci].seq); if (V) S.t4baked++; } }
    if (!V) S.no_tex++;
    return V;
}
'''
def main():
    d = tempfile.mkdtemp(prefix='state_eq')   # (TMPDIR)
    try:
        A = KOS + '/kernel/arch/dreamcast/include'
        for x in ('kos', 'arch', 'dc'): os.makedirs(d + '/s/' + x)
        open(d + '/s/kos/img.h', 'w').write('typedef struct kos_img kos_img_t;\n'); open(d + '/s/dc/memory.h', 'w'); open(d + '/s/dc/sq.h', 'w')
        open(d + '/s/arch/arch.h', 'w').write('#define PAGESIZE 4096\n#define HW_TYPE_RETAIL 0\n#define hardware_sys_mode(p) 0\n')
        for x in ('cdefs.h', 'regfield.h'): shutil.copy(KOS + '/include/kos/' + x, d + '/s/kos/')
        def run(s, k, seeds=('1', '2', '3')):
            open(d + '/%s.inc' % k, 'w').write(cut(s))
            subprocess.run(['cc', '-O1', '-w', '-I' + d + '/s', '-I' + A, '-DSTATE_INC="%s"' % os.path.realpath(d + '/%s.inc' % k), 'tests/pvr/state_eq.c', '-o', d + '/' + k], check=True)
            r = [subprocess.run([d + '/' + k, N, x], capture_output=True, text=True, check=True) for x in seeds]
            return [x.stdout for x in r], ' '.join(x.stderr.strip() for x in r)
        a, _ = run(old, 'old'); b, e = run(new, 'new')
        df = [next((l for l in zip(x.split('\n'), y.split('\n')) if l[0] != l[1]), None) for x, y in zip(a, b)]
        bad = a != b
        print('state_eq: %d builds, %s: %s' % (sum(x.count('\n') for x in a), e, 'FAIL ' + str([x for x in df if x][:2]) if bad else 'PASS'))
        if bad: print(e); return 1
        M = [('k = kb | (((', 'k = (kb & ~4u) | ((('), ('cont) << 18;', 'cont) * 0;'), ('(e->te ^ t2)', '0'), ('(e->al ^ a0)', '0'), ('a1 = ah;', 'a1 = 0;'), ('((uint32_t)g->clamp & 15) | ', ''),
             ('((uint32_t)gs.c[1].alpha & 0x30) << 12', '0'), ('(uint32_t)(tr_before(T) != 0) << 5', '0'), ('((uint32_t)(zb >> 32) & 1) << 20', '0'), ('geo.ok = 0; gs_pvr_hot.kl = NULL;', 'geo.ok = 0;'), ('    h[1] = e->h1;\n', ''),
             ('(0xF | 0x1EFu << 7)', '0xF'), ('(0xF | 0x1EFu << 7)', '(0x1EFu << 7)'), ('(0xF | 0x1EFu << 7)', '(0xF | 0x1CFu << 7)'), ('(0xF | 0x1EFu << 7)', '(0xF | 0x1E0u << 7)'), ('(k ^ ord_bits()) & 0x70)', '0)'), (' | (geo.chg != 0)', ''), ('geo.chg |= ch & D_GEO', 'geo.chg = ch & D_GEO'), (' | (c ^ geo.c)', ''),
             ('& 0x21) != (1u', '& 0x20) != (0u'), (' | ((te & 15) == 1)', ''), (' | ((te & 0x70000) == 0x10000)', ''), (' | (cur.gk >> 19 & 1)', ''), ('if (ch & (D_LOOK | D_ZB)) { state_key(V, kb); return; }', ''), ('cur.gk ^= x << 20;', ''), ('((uint32_t)geo.zb ^ (uint32_t)zb)', '0'), ('if (__builtin_expect(!was, 0)) state_first();', ''),
             ('if (__builtin_expect(e->l >> 8 & 1, 0)) fk_alut();', ''), (' | gs_pvr_hot.odd', ''), ('(uint32_t)cur.stq << cur.ztest', '(uint32_t)cur.stq'),
             ('    if (__builtin_expect(cur.late, 0)) late_off();\n', ''),
             ('    lh[0].e = lh[1].e = lh[2].e = NULL;\n    cur.ok', '    cur.ok'), (' | (L->h[3] ^ h[3])', '')]
        if len(sys.argv) < 4: M = []                      # controls: a third argument
        for i, (x, y) in enumerate(M):
            if new.count(x) != 1: raise SystemExit('state_eq: control anchor: ' + x)
            c, _ = run(new.replace(x, y), 'c%d' % i); same = c == a; bad |= same
            print('  control %-60s %s' % (repr((x)[:58]), 'STAYS EQUAL' if same else 'differs, as it must'))
        print('state_eq:', 'FAIL' if bad else 'PASS'); return bad
    finally:
        if not os.environ.get('KEEP'): shutil.rmtree(d)
sys.exit(main())
