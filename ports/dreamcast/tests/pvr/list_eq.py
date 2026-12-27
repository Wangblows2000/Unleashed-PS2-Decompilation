#!/usr/bin/env python3
"""gs_pvr.c list_ready (segment, room, clip, header of the state) of two versions over the same random calls: every word of the lists, scenes and counters after each one.
(No control for cur_seg < 0: it guards an index.)
usage (from ports/dreamcast): python3 tests/pvr/list_eq.py OLD_gs_pvr.c|- [CALLS [c]]     -: the version in git before list_ready lost its rare parts; c: broken copies, which must differ.  TEST ONLY, host."""
import os, re, shutil, subprocess, sys, tempfile
C = r'''
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
enum { TA_OP = 0, TA_PT = 1, TA_TR = 2, TA_NLISTS = 3 };
#define DC_STAT(...) __VA_ARGS__
#define TA_CHUNK 32
#define TA_ENTRY_VRAM 40u
#define PVR_DEPTHCMP_GREATER 4
#define RS_MAX 8
#define HIDE(p) __asm__("" : "+r"(p))
#define ta_guard_type(l, c) ((void)0)
SCN
static scn_t scn[4]; static struct { int8_t open; char pad[91]; } tg[3];
static uint8_t seg_scn[8]; static int nseg, cur_seg = -1, cur_scn = -1, cur_sgt = -1, strm = -1; static uint32_t lserial[3], strm_done, rs_n, rs_late; static float rs_z = 1.0f;
static struct { struct { uint32_t cmd, m[7]; } hdr; int list; uint32_t serial; int clip_en; uint32_t cr, reads; int tgt; uint32_t late; int force_a; uint32_t clip[8]; } cur __attribute__((aligned(32)));
static struct { uint32_t clip_n, raise; } S;
static uint32_t pool[64 * TA_CHUNK * 8] __attribute__((aligned(32))), *ta_wp[3], *ta_we[3], ta_cnt[3], ta_less[3], ta_ovf, used, lim = 64;
__attribute__((noinline)) uint32_t *ta_grow(int l) { if (used >= lim) return NULL; uint32_t *p = pool + 8 * TA_CHUNK * used++; ta_wp[l] = p; ta_we[l] = p + 8 * TA_CHUNK; return p; }
static inline uint32_t ta_room(int l) { return (uint32_t)(ta_we[l] - ta_wp[l]) >> 3; }
static inline void ta_movca(uint32_t *d, uint32_t w) { d[0] = w; }
static void ta_put32(int l, const uint32_t *e) { uint32_t *d = ta_wp[l]; if (d == ta_we[l] && !(d = ta_grow(l))) { ta_ovf++; return; } memcpy(d, e, 32); ta_wp[l] = d + 8; ta_cnt[l]++; }
static void ta_none(uint32_t *e, int l, uint32_t cr) { for (int i = 0; i < 32; i++) e[i] = i * 77u + (uint32_t)l + cr; }
CUT_CONST
static __attribute__((noinline)) void clip_to(scn_t *s, int l, const uint32_t *c, int in);
CUT_CLIP
static uint64_t rs = 1; static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static int fail_front;
static __attribute__((noinline)) int list_front(int clear) {     /* its contract: a segment of the target's scene, a list that still takes entries, room in the pool */
    if (fail_front) return 0;
    if (strm_done >> cur.list & 1) { if (!(strm_done >> TA_TR & 1)) { cur.late = 1; cur.list = TA_TR; } else { strm_done = 0; strm = -1; } }
    const int k = tg[cur.tgt].open < 0 ? (tg[cur.tgt].open = (int8_t)cur.tgt) : tg[cur.tgt].open;
    if (cur_seg < 0 || seg_scn[cur_seg] != k) { cur_seg = nseg++ & 7; seg_scn[cur_seg] = (uint8_t)k; cur_scn = k; memset(lserial, 0, sizeof lserial); }
    cur_sgt = cur.tgt;
    return 1;
}
CUT_READY
static uint32_t fh(uint32_t h, const void *p, size_t n) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
int main(int argc, char **argv) {
    const long n = atol(argv[1]); rs = strtoull(argv[2], 0, 0);
    for (int i = 0; i < 3; i++) tg[i].open = -1;
    cur.serial = 1; cur.hdr.m[0] = 4u << 29;
    for (long t = 0; t < n; t++) {
        if (rnd(8)) { cur.serial++; cur.list = rnd(3); cur.late = 0; cur.hdr.cmd = rnd(1 << 30); cur.hdr.m[0] = (rnd(3) ? 4u : 6u) << 29 | rnd(99); for (int i = 1; i < 7; i++) cur.hdr.m[i] = rnd(1 << 30); if (!rnd(9)) cur.reads = rnd(3) ? 0 : 1u << rnd(4); }
        if (!rnd(12)) { cur.clip_en = (int)rnd(2); cur.cr = 0; for (int i = 0; i < 8; i++) cur.clip[i] = rnd(16); if (cur.clip_en) cur.cr = 1u << 31 | cur.clip[4] << 15 | cur.clip[5] << 10 | cur.clip[6] << 5 | cur.clip[7]; }
        if (!rnd(20)) cur.tgt = (int)rnd(3);
        if (!rnd(40)) { strm = (int)rnd(4) - 1; strm_done = strm < 0 ? 0 : rnd(8); rs_n = rnd(3) ? 0 : rnd(RS_MAX + 1); rs_late = rnd(2); }
        if (!rnd(200)) { cur_seg = cur_scn = cur_sgt = -1; for (int i = 0; i < 3; i++) tg[i].open = -1; memset(scn, 0, sizeof scn); for (int i = 0; i < 4; i++) scn[i].src = (int8_t)((int)rnd(5) - 1); used = 0; for (int i = 0; i < 3; i++) { ta_wp[i] = ta_we[i] = NULL; ta_cnt[i] = ta_less[i] = 0; } memset(lserial, 0, sizeof lserial); lim = rnd(6) ? 64 : 3; }
        fail_front = !rnd(50);
        const int l = cur.list; if (ta_wp[l] && ta_room(l)) { uint32_t k = rnd(ta_room(l) + 1); if (k > 8) k = 8; ta_wp[l] += 8 * k; ta_cnt[l] += k; }   /* vertices */
        const int r = list_ready((int)rnd(2));
        uint32_t x = fh(2166136261u, scn, sizeof scn), y = 2166136261u;
        x = fh(x, lserial, sizeof lserial); x = fh(x, ta_cnt, sizeof ta_cnt); x = fh(x, ta_less, sizeof ta_less); x = fh(x, &ta_ovf, 4); x = fh(x, &used, 4); x = fh(x, &rs_z, 4); x = fh(x, &rs_n, 4); x = fh(x, &rs_late, 4); x = fh(x, &S, sizeof S); x = fh(x, &cur, sizeof cur);
        for (int i = 0; i < 3; i++) { const uint32_t w[2] = { ta_wp[i] ? (uint32_t)(ta_wp[i] - pool) : 1u, ta_we[i] ? (uint32_t)(ta_we[i] - pool) : 1u }; x = fh(x, w, 8); if (ta_wp[i] && ta_cnt[i]) y = fh(y, ta_wp[i] - (ta_room(i) < TA_CHUNK - 7 && ta_room(i) < TA_CHUNK ? 8 : 0), 32); }
        printf("%ld %d %08x %08x\n", t, r, x, y);
    }
    return 0;
}
'''
def fn(s, head):
    i = s.index('\n' + head) + 1; return s[i:s.index('\n}\n', i) + 3]
def fre(s, name):                         # a static function's definition, whatever its attributes
    m = re.search(r'^static [^\n;]*\b%s\([^\n;]*\) \{' % name, s, re.M); return s[m.start():s.index('\n}\n', m.start()) + 3]
def cut(s):
    o = C.replace('SCN', re.search(r'^typedef struct \{ int8_t tgt, src, dst;.*?\} scn_t;', s, re.M | re.S)[0], 1)
    o = o.replace('CUT_CONST', '\n'.join(re.findall(r'^#define (?:CLIP_ROOM|LIST_ROOM)\b.*', s, re.M)), 1)
    c = fre(s, 'clip_to'); c = c if 'noinline' in c.split('\n')[0] else c.replace('static ', 'static __attribute__((noinline)) ', 1)
    o = o.replace('CUT_CLIP', c, 1)
    r = fre(s, 'list_ready'); r = r if 'noinline' in r.split('\n')[0] else r.replace('static ', 'static __attribute__((noinline)) ', 1)
    return o.replace('CUT_READY', fre(s, 'strm_order') + r, 1)
def main():
    old = subprocess.run(['git', 'show', '54ec552b1:ports/dreamcast/src/pvr/gs_pvr.c'], capture_output=True, text=True, check=True).stdout if sys.argv[1] == '-' else open(sys.argv[1]).read()
    new = open('src/pvr/gs_pvr.c').read(); N = sys.argv[2] if len(sys.argv) > 2 else '200000'
    d = tempfile.mkdtemp(prefix='list_eq')
    try:
        def run(s, k):
            open(d + '/%s.c' % k, 'w').write(cut(s))
            subprocess.run(['cc', '-O1', '-w', d + '/%s.c' % k, '-o', d + '/' + k], check=True)
            r = [subprocess.run([d + '/' + k, N, x], capture_output=True, text=True) for x in '123']      # (a broken copy may crash)
            return [x.stdout + str(x.returncode) for x in r]
        a, b = run(old, 'old'), run(new, 'new'); bad = a != b
        print('list_eq: %d calls: %s' % (sum(x.count('\n') for x in a), 'FAIL ' + str([next((l for l in zip(x.split('\n'), y.split('\n')) if l[0] != l[1]), None) for x, y in zip(a, b)]) if bad else 'PASS'))
        M = [(' | (strm_done >> l & 1)', ''), ('cur_sgt != cur.tgt', '0'), ('< 8 * LIST_ROOM', '< 0'), ('        l = cur.list;\n', ''), ('strm_done | rs_n', 'strm_done'), ('strm_done | rs_n', 'rs_n'), ('s->tr_seen = 1;', ';'), ('s->pt_seen = 1', ''),
             ('lserial[l] != cur.serial', '1'), ('(cur.cr ^ s->cr[l])', '0'), ('s->cm[l] ^ 1', '0'), ('if (__builtin_expect(d == ta_we[l], 0)) d = ta_grow(l);', ''), ('int i = 7; i', 'int i = 6; i'), ('ta_cnt[l]++', ''), ('        ta_less[l] += TA_ENTRY_VRAM;\n        if (__b', '        if (__b'), ('s->reads |= (uint16_t)cur.reads; ', ''), ('(cur.reads >> s->src & 1)', '0')]
        for i, (x, y) in enumerate(M if len(sys.argv) > 3 and not bad else []):
            f = fre(new, 'list_ready')
            if f.count(x) != 1: raise SystemExit('list_eq: control anchor: ' + x)
            same = run(new.replace(f, f.replace(x, y)), 'c%d' % i) == a
            bad |= same; print('  control %-52s %s' % (repr(x[:50]), 'STAYS EQUAL' if same else 'differs, as it must'))
        print('list_eq:', 'FAIL' if bad else 'PASS'); return bad
    finally:
        if os.environ.get('KEEP'): print(d)
        else: shutil.rmtree(d)
sys.exit(main())
