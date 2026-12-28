/* A noted init (dc_vu1.c note_init) == the init run at once: registers, VU memory, TPC / TOP / ITOP, VIF1 state and the PRMODE writes at every point where
 * the registers are asked for; uploads known by address (dc_vu1_prog) == the micro memory map by a clear and a fill of 2048 entries.  The game's
 * image at its own addresses, random constants; constants changed after the init, translated and native batches behind it, batches the strips took in between,
 * inits that are not noted.  strip_part.h (note_eq.sh: rows() and lights() of dc_strip.c as they are): what they take from VU memory == what the registers of
 * the init give (ref_rows: the strips' code before the inits were noted).  live(): no program reads a register that neither its own init nor its batch has set,
 * so a noted init that another init replaces is not missed.  TEST ONLY, host: tests/vu1/note_eq.sh, which also breaks the sources one at a time. */
#define dc_dma_chain_serial test_serial
#ifndef VU1_C
#define VU1_C "../../src/platform/dc_vu1.c"
#endif
#include VU1_C
#include <math.h>
#include "strip_part.h"
#include <sys/mman.h>
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32]; const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
static uint32_t h, prm, n_noted;
/* (a NaN, which no VU has: a garbage batch wrote over a constant: which of two operands gives its bits is the host compiler's choice) */
static void hw(const void *p, size_t n) { const uint32_t *w = p; for (n /= 4; n; n--, w++) h = (h ^ ((*w << 1) > 0xFF000000u ? 0x7FC00000u : *w)) * 16777619u; }
int gs_pvr_prmode(uint32_t v) { prm = v & 0x7FF; return 1; }
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { if (qwc == 2 && (uint8_t)p[3] == 0x1B) prm = p[2] & 0x7FF; else hw(p, qwc * 16); }
uint32_t dc_strip_run(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *a, const struct dc_nnmesh_pk *t, uint32_t n, const uint32_t **p, const uint32_t o[2]) { return 0; }
uint32_t dc_strip_rec(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *a, const uint32_t **p, const uint32_t o[2]) { return 0; }
uint32_t dc_strip_lit(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *a, const uint32_t o[2]) { return 0; }
uint32_t dc_skin_run(dc_vu1_t *v, uint32_t f, const uint32_t *a, uint32_t n, uint32_t b, const struct dc_nm1_ev *r, const uint32_t t[2], const struct dc_nm1_part *p) { return 0; }
static uint32_t rs; static uint32_t rn(void) { rs = rs * 1664525u + 1013904223u; return rs >> 8; }
static float rf(void) { const uint32_t r = rn(); return r % 9 == 0 ? 0.0f : r % 9 == 1 ? -0.0f : ((int)(r & 0xFFFF) - 32768) * 0.013f; }
static const uint32_t *pr[512]; static uint32_t np;
static uint16_t ref[2048];
static void ref_up(uint32_t a, uint32_t n, int idx) {
    for (uint32_t i = 0; i < n; i++) { const uint16_t o = ref[(a + i) & 2047]; if (o != 0xFFFF) for (int j = 0; j < 2048; j++) if (ref[j] == o) ref[j] = 0xFFFF; }
    if (idx >= 0) for (uint32_t i = 0; i < n; i++) ref[(a + i) & 2047] = (uint16_t)idx;
}
static uint32_t cl = 4, wl = 4, n_two;
static int kind;
static void cons(uint32_t ad, uint32_t n) {
    uint32_t w[4 * 40]; w[0] = 0x01000404u; w[1] = w[2] = 0; w[3] = 0x6C000000u | n << 16 | ad;
    for (uint32_t i = 0; i < 4 * n; i++) ((float *)w)[4 + i] = rf();
    if (dc_vu1_packet(w, n + 1, &cl, &wl) != DC_PKT_CONST) abort();
}
/* the same by a plain UNPACK: the general one or the VIF1 path's */
static void plain(uint32_t ad, uint32_t n) {
    uint32_t w[2 + 4 * 40]; unsigned vc[128] = { 0 }, ub = 0, mb = 0; w[0] = 0x01000101u; w[1] = 0x6C000000u | n << 16 | ad;
    for (uint32_t i = 0; i < 4 * n; i++) ((float *)w)[2 + i] = rf();
    if (rn() & 1) { dc_vu1_vifcode(w[0], NULL, 0); dc_vu1_vifcode(w[1], w + 2, 4 * n); }
    else if (dc_vu1_vif1_run(w, 2 + 4 * n, vc, &ub, &mb, &cl, &wl) != 2 + 4 * n) abort();
}
static uint32_t n_plain, n_sd, n_sdno;
static uint32_t bad_map, n_batch, n_after, n_late, n_other, n_rows, n_rowbad, n_rowno;
/* a program's constants as the strips accept them: limits, scales, colours not negative */
static void good(void) {
    uint32_t w[4 * 40]; float *const f = (float *)w;
    static const struct { uint16_t a, n; } g[7] = { { 218, 3 }, { 496, 8 }, { 506, 2 }, { 508, 4 }, { 730, 2 }, { 1008, 8 }, { 1016, 8 } };
    for (int k = 0; k < 7; k++) {
        const uint32_t n = g[k].n; w[0] = 0x01000404u; w[1] = w[2] = 0; w[3] = 0x6C000000u | n << 16 | g[k].a;
        for (uint32_t i = 0; i < 4 * n; i++) f[4 + i] = g[k].a == 496 || g[k].a == 1016 ? fabsf(rf()) * 0.01f : rf();
        float *const q = f + 4;
        if (k == 0) w[4 + 8] = 1;                                                                                    /* 220 */
        if (k == 1) { q[13] = 255.0f; q[14] = 100.0f; q[29] = 255.0f; q[30] = 100.0f; }                               /* 499, 503: caps */
        if (k == 2) { q[2] = rn() % 3 ? (rn() & 1 ? 1.0f : -1.0f) : 0.0f; q[3] = 0.5f + (rn() & 7); q[7] = 1000.0f + (rn() & 255); }
        if (k == 4) q[3] = 1.0f;
        if (k == 5) for (int c = 0; c < 2; c++) { q[16 * c + 2] = q[16 * c + 6] = q[16 * c + 10] = 0.0f; q[16 * c + 14] = 1.0f; }
        if (k == 6) { for (int c = 0; c < 8; c++) q[4 * c + 3] = 0.0f; q[15] = 1.0f; q[31] = 50.0f; }
        if (dc_vu1_packet(w, n + 1, &cl, &wl) != DC_PKT_CONST) abort();
    }
}
#define EQ(a, b) eq((const float *)&(a), (const float *)&(b), sizeof(a) / 4)
static int eq(const float *a, const float *b, size_t n) { for (; n--; a++, b++) if (*a != *b && !(*a != *a || *b != *b)) return 0; return 1; }   /* (+0 == -0: the no-clip init adds zeros; NaN, which no VU has: a garbage batch wrote over a constant) */
/* the skinned programs without the clip library (dc_strip.h DC_STRIP_SKNC) */
static uint32_t SKNC(const uint32_t key) { return key == 0x9e9caa29u ? DC_STRIP_SKIN2 | DC_STRIP_SKNC : key == 0xa653623fu ? DC_STRIP_SKIN1 | DC_STRIP_SKNC : key == 0x45490daeu ? DC_STRIP_SKINC2 | DC_STRIP_SKNC : key == 0x6d14ad84u ? DC_STRIP_SKINC1 | DC_STRIP_SKNC : 0; }
/* rows() asked first, with the init noted; then the registers */
static void rows_check(const uint32_t key) {
    uint32_t fam = key == 0x6acba9e3u ? 1 : key == 0xc7a466dau ? 2 : key == 0x51e3322au ? 3 | 8 : key == 0x3c86d23cu ? 4 | 8 : key == 0x1a472631u ? DC_STRIP_SKINC2 : key == 0xeb12b6d1u ? DC_STRIP_SKINC1 : key == 0xdb955cfau ? 1 | 8 : key == 0xfa46111fu ? 1 | 8 | 32
        : key == 0x41493c4eu ? 2 | 8 : key == 0x5914e443u ? 2 | 8 | 32 : key == 0x3948d9adu ? 1 | 8 | 16 : key == 0x45920168u ? 1 | 8 | 16 | 32
        : key == 0x7b747471u ? 2 | 8 | 16 : key == 0x61ab6261u ? 2 | 8 | 16 | 32 : SKNC(key);
    if (!fam) { dc_vu1_sync(); return; }
    if ((fam & 7) >= DC_STRIP_SKIN2) fam &= ~(uint32_t)DC_STRIP_LIT;
    if (!STALE(&dc_vu1, fam)) { dc_vu1_sync(); return; }                       /* (as dc_strip_run: the rows there are taken) */
    const int r = rows(&dc_vu1, fam);
    memcpy(&S1, &S, sizeof S); R1 = *S.r; memcpy(&SL1, &SL, sizeof SL);
    dc_vu1_sync();
    const int o = ref_rows(&dc_vu1, fam);
    if (!r) { n_rowno += (uint32_t)o; return; }
    n_rows++;
    const dc_rows_t *const r_ = S.r;
    int ok = o && EQ(r_->R, R1.R) && EQ(r_->uv, R1.uv) && EQ(r_->fa, R1.fa) && EQ(r_->fb, R1.fb) && r_->lo == R1.lo && r_->hi == R1.hi && r_->cull == R1.cull && r_->orth == R1.orth;
    if (fam & DC_STRIP_ENV) ok = ok && EQ(S.E, S1.E);
    if ((fam & DC_STRIP_LIT) || (fam & 7) == DC_STRIP_SKIN2 || (fam & 7) == DC_STRIP_SKIN1) ok = ok && EQ(SL.L, SL1.L) && EQ(SL.C, SL1.C) && SL.a == SL1.a;
    if (fam & DC_STRIP_LIT) ok = ok && EQ(SL.N, SL1.N);
    n_rowbad += (uint32_t)!ok;
    memcpy(&S, &S1, sizeof S); *S.r = R1; memcpy(&SL, &SL1, sizeof SL);
}
static const struct { uint32_t key, cont; } conts[] = { { 0x9e9caa29u, 146 }, { 0xa653623fu, 124 }, { 0x45490daeu, 136 }, { 0x6d14ad84u, 115 }, { 0x1a472631u, 141 }, { 0xeb12b6d1u, 120 }, { 0xc7a466dau, 96 }, { 0xd8dd38e2u, 96 }, { 0x41493c4eu, 110 }, { 0x5914e443u, 112 }, { 0x51e3322au, 196 }, { 0x3c86d23cu, 170 },
    { 0x6acba9e3u, 93 }, { 0xc515657bu, 93 }, { 0xdb955cfau, 96 }, { 0xfa46111fu, 98 }, { 0x3948d9adu, 107 }, { 0x45920168u, 110 }, { 0x95a108bbu, 187 }, { 0xbca5ca92u, 187 }, { 0x03863a48u, 191 }, { 0x1ff34e24u, 191 }, { 0x7b747471u, 120 }, { 0x61ab6261u, 120 } };
/* what is left where the strips took a batch (dc_nnmesh_run, dc_strip_run) */
static void strips_took(const uint32_t key) {
    uint32_t ct = 0; for (size_t i = 0; i < sizeof conts / sizeof conts[0]; i++) if (conts[i].key == key) ct = conts[i].cont;
    const uint32_t first = dc_vu1.tpc != ct;
    dc_vu1.tops = vif.tops_cur; dc_vu1.itop = vif.itops; vif.dbf ^= 1; vif.tops_cur = (vif.base + (vif.dbf ? vif.offset : 0)) & 0x3FF;
    dc_vu1.tpc = ct;
    if ((key == 0x3948d9adu || key == 0x45920168u) && first) memcpy(dc_vu1.vf[28], &dc_vu1.mem[1008], 64);
    if (kind == 5 && first) memcpy(dc_vu1.vf[28], &dc_vu1.mem[1012], 64);
    if (kind != 3 && kind != 5 && !dc_vu1_noted) { memcpy(dc_vu1.vf[16], &dc_vu1.mem[506], 16); dc_vu1.vi[6] = 506; dc_vu1.vi[7] = dc_vu1.tops & 0xFFFF; dc_vu1.i = 255.0f; }
}
static void batch_mem(void) {
    dc_vq_t *const m = dc_vu1.mem + vif.tops_cur; const uint32_t n = 3 + rn() % 20;
    m[0].u[0] = 0x8000u | n; m[0].u[1] = 0x300E4000u; m[0].u[2] = 0x412; m[0].u[3] = 0;
    for (uint32_t i = 0; i < 12 * n; i++) m[1].f[i] = rf() * 0.01f;
}
/* a batch as the game sends it, for the program's handler (dc_sd.h, shape P / L) */
static void sd_batch(const int note, const int lit) {
    static uint32_t w[256] __attribute__((aligned(16))); unsigned vc[128] = { 0 }, ub = 0, mb = 0;
    const uint32_t n = 3 + rn() % 20, nn = n << 16, i0 = dc_vu1_stats.unpack; uint32_t *p = w;
    *p++ = 0x01000404u; *p++ = 0x6C028000u; *p++ = n; *p++ = 0; *p++ = 0; *p++ = n * 208; *p++ = 0x8000u | n; *p++ = 0x300E4000u; *p++ = 0x412; *p++ = 0;
    *p++ = 0x01000103u; *p++ = 0x68008002u | nn; for (uint32_t i = 0; i < 3 * n; i++) *(float *)p++ = rf() * 0.01f;
    if (lit) { *p++ = 0x68008003u | nn; for (uint32_t i = 0; i < 3 * n; i++) *(float *)p++ = rf() * 0.002f; }
    else { *p++ = 0x6E00C003u | nn; for (uint32_t i = 0; i < n; i++) *p++ = rn() * 251u; }
    *p++ = 0x65008004u | nn; for (uint32_t i = 0; i < n; i++) *p++ = rn() * 251u;
    *p++ = 0x17000000u;
    const uint32_t c0 = sd_pm_n[0] + sd_pm_n[1]; (void)i0;
    if (dc_vu1_vif1_run(w, (uint32_t)(p - w), vc, &ub, &mb, &cl, &wl) != (uint32_t)(p - w)) abort();
    if (note) { if (sd_pm_n[0] + sd_pm_n[1] != c0) n_sd++; else n_sdno++; }
}
static uint32_t out[1 << 20], nout;
/* the registers the init of `kind` sets (another program's leftovers in the others are nobody's): the words equal after it from two different states */
static uint8_t sets[7][offsetof(dc_vu1_t, mem) / 4];
static void sets_find(void) {
    static dc_vu1_t t[2];
    for (int k = 0; k < 7; k++) {
        for (int j = 0; j < 2; j++) {
            for (size_t i = 0; i < sizeof t[j] / 4; i++) ((float *)&t[j])[i] = i < offsetof(dc_vu1_t, mem) / 4 ? 3.0f + i + 100000.0f * j : 1.0f + i % 977;
            memset(t[j].vf[0], 0, 16); t[j].vf[0][3] = 1.0f; t[j].vi[0] = 0; dc_vu1_kgen++;
            dc_vu1n_init_regs(&t[j], k);
        }
        for (size_t i = 0; i < sizeof sets[k]; i++) sets[k][i] = ((uint32_t *)&t[0])[i] == ((uint32_t *)&t[1])[i];
    }
}
static void snap(void) { h = 2166136261u; for (size_t i = 0; i < sizeof sets[0]; i++) if (sets[kind][i]) hw((uint32_t *)&dc_vu1 + i, 4);
    hw(&dc_vu1.tpc, 4); hw(&dc_vu1.tops, 4); hw(&dc_vu1.itop, 4); hw(dc_vu1.mem, sizeof dc_vu1.mem); hw(&vif, sizeof vif); hw(&prm, 4); out[nout++] = h; }
/* the clip library's copy of VF31-9 at TOP + 473: registers the init does not set are nobody's there either */
static void copy_clear(void) {
    for (uint32_t k = 9; k < 32; k++) for (uint32_t c = 0; c < 4; c++)
        if (!sets[kind][offsetof(dc_vu1_t, vf) / 4 + 4 * k + c]) dc_vu1.mem[473 + 31 - k].u[c] = dc_vu1.mem[985 + 31 - k].u[c] = 0;
}
static int translated(const uint32_t key) { (void)key; return 1; }
/* every program, of one part and of more, the clip library in its place: its init and two batches from two register states that differ in what the noted inits set:
 * the same memory and GIF data, or it reads what such an init left and a noted one, replaced, has not.  The clip library saves VF9-31 in VU memory and puts them back:
 * a difference that is gone with VF9-12 equal is that copy only (`saved`), and the program itself must not load them (note_eq.sh cannot see that: docs/VU1.md) */
static const uint32_t *mp[64]; static uint32_t nmp;
static uint32_t walk(const uint32_t *p, const int load) {   /* number of MPG codes of the packet p, 0: not one */
    const uint32_t qw = p[0] & 0xFFFF, *b = p + 4, *const e = b + 4 * qw; uint32_t c = 0;
    if ((uintptr_t)e > 0x818000 || !qw || p[0] >> 16 & 0xFFF || (p[4] | p[5] | p[6])) return 0;
    while (b < e) {
        const uint32_t x = *b++, k = x >> 16 & 0xFF ? x >> 16 & 0xFF : 256;
        if (!x) continue;
        if (x >> 24 != 0x4A || b + 2 * k > e) return 0;
        if (load) mpg(x & 0xFFFF, b, 2 * k);
        b += 2 * k; c++;
    }
    return c;
}
#define CLIP_LIB ((const uint32_t *)0x702700)
static uint32_t keep[offsetof(dc_vu1_t, mem) / 4];
/* the hash of one run (every program ends, whatever its data: no time limit, which would make the result depend on the load of the machine); j: the register state; same: VF9-12 equal in both */
static uint32_t live1(const uint32_t *const p, const uint32_t seed, const int j, const int same) {
    rs = seed; nout = 0; dc_vu1_init(); memset(&dc_vu1, 0, sizeof dc_vu1); dc_vu1_native_on = (int)(seed & 1); dc_vu1_kgen += 5;
    memset(note_k, 1, sizeof note_k);
    walk(CLIP_LIB, 1); walk(p, 1);
    if (prog_at(0) == SEG_NONE) return 1;                         /* a part loaded behind another one */
    for (uint32_t k = 1; k < 1024; k++) for (int c = 0; c < 4; c++) dc_vu1.mem[k].f[c] = rf();
    good();
    for (int k = 1; k < 32; k++) for (int c = 0; c < 4; c++) dc_vu1.vf[k][c] = 1.0f + 0.25f * (float)((k * 4 + c) * (j && !(same && k >= 9 && k <= 12) ? 7 : 3) % 113);
    for (int k = 1; k < 16; k++) dc_vu1.vi[k] = (uint32_t)(300 + k * (j ? 13 : 5));
    for (int c = 0; c < 4; c++) dc_vu1.acc[c] = 2.0f + (float)(j * 9 + c);
    const size_t fog28 = offsetof(dc_vu1_t, vf) / 4 + 4 * 28;     /* (kind 4's VF28 / VF29: loaded when it is noted) */
    if (j) { for (size_t k = 0; k < sizeof sets[0]; k++) if (!(sets[0][k] | sets[1][k] | sets[2][k] | sets[3][k] | (sets[4][k] && (k < fog28 || k >= fog28 + 8)) | sets[5][k] | sets[6][k])) ((uint32_t *)&dc_vu1)[k] = keep[k]; }   /* (only what a noted init would have set) */
    else memcpy(keep, &dc_vu1, sizeof keep);
    dc_vu1.vf[0][0] = dc_vu1.vf[0][1] = dc_vu1.vf[0][2] = 0.0f; dc_vu1.vf[0][3] = 1.0f; dc_vu1.vi[0] = 0;
    dc_vq_t *const m = dc_vu1.mem;
    m[504].u[0] = 0x8001; m[504].u[1] = 0x10000000u; m[504].u[2] = 0xE; m[504].u[3] = 0; m[505].u[0] = 0x55; m[505].u[1] = 0; m[505].u[2] = 0x1B; m[505].u[3] = 0;
    const uint32_t w[4] = { 0x03000000u, 0x02000000u | 512, 0x14000000u, 0 };
    prm = 0; h = 2166136261u; batch_mem();
    if (dc_vu1_packet(w, 1, &cl, &wl) != DC_PKT_INIT) abort();
    for (int b = 0; b < 2; b++) { batch_mem(); dc_vu1_vifcode(0x17000000u, NULL, 0); }
    dc_vu1_sync(); hw(dc_vu1.mem, sizeof dc_vu1.mem); hw(&dc_vu1.tpc, 4); hw(&prm, 4);
    return h;
}
static uint32_t live_seed = 78;
static uint32_t live(void) {
    uint32_t dep = 0, ran = 0, saved = 0;
    for (uint32_t i = 0; i < np + nmp; i++) {
        const uint32_t *const p = i < np ? pr[i] : mp[i - np];
        if (p[7] & 0x7FF) continue;                               /* a later part or the library */
        for (uint32_t s = 0; s < 6; s++) {
            const uint32_t seed = live_seed + s * 31 + i * 1014, a = live1(p, seed, 0, 0), b = live1(p, seed, 1, 0);
            ran++;
            if (a == b) continue;
            if (live1(p, seed, 1, 1) == a) { saved++; continue; }
            printf("live: program %08lx (seed %u) depends on registers from before its init\n", (unsigned long)dc_vu1_progs[prog_at(0)].key, s); dep++;
        }
    }
    printf("live: %u programs of one part, %u of more; %u pairs of runs; %u depend on older registers, %u more in the clip library's copy of VF9-12 only\n",
           np, nmp, ran, dep, saved);
    return dep;
}
static void pass(const int note, const uint32_t seed) {
    rs = seed; nout = 0; dc_vu1_init(); memset(&dc_vu1, 0, sizeof dc_vu1); dc_vu1.vf[0][3] = 1.0f; memset(&ng, 0, sizeof ng); dc_vu1_kgen += 5; memset(ref, 0xFF, sizeof ref); prm = 0; dc_vu1_native_on = 1;
    memset(note_k, note ? 0 : 1, sizeof note_k);
    for (uint32_t i = 0; i < 6000; i++) {
        const uint32_t r = rn() % 16;
        if (r == 5 && rn() % 8 == 0) {               /* words without a translation, anywhere: they take out what they touch */
            uint32_t w[1 + 512]; const uint32_t k = 1 + rn() % 256, a = rn() & 0x7FF;
            for (uint32_t j = 0; j < 2 * k; j++) w[1 + j] = rn();
            dc_vu1_vifcode(0x4A000000u | (k & 0xFF) << 16 | a, w + 1, 2 * k); ref_up(a, k, -1);
        }
        if (r < 4) {
            const uint32_t two = rn() % 3 == 0, *p = two ? mp[rn() % 2 ? rn() % nmp : rn() % 4 * 5 % nmp] : pr[rn() % 4 ? rn() % np : rn() % 6 * 7 % np], n = p[0] & 0xFFFF;
            const uint32_t parts = two ? walk(p, 0) : 1, *q = p + 7; uint32_t m = 0;
            for (uint32_t i = 0; i < parts; i++) {   /* (MPG at an odd word, its data at an even one) */
                while (!*q) q++;
                const uint32_t k = *q >> 16 & 0xFF ? *q >> 16 & 0xFF : 256;
                ref_up(*q & 0xFFFF, k, find_prog(hash_chunk(*q & 0xFFFF, q + 1, 2 * k))); q += 1 + 2 * k; m += k;
            }
            const uint32_t g = dc_vu1_prog(p + 4, n);
            if (g != (parts > 2 ? 0 : m)) { printf("dc_vu1_prog %p: %u of %u instructions\n", (void *)p, g, m); abort(); }
            if (!g) walk(p, 1);                      /* (the library: its codes one by one) */
            n_two += parts == 2;
            if (rn() % 4 == 0) for (uint32_t a = 0; a < 2048; a++) bad_map += ref[a] != prog_at(a) || ref[a] != prog_at(a + 2048);
        } else if (r < 6) cons(508, 4); else if (r == 6) cons(1016, 8); else if (r == 7) cons(496, 4 + rn() % 5);
        else if (r == 8) { cons(218, 2); cons(730, 2); cons(1008, 4); } else if (r == 9) { cons(506, 2); const uint32_t w[4] = { 0x20000000u, rn(), 0, 0 }; dc_vu1_packet(w, 1, &cl, &wl); }
        if (r >= 8 && prog_at(0) != SEG_NONE) {
            dc_vq_t *const m = dc_vu1.mem;           /* the PRMODE packet, the clip words */
            m[504].u[0] = 0x8001; m[504].u[1] = 0x10000000u; m[504].u[2] = 0xE; m[504].u[3] = 0; m[505].u[0] = rn() & 0x7FF; m[505].u[1] = 0; m[505].u[2] = 0x1B; m[505].u[3] = 0;
            const uint32_t w[4] = { 0x03000000u, 0x02000000u | 512, 0x14000000u, 0 }, key = dc_vu1_progs[prog_at(0)].key;
            const int k1 = dc_vu1n_init_kind(key);
            if (k1 < 0) {                            /* an init that is never noted, after one that may be */
                if (rn() % 4 || !translated(key)) continue;
                n_other += (uint32_t)note;
                if (dc_vu1_packet(w, 1, &cl, &wl) != DC_PKT_INIT) abort();
                h = 2166136261u; hw(dc_vu1.mem, sizeof dc_vu1.mem); hw(&dc_vu1.tpc, 4); hw(&dc_vu1.tops, 4); hw(&vif, sizeof vif); hw(&prm, 4); out[nout++] = h;
                kind = -1; continue;
            }
            kind = k1;
            if (rn() & 1) good();
            if (dc_vu1_packet(w, 1, &cl, &wl) != DC_PKT_INIT) abort();
            if (note && dc_vu1_noted) n_noted++;
            const uint32_t q = rn() % 6, took = rn() % 3, late = rn() % 3 == 0, nb = 1 + rn() % 3;
            if (q == 0) { if (rn() & 1) dc_vu1_vifcode(0x06000000u, NULL, 0); dc_vu1_sync(); snap(); continue; }
            if (q == 1) { h = 2166136261u; hw(dc_vu1.mem, sizeof dc_vu1.mem); hw(&dc_vu1.tpc, 4); hw(&dc_vu1.tops, 4); hw(&vif, sizeof vif); hw(&prm, 4); out[nout++] = h; continue; }
            if (q == 2) { if (note) rows_check(key); else dc_vu1_sync(); snap(); continue; }
            if (key != 0xd8dd38e2u && key != 0xc515657bu) for (uint32_t b = 0; b < took; b++) strips_took(key);   /* (those two: no strips) */
            h = 2166136261u;
            if (late) {                              /* constants after the init, with no other init: the program has the old ones in its registers */
                static const uint16_t la[10][2] = { { 221, 1 }, { 221, 4 }, { 508, 4 }, { 496, 4 }, { 218, 2 }, { 506, 2 }, { 730, 2 }, { 1016, 8 }, { 1008, 4 }, { 1012, 4 } };
                for (uint32_t c = 1 + rn() % (rn() % 8 ? 3 : 14); c--;) { const uint32_t z = rn() % 10; if (rn() % 4) cons(la[z][0], la[z][1]); else { plain(la[z][0], la[z][1]); n_plain += (uint32_t)note; } }
                n_late += (uint32_t)note;
            }
            if (note && late && took) rows_check(key);  /* rows asked for after the change: none, or the old constants' */
            if (kind == 2 || kind == 6 || SKNC(key) || q == 3) { dc_vu1_sync(); snap(); continue; }   /* (skinned: a batch needs its bones; the registers say it) */
            if (q == 4) for (uint32_t b = 0; b < nb; b++) sd_batch(note, key == 0x41493c4eu || key == 0x5914e443u || key == 0x3948d9adu || key == 0x45920168u || kind >= 4);
            else for (uint32_t b = 0; b < nb; b++) { batch_mem(); dc_vu1_vifcode(0x17000000u, NULL, 0); }
            n_batch += (uint32_t)note; if (took) n_after += (uint32_t)note;
            dc_vu1_sync(); copy_clear(); hw(dc_vu1.mem, sizeof dc_vu1.mem); hw(&dc_vu1.tpc, 4); hw(&prm, 4); out[nout++] = h;
        }
    }
}
/* the native init of every kind == the translated program's: every register, VU memory, TPC, PRMODE; from random registers, twice (the second with the same inputs) */
static uint32_t init_eq(void) {
    static dc_vu1_t a, b; uint32_t n = 0, bad = 0;
    for (uint32_t i = 0; i < np; i++) {
        dc_vu1_init(); walk(pr[i], 1);
        if ((pr[i][7] & 0x7FF) || prog_at(0) == SEG_NONE || dc_vu1n_init_kind(dc_vu1_progs[prog_at(0)].key) < 0) continue;
        const uint32_t key = dc_vu1_progs[prog_at(0)].key; memset(note_k, 1, sizeof note_k);
        for (uint32_t s = 0; s < 200; s++) {
            rs = s * 977 + i;
            if (!(s & 1)) for (size_t k = 0; k < sizeof dc_vu1 / 4; k++) ((float *)&dc_vu1)[k] = rf();
            else for (int k = 13; k < 32; k++) for (int c = 0; c < 4; c++) dc_vu1.vf[k][c] = rf();
            for (int k = 0; k < 16; k++) dc_vu1.vi[k] = k ? rn() & 0xFFFF : 0;
            dc_vu1.vf[0][0] = dc_vu1.vf[0][1] = dc_vu1.vf[0][2] = 0.0f; dc_vu1.vf[0][3] = 1.0f; dc_vu1.clip = 0; if (!(s & 1)) dc_vu1_kgen++;
            dc_vq_t *const m = dc_vu1.mem; m[504].u[0] = 0x8001; m[504].u[1] = 0x10000000u; m[504].u[2] = 0xE; m[504].u[3] = 0; m[505].u[0] = rn() & 0x7FF; m[505].u[1] = 0; m[505].u[2] = 0x1B; m[505].u[3] = 0;
            memcpy(&a, &dc_vu1, sizeof a); const uint32_t g = dc_vu1_kgen;
            dc_vu1_native_on = 0; prm = 0; start_program(0); dc_vu1_sync(); const uint32_t p0 = prm; memcpy(&b, &dc_vu1, sizeof b);
            memcpy(&dc_vu1, &a, sizeof a); dc_vu1_kgen = g; dc_vu1_native_on = 1; prm = 0; start_program(0); dc_vu1_sync(); n++;
            uint32_t x = p0 != prm; size_t w = 0;
            for (size_t k = 0; k < sizeof b / 4; k++) if (!eq((float *)&b + k, (float *)&dc_vu1 + k, 1)) { if (!x) w = k; x++; }
            if (x && bad++ < 5) printf("init %08lx case %u: %u words, first %lu (memory from %lu): %08lx, translated %08lx\n", (unsigned long)key, s, x, (unsigned long)w, (unsigned long)(offsetof(dc_vu1_t, mem) / 4), (unsigned long)((uint32_t *)&dc_vu1)[w], (unsigned long)((uint32_t *)&b)[w]);
        }
    }
    printf("init_eq: %u native inits against the translated ones, %u differing\n", n, bad);
    return bad | !n;
}
/* the lights kept from one lit mesh to the next (dc_strip.c LS): constants through put_const, one group at a time or none, most often the matrix, then rows() for some lit program;
 * its lights and environment rows against those of a second rows() that keeps nothing */
static float kf(void) { return (float)(rn() % 1000 + 1) / 512.0f; }
static uint32_t kept_eq(void) {
    rs = 28;
    static const uint8_t fams[8] = { 1 | 8, 1 | 8 | 32, 2 | 8, 2 | 8 | 32, 1 | 8 | 16, 1 | 8 | 16 | 32, 2 | 8 | 16, 2 | 8 | 16 | 32 };
    static const uint16_t at[9] = { 508, 1016, 1020, 496, 1008, 730, 218, 506, 508 }, len[9] = { 4, 4, 4, 4, 4, 2, 2, 2, 8 };
    uint32_t n = 0, kept = 0, bad = 0, fam = fams[0];
    dc_vu1_init(); memset(&dc_vu1, 0, sizeof dc_vu1); LS.key = 0;
    dc_vu1.mem[220].u[0] = dc_vu1.mem[221].u[0] = 1;
    for (uint32_t t = 0; t < 200000; t++) {
        const uint32_t k = t < 8 ? t : rn() % 3 ? 0 : rn() % 9, a = at[k];
        float q[8][4] __attribute__((aligned(16)));
        if (k < 8 && (t < 8 || rn() % 8)) {
            for (int i = 0; i < 8; i++) for (int j = 0; j < 4; j++) q[i][j] = kf();
            if (a >= 1008) for (int i = 0; i < 4; i++) q[i][3] = i == 3 ? 1.0f : 0.0f;
            if (a == 1008) for (int i = 0; i < 4; i++) q[i][2] = i == 3 ? 1.0f : 0.0f;
            if (a == 496) q[3][1] = 255.0f;
            if (a == 730) q[0][3] = 1.0f;
            if (a == 506) { q[0][2] = 0.0f; q[0][3] = 0.5f; q[1][3] = 9.0f; }
            put_const(a, (const uint32_t *)(const void *)q, len[k]);
        }
        if (rn() % 2) dc_vu1_kgen += DC_KGEN_MAT;                /* (a noted init) */
        if (rn() % 4 == 0) fam = fams[rn() % 8];
        if (t < 8) continue;
        dc_vu1_cnew = 0;
        const uint32_t had = LS.key == fam && !((LS.gen ^ dc_vu1_kgen) & DC_KGEN_LIT);
        const int r1 = rows(&dc_vu1, fam);
        memcpy(&SL1, &SL, sizeof SL); memcpy(&S1, &S, sizeof S);
        LS.key = 0;
        const int r2 = rows(&dc_vu1, fam);
        n += r1; kept += had & r1;
        if (r1 != r2 || !r1 || memcmp(SL.L, SL1.L, 64) || memcmp(SL.C, SL1.C, 64) || memcmp(SL.N, SL1.N, 64) || SL.a != SL1.a || ((fam & 16) && memcmp(S.E, S1.E, sizeof S.E))) bad++;
    }
    printf("kept_eq: %u lit meshes, %u with the lights of the mesh before, %u differing\n", n, kept, bad);
    return bad | !kept;
}
int main(int c, char **v) {
    if (c > 2 && !strcmp(v[2], "kept")) return kept_eq() != 0;      /* note_eq IMAGE kept: that part alone */
    FILE *f = fopen(v[1], "rb"); if (!f) return 2;
    uint8_t *im = mmap((void *)0xD0000, 0x7A3000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (im != (void *)0xD0000) { perror("mmap"); return 2; }
    fseek(f, 0x200, SEEK_SET); if (fread(im, 1, 0x7A2C00, f) != 0x7A2C00) return 2;
    for (uint32_t a = 0x6FF200; a < 0x818000; a += 16) {
        const uint32_t *p = (const uint32_t *)(uintptr_t)a, q = p[0] & 0xFFFF, d = p[7], k = d >> 16 & 0xFF ? d >> 16 & 0xFF : 256;
        if (d >> 24 == 0x4A && !(p[4] | p[5] | p[6]) && q == (2 * k + 4 + 3) / 4 && np < 512) pr[np++] = p;
    }
    for (uint32_t a = 0x6FF200; a < 0x818000 && nmp < 64; a += 16) { const uint32_t *p = (const uint32_t *)(uintptr_t)a; if (p[7] >> 24 == 0x4A && walk(p, 0) > 1) mp[nmp++] = p; }
    sets_find();
    if (c > 3) { live_seed = strtoul(v[3], NULL, 0); return live() != 0; }     /* note_eq IMAGE live SEED: that part alone */
    for (int k = 0; k < 7; k++) { unsigned q = 0; for (size_t i = 0; i < sizeof sets[k]; i++) q += sets[k][i]; printf("init %d sets %u register words\n", k, q); }
    static uint32_t o2[1 << 20]; uint32_t bad = 0, n = 0;
    for (uint32_t s = 1; s <= 8; s++) {
        pass(0, s * 7919); memcpy(o2, out, sizeof out[0] * nout); const uint32_t n1 = nout;
        pass(1, s * 7919); if (n1 != nout) bad++;
        for (uint32_t i = 0; i < nout; i++) if (o2[i] != out[i]) { if (!bad) printf("seed %u snapshot %u of %u\n", s, i, nout); bad++; }
        n += nout;
    }
    printf("note_eq: %u programs, %u noted inits, %u snapshots, %u differing; micro memory map: %u differing (%u uploads in two parts); words %u\n", np, n_noted, n, bad, bad_map, n_two, pk_bad);
    printf("  batches behind an init %u, after strips %u, constants changed in between %u (asked for %u), other inits %u; rows() %u, differing %u, declined %u\n", n_batch, n_after, n_late, note_lost, n_other,
           n_rows, n_rowbad, n_rowno);
    printf("  constants by a plain UNPACK %u; batches for a handler %u, for programs without one %u\n", n_plain, n_sd, n_sdno);
    const uint32_t dep = init_eq() + kept_eq() + (c > 2 ? 0 : live());
    return (bad | bad_map | n_rowbad | dep) != 0 || !n_noted || !n_rows || !n_late || !n_other || !n_plain || !n_sd;
}
