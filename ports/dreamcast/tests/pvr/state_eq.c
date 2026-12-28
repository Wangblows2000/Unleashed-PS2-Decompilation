/* gs_pvr.c build_state of two versions (STATE_INC: the functions cut out by state_eq.py) over the same stream of register writes, uploads, culling changes, list
 * ends, scene changes, depth fits and flips: one line of state (cur, fk, counters) a build.  TEST ONLY, host: python3 tests/pvr/state_eq.py */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <dc/pvr.h>
enum { TA_OP = 0, TA_PT = 1, TA_TR = 2, TA_NLISTS = 3 };
#define TA_PCW_STRIP6 (3u << 18)
#define PVR_HOT
#define DC_STAT(...) __VA_ARGS__
#define VSC(x) ((void)0)
#define fDtHeader int
#define DC_GFX_BLOB_ALPHA 77
#define warn_once(i, m) ((void)0)
#define TX32 0
typedef struct { const void *hdr_copy; } dc_tex;
typedef struct { void *vram; int32_t toff; uint16_t w, h, amask; uint8_t nsu, nsv, alpha, pal, amin, ns, sz, kb, tw, th; uint32_t fmt; const dc_tex *dt; float dus, dvs; } view_t;
typedef struct { int screen, open, latest, gcls, wide; float sx, sy, pw, ph; uint32_t gw, gh, dstates, gpend; uint64_t dxy, dsc; } tgt_t;
typedef struct { int tr_seen, pt_seen, w; } scn_t;
typedef struct { uint32_t seq; } upl_t;
#define SCR_NARROW 512u
#define scene_seal(...) ((void)0)
static tgt_t tg[8]; static scn_t scn[4]; static upl_t upl[64]; static struct { uint16_t ge1, ge80; } pb[64];
static struct { unsigned promoted, pt_op, pt_keep, hits, pal_hit, t4baked, no_tex, late, again, late_pt; } S;
static uint32_t ta_pass;
#define TA_GAME_PASSES 1u
#define DC_TP_SYNC() ((void)0)
#define ta_udiv(a, b) ((uint32_t)(a) / (uint32_t)(b))
static struct { unsigned shadow_drop, shadow_blob, postfx_drop; } dc_gfx_stats;
static struct { float a, inv_b, b; int ok; } zc;
enum { GK_KEEP = 0, GK_DROP_SHADOW, GK_DROP_POSTFX, GK_BLOB };
static uint32_t tgr_lo, tgr_hi, tgr_chg, zcarry, strm_done, gs_pvr_vu_fgen, bs_epoch, frame_no; static int strm = 1, view_t4baked, zk;
#define lserial gs_pvr_hot.lserial_
#define rs_n gs_pvr_hot.rs_n_
static uint8_t c8lut[256];
static void strip_end(void) {} static void prim_reset(void) {}
static void **tgt_bufp(tgt_t *T, int k) { static void *b; return &b; }
static int ta_zkeep(const void *p, const uint32_t **e) { return zk; }
static int tgt_get(uint32_t fbp, uint32_t fbw, uint32_t psm) { return fbp == 7 ? -1 : (int)(fbp & 7); }
static void tgt_geometry(tgt_t *T) {}
static uint32_t h32(uint64_t x) { x ^= x >> 31; x *= 0x9E3779B97F4A7C15ull; x ^= x >> 29; x *= 0xBF58476D1CE4E5B9ull; return (uint32_t)(x >> 32); }
static void tgr_set(uint32_t a, uint32_t b) { tgr_lo = a; tgr_hi = b; }   /* (for tgt_lookup_tex: in the include these names may be macros) */
static int tgt_lookup_tex(uint32_t b, uint32_t *ox, uint32_t *oy) { *ox = b & 3; *oy = b & 5; return b >= tgr_lo && b < tgr_hi ? (int)(b & 3) : -1; }
static uint32_t gen;                                     /* uploads replaced so far: another view behind the same registers */
static dc_tex dtx; static view_t vw; static float dt_uv[4];
static int dtv;                                          /* DT bindings exist */
static int t4b(void) { return view_t4baked; }
static int clut_upl(uint32_t cbp, uint32_t cpsm) { return cbp % 9 == 8 ? -1 : (int)(cbp & 63); }
static void late_end(void); static __attribute__((unused)) void late_off(void);
static void flush(void);
static view_t *view_get(uint32_t b, unsigned psm, unsigned tw, unsigned th, int baked, uint32_t cbp, uint32_t csa, uint32_t cpsm, uint32_t cseq) {
    const uint32_t r = h32((uint64_t)b << 32 ^ gen << 20 ^ psm << 8 ^ cbp * 77 ^ csa), q = h32(r + 1u);
    view_t4baked = 0;
    if (r % 41 == 0) return NULL;
    if (psm == 0x14 && !baked && r % 5 == 0) { view_t4baked = 1; return NULL; }
    if (r % 23 == 1) flush();                                /* room made: the scene ends */
    S.hits++;
    memset(&vw, 0, sizeof vw);
    vw.vram = (void *)(uintptr_t)(0xA4000000u + (r >> 8 & 0x3FFFE0)); vw.toff = (int32_t)(q & 0x60); vw.w = 8u << (q >> 8 & 3); vw.h = 8u << (q >> 10 & 3); vw.nsu = q >> 12 & 1 ; vw.nsv = q >> 13 & 1;
    vw.w <<= vw.nsu; vw.h <<= vw.nsv;
    vw.alpha = q >> 14 & 1; vw.amin = (q >> 15 & 3) % 3; vw.fmt = (q >> 17 & 3) << 27; vw.pal = q % 5 ? 0 : q >> 20 & 1 ? 8 : 4; vw.amask = vw.pal == 4 && (q >> 21 & 1) ? 1u << (q >> 22 & 15) : 0;
    vw.tw = (uint8_t)__builtin_ctz(vw.w); vw.th = (uint8_t)__builtin_ctz(vw.h); vw.ns = (uint8_t)(vw.nsu | vw.nsv << 2);
    vw.sz = (uint8_t)((vw.tw - 3 - vw.nsu) << 3 | (vw.th - 3 - vw.nsv)); vw.kb = (uint8_t)(8 | vw.alpha << 2 | vw.amin);
    if (dtv && q % 7 == 3) { vw.kb = 0; vw.pal = 0; vw.dt = &dtx; vw.dus = q >> 23 & 1 ? 0.5f : 0.0f; vw.dvs = 0.25f; }
    return &vw;
}
static int pal_bind(uint32_t cbp, uint32_t csa, uint32_t cpsm, unsigned ncol) { const uint32_t r = h32(cbp * 31 + csa + gen); S.pal_hit++; return r % 19 == 0 ? -1 : r % 19 == 1 ? -2 : (int)(r & 63); }
static void fDtSetTAParameters(void *h, const void *f, const void *v) { ((uint32_t *)h)[3] ^= 0x55; }
#define never_state(a, b, c, d) ((void)0)
#include STATE_INC
#ifdef GS_BY_CTX
#define GSC(r, x) gs.c[x].r
#else
#define GSC(r, x) gs.r[x]                                    /* a version from before the registers lay by context */
#endif
static int gfx_ok;
#define R(f) (uint32_t)(f)
static void flush(void) { late_end(); tg[0].open = (int)(gen % 3) - 1; zk = gen & 1; if (tg[0].open >= 0) scn[tg[0].open].tr_seen = scn[tg[0].open].pt_seen = 0; }
static uint64_t rs = 1; static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static uint32_t fh(uint32_t h, const void *p, size_t n) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
/* what a serial stands for: the state and its header; the constants without the depth fit's (fk_z), which move under a state that stays */
enum { NV = 25 };
static uint32_t sh[1u << 16][NV];
static void snap(uint32_t *const v) {
    const uint32_t *const h = (const uint32_t *)&cur.hdr; uint32_t z = 2166136261u;
    if (cur.ok) { z = fh(z, &fk.kx, 4); z = fh(z, &fk.ofx, 4); z = fh(z, &fk.ofy, 4); z = fh(z, &fk.ua, 16); z = fh(z, &fk.fogmask, 8); z = fh(z, &fk.mode, 4); z = fh(z, fk.alut, 256); }
    const uint32_t f[NV] = { cur.serial, z, cur.ok, cur.avmin, cur.late, cur.rtt, cur.reads, cur.promoted, cur.pt_need, cur.list, cur.textured, cur.stq, cur.decal, cur.fge, cur.tgt, cur.ztest, cur.clip_en,
        cur.use_fix, cur.force_a, cur.ctx, cur.use_fix ? cur.fixalpha : 0 /* else nobody asks */, h[0], h[1], h[2], h[3] };
    memcpy(v, f, sizeof f);
}
int main(int argc, char **argv) {
    const long dbg = getenv("DBG") ? atol(getenv("DBG")) : -1;   /* the fields after that step */
    const long n = atol(argv[1]); rs = strtoull(argv[2], 0, 0);
    static const uint32_t te[9] = { 0x0000D /* ZTE 0 */, 0x5000D, 0x51001, 0x50000, 0x3000D | 0x800 << 4 >> 4, 0x5080B, 0x30000, 0x10000, 0x5000B | 0x40 << 4 }, al[8] = { 0x44, 0x44, 0x48, 0x68, 0x2A, 0x54, 0x0A, 0x64 };
    for (int i = 0; i < 256; i++) c8lut[i] = i >= 128 ? 255 : (uint8_t)(i * 2);
    for (int i = 0; i < 8; i++) { tg[i].screen = i < 3; tg[i].open = -1; tg[i].latest = i & 1 ? -1 : 0; tg[i].sx = 1.0f; tg[i].sy = 1.0714f; tg[i].pw = 640; tg[i].ph = 480; }
    for (int i = 0; i < 64; i++) { pb[i].ge1 = (uint16_t)h32(i) | (i & 1 ? 0xFFFF : 0); pb[i].ge80 = (uint16_t)h32(i + 99) & pb[i].ge1; }
    tgr_lo = 0x100; tgr_hi = 0x140; tgr_set(0x100, 0x140); tgr_chg = 0;
    for (int c = 0; c < 2; c++) { GSC(frame, c) = 0xA0000; GSC(scissor, c) = 639u << 16 | (uint64_t)447 << 48; GSC(xyoff, c) = 0x7000 | (uint64_t)0x7200 << 32; GSC(test, c) = 0x50000; GSC(zbuf, c) = 0x31000000; }
    gs.prmodecont = 1;
    long ok = 0, again = 0, again_bad = 0;
    for (long t = 0; t < n; t++) {
        const int c = rnd(8) == 0;
        for (int w = rnd(4); w >= 0; w--) {
            const uint32_t k = rnd(64);
            if (k < 30) { SETR(GSC(tex0, c), (uint64_t)(rnd(30) ? 0x400 + rnd(6) * 64 : 0x100 + rnd(8)) | (uint64_t)(rnd(3) ? 0x13 : rnd(2) ? 0x14 : 0) << 20 | (uint64_t)(4 + rnd(4)) << 26 | (uint64_t)(4 + rnd(4)) << 30
                                   | (uint64_t)(rnd(9) != 0) << 34 | (uint64_t)(rnd(9) == 0) << 35 | (uint64_t)rnd(40) << 37 | (uint64_t)rnd(4) << 56); }
            else if (k < 44) { gen++; dirty |= D_UPL; }                                        /* a texture packet */
            else if (k < 47) SETR(GSC(test, c), te[rnd(9)]); else if (k < 50) SETR(GSC(alpha, c), al[rnd(8)] | (uint64_t)(rnd(2) ? 0x80 : rnd(256)) << 32);
            else if (k < 52) SETR(GSC(clamp, c), rnd(16) | (uint64_t)rnd(3) << 14); else if (k == 52) SETR(GSC(tex1, c), rnd(2) << 5 | (uint64_t)rnd(3) << 32);
            else if (k == 53) SETR(GSC(frame, c), (rnd(6) ? 0xA0000 : 0xA0000 + rnd(8)) | (uint64_t)(rnd(4) ? 0 : 0xFFFFFF) << 32 | (uint64_t)rnd(2) << 24);
            else if (k == 54) SETR(GSC(zbuf, c), (uint64_t)(rnd(2) ? 0x31000000 : 0x30000000) | (uint64_t)rnd(2) << 32);
            else if (k == 55) SETR(GSC(scissor, c), (uint64_t)(rnd(2) ? 639 : 300) << 16 | (uint64_t)447 << 48);
            else if (k == 56 && !rnd(6)) SETR(gs.prmodecont, rnd(2)); else if (k == 57) SETR(gs.prmode, rnd(256) << 3);
            else if (k == 58) SETR(GSC(xyoff, c), (uint64_t)(0x7000 | rnd(2) << 4) | (uint64_t)0x7208 << 32); else gs_prim((rnd(5) ? 4 : rnd(7)) | (rnd(8) ? gs.prim & 0x7F8 : (uint32_t)rnd(256) << 3 | 0x10));
        }
        const uint32_t e = rnd(40);
        if (e == 0) { geo.ok = 0; dirty = 1; pt_lock = 0; }                               /* flip */
        else if (e < 4) { zc.ok = rnd(4) != 0; zc.a = (float)rnd(100); zc.b = 2.0f; zc.inv_b = 1.0f / (float)(1 + rnd(9)); fk_z(); }
        else if (e < 6) { zcarry = rnd(2); zk = rnd(2); }
        else if (e < 8) { strm_done = rnd(4); late_tr(); } else if (e == 8) late_end();
        else if (e == 9 && cur.ok && cur.avmin) { pt_lock = 1; dirty = 1; }               /* a vertex below avmin */
        else if (e < 14) { tg[0].open = (int)rnd(3) - 1; }
        else if (e < 17) scn[rnd(2)].tr_seen = (int)rnd(2); else if (e < 20) scn[rnd(2)].pt_seen = (int)rnd(2);
        else if (e < 26) gs_pvr_vu_cull(1 + rnd(3));
        else if (e == 26) tgr_chg = rnd(6) == 0;
        else if (e == 27 && !rnd(3)) { dtv ^= 1; dirty = 1; }
#ifdef HOT
        dtm_any = (uint8_t)dtv; if (rnd(3)) lserial[cur.list] = cur.serial; if (!rnd(50)) lserial[rnd(3)] = 0; if (!rnd(9)) { strm_done = 0; lserial[0] = lserial[1] = lserial[2] = 0; }   /* (a new scene: as strm_close) */ dtm_chg = 0;      /* (dt_any) */
#endif
        if (!dirty) continue;
        const uint32_t s0 = serial_ctr; snap(sh[cur.serial & 0xFFFF]);      /* (as the build finds it: culling, late_tr) */
        build_state();
        ok += cur.ok;
        uint32_t x = fh(2166136261u, &cur.ok, 4), y = 2166136261u;
        x = fh(x, &cur.avmin, 4); x = fh(x, &cur.late, 4); x = fh(x, &cur.rtt, 4); x = fh(x, &cur.reads, 4); x = fh(x, &cur.promoted, 4); x = fh(x, &cur.pt_need, 4);
        if (cur.ok) {
            const int q[] = { cur.list, cur.textured, cur.stq, cur.decal, cur.fge, cur.tgt, cur.ztest, cur.clip_en, cur.use_fix, cur.force_a, cur.ctx, (int)cur.fixalpha };
            x = fh(x, q, sizeof q); x = fh(x, &cur.hdr, 16);
            y = fh(y, &fk.kx, 4); y = fh(y, &fk.ky, 4); y = fh(y, &fk.ofx, 4); y = fh(y, &fk.ofy, 4); y = fh(y, &fk.ua, 16); if (cur.textured) y = fh(y, &fk.uf, 8);
            y = fh(y, &fk.zsub, 12); y = fh(y, &fk.zok, 4); y = fh(y, &fk.zscale, 4); y = fh(y, &fk.zmax, 4); y = fh(y, &fk.fogmask, 8); y = fh(y, &fk.mode, 4); y = fh(y, fk.alut, 256);
        }
        if (dbg == t) { const uint32_t *h = (const uint32_t *)&cur.hdr; fprintf(stderr, "ok %d avmin %u late %d rtt %d reads %x promoted %d pt_need %u list %d tex %d stq %d decal %d fge %d tgt %d zt %d clip %d fix %d fa %d ctx %d fixa %u hdr %08x %08x %08x %08x\n", (int)cur.ok, (unsigned)cur.avmin, (int)cur.late, (int)cur.rtt, (unsigned)cur.reads, (int)cur.promoted, (unsigned)cur.pt_need, cur.list, (int)cur.textured, (int)cur.stq, (int)cur.decal, (int)cur.fge, cur.tgt, (int)cur.ztest, (int)cur.clip_en, cur.use_fix, cur.force_a, cur.ctx, (unsigned)cur.fixalpha, h[0], h[1], h[2], h[3]); }
        printf("%ld %08x %08x %u %u %u %u %u %u %u %u %d\n", t, x, y, S.promoted, S.pt_op, S.pt_keep, S.hits, S.pal_hit, S.no_tex, tg[0].dstates, dc_gfx_stats.shadow_blob, 1);
        if (cur.serial <= s0) {   /* a serial that comes back stands for the same state */
            uint32_t v[NV]; const uint32_t *const w = sh[cur.serial & 0xFFFF]; again++; snap(v);
            if (memcmp(w, v, sizeof v)) { printf("%ld: serial %u for another state\n", t, cur.serial); again_bad++; }
        }
    }
#ifdef HAVE_KB
    fprintf(stderr, "kept %u of %ld, headers again %ld (%ld wrong)\n", rc_s.kt, ok, again, again_bad);
#endif
    return 0;
}
