/* Stream-direct compare harness (src/platform/dc_sd.h; docs/VU1.md "Stream-direct batches").  TEST ONLY.
 * Built twice from the same sources (tests/vu1/sd.mk): sdcmp_off without dc_sd.o (every batch code by code, the native
 * kernels: today's path) and sdcmp_on with it (-DDC_SD_TEST).  Each run pushes a corpus through vmc_kick on the game's
 * VIF1 path (dc_vu1_vif1_run, VMC_VIF1RUN) and writes one record per mesh: GIF stream hash, the VU1 registers, VU1 data
 * memory, the VU1 counters and (on) the qwords the SD path did not write (the taken batches' input [TOP, TOP+2+3n)).
 *   sdcmp_X CORPUS.vmc DUMP [-r ROUNDS] [-g GIF] [-P]    -P (on): poison every taken batch's input range after the batch
 *   sdcmp_X -c DUMP_OFF DUMP_ON                             compare: 0 differing meshes = exit 0
 * The GIF stream (-g) is byte-comparable with meshrun -N's.
 *   sdcmp_ta CORPUS.vmc DUMP -T TRI [-W]    the triangles in the TA pool per mesh, in order (x y z u v colour fog a vertex);
 *                                           -W: no window (nothing dropped for being outside it)
 *   sdcmp_ta -t TRI_A TRI_B [-x]            the same triangles in the same order; -x: but for triangles outside the
 *                                           window (-xw: -w's) or under 2 pixels in x and y (the drops differ) */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_sd.h"
#include "vmc.h"
#ifdef VMC_VIF1RUN
#include "dc_nnmesh.h"
#endif

const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
static uint32_t gh = 2166136261u; static uint64_t gq; static FILE *gf;
static uint32_t fnv(uint32_t h, const void *p, size_t n) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
#ifdef SD_TA          /* tests/vu1/ta_stub.c linked: the direct TA path runs; a GIF packet closes an open strip batch first */
void dc_vu1_ta_close(void);
uint32_t ta_stub_hash(uint32_t *nent); uint32_t ta_stub_pool_hash(void); void ta_stub_eol(void);
extern uint32_t ta_stub_calls[8];
#endif
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
#ifdef SD_TA
    dc_vu1_ta_close(); ta_stub_eol();
#endif
    gh = fnv(gh, p, (size_t)qwc * 16); gq += qwc; if (gf) fwrite(p, 16, qwc, gf);
}

typedef struct {
    uint32_t mesh, round, gh; uint64_t gq;
    uint32_t th, tp, tn;              /* SD_TA: TA pool + call sequence hash, pool hash, committed entries */
    uint32_t nr;                      /* on: near-plane batches taken so far (from then on GIF, TA calls and counters
                                       * differ by design: compared are the TA entries, registers and memory) */
    uint8_t regs[offsetof(dc_vu1_t, mem)];
    dc_vq_t mem[1024];
    uint8_t mask[1024];               /* 1: not written by the SD path (excluded from the memory compare) */
    dc_vu1_stats_t st;
} rec_t;
#ifndef DC_SD_TEST
dc_sd_stats_t dc_sd_stats;         /* dc_vu1_native2.c counts in it; no dc_sd.o here */
#endif
static uint8_t mask[1024];
static int poison;
#ifdef DC_SD_TEST
static void taken(uint32_t top, uint32_t n) {
    static uint32_t culled, nr, bh;
    if (dc_sd_stats.behind != bh) {           /* every vertex behind: the packet area past the tag is dead (batch_k's
                                               * pass 2 may have written part of it before its library exit) */
        bh = dc_sd_stats.behind;
        for (uint32_t i = top + 113; i < top + 113 + 3 * n && i < 1024; i++) mask[i] = 1;
    }
    if (dc_sd_stats.near != nr) {             /* the near-plane path: the library's piece buffers are not written */
        nr = dc_sd_stats.near;
        for (uint32_t i = top + 224; i < top + 496 && i < 1024; i++) mask[i] = 1;
    }
    if (dc_sd_stats.culled != culled) {       /* a dropped batch: its packet area (TOP+112..) is dead, and the per-code
                                               * path's pre-pass drop (batch_out) leaves it unwritten */
        culled = dc_sd_stats.culled;
        for (uint32_t i = top + 112; i < top + 113 + 3 * n && i < 1024; i++) mask[i] = 1;
    }
    for (uint32_t i = top; i < top + 2 + 3 * n && i < 1024; i++) {
        mask[i] = 1;
        if (poison) for (int k = 0; k < 4; k++) dc_vu1.mem[i].u[k] = 0x7F7F03FFu;
    }
}
#endif

#ifdef DC_SD_TEST
static void ivh(uint32_t lo, uint32_t hi) { for (uint32_t i = lo; i < hi && i < 1024; i++) mask[i] = 1; }   /* compact batches */
#endif
static int compare(const char *fa, const char *fb) {
    FILE *a = fopen(fa, "rb"), *b = fopen(fb, "rb");
    if (!a || !b) { perror("open"); return 2; }
    static rec_t ra, rb;
    unsigned nm = 0, bad = 0, bg = 0, br = 0, bm = 0, bs = 0, excl = 0, nap = 0;
    while (fread(&ra, sizeof ra, 1, a) == 1) {
        if (fread(&rb, sizeof rb, 1, b) != 1 || ra.mesh != rb.mesh || ra.round != rb.round) { printf("record mismatch at %u\n", nm); return 1; }
        nm++; excl = 0;
        for (int i = 0; i < 1024; i++) excl += rb.mask[i];
        const int ap = rb.nr != 0;
        const int g = ap ? ra.tp != rb.tp || ra.tn != rb.tn : ra.gh != rb.gh || ra.gq != rb.gq || ra.th != rb.th || ra.tn != rb.tn;
        const int r = memcmp(ra.regs, rb.regs, sizeof ra.regs) != 0;
        int mm = 0;
        for (int i = 0; i < 1024; i++) {
            if (rb.mask[i]) continue;
            if (memcmp(&ra.mem[i], &rb.mem[i], 16)) { if (!mm) mm = i + 1; }
        }
        const int s = !ap && memcmp(&ra.st, &rb.st, sizeof ra.st) != 0;
        nap += ap;
        if (g || r || mm || s) {
            if (bad < 10) {
                printf("mesh %u round %u:%s%s%s%s", ra.mesh, ra.round, g ? " GIF/TA" : "", r ? " regs" : "", s ? " counters" : "", mm ? " mem" : "");
                if (g) printf(" [gif %s, TA seq %s, pool %s, entries %u/%u]", ra.gh != rb.gh ? "differs" : "same", ra.th != rb.th ? "differs" : "same",
                              ra.tp != rb.tp ? "differs" : "same", ra.tn, rb.tn);
                if (mm) printf(" (qword %d)", mm - 1);
                if (r) for (size_t k = 0; k < sizeof ra.regs; k += 4) if (memcmp(ra.regs + k, rb.regs + k, 4)) { printf(" [reg byte %zu]", k); break; }
                if (s) printf(" runs %u/%u native %u/%u unpack %u/%u mscal %u/%u xgkick %u/%u", ra.st.runs, rb.st.runs, ra.st.native, rb.st.native,
                              ra.st.unpack, rb.st.unpack, ra.st.mscal, rb.st.mscal, ra.st.xgkick, rb.st.xgkick);
                printf("\n");
            }
            bad++; bg += g; br += r; bm += mm != 0; bs += s;
        }
    }
    printf("sdcmp: %u mesh records, %u differing (GIF %u, regs %u, mem %u, counters %u); last GIF %llu qw; excluded input qwords at the end %u"
           "; %u records after a near-plane batch (TA entries compared)\n", nm, bad, bg, br, bm, bs, (unsigned long long)ra.gq, excl, nap);
    return bad != 0;
}

#ifdef SD_TA
static FILE *tf;
static void tri_dump(uint32_t mesh) {
    extern const uint32_t *ta_stub_pool(uint32_t *);
    static uint32_t done;
    uint32_t n, nt = 0;
    const uint32_t *const p = ta_stub_pool(&n);
    static uint32_t t[1 << 23];
    for (uint32_t i = done, k = 0; i < n; i++) {
        if (++k >= 3) { for (int j = 0; j < 3; j++) memcpy(t + 21 * nt + 7 * j, p + 8 * (i - 2 + j) + 1, 28); nt++; }
        if (p[8 * i] == 0xF0000000u) k = 0;
    }
    done = n;
    fwrite(&mesh, 4, 1, tf); fwrite(&nt, 4, 1, tf); fwrite(t, 84, nt, tf);
}
static float tri_w = 640, tri_h = 480;
static int tri_out(const uint32_t *t) {      /* outside the window (ta_stub.c's; -xw: sdcmp -w's), or tiny */
    const float *const f = (const float *)t;
    float x0 = 1e30f, x1 = -1e30f, y0 = 1e30f, y1 = -1e30f;
    for (int j = 0; j < 3; j++) {
        const float x = f[7 * j], y = f[7 * j + 1];
        if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
    }
    return x1 < 0 || y1 < 0 || x0 > tri_w || y0 > tri_h || (x1 - x0 < 2.1f && y1 - y0 < 2.3f);
}
static int tri_cmp(const char *fa, const char *fb, const int more) {
    FILE *a = fopen(fa, "rb"), *b = fopen(fb, "rb");
    static uint32_t ta[1 << 23], tb[1 << 23];
    uint32_t ha[2], hb[2], bad = 0, nm = 0, na = 0, nb = 0, ex = 0, ea = 0;
    if (!a || !b) return 2;
    while (fread(ha, 4, 2, a) == 2) {
        if (fread(hb, 4, 2, b) != 2 || ha[0] != hb[0]) { printf("sdcmp -t: records differ\n"); return 1; }
        if (fread(ta, 84, ha[1], a) != ha[1] || fread(tb, 84, hb[1], b) != hb[1]) return 2;
        nm++; na += ha[1]; nb += hb[1];
        uint32_t i = 0, k = 0, d = 0;
        while (i < ha[1] || k < hb[1]) {
            if (i < ha[1] && k < hb[1] && !memcmp(ta + 21 * i, tb + 21 * k, 84)) { i++; k++; continue; }
            if (more && k < hb[1] && tri_out(tb + 21 * k)) { ex++; k++; continue; }
            if (more && i < ha[1] && tri_out(ta + 21 * i)) { ea++; i++; continue; }
            d = 1; break;
        }
        if (d) { if (bad++ < 5) printf("mesh %u: triangle %u of %u / %u of %u differs\n", ha[0], i, ha[1], k, hb[1]); }
    }
    printf("sdcmp: triangles of %u meshes: %u / %u, %u meshes differing, only in the first / second (outside the window or tiny) %u / %u\n", nm, na, nb, bad, ea, ex);
    return bad != 0;
}
#endif
int main(int argc, char **argv) {
#ifdef SD_TA
    if (argc >= 4 && !strcmp(argv[1], "-t")) {
        if (argc > 4 && !strcmp(argv[4], "-xw")) { tri_w = 260; tri_h = 219; }
        return tri_cmp(argv[2], argv[3], argc > 4);
    }
#endif
    if (argc >= 4 && !strcmp(argv[1], "-c")) return compare(argv[2], argv[3]);
    if (argc < 3) { fprintf(stderr, "usage: sdcmp CORPUS.vmc DUMP [-r ROUNDS] [-g GIF] [-P] | sdcmp -c A B\n"); return 2; }
    int rounds = 2, offm = 0;
#if defined(SD_TA) && !defined(DC_SD_TEST)
    { extern int ta_stub_nofuse; ta_stub_nofuse = 1; }   /* the reference: joins by gs_pvr_vu_next + dc_vu1n_ta_conv only */
#endif
    for (int i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "-r") && i + 1 < argc) rounds = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-g") && i + 1 < argc) { gf = fopen(argv[++i], "wb"); if (!gf) { perror(argv[i]); return 2; } }
        else if (!strcmp(argv[i], "-P")) {
            poison = 1;
#ifdef DC_SD_TEST
            extern int dc_sd_poison_pre;
            dc_sd_poison_pre = 1;
#endif
        }
#ifdef SD_TA
        else if (!strcmp(argv[i], "-w")) {        /* a small drawn area (the window's top-left part) and a wide depth fit:
                                                   * batches beyond its edges are dropped (batch_out / the post-pass drop) */
            extern float ta_stub_win[6];
            const float w[6] = { 2048.0f - 322.0f, 2048.0f - 60.0f, 2048.0f - 226.0f, 2048.0f - 20.0f, 1e-30f, 1e30f };
            memcpy(ta_stub_win, w, sizeof w);
        }
        else if (!strcmp(argv[i], "-T") && i + 1 < argc) { tf = fopen(argv[++i], "wb"); if (!tf) { perror(argv[i]); return 2; } }
        else if (!strcmp(argv[i], "-W")) { extern int ta_stub_win_on; ta_stub_win_on = 0; }
        else if (!strcmp(argv[i], "-o")) offm = 1;   /* every third mesh drawn off-target (begin 2, the off query) */
        else if (!strcmp(argv[i], "-r")) { extern int ta_stub_refuse; ta_stub_refuse = 1; }   /* begin refuses some packets */
#endif
    }
    FILE *f = fopen(argv[1], "rb"); if (!f) { perror(argv[1]); return 2; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *blob = aligned_alloc(16, (size_t)(sz + 15) & ~(size_t)15);
    if (fread(blob, 1, (size_t)sz, f) != (size_t)sz) return 2;
    fclose(f);
    FILE *d = fopen(argv[2], "wb"); if (!d) { perror(argv[2]); return 2; }
    vmc_t v;
    if (vmc_open(&v, blob, (uint32_t)sz)) { fprintf(stderr, "bad corpus\n"); return 2; }
#ifdef DC_SD_TEST
    dc_sd_taken_hook = taken;
    dc_sd_iv_hook = ivh;
#endif
    dc_vu1_init(); memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);
    static rec_t r;
    int bad = 0;
    for (int k = 0; k < rounds; k++)
        for (uint32_t i = 0; i < v.h->nmesh; i++) {
#ifdef SD_TA
            { extern int ta_stub_off; ta_stub_off = offm && i % 3 == 1; }
#endif
            if (vmc_kick(&v, i, VMC_PATH_VIF)) bad++;
#ifdef SD_TA
            dc_vu1_ta_close();                                /* as the next GS entry would */
            r.th = ta_stub_hash(&r.tn); r.tp = ta_stub_pool_hash();
            if (tf) tri_dump(i);
#endif
            r.mesh = i; r.round = (uint32_t)k; r.gh = gh; r.gq = gq;
#ifdef DC_SD_TEST
            r.nr = dc_sd_stats.near + dc_sd_stats.behind;   /* behind: its empty packet is not XGKICKed (dc_sd.c sd_behind) */
#endif
            dc_vu1_sync();
            memcpy(r.regs, &dc_vu1, sizeof r.regs); memcpy(r.mem, dc_vu1.mem, sizeof r.mem); memcpy(r.mask, mask, sizeof mask);
            r.st = dc_vu1_stats;
            fwrite(&r, sizeof r, 1, d);
        }
    fclose(d);
    if (gf) fclose(gf);
    fprintf(stderr, "sdcmp: %u meshes x %d rounds, %d kick errors, GIF %llu qw, VU1 runs %u (native %u, TA direct %u, lib %u, cull %u, bf %u)\n",
            v.h->nmesh, rounds, bad, (unsigned long long)gq, dc_vu1_stats.runs, dc_vu1_stats.native, dc_vu1_stats.ta_direct,
            dc_vu1_stats.native_lib, dc_vu1_stats.native_cull, dc_vu1_stats.cull_bf);
#ifdef SD_TA
    { extern uint32_t ta_stub_fused;
    fprintf(stderr, "sdcmp: TA stub begin %u (refused %u) next %u (fused %u, refused %u) grow %u end %u window %u\n", ta_stub_calls[0], ta_stub_calls[1],
            ta_stub_calls[2], ta_stub_fused, ta_stub_calls[3], ta_stub_calls[4], ta_stub_calls[5], ta_stub_calls[6]); }
#endif
#ifdef DC_SD_TEST
    if (dc_sd_report) dc_sd_report();
    {   /* the VIF counters the feed left (vmc.c) and the chunk dispatches per program: equal for two paths that take
         * the same codes */
        extern unsigned vmc_vifcnt[0x80], vmc_vifb[2]; extern uint32_t vmc_vifcyc[2];
        printf("VIFCNT: %08x ub %u mb %u cl %u wl %u calls %08x\n", (unsigned)fnv(2166136261u, vmc_vifcnt, sizeof vmc_vifcnt), vmc_vifb[0],
               vmc_vifb[1], (unsigned)vmc_vifcyc[0], (unsigned)vmc_vifcyc[1], (unsigned)fnv(2166136261u, dc_vu1_prog_calls, sizeof dc_vu1_prog_calls));
    }
#ifdef VMC_VIF1RUN    /* native mesh packets (dc_nnmesh.h): the counters, and sd_behind decided by the batch sphere */
    dc_nnmesh_report();
    printf("nnmesh: all-behind batches %lu, of them by their sphere %lu\n", (unsigned long)dc_sd_stats.behind, (unsigned long)dc_sd_stats.b_sphere);
#endif
#endif
    return bad != 0;
}
