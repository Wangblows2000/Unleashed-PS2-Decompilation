/* VU1 differential test (host): reference interpreter (vu1ref.c) vs tools/vu1c.py translated chunks driven by the
 * real runtime src/platform/dc_vu1.c (MPG hash match, seg_at dispatch, XGKICK sizing).
 *   vu1diff <units.txt> [-u unit] [-e entry] [-s seeds] [-m modes(RZHN)] [-r runs] [-S stalls(0|1)] [-v n] [-V n]
 *           [-c covfile] [-t] [-x <mode><seed>] [-D benchfile] [-E] [-C] [-L maxcycles]
 * Modes: R realistic floats/ints, Z w=0 often, H finite edge values (huge, tiny, denormal, +-0), N inf/NaN patterns.
 * Not counted as mismatches (documented in docs/VU1.md, totals printed): runs whose float operands had exponent 255
 * (N mode: PS2 has no inf/NaN, data never holds them), ACC at a program end (dead), denormals kept where the VU
 * flushes to 0 (gcc folds x*1.0), JR/JALR through a VI never written in the case (random entry state, not a real
 * return address).  -D writes the R-mode run-0 cases for the SH-4 benchmark (tests/vu1/vu1bench.h).
 * Per case: load the unit's chunks (MPG vifcodes through dc_vu1_vifcode), replay its static post-stream (UNPACK
 * constants), random registers; VU data memory is materialised lazily by the reference (first read decides: float
 * vertex/matrix data for LQ, small integers for ILW, GIF tags for XGKICK) and the same words are uploaded to the
 * translation before its run.  Runs: entry, then MSCNT continuations (TOP double buffer, input buffer re-uploaded).
 * Compared after every run: stop pc / end, vf1-31, vi1-15, ACC, Q, P, I, clip, TPC, all 16 KiB, XGKICK packets. */
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "dc_vu1.h"
#include "vu1ref.h"
#include "vu1bench.h"
#include "dc_vumem.h"
#include <stddef.h>
__attribute__((weak)) volatile uint32_t dc_vu1_ta_sopen;   /* defined in dc_vu1_native.c, which this link may leave out */

/* dc_vu1.c VU0 section externs (unused here) */
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];
extern float dc_xm_host[16];

/* ------------------------------------------------------------------ units */
typedef struct { char id[12]; uint32_t addr, num; uint32_t *w; } chunk_t;
typedef struct { int nch, nent, npost, idx; chunk_t ch[16]; uint32_t ent[64]; uint32_t post[64][20]; } unit_t;
static unit_t *U; static int NU;

static void load_units(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(2); }
    char tag[4]; int cap = 512;
    U = calloc(cap, sizeof *U);
    while (fscanf(f, "%3s", tag) == 1) {
        if (tag[0] == 'U') {
            unit_t *u = &U[NU++];
            if (fscanf(f, "%d %d %d %d", &u->nch, &u->nent, &u->npost, &u->idx) != 4) exit(3);
            for (int k = 0; k < u->nch; k++) {
                chunk_t *c = &u->ch[k];
                if (fscanf(f, "%3s %11s %u %u", tag, c->id, &c->addr, &c->num) != 4 || tag[0] != 'C') exit(4);
                c->w = malloc(8 * c->num);
                for (uint32_t j = 0; j < 2 * c->num; j++) if (fscanf(f, "%x", &c->w[j]) != 1) exit(5);
            }
            if (fscanf(f, "%3s", tag) != 1 || tag[0] != 'E') exit(6);
            for (int k = 0; k < u->nent; k++) if (fscanf(f, "%u", &u->ent[k]) != 1) exit(7);
            for (int k = 0; k < u->npost; k++) {
                uint32_t n;
                if (fscanf(f, "%3s %x %u", tag, &u->post[k][0], &n) != 3 || tag[0] != 'P' || n > 16) exit(8);
                u->post[k][1] = n;
                for (uint32_t j = 0; j < n; j++) if (fscanf(f, "%x", &u->post[k][2 + j]) != 1) exit(9);
            }
        }
    }
    fclose(f);
}

/* ------------------------------------------------------------------ randomness */
static uint64_t rs;
static uint32_t rnd(void) { rs ^= rs >> 12; rs ^= rs << 25; rs ^= rs >> 27; return (uint32_t)((rs * 0x2545F4914F6CDD1DULL) >> 32); }
static float urand(float lo, float hi) { return lo + (hi - lo) * (float)(rnd() & 0xFFFFFF) / 16777216.0f; }
static uint32_t F2U(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static int mode;   /* 'R' realistic, 'Z' zero w, 'H' finite edge values (huge, tiny, denormal, +-0), 'N' inf/NaN bit patterns */
static const uint32_t EDGE_H[] = { 0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x0DA24260, 0x7149F2CA, 0xF149F2CA,
    0x7F7FFFFF, 0xFF7FFFFF, 0x7F7FFFFE, 0x00000001, 0x80400000, 0x007FFFFF, 0x00800000, 0x80800000, 0x4B000000,
    0x5F000000, 0xDF000000, 0x4F000000, 0x00000005, 0x000000FF, 0x7E967699, 0x01000000 };
static const uint32_t EDGE_N[] = { 0x7F800000, 0xFF800000, 0x7FC00000, 0x7FFFFFFF, 0xFFFFFFFF, 0x7F800001 };
static uint32_t gen_float(unsigned lane) {
    uint32_t r = rnd() % 100;
    if (mode == 'H' && r < 45) return EDGE_H[rnd() % (sizeof EDGE_H / sizeof EDGE_H[0])];
    if (mode == 'N' && r < 25) return EDGE_N[rnd() % (sizeof EDGE_N / sizeof EDGE_N[0])];
    if (lane == 3) {
        if (mode == 'Z' && r < 40) return 0;
        if (r < 55) return 0x3F800000;
        return F2U(urand(0.25f, 4.0f));
    }
    if (r < 4) return 0;
    if (r < 8) return (rnd() & 1) ? 0x3F800000 : 0xBF800000;
    if (r < 15) return F2U(urand(-200.0f, 200.0f));
    return F2U(urand(-8.0f, 8.0f));
}
static uint32_t gen_int(void) {
    uint32_t r = rnd() % 100;
    if (r < 50) return 1 + rnd() % 16;
    if (r < 65) return 0;
    if (r < 85) return 17 + rnd() % 84;
    if (r < 95) return 0x8000 | (1 + rnd() % 16);
    return rnd() & 0xFFFF;
}

/* ------------------------------------------------------------------ reference hooks */
typedef struct { uint16_t a; uint8_t c; uint32_t x; } up_t;
static up_t upl[16384]; static int nupl;
static uint32_t lazy_fn(vuref_t *v, unsigned a, unsigned c, int kind) {
    (void)v;
    uint32_t x;
    if (kind == 0) x = gen_float(c);
    else if (kind == 1) x = gen_int();
    else if (kind == 2) {                        /* GIF tag lane */
        if (c == 0) x = (1 + rnd() % 6) | ((rnd() % 10) ? 0x8000u : 0) | (rnd() & 0xFFFF0000u);
        else if (c == 1) { uint32_t flg = (rnd() % 10) < 8 ? 0 : 1 + rnd() % 2; x = (rnd() & 0x03FFFFFFu) | (flg << 26) | ((1 + rnd() % 4) << 28); }
        else x = rnd();
    } else x = rnd();
    if (nupl < 16384) { upl[nupl].a = (uint16_t)a; upl[nupl].c = (uint8_t)c; upl[nupl++].x = x; }
    return x;
}
typedef struct { unsigned idx, addr, qwc; uint32_t d[1024 * 4]; } kick_t;
#define MAXK 64
static kick_t RK[MAXK], TK[MAXK]; static int nrk, ntk, rk_over, tk_over;   /* *_over: kicks beyond MAXK (counted) */
static unsigned ref_kick(vuref_t *v, unsigned a) {
    unsigned start = a & 0x3FF, total = 0, cur = start;
    for (int g = 0; g < 1024; g++) {
        uint32_t l0 = vuref_rd(v, cur, 0, 2), l1 = vuref_rd(v, cur, 1, 2);
        vuref_rd(v, cur, 2, 2); vuref_rd(v, cur, 3, 2);
        uint32_t nloop = l0 & 0x7FFF, eop = (l0 >> 15) & 1, flg = (l1 >> 26) & 3, nreg = (l1 >> 28) & 15, d;
        if (!nreg) nreg = 16;
        d = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
        for (uint32_t q = 1; q <= d && total + q < 1024; q++) for (int c = 0; c < 4; c++) vuref_rd(v, cur + q, c, 3);
        total += 1 + d; cur += 1 + d;
        if (eop || total >= 1024) break;
    }
    if (total > 1024) total = 1024;
    if (nrk >= MAXK) { rk_over++; return total; }
    kick_t *k = &RK[nrk++]; k->addr = start; k->qwc = total;
    for (unsigned q = 0; q < total; q++) memcpy(&k->d[4 * q], v->mem[(start + q) & 0x3FF], 16);
    return total;
}
static uint32_t g_kh, g_kq, g_kn;        /* running hash / qwords / calls of everything sent to the GIF (-D) */
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    const uint32_t *pw = (const uint32_t *)p;
    for (uint32_t w = 0; w < 4 * qwc; w++) g_kh = vub_h(g_kh, pw[w]);
    for (int k = 0; k < 16; k++) dc_xm_host[k] = 12345.0f;   /* the GIF backend may use XMTRX: generated code must reload */
    g_kq += qwc; g_kn++;
    unsigned idx = dc_vu1_stats.xgkick, addr = (unsigned)((const dc_vq_t *)p - dc_vu1.mem);
    if (ntk && TK[ntk - 1].idx == idx) {
        kick_t *k = &TK[ntk - 1];
        if (k->qwc + qwc <= 1024) memcpy(&k->d[4 * k->qwc], p, 16 * qwc);
        k->qwc += qwc; return;
    }
    if (ntk >= MAXK) { tk_over++; return; }
    kick_t *k = &TK[ntk++]; k->idx = idx; k->addr = addr; k->qwc = qwc;
    memcpy(k->d, p, 16 * (qwc > 1024 ? 1024 : qwc));
}

/* ------------------------------------------------------------------ case */
static vuref_t R;
static sigjmp_buf jb;
static void on_alarm(int s) { (void)s; siglongjmp(jb, 1); }
static int verbose, verbose_nan, stalls = 1, onlyent = -1, trace, onlyseed = -1; static char onlymode;
static long capm[128], n_cap0, n_cap_print, maxcyc = 2000000;    /* -L: reference cycle cap (unmasked 0x8000|n loop counts need ~1M; 400k left 40% uncompared) */
static long n_cases, n_runs, n_bad, n_cap, n_timeout, n_miss, n_leave, n_nan, n_nanbad, n_accdead, n_jrentry;
static long fieldbad[16];
static const char *FN[] = { "rc", "vf", "vi", "acc", "q", "p", "i", "clip", "tpc", "mem", "kick", "miss" };
static uint8_t cov[2048];

static unsigned last_mask; static long n_denorm;
/* -E: the case's input words are EE stores to 0x1100C000+ (dc_vu_ee_ptr, the dc_hw_w32 path) and the result memory
 * is read back through the same EE window: checks that the VU1 programs and the EE share one data memory. */
static int ee_path;
static uint32_t *ee_word(unsigned a, unsigned c) { return dc_vu_ee_ptr(0x1100C000u + 16 * (a & 0x3FF) + 4 * c); }
static uint32_t tmem(unsigned a, unsigned c) { return ee_path ? *ee_word(a, c) : dc_vu1.mem[a].u[c]; }
/* reference flushed a denormal to +-0 where the translation kept it: gcc folds x*1.0 (vf0.w) to x, so a denormal
 * operand passes a MUL/MADD-by-one unflushed (SH-4 DN / host DAZ only act inside real FPU ops).  Documented. */
static int denorm_only(uint32_t ref, uint32_t c) { return ref == (c & 0x80000000u) && ((c >> 23) & 255) == 0 && (c & 0x7FFFFF); }
static int nanlike(uint32_t x) { return ((x >> 23) & 255) == 255; }

static int compare(const unit_t *u, int ent, int run, int rrc, char *why, int n) {
    int bad = 0; unsigned mask = 0; why[0] = 0;
    dc_vu1_sync();
    char *p = why;
#define NOTE(fi, ...) do { mask |= 1u << (fi); if (p - why < n - 80) p += snprintf(p, n - (p - why), __VA_ARGS__); bad++; } while (0)
    for (int r = 1; r < 32; r++) for (int c = 0; c < 4; c++) {
        uint32_t a = R.vf[r][c], b = F2U(dc_vu1.vf[r][c]);
        if (a != b && denorm_only(a, b)) { n_denorm++; continue; }
        if (a != b && !(nanlike(a) && nanlike(b))) NOTE(1, " vf%d.%c ref %08x c %08x;", r, "xyzw"[c], a, b);
    }
    for (int r = 1; r < 16; r++) if ((R.vi[r] & 0xFFFF) != (dc_vu1.vi[r] & 0xFFFF)) NOTE(2, " vi%d ref %04x c %04x;", r, R.vi[r] & 0xFFFF, dc_vu1.vi[r] & 0xFFFF);
    /* ACC at a program end (E-bit) is dead: no MSCAL/MSCNT entry reads it before writing all lanes (static check,
     * docs/VU1.md), and vu1c's FTRV chains leave it unwritten.  Compared when control leaves to another chunk. */
    for (int c = 0; c < 4; c++) if (R.acc[c] != F2U(dc_vu1.acc[c])) {
        if (rrc == VUREF_END) { n_accdead++; break; }
        if (denorm_only(R.acc[c], F2U(dc_vu1.acc[c]))) { n_denorm++; continue; }
        NOTE(3, " acc.%c ref %08x c %08x;", "xyzw"[c], R.acc[c], F2U(dc_vu1.acc[c]));
    }
    if (R.q != F2U(dc_vu1.q)) NOTE(4, " q ref %08x c %08x;", R.q, F2U(dc_vu1.q));
    if (R.p != F2U(dc_vu1.p)) NOTE(5, " p ref %08x c %08x;", R.p, F2U(dc_vu1.p));
    if (R.i != F2U(dc_vu1.i)) NOTE(6, " i ref %08x c %08x;", R.i, F2U(dc_vu1.i));
    if ((R.clip & 0xFFFFFF) != (dc_vu1.clip & 0xFFFFFF)) NOTE(7, " clip ref %06x c %06x;", R.clip & 0xFFFFFF, dc_vu1.clip & 0xFFFFFF);
    if (rrc == VUREF_END && R.tpc != (dc_vu1.tpc & 0x7FF)) NOTE(8, " tpc ref %u c %u;", R.tpc, dc_vu1.tpc);
    int nm = 0;
    for (int a = 0; a < 1024; a++) for (int c = 0; c < 4; c++) if (R.mem[a][c] != tmem(a, c)) {
        if (denorm_only(R.mem[a][c], tmem(a, c))) { n_denorm++; continue; }
        if (!nm++) NOTE(9, " mem[%d].%c ref %08x c %08x", a, "xyzw"[c], R.mem[a][c], tmem(a, c));
    }
    if (nm) { if (p - why < n - 40) p += snprintf(p, n - (p - why), " (+%d words);", nm - 1); }
    if (nrk != ntk || rk_over != tk_over) NOTE(10, " kicks ref %d+%d c %d+%d;", nrk, rk_over, ntk, tk_over);
    else for (int k = 0; k < nrk; k++) {
        if (RK[k].addr != TK[k].addr || RK[k].qwc != TK[k].qwc) { NOTE(10, " kick%d ref @%u x%u c @%u x%u;", k, RK[k].addr, RK[k].qwc, TK[k].addr, TK[k].qwc); break; }
        int kd = 0;
        for (unsigned w = 0; w < 4 * (RK[k].qwc > 1024 ? 1024 : RK[k].qwc); w++)
            if (RK[k].d[w] != TK[k].d[w]) { if (denorm_only(RK[k].d[w], TK[k].d[w])) n_denorm++; else kd++; }
        if (kd) { NOTE(10, " kick%d %d words differ;", k, kd); break; }
    }
    last_mask |= mask;
    (void)u; (void)ent; (void)run;
    return bad;
#undef NOTE
}

static int setup_trans(const unit_t *u) {
    dc_vu1_init();
    memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);    /* reset keeps data memory: start every case from zero */
    for (int k = 0; k < u->nch; k++) {
        const chunk_t *c = &u->ch[k];
        uint32_t code = 0x4A000000u | ((c->num & 0xFF) << 16) | c->addr;
        dc_vu1_vifcode(code, c->w, 2 * c->num);
    }
    if (dc_vu1_stats.mpg_unknown) { printf("unit %d: MPG not translated (key %08x)\n", u->idx, dc_vu1_stats.last_unknown_key); return -1; }
    return 0;
}

/* vertices in the translation's kicks: GIF PACKED/REGLIST register descriptors XYZ2/XYZF2/XYZF3/XYZ3 (A+D by address) */
static int isxyz(uint32_t r) { return r == 4 || r == 5 || r == 0xC || r == 0xD; }
static uint32_t count_verts(void) {
    uint32_t nv = 0;
    for (int k = 0; k < ntk; k++) {
        const uint32_t *d = TK[k].d; uint32_t n = TK[k].qwc > 1024 ? 1024 : TK[k].qwc, q = 0;
        while (q < n) {
            uint32_t nloop = d[4 * q] & 0x7FFF, eop = (d[4 * q] >> 15) & 1, flg = (d[4 * q + 1] >> 26) & 3, nreg = (d[4 * q + 1] >> 28) & 15;
            uint64_t regs = d[4 * q + 2] | ((uint64_t)d[4 * q + 3] << 32);
            if (!nreg) nreg = 16;
            uint32_t xyz = 0, ad = 0;
            for (uint32_t r = 0; r < nreg; r++) { uint32_t id = (regs >> (4 * r)) & 15; xyz += isxyz(id); ad |= (id == 0xE) << r; }
            uint32_t dq = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
            if (flg <= 1) nv += nloop * xyz;
            if (flg == 0 && ad) for (uint32_t l = 0; l < nloop; l++) for (uint32_t r = 0; r < nreg; r++)
                if (ad >> r & 1) { uint32_t qq = q + 1 + l * nreg + r; if (qq < n && isxyz(d[4 * qq + 2] & 0xFF)) nv++; }
            q += 1 + dq;
            if (eop) break;
        }
    }
    return nv;
}
static FILE *dumpf; static uint32_t dump_nrec; static dc_vu1_t snap;
static void dump_units(void) {
    vub_hdr_t h = { VUB_MAGIC, (uint32_t)NU, 0, (uint32_t)offsetof(dc_vu1_t, mem) };
    fwrite(&h, sizeof h, 1, dumpf);
    for (int ui = 0; ui < NU; ui++) {
        uint32_t hd[2] = { (uint32_t)U[ui].idx, (uint32_t)U[ui].nch };
        fwrite(hd, 4, 2, dumpf);
        for (int k = 0; k < U[ui].nch; k++) {
            uint32_t ch[2] = { U[ui].ch[k].addr, U[ui].ch[k].num };
            fwrite(ch, 4, 2, dumpf); fwrite(U[ui].ch[k].w, 4, 2 * U[ui].ch[k].num, dumpf);
        }
    }
}
static void dump_record(const unit_t *u, uint32_t entry, int bad) {
    vub_rec_t r = { (uint32_t)u->idx, entry, 0, (uint32_t)(bad != 0), vub_hash_regs(&dc_vu1), vub_hash_mem(&dc_vu1), g_kh, g_kq, g_kn, count_verts(), dc_vu1.tpc & 0x7FF, (uint32_t)(R.cyc - R.stall_cycles) };
    for (int a = 0; a < 1024; a++) for (int c = 0; c < 4; c++) r.nmem += snap.mem[a].u[c] != 0;
    fwrite(&r, sizeof r, 1, dumpf);
    fwrite(&snap, offsetof(dc_vu1_t, mem), 1, dumpf);
    for (uint32_t a = 0; a < 1024; a++) for (int c = 0; c < 4; c++) if (snap.mem[a].u[c]) {
        uint32_t pr[2] = { a << 2 | (uint32_t)c, snap.mem[a].u[c] }; fwrite(pr, 4, 2, dumpf);
    }
    dump_nrec++;
}

/* returns 1 if mismatch */
static int run_case(const unit_t *u, uint32_t entry, int md, uint32_t seed, int nruns) {
    char why[1024];
    mode = md; rs = 0x9E3779B97F4A7C15ULL ^ ((uint64_t)seed * 0x100000001B3ULL) ^ ((uint64_t)u->idx << 40) ^ ((uint64_t)entry << 20) ^ (uint64_t)md;
    for (int k = 0; k < 4; k++) rnd();
    if (setup_trans(u)) return 1;
    memset(&R, 0, sizeof R);
    R.lazy = lazy_fn; R.kick = ref_kick; R.stalls = stalls; R.trace = trace;
    for (int k = 0; k < u->nch; k++) {
        const chunk_t *c = &u->ch[k];
        for (uint32_t j = 0; j < c->num; j++) { uint32_t a = (c->addr + j) & 0x7FF; R.micro[a][0] = c->w[2 * j]; R.micro[a][1] = c->w[2 * j + 1]; R.mload[a] = 1; }
    }
    /* static post stream: UNPACK constants (both sides), BASE/OFFSET */
    uint32_t base = 0, offset = 0x200;
    for (int k = 0; k < u->npost; k++) {
        uint32_t code = u->post[k][0], cmd = (code >> 24) & 0x7F, n = u->post[k][1];
        if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17) continue;
        if (cmd == 0x03) base = code & 0x3FF;
        if (cmd == 0x02) offset = code & 0x3FF;
        dc_vu1_vifcode(code, &u->post[k][2], n);
        if (cmd >= 0x60) {
            uint32_t num = (code >> 16) & 0xFF, a = code & 0x3FF;
            for (uint32_t q = 0; q < num; q++) for (int c = 0; c < 4; c++) { R.mem[(a + q) & 0x3FF][c] = dc_vu1.mem[(a + q) & 0x3FF].u[c]; R.minit[(a + q) & 0x3FF][c] = 1; }
        }
    }
    /* registers */
    for (int r = 1; r < 32; r++) for (int c = 0; c < 4; c++) R.vf[r][c] = gen_float(c);
    for (int r = 1; r < 16; r++) R.vi[r] = gen_int();
    for (int c = 0; c < 4; c++) R.acc[c] = gen_float(c);
    R.q = gen_float(0); R.p = gen_float(0); R.i = gen_float(0); R.clip = rnd() & 0xFFFFFF; R.mac = rnd() & 0xFFFF;
    /* NaN/inf/denormal register patterns only in 'E' mode; the reference reads them per VU rules */
    memcpy(dc_vu1.vf, R.vf, sizeof R.vf); dc_vu1.vf[0][0] = dc_vu1.vf[0][1] = dc_vu1.vf[0][2] = 0; dc_vu1.vf[0][3] = 1.0f;
    for (int r = 0; r < 16; r++) dc_vu1.vi[r] = R.vi[r];
    memcpy(dc_vu1.acc, R.acc, 16); memcpy(&dc_vu1.q, &R.q, 4); memcpy(&dc_vu1.p, &R.p, 4); memcpy(&dc_vu1.i, &R.i, 4);
    dc_vu1.clip = R.clip; dc_vu1.mac = R.mac;
    uint32_t pc = entry, top = base;
    R.videf = 0;
    int bad = 0, nanclass = 0;
    for (int run = 0; run < nruns; run++) {
        R.jr_entry = 0;
        if (run) {                               /* CPU re-uploads the input buffer the next program reads */
            top = (top == base) ? base + offset : base;
            for (uint32_t q = 0; q < offset; q++) for (int c = 0; c < 4; c++) R.minit[(top + q) & 0x3FF][c] = 0;
        }
        R.top = top & 0x3FF; R.itop = 1 + rnd() % 64;
        nupl = 0; nrk = ntk = rk_over = tk_over = 0;
        vuref_nanop = 0;
        int rrc = vuref_run(&R, pc, maxcyc);
        int nanrun = vuref_nanop != 0;
        if (nanrun) n_nan++;
        n_runs++;
        for (int a = 0; a < 2048; a++) cov[a] |= R.exec[a];
        if (rrc == VUREF_CAP) { n_cap++; capm[md & 127]++; if (run == 0) n_cap0++; break; }
        for (int k = 0; k < nupl; k++) {
            if (ee_path) *ee_word(upl[k].a, upl[k].c) = upl[k].x;
            else dc_vu1.mem[upl[k].a].u[upl[k].c] = upl[k].x;
        }
        dc_vu1.tops = R.top; dc_vu1.itop = R.itop;
        unsigned miss0 = dc_vu1_stats.dispatch_miss;
        if (dumpf && run == 0) { dc_vu1_sync(); memcpy(&snap, &dc_vu1, sizeof snap); g_kh = 2166136261u; g_kq = g_kn = 0; }
        alarm(2);
        if (sigsetjmp(jb, 1)) { n_timeout++; bad = 1; printf("TIMEOUT unit %d entry %u mode %c seed %u run %d\n", u->idx, entry, md, seed, run); break; }
        dc_vu1_run(pc);
        alarm(0);
        int missed = dc_vu1_stats.dispatch_miss != miss0;
        int nb = 0; why[0] = 0; last_mask = 0;
        if (rrc >= 0) {                          /* reference left the loaded code at pc rrc */
            n_leave++;
            if (!missed || dc_vu1_stats.last_miss_pc != (uint32_t)rrc || dc_vu1_stats.last_miss_key) { nb++; last_mask |= 1; snprintf(why, sizeof why, " rc ref leave@%d c miss=%d pc %u key %08x;", rrc, missed, dc_vu1_stats.last_miss_pc, dc_vu1_stats.last_miss_key); }
        } else if (missed && R.jr_entry && dc_vu1_stats.last_miss_pc == R.jr_entry_tgt) {
            n_jrentry++;                         /* JR through a VI holding random entry state: not a real target */
            break;
        } else if (missed) {
            n_miss++; nb++; last_mask |= 1u << 11;
            snprintf(why, sizeof why, " dispatch miss pc %u key %08x;", dc_vu1_stats.last_miss_pc, dc_vu1_stats.last_miss_key);
        }
        if (!nb) nb = compare(u, entry, run, rrc, why, sizeof why);
        if (dumpf && run == 0 && rrc == VUREF_END && !missed && !nanrun) dump_record(u, entry, nb);
        if (nb && nanrun) {                      /* inf/NaN bit patterns used as float operands: documented difference */
            n_nanbad++; nanclass = 1;
            if (verbose_nan > 0) { printf("NANCLASS unit %d entry %u mode %c seed %u run %d:%s\n", u->idx, entry, md, seed, run, why); verbose_nan--; }
            break;
        }
        if (nb) {
            bad = 1;
            for (int f = 0; f < 12; f++) if (last_mask & (1u << f)) fieldbad[f]++;
            if (verbose > 0) { printf("MISMATCH unit %d [%s%s] entry %u mode %c seed %u run %d stalls %lld:%s\n", u->idx, u->ch[0].id, u->nch > 1 ? "+" : "", entry, md, seed, run, (long long)R.stall_cycles, why); verbose--; }
            break;
        }
        if (rrc != VUREF_END) break;
        pc = R.tpc;
    }
    n_cases++;
    if (bad) n_bad++;
    (void)nanclass;
    return bad;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: vu1diff units.txt [-u unit] [-e entry] [-s seeds] [-m modes] [-r runs] [-S 0|1] [-v n] [-c covfile] [-D benchfile]\n"); return 2; }
    int onlyu = -1, seeds = 8, runs = 3; const char *modes = "RZHN", *covf = NULL;
    for (int k = 2; k < argc; k++) {
        if (!strcmp(argv[k], "-u")) onlyu = atoi(argv[++k]);
        else if (!strcmp(argv[k], "-e")) onlyent = atoi(argv[++k]);
        else if (!strcmp(argv[k], "-s")) seeds = atoi(argv[++k]);
        else if (!strcmp(argv[k], "-m")) modes = argv[++k];
        else if (!strcmp(argv[k], "-r")) runs = atoi(argv[++k]);
        else if (!strcmp(argv[k], "-S")) stalls = atoi(argv[++k]);
        else if (!strcmp(argv[k], "-v")) verbose = atoi(argv[++k]);
        else if (!strcmp(argv[k], "-c")) covf = argv[++k];
        else if (!strcmp(argv[k], "-t")) trace = 1;
        else if (!strcmp(argv[k], "-V")) verbose_nan = atoi(argv[++k]);
        else if (!strcmp(argv[k], "-C")) n_cap_print = 1;
        else if (!strcmp(argv[k], "-E")) ee_path = 1;
        else if (!strcmp(argv[k], "-L")) maxcyc = atol(argv[++k]);
        else if (!strcmp(argv[k], "-D")) { dumpf = fopen(argv[++k], "wb"); if (!dumpf) { perror(argv[k]); return 2; } }
        else if (!strcmp(argv[k], "-x")) { onlymode = argv[++k][0]; onlyseed = atoi(argv[k] + 1); }
    }
    load_units(argv[1]);
    if (dumpf) dump_units();
    vuref_fpu_mode();
    signal(SIGALRM, on_alarm);
    FILE *cf = covf ? fopen(covf, "w") : NULL;
    long tot_bad_units = 0; unsigned hz[6] = { 0 };
    for (int ui = 0; ui < NU; ui++) {
        const unit_t *u = &U[ui];
        if (onlyu >= 0 && u->idx != onlyu) continue;
        long b0 = n_bad, c0 = n_cases, k0 = n_cap0; long fb0[12]; memcpy(fb0, fieldbad, sizeof fb0);
        memset(cov, 0, sizeof cov);
        for (int e = 0; e < u->nent; e++) {
            if (onlyent >= 0 && (int)u->ent[e] != onlyent) continue;
            for (const char *m = modes; *m; m++)
                for (int s = 0; s < (*m == 'R' ? seeds : (seeds + 1) / 2); s++) {
                    if (onlymode && (*m != onlymode || s != onlyseed)) continue;
                    run_case(u, u->ent[e], *m, (uint32_t)s, runs);
                    hz[0] += R.hz_videlay; hz[1] += R.hz_kickwrite; hz[2] += R.hz_samewrite; hz[3] += R.hz_brdelay; hz[4] += R.hz_unloaded_slot; hz[5] += R.hz_illegal;
                }
        }
        if (n_bad != b0) {
            tot_bad_units++;
            printf("unit %3d %-8s%s n%d: cases %ld mismatches %ld [", u->idx, u->ch[0].id, u->nch > 1 ? "+" : " ", u->nch, n_cases - c0, n_bad - b0);
            for (int f = 0; f < 12; f++) if (fieldbad[f] != fb0[f]) printf(" %s:%ld", FN[f], fieldbad[f] - fb0[f]);
            printf(" ]\n");
        }
        if (n_cap_print && n_cap0 != k0) printf("caps unit %3d %-8s: run 0 capped in %ld of %ld cases\n", u->idx, u->ch[0].id, n_cap0 - k0, n_cases - c0);
        if (cf) for (int k = 0; k < u->nch; k++) {
            const chunk_t *c = &u->ch[k]; unsigned ex = 0;
            for (uint32_t j = 0; j < c->num; j++) ex += cov[(c->addr + j) & 0x7FF];
            fprintf(cf, "%s %d %u %u %ld %ld\n", c->id, u->idx, c->num, ex, n_cases - c0, n_bad - b0);
        }
        fflush(stdout);
    }
    if (cf) fclose(cf);
    if (dumpf) { fseek(dumpf, 8, SEEK_SET); fwrite(&dump_nrec, 4, 1, dumpf); fclose(dumpf); printf("dump: %u records\n", dump_nrec); }
    printf("cases %ld runs %ld mismatching cases %ld (units %ld) | ref cap %ld, leave %ld, dispatch-miss %ld, timeout %ld | stalls=%d\n",
           n_cases, n_runs, n_bad, tot_bad_units, n_cap, n_leave, n_miss, n_timeout, stalls);
    printf("not counted (documented): inf/NaN-operand runs %ld (differing %ld), dead ACC at program end %ld, denormal kept %ld words, JR via entry-state VI %ld\n", n_nan, n_nanbad, n_accdead, n_denorm, n_jrentry);
    printf("ref cap by mode:"); for (const char *m = "RZHN"; *m; m++) printf(" %c:%ld", *m, capm[(int)*m]); printf(" (run 0: %ld cases never compared)\n", n_cap0);
    printf("fields:"); for (int f = 0; f < 12; f++) printf(" %s:%ld", FN[f], fieldbad[f]); printf("\n");
    printf("hazards: vi-delay %u kick-write %u same-write %u branch-in-delay %u unloaded-slot %u illegal %u\n", hz[0], hz[1], hz[2], hz[3], hz[4], hz[5]);
    return n_bad ? 1 : 0;
}
