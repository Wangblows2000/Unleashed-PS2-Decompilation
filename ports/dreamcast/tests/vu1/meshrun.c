/* VU1 differential test on REAL game meshes (host): reference interpreter (vu1ref.c) vs the translated programs driven
 * by the real dc_vu1.c, fed with the corpus VIF1 streams (tests/vu1/mesh_corpus.py, vmc.h) exactly as the game sends
 * them.  Per mesh: fresh VU1 + reference state, library + program MPG, constants, MSCAL 0, then the mesh packet's
 * UNPACK/MSCNT batches.  Every UNPACK goes to dc_vu1_vifcode (the translation side unpacks it) and the qwords it wrote
 * are copied to the reference memory; every MSCAL/MSCNT runs the translation (inside dc_vu1_vifcode) and then the
 * reference from the same TOP/ITOP/pc, and compares stop pc, vf1-31, vi1-15, ACC (not at a program end), Q, P, I,
 * clip, TPC, all 16 KiB and every XGKICK packet byte for byte.  Reads of VU memory the corpus never wrote are
 * counted (they would mean a missing constant).
 *   meshrun corpus.vmc [-g gif.bin] [-m mesh] [-v] [-p] [-N]
 * -N: native kernels on (dc_vu1_native.c); their runs are compared by compare_native().
 * -g: the translation's GIF output per mesh {u32 mesh, u32 qwc, data} for tests/vu1/gif_raster.py.
 * -S tex.bin bnd.bin: the corpus is the vstress scene (tests/vu1/vstress.mk data, vscene.h): every mesh in view of
 *    every frame of the phases in -F (mask, default 0x3C: 1x, 2x, 4x, high camera; -f frames per phase, default 16) runs
 *    with that frame's MVP (the third-person views put terrain batches across the guard band: the library path);
 *    MESH lines only for failing runs (-v: all).
 * Prints one line per mesh (runs, mismatches, kicks, GS vertices, reference VU1 cycles = PS2 time, chunk calls,
 * dispatch misses) and totals; exit 1 on any mismatch, unknown MPG or uninitialised read. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
#include "vu1ref.h"
#include "vmc.h"
#include "dc_nnmesh.h"
#include "vscene.h"

const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];
extern uint32_t dc_vu1_prog_calls[DC_VU1_MAXPROG];    /* build-vu1/vu1use.patch */

static vuref_t R;
static long n_uninit;
/* Reads of words the corpus never wrote.  The programs' software pipelines prefetch the vertex after the last one
 * (LQ/LQI/ILW up to 3 qwords past header + 2 + 3 * nvert of the running buffer): those values are discarded and counted
 * apart (n_over); any other uninitialised read means a missing constant. */
static unsigned un_a[4], un_c[4], un_k[4], un_pc[4]; static unsigned run_end; static long n_over;
static uint32_t lazy_fn(vuref_t *v, unsigned a, unsigned c, int kind) {
    if (kind <= 1 && a >= run_end && a < run_end + 3) { n_over++; return 0; }
    unsigned i = (unsigned)(n_uninit & 3); un_a[i] = a; un_c[i] = c; un_k[i] = (unsigned)kind; un_pc[i] = v->last_pc;
    n_uninit++; return 0;
}

typedef struct { unsigned addr, qwc; uint32_t *d; } kick_t;
#define MAXK 64
static kick_t RK[MAXK], TK[MAXK]; static int nrk, ntk;
static unsigned ref_kick(vuref_t *v, unsigned a) {
    unsigned start = a & 0x3FF, total = 0, cur = start;
    for (int g = 0; g < 1024; g++) {
        uint32_t l0 = vuref_rd(v, cur, 0, 2), l1 = vuref_rd(v, cur, 1, 2);
        uint32_t nloop = l0 & 0x7FFF, eop = (l0 >> 15) & 1, flg = (l1 >> 26) & 3, nreg = (l1 >> 28) & 15, d;
        if (!nreg) nreg = 16;
        d = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
        total += 1 + d; cur += 1 + d;
        if (eop || total >= 1024) break;
    }
    if (total > 1024) total = 1024;
    if (nrk < MAXK) {
        kick_t *k = &RK[nrk++]; k->addr = start; k->qwc = total;
        for (unsigned q = 0; q < total; q++) memcpy(&k->d[4 * q], v->mem[(start + q) & 0x3FF], 16);
    }
    return total;
}
static FILE *gf; static uint32_t cur_mesh; static uint64_t gif_qw;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    gif_qw += qwc;
    if (gf) { uint32_t h[2] = { cur_mesh, qwc }; fwrite(h, 4, 2, gf); fwrite(p, 16, qwc, gf); }
    unsigned addr = (unsigned)((const dc_vq_t *)p - dc_vu1.mem);
    if (addr < 1024 && ntk < MAXK) {
        kick_t *k = &TK[ntk++]; k->addr = addr; k->qwc = qwc;
        memcpy(k->d, p, 16 * (qwc > 1024 ? 1024 : qwc));
    }
}

static uint32_t F2U(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static int nanlike(uint32_t x) { return ((x >> 23) & 255) == 255; }
static long fieldbad[12];
static const char *FN[] = { "rc", "vf", "vi", "acc", "q", "p", "i", "clip", "tpc", "mem", "kick", "top" };
static int compare(int rrc, char *why, int n) {
    int bad = 0; char *p = why; why[0] = 0;
    dc_vu1_sync();
#define NOTE(fi, ...) do { fieldbad[fi]++; if (p - why < n - 80) p += snprintf(p, n - (p - why), __VA_ARGS__); bad++; } while (0)
    for (int r = 1; r < 32; r++) for (int c = 0; c < 4; c++) {
        uint32_t a = R.vf[r][c], b = F2U(dc_vu1.vf[r][c]);
        if (a != b && !(nanlike(a) && nanlike(b))) NOTE(1, " vf%d.%c ref %08x c %08x;", r, "xyzw"[c], a, b);
    }
    for (int r = 1; r < 16; r++) if ((R.vi[r] & 0xFFFF) != (dc_vu1.vi[r] & 0xFFFF)) NOTE(2, " vi%d ref %04x c %04x;", r, R.vi[r] & 0xFFFF, dc_vu1.vi[r] & 0xFFFF);
    if (rrc != VUREF_END) for (int c = 0; c < 4; c++) if (R.acc[c] != F2U(dc_vu1.acc[c])) NOTE(3, " acc.%c;", "xyzw"[c]);
    if (R.q != F2U(dc_vu1.q)) NOTE(4, " q ref %08x c %08x;", R.q, F2U(dc_vu1.q));
    if (R.p != F2U(dc_vu1.p)) NOTE(5, " p;");
    if (R.i != F2U(dc_vu1.i)) NOTE(6, " i ref %08x c %08x;", R.i, F2U(dc_vu1.i));
    if ((R.clip & 0xFFFFFF) != (dc_vu1.clip & 0xFFFFFF)) NOTE(7, " clip ref %06x c %06x;", R.clip & 0xFFFFFF, dc_vu1.clip & 0xFFFFFF);
    if (rrc == VUREF_END && R.tpc != (dc_vu1.tpc & 0x7FF)) NOTE(8, " tpc ref %u c %u;", R.tpc, dc_vu1.tpc);
    int nm = 0;
    for (int a = 0; a < 1024; a++) for (int c = 0; c < 4; c++) if (R.mem[a][c] != dc_vu1.mem[a].u[c])
        if (!nm++) NOTE(9, " mem[%d].%c ref %08x c %08x", a, "xyzw"[c], R.mem[a][c], dc_vu1.mem[a].u[c]);
    if (nm > 1 && p - why < n - 40) p += snprintf(p, n - (p - why), " (+%d words);", nm - 1);
    if (nrk != ntk) NOTE(10, " kicks ref %d c %d;", nrk, ntk);
    else for (int k = 0; k < nrk; k++) {
        if (RK[k].addr != TK[k].addr || RK[k].qwc != TK[k].qwc) { NOTE(10, " kick%d ref @%u x%u c @%u x%u;", k, RK[k].addr, RK[k].qwc, TK[k].addr, TK[k].qwc); break; }
        int kd = 0;
        for (unsigned w = 0; w < 4 * RK[k].qwc; w++) kd += RK[k].d[w] != TK[k].d[w];
        if (kd) { NOTE(10, " kick%d %d words differ;", k, kd); break; }
    }
    return bad;
#undef NOTE
}

/* A run a native kernel (dc_vu1_native.c) handled: every XGKICK byte, TPC, the registers later runs read (VF16,
 * VF28/VF29 xyz: cull history, VI6) and all memory except what the kernels skip by design: the skinned programs'
 * in-place rewrite of the batch (TOP+2 .. +3n), the clipper's clip-space array (TOP+192 .. +n) and, on the library
 * path, the w lanes of VF13-15 in the clipper's register save area (TOP+489 .. 491: program loop temporaries). */
static int compare_native(char *why, int n, int lib) {
    int bad = 0; char *p = why; why[0] = 0;
    dc_vu1_sync();
#define NOTE(fi, ...) do { fieldbad[fi]++; if (p - why < n - 80) p += snprintf(p, n - (p - why), __VA_ARGS__); bad++; } while (0)
    static const int rr[3] = { 16, 28, 29 };
    for (int k = 0; k < 3; k++) for (int c = 0; c < (rr[k] == 16 ? 4 : 3); c++) {
        uint32_t a = R.vf[rr[k]][c], b = F2U(dc_vu1.vf[rr[k]][c]);
        if (a != b) NOTE(1, " vf%d.%c ref %08x c %08x;", rr[k], "xyzw"[c], a, b);
    }
    if ((R.vi[6] & 0xFFFF) != (dc_vu1.vi[6] & 0xFFFF)) NOTE(2, " vi6 ref %04x c %04x;", R.vi[6] & 0xFFFF, dc_vu1.vi[6] & 0xFFFF);
    if (R.tpc != (dc_vu1.tpc & 0x7FF)) NOTE(8, " tpc ref %u c %u;", R.tpc, dc_vu1.tpc);
    unsigned top = R.top & 0x3FF, nv = R.mem[top][0] & 0xFFFF;
    int nm = 0;
    for (unsigned a = 0; a < 1024; a++) {
        if ((a >= top + 2 && a < top + 2 + 3 * nv) || (a >= top + 192 && a < top + 192 + nv)) continue;
        for (int c = 0; c < 4; c++) if (R.mem[a][c] != dc_vu1.mem[a].u[c] && !(lib && c == 3 && a >= top + 489 && a <= top + 491))
            if (!nm++) NOTE(9, " mem[%u].%c ref %08x c %08x", a, "xyzw"[c], R.mem[a][c], dc_vu1.mem[a].u[c]);
    }
    if (nm > 1 && p - why < n - 40) p += snprintf(p, n - (p - why), " (+%d words);", nm - 1);
    if (nrk != ntk) NOTE(10, " kicks ref %d c %d;", nrk, ntk);
    else for (int k = 0; k < nrk; k++) {
        if (RK[k].addr != TK[k].addr || RK[k].qwc != TK[k].qwc) { NOTE(10, " kick%d ref @%u x%u c @%u x%u;", k, RK[k].addr, RK[k].qwc, TK[k].addr, TK[k].qwc); break; }
        int kd = 0, first = -1;
        for (unsigned w = 0; w < 4 * RK[k].qwc; w++) if (RK[k].d[w] != TK[k].d[w]) { kd++; if (first < 0) first = (int)w; }
        if (kd) { NOTE(10, " kick%d %d words differ (first qw %d.%c ref %08x c %08x);", k, kd, first / 4, "xyzw"[first & 3], RK[k].d[first], TK[k].d[first]); break; }
    }
    return bad;
#undef NOTE
}

/* A native library-path run (dc_vu1_native.c lib_emit) also leaves: VF24-27 (reloaded after the JALR), VI7, VI8, Q, I and,
 * after the triangle loop (dc_vu1n_lib_last 0), its registers: VF13-15 xyz, VF18.w, VF19-22, VF28-30, CLIP. */
extern uint32_t dc_vu1n_lib_last;
static int compare_lib(char *why, int n) {
    int bad = 0; char *p = why + strlen(why);
#define NOTE(fi, ...) do { fieldbad[fi]++; if (p - why < n - 80) p += snprintf(p, n - (p - why), __VA_ARGS__); bad++; } while (0)
    const int loop = dc_vu1n_lib_last == 0;
    for (int r = 13; r < 32; r++) for (int c = 0; c < 4; c++) {
        int chk = (r >= 24 && r <= 27) || ((r == 28 || r == 29) && c == 3 && loop);
        if (loop && ((r >= 13 && r <= 15 && c < 3) || (r == 18 && c == 3) || (r >= 19 && r <= 22) || r == 30)) chk = 1;
        if (!chk) continue;
        uint32_t a = R.vf[r][c], b = F2U(dc_vu1.vf[r][c]);
        if (a != b) NOTE(1, " lib vf%d.%c ref %08x c %08x;", r, "xyzw"[c], a, b);
    }
    for (int r = 7; r <= 8; r++) if ((R.vi[r] & 0xFFFF) != (dc_vu1.vi[r] & 0xFFFF)) NOTE(2, " lib vi%d ref %04x c %04x;", r, R.vi[r] & 0xFFFF, dc_vu1.vi[r] & 0xFFFF);
    if (R.q != F2U(dc_vu1.q)) NOTE(4, " lib q ref %08x c %08x;", R.q, F2U(dc_vu1.q));
    if (R.i != F2U(dc_vu1.i)) NOTE(6, " lib i ref %08x c %08x;", R.i, F2U(dc_vu1.i));
    if (loop && (R.clip & 0xFFFFFF) != (dc_vu1.clip & 0xFFFFFF)) NOTE(7, " lib clip ref %06x c %06x;", R.clip & 0xFFFFFF, dc_vu1.clip & 0xFFFFFF);
    return bad;
#undef NOTE
}

/* GS vertices in GIF PACKED packets (XYZF2/XYZ2 descriptors) */
static uint32_t verts(const kick_t *K, int nk) {
    uint32_t nv = 0;
    for (int k = 0; k < nk; k++) {
        const uint32_t *d = K[k].d; uint32_t q = 0, n = K[k].qwc;
        while (q < n) {
            uint32_t nloop = d[4 * q] & 0x7FFF, eop = (d[4 * q] >> 15) & 1, flg = (d[4 * q + 1] >> 26) & 3, nreg = (d[4 * q + 1] >> 28) & 15;
            uint64_t regs = d[4 * q + 2] | ((uint64_t)d[4 * q + 3] << 32);
            if (!nreg) nreg = 16;
            if (flg == 0) for (uint32_t r = 0; r < nreg; r++) { uint32_t id = (regs >> (4 * r)) & 15; nv += nloop * (id == 4 || id == 5); }
            q += 1 + (flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop);
            if (eop) break;
        }
    }
    return nv;
}

static int verbose;
static long t_runs, t_bad, t_meshes_bad, t_kicks, t_verts, t_cap, t_nat, t_lib;
static int quiet;              /* -S: MESH lines only for failing runs */
static int64_t t_cyc;

static int s_fail, s_last;    /* -S: any / last run_mesh failure */
static int run_mesh(vmc_t *v, uint32_t mi);
static void vs_mesh(uint32_t i, const mat4 *W) {   /* vscene.h: mesh i in view -> run with this frame's MVP */
    mat4 M;
    if (!vs_mvp(i, W, &M)) return;
    float *c = (float *)vmc_stream(&VMC, VMC.m[i].s_const, NULL);
    memcpy(c + VMC.m[i].mvp_word, M.m, 64);
    s_last = run_mesh(&VMC, i); s_fail |= s_last;
}
static int native;            /* -N: dc_vu1_native.c kernels on (default off: the translation alone) */
static int poison_all;        /* -P: VU memory starts as garbage (0x7F7F03FF) instead of 0: GIF output must not change */
static int poison; static uint32_t last_unpack;   /* -p: prove the prefetched words past the last vertex are discarded */
static int run_mesh(vmc_t *v, uint32_t mi) {
    const vmc_mesh_t *m = &v->m[mi];
    cur_mesh = mi;
    dc_vu1_init(); memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);
    if (poison_all) for (int a = 0; a < 1024; a++) for (int c = 0; c < 4; c++) dc_vu1.mem[a].u[c] = 0x7F7F03FFu;
    memset(&R, 0, sizeof R);
    R.lazy = lazy_fn; R.kick = ref_kick; R.stalls = 1; R.vf[0][3] = 0x3F800000u;
    for (int k = 0; k < MAXK; k++) { if (!RK[k].d) RK[k].d = malloc(1024 * 16); if (!TK[k].d) TK[k].d = malloc(1024 * 16); }
    unsigned miss0 = dc_vu1_stats.dispatch_miss, unk0 = dc_vu1_stats.mpg_unknown;
    uint32_t calls0 = 0; for (int k = 0; k < DC_VU1_MAXPROG; k++) calls0 += dc_vu1_prog_calls[k];
    long un0 = n_uninit, runs = 0, bad = 0, kicks = 0, gsv = 0, cap = 0, nat = 0; int64_t cyc = 0;
    unsigned fb0 = dc_vu1_stats.native_fallback;
    uint32_t cl = 4, wl = 4;
    uint32_t si[4] = { m->s_lib, m->s_prog, m->s_const, m->s_mesh };
    char why[1024];
    for (int k = 0; k < 4; k++) {
        uint32_t n; const uint32_t *w = vmc_stream(v, si[k], &n);
        if (dc_nnmesh_is(w, n)) {                                 /* a native packet: its GIF packets for -g, no reference (tests/vu1/skinc_test.py) */
            unsigned cnt[0x80] = { 0 }, ub = 0, mb = 0;
            dc_nnmesh_run(w, n, cnt, &ub, &mb, &cl, &wl);
            runs += cnt[0x17]; continue;
        }
        while (n) {
            uint32_t code = *w++, cmd = (code >> 24) & 0x7F, imm = code & 0xFFFF, num = (code >> 16) & 0xFF; n--;
            if (cmd == 0x00) continue;
            if (cmd == 0x01) { cl = imm & 0xFF; wl = (imm >> 8) & 0xFF; }
            if (cmd == 0x4A) {
                uint32_t nn = num ? num : 256;
                for (uint32_t j = 0; j < nn; j++) { uint32_t a = (imm + j) & 0x7FF; R.micro[a][0] = w[2 * j]; R.micro[a][1] = w[2 * j + 1]; R.mload[a] = 1; }
            }
            int isrun = cmd == 0x14 || cmd == 0x15 || cmd == 0x17;
            uint32_t pc = cmd == 0x17 ? (R.tpc & 0x7FF) : (imm & 0x7FF);
            if (isrun && poison && cmd == 0x17) {                 /* -p: never-written words past the batch = garbage */
                uint32_t e = last_unpack + 2 + 3 * (dc_vu1.mem[last_unpack].u[0] & 0x3FF);
                for (uint32_t a = e; a < e + 3; a++) for (int c = 0; c < 4; c++)
                    if (!R.minit[a & 0x3FF][c]) dc_vu1.mem[a & 0x3FF].u[c] = 0x7F7F03FFu;
            }
            if (isrun) {                                          /* VIF-written words since the last run -> reference */
                nrk = ntk = 0;
                for (int a = 0; a < 1024; a++) for (int c = 0; c < 4; c++)
                    if (R.mem[a][c] != dc_vu1.mem[a].u[c]) { R.mem[a][c] = dc_vu1.mem[a].u[c]; R.minit[a][c] = 1; }
            }
            unsigned nat0 = dc_vu1_stats.native, lib0 = dc_vu1_stats.native_lib;
            int r = dc_vu1_vifcode(code, w, n);
            int was_native = dc_vu1_stats.native != nat0, was_lib = dc_vu1_stats.native_lib != lib0;
            if (r < 0) { printf("mesh %u: VIF code %08x not handled\n", mi, code); return -1; }
            if (cmd >= 0x60 && !(imm & 0x8000)) {                 /* mark the qwords this UNPACK wrote as initialised */
                uint32_t nn = num ? num : 256, a0 = imm & 0x3FF;     /* (values are synced before the next run) */
                if (((cmd >> 2) & 3) == 3 && (a0 == 0 || a0 == 0x200)) last_unpack = a0;
                for (uint32_t j = 0; j < nn; j++) {
                    uint32_t a = (cl >= wl ? a0 + (j / wl) * cl + (j % wl) : a0 + j) & 0x3FF;
                    for (int c = 0; c < 4; c++) R.minit[a][c] = 1;
                }
            }
            w += r; n -= (uint32_t)r;
            if (!isrun) continue;
            /* the translation ran inside dc_vu1_vifcode; now the reference from the same state */
            R.top = dc_vu1.tops & 0x3FF; R.itop = dc_vu1.itop & 0x3FF;
            run_end = cmd == 0x17 ? R.top + 2 + 3 * (R.mem[R.top][0] & 0x3FF) : 0x7FFFFFFF;
            long u0 = n_uninit;
            int rrc = vuref_run(&R, pc, 20000000);
            cyc += R.cyc; runs++;                                 /* vuref_run counts from 0 */
            if (verbose && n_uninit != u0) printf("mesh %u run %ld pc %u: %ld uninit reads, last @%u.%c kind %u pc %u\n", mi, runs, pc,
                                                  n_uninit - u0, un_a[(n_uninit - 1) & 3], "xyzw"[un_c[(n_uninit - 1) & 3]], un_k[(n_uninit - 1) & 3], un_pc[(n_uninit - 1) & 3]);
            if (rrc == VUREF_CAP) { cap++; continue; }
            int b = was_native ? compare_native(why, sizeof why, was_lib) : compare(rrc, why, sizeof why);
            if (was_lib) b += compare_lib(why, sizeof why);
            nat += was_native; t_lib += was_lib;
            kicks += ntk; gsv += verts(TK, ntk);
            if (b) { bad++; if (verbose || bad <= 2) printf("mesh %u run %ld pc %u: %s\n", mi, runs, pc, why); }
        }
    }
    uint32_t calls = 0; for (int k = 0; k < DC_VU1_MAXPROG; k++) calls += dc_vu1_prog_calls[k];
    long un = n_uninit - un0; unsigned miss = dc_vu1_stats.dispatch_miss - miss0, unk = dc_vu1_stats.mpg_unknown - unk0;
    if (!quiet || bad || un || unk || cap)
    printf("MESH %3u %-28s chunk %08x k %08x nv %5u nb %4u | runs %4ld bad %ld cap %ld uninit %ld kicks %4ld gsv %5ld "
           "refcyc %8lld (%.1f/v) calls %5u miss %u unk %u native %ld fallback %u\n", mi, vmc_str(v, m->name), m->chunk, m->k, m->nvert, m->nbatch,
           runs, bad, cap, un, kicks, gsv, (long long)cyc, m->nvert ? (double)cyc / m->nvert : 0.0, calls - calls0, miss, unk,
           nat, dc_vu1_stats.native_fallback - fb0);
    t_nat += nat;
    if (poison) un = 0;           /* -p: poisoned bone refs chase into unwritten words by design; the check is the GIF cmp */
    t_runs += runs; t_bad += bad; t_meshes_bad += bad || un || unk || cap; t_kicks += kicks; t_verts += gsv; t_cyc += cyc; t_cap += cap;
    return (bad || un || unk || cap) ? 1 : 0;
}

int main(int argc, char **argv) {
    const char *cp = NULL, *gp = NULL, *stex = NULL, *sbnd = NULL; int only = -1, phmask = 0x3C, nframes = 16;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-g") && i + 1 < argc) gp = argv[++i];
        else if (!strcmp(argv[i], "-m") && i + 1 < argc) only = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-v")) verbose = 1;
        else if (!strcmp(argv[i], "-p")) poison = 1;
        else if (!strcmp(argv[i], "-N")) native = 1;
        else if (!strcmp(argv[i], "-P")) poison_all = 1;
        else if (!strcmp(argv[i], "-S") && i + 2 < argc) { stex = argv[++i]; sbnd = argv[++i]; }
        else if (!strcmp(argv[i], "-F") && i + 1 < argc) phmask = (int)strtol(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "-f") && i + 1 < argc) nframes = atoi(argv[++i]);
        else cp = argv[i];
    }
    if (!cp) { fprintf(stderr, "usage: meshrun corpus.vmc [-g gif.bin] [-m mesh] [-v]\n"); return 2; }
    FILE *f = fopen(cp, "rb"); if (!f) { perror(cp); return 2; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    void *blob = aligned_alloc(16, (sz + 15) & ~15L);
    if (fread(blob, 1, sz, f) != (size_t)sz) return 2;
    fclose(f);
    vmc_t v;
    if (vmc_open(&v, blob, (uint32_t)sz)) { fprintf(stderr, "bad corpus\n"); return 2; }
    if (gp) gf = fopen(gp, "wb");
    vuref_fpu_mode();
    dc_vu1_native_on = native;
    int fail = 0;
    if (stex) {                       /* the vstress scene's views */
        static void *sb[2]; const char *sp[2] = { stex, sbnd };
        for (int k = 0; k < 2; k++) {
            FILE *g = fopen(sp[k], "rb"); if (!g) { perror(sp[k]); return 2; }
            fseek(g, 0, SEEK_END); long gz = ftell(g); fseek(g, 0, SEEK_SET);
            sb[k] = aligned_alloc(16, (gz + 15) & ~15L);
            if (fread(sb[k], 1, gz, g) != (size_t)gz) return 2;
            fclose(g);
        }
        const uint32_t *H = sb[0];
        if (H[0] != 0x31525453 || ((const uint32_t *)sb[1])[0] != 0x31444E42 || H[15] != v.h->nmesh || ((const uint32_t *)sb[1])[1] != v.h->nmesh) {
            fprintf(stderr, "-S: data does not match the corpus\n"); return 2;
        }
        VX = (const vmcx_t *)((const uint8_t *)sb[0] + H[14]); BN = (const bnd_t *)((const uint8_t *)sb[1] + 8);
        VMC = v; quiet = !verbose;
        uint32_t tot;
        if (vs_models(&tot) < 0) { fprintf(stderr, "-S: model missing\n"); return 2; }
        for (int ph = 0; ph < NPHASE; ph++) {
            if (!((phmask >> ph) & 1)) continue;
            long r0 = t_runs, b0 = t_bad, l0 = t_lib; unsigned f0 = dc_vu1_stats.native_fallback, c0 = dc_vu1_stats.lib_clip;
            for (int fi = 0; fi < nframes; fi++) { vs_frame(ph, fi); vs_draw(ph); s_fail |= s_last; }
            printf("PHASE %d %-18s frames %d runs %ld mismatching %ld | native library path %ld, handed back %u, clipped triangles %u\n", ph, pname[ph], nframes,
                   t_runs - r0, t_bad - b0, t_lib - l0, dc_vu1_stats.native_fallback - f0, dc_vu1_stats.lib_clip - c0);
        }
        fail = s_fail;
    } else
    for (uint32_t i = 0; i < v.h->nmesh; i++) if (only < 0 || (uint32_t)only == i) fail |= run_mesh(&v, i);
    if (gf) fclose(gf);
    printf("meshes %u runs %ld mismatching runs %ld (meshes failing %ld) ref cap %ld uninit reads %ld (prefetch past the last vertex %ld) "
           "| kicks %ld GS vertices %ld refcyc %lld | native %s: %ld runs (library path %ld), %u fallbacks, clipped triangles %u\n", v.h->nmesh, t_runs, t_bad,
           t_meshes_bad, t_cap, n_uninit, n_over, t_kicks, t_verts, (long long)t_cyc, native ? "on" : "off", t_nat, t_lib, dc_vu1_stats.native_fallback,
           dc_vu1_stats.lib_clip);
    printf("fields:"); for (int k = 0; k < 12; k++) printf(" %s:%ld", FN[k], fieldbad[k]); printf("\n");
#ifdef DC_VU1N_FTRV_MEAS
    { void dc_vu1n_ftrv_report(void); dc_vu1n_ftrv_report(); }
#endif
    return fail;
}
