/* Host test of upl_take (src/pvr/gs_pvr_set.h): the slot of a new IMAGE upload when the upload table is full of live and sleeping
 * uploads, with a table of 32 slots. Random uploads, sets made of live uploads, sets woken as gs_pvr_upl_run does, set ageing. After
 * every operation: us[] = the live slots in order with disjoint ranges, uu / uz / ub1 / upl_hi agree, and an upload is refused only
 * when every slot is live.
 *   cc -O2 -Wall -Isrc/pvr tests/pvr/upl_full.c -o build-rh/upl_full && build-rh/upl_full [ops] [seed]
 * Exit 0: equal. -DOLD_TAKE: the step as it was before (58dc2ce34) must fail. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DC_NOSTATS 1
#define UPL_MAX 32
#define RS_N 24u
#define RS_T 4u
#define PARK_TICKS 2
enum { PF_FULL = 0, PF_AGE, PF_VRAM, PF_N, PF_PARK = -1 };
typedef struct { uint32_t hhi, hlo; } pvtx_rec_t;
typedef struct { uint16_t unext; uint8_t ghost; int upl; } view_t;
typedef struct { uint16_t vhead, cn, nr; uint8_t vk; uint32_t vstamp, vbytes, vfp, cfp; void *vram; uint32_t *cdat; const pvtx_rec_t *r0; } upl_t;
static upl_t upl[UPL_MAX];
static view_t views[1];
static uint16_t ub0[UPL_MAX], ub1[UPL_MAX], us[UPL_MAX], uo[UPL_MAX], upl_live, upl_peak;
static int nus, upl_hi, us_keep, npark;
static uint32_t us_gen, us_repl, uu[UPL_MAX / 32], uz[UPL_MAX / 32], bs_epoch, park_tick;
static uint8_t uset[UPL_MAX], uhv[UPL_MAX];
static struct { uint32_t inl_vram, inl_park, inl_reuse, inl_reuse_bytes; } gs_pvr_tex_stats;
static void park_put(const upl_t *U, uint32_t s, uint16_t g) { (void)U; (void)s; (void)g; }
static void park_free(int j, int w) { (void)j; (void)w; }
static void ghost_kill(view_t *v) { (void)v; }
static uint16_t upl_ghosts(upl_t *U, uint32_t *s, int g) { (void)U; (void)s; (void)g; return 0; }
static void cdat_put(uint32_t *d, uint32_t n, uint32_t a, uint32_t b, uint32_t c) { (void)d; (void)n; (void)a; (void)b; (void)c; }
static void rc_put(const pvtx_rec_t *r, int n) { (void)r; (void)n; }
static void vh_link(view_t *v) { (void)v; }
static void ul_link(view_t *v) { (void)v; }
#include "gs_pvr_us.h"
static void rs_free(unsigned s, int why);
static void upl_release(int i) {   /* the index part of gs_pvr.c's */
    if (uset[i]) rs_free(uset[i] - 1u, PF_PARK);
    us_del(i);
    memset(&upl[i], 0, sizeof upl[i]); ub0[i] = ub1[i] = 0; uhv[i] = 0; upl_live--;
    while (upl_hi && !ub1[upl_hi - 1]) upl_hi--;
}
#include "gs_pvr_set.h"
static int take(uint32_t dbp, uint32_t n1, int *kl) {
#ifndef OLD_TAKE
    return upl_take(dbp, n1, kl);
#else
    const int no = us_overlap_k(*kl, dbp, uo), k0 = *kl - no;
    int slot = upl_free_lo();
    us_keep = 1;
    for (int k = 0; k < no; k++)
        if (uset[uo[k]]) upl_sleep(uo[k]); else { upl_release(uo[k]); if (slot < 0 || uo[k] < slot) slot = uo[k]; }
    us_keep = 0;
    if (slot < 0 && upl_hi < UPL_MAX) slot = upl_hi;
    while (slot < 0 && rs_evict(PF_FULL)) slot = upl_free_lo();
    if (no && slot < 0) for (int k = 0; k < no; k++) us_del(uo[k]);
    else if (no) { ub0[slot] = (uint16_t)dbp; ub1[slot] = (uint16_t)n1; us_run_replace(k0, no, uo, slot); us_repl++; }
    if (no) *kl = -1;
    return slot;
#endif
}
static uint32_t rng;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng % n; }
static const char *check(void) {
    uint32_t live = 0;
    for (int k = 0; k < nus; k++) {
        const int i = us[k];
        if (i >= UPL_MAX || live >> i & 1) return "us[] entry twice";
        live |= 1u << i;
        if (!ub1[i]) return "us[] holds a freed slot";
        if (k && ub1[us[k - 1]] > ub0[i]) return "us[] out of order";
    }
    if (live != uu[0]) return "uu is not us[]";
    if (uu[0] & uz[0]) return "live and asleep";
    for (int i = 0; i < UPL_MAX; i++) {
        if (!ub1[i] != !((uu[0] | uz[0]) >> i & 1)) return "slot used and free";
        if (ub1[i] && i >= upl_hi) return "slot above upl_hi";
    }
    return nus == upl_live ? NULL : "upl_live";
}
int main(int argc, char **argv) {
    const long ops = argc > 1 ? atol(argv[1]) : 2000000;
    rng = argc > 2 ? (uint32_t)atol(argv[2]) : 12345u;
    long full = 0, own = 0, hi = 0, refused = 0, wakes = 0;
    for (long op = 0; op < ops; op++) {
        const uint32_t what = rnd(16);
        const char *bad = NULL;
        if (what < 9) {                              /* an upload */
            const uint32_t dbp = rnd(60) * 4, n1 = dbp + 1 + rnd(rnd(4) ? 4 : 24);
            int kl = us_lt(n1);
            const int no = us_overlap_k(kl, dbp, uo);
            int asleep = no > 0;
            for (int k = 0; k < no; k++) asleep &= uset[uo[k]] != 0;
            const uint32_t lost = rc_s.lost, hi0 = (uint32_t)upl_hi;
            const int was_full = upl_free_lo() < 0 && upl_hi == UPL_MAX && (!no || asleep);
            uint16_t o[UPL_MAX]; memcpy(o, uo, sizeof o);
            const int slot = take(dbp, n1, &kl);
            if (was_full) { full++; if (rc_s.lost != lost) for (int k = 0; k < no; k++) if (!ub1[o[k]] || o[k] == slot) { own++; break; } hi += (uint32_t)upl_hi < hi0; }
            if (slot < 0) { refused++; if (nus != UPL_MAX) bad = "refused with a slot not live"; }
            else {
                ub0[slot] = (uint16_t)dbp; ub1[slot] = (uint16_t)n1;
                if (kl >= 0) us_add_at(slot, kl);
                if (slot >= upl_hi) upl_hi = slot + 1;
                upl_live++;
            }
        } else if (what < 12) {                      /* a set of live uploads that have none */
            unsigned s = 0; int n = 0;
            while (s < RS_N && rs[s].n) s++;
            if (s == RS_N || !nus) continue;
            rset_t *S1 = &rs[s];
            memset(S1, 0, sizeof *S1);
            for (int k = (int)rnd((uint32_t)nus), w = 1 + (int)rnd(RS_T); k < nus && n < w; k++) if (!uset[us[k]]) { S1->t[n++].slot = us[k]; uset[us[k]] = (uint8_t)(s + 1); }
            if (!n) continue;
            S1->n = (uint8_t)n; S1->stub = rnd(1u << 20); S1->nx = sh[SH_H(S1->stub)]; sh[SH_H(S1->stub)] = (uint8_t)(s + 1);
        } else if (what < 15) {                      /* a sleeping set comes back (gs_pvr_upl_run) */
            rset_t *S1 = &rs[rnd(RS_N)];
            if (!S1->n || !S1->nz) continue;
            for (int k = 0; k < S1->n; k++) {
                const int i = S1->t[k].slot;
                if (!upl_asleep(i)) continue;
                const int kl = us_lt(ub1[i]), no = us_overlap_k(kl, ub0[i], uo);
                if (no) {
                    us_keep = 1;
                    for (int j = 0; j < no; j++) if (uset[uo[j]]) upl_sleep(uo[j]); else upl_release(uo[j]);
                    us_keep = 0;
                    us_run_replace(kl - no, no, uo, i);
                } else us_add_at(i, kl);
                upl_wake(i); wakes++;
            }
            S1->nz = 0;
            for (int k = 0; k < S1->n; k++) S1->nz += (uint8_t)upl_asleep(S1->t[k].slot);
        } else if (!rnd(8)) { park_tick++; rs_age(); }
        if (!bad) bad = check();
        if (bad) { printf("upl_full: op %ld: %s: FAIL\n", op, bad); return 1; }
    }
    printf("upl_full: %ld ops, table full %ld (an overlapped one's set ended %ld, top lowered %ld, refused %ld), woken %ld: %s\n", ops, full, own, hi, refused, wakes,
           full && own && hi ? "equal" : "PATH NOT REACHED, FAIL");
    return !(full && own && hi);
}
