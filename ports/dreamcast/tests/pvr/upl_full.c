/* Host test of upl_take (src/pvr/gs_pvr_set.h): the slot of a new IMAGE upload when the upload table is full of live and sleeping
 * uploads, with a table of 32 slots. Random uploads, sets made of live uploads, sets woken (rs_wake), set ageing. After
 * every operation: us[] = the live slots in order with disjoint ranges, uu / st / b1 / upl_hi agree, and an upload is refused only
 * when every slot is live. rs_wake must leave the tables its uploads leave when they come one by one.
 * Faults it must catch in rs_wake: released uploads, the gap, the first base, the length of the run or the other order not asked.
 *   cc -O2 -Wall -Isrc/pvr tests/pvr/upl_full.c -o build-rh/upl_full && build-rh/upl_full [ops] [seed]
 * Exit 0: equal. -DOLD_TAKE: the step as it was before (58dc2ce34) must fail. */
#include <stdint.h>
#define PVR_HOT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DC_NOSTATS 1
#define DC_STAT(...) ((void)0)
#define UPL_MAX 32
#define VIEW_MAX 256
#define RC_MAX 384
#define RS_N 24u
#define RS_T 2u
#define PARK_TICKS 2
enum { PF_FULL = 0, PF_AGE, PF_VRAM, PF_N, PF_PARK = -1 };
typedef struct { uint32_t hhi, hlo, kind; } pvtx_rec_t;
enum { PVTX_CLUT = 2 };
typedef struct { uint16_t vhead, cn, nr; uint8_t vk; uint32_t vstamp, vbytes, vfp, cfp; void *vram; uint32_t *cdat; const pvtx_rec_t *r0; } upl_t;
static upl_t upl[UPL_MAX];
typedef struct { uint16_t b0, b1; uint8_t set, hv, st, pu; } ub_t;
static ub_t ub[UPL_MAX];
enum { US_FREE = 0, US_LIVE, US_ASLEEP };
static uint16_t us[UPL_MAX], uo[UPL_MAX];
static int nus, upl_hi, us_keep, npark;
static uint32_t pd_n, view_live, rc_live;
static uint32_t us_gen, us_repl, uu[UPL_MAX / 32], bs_epoch, park_tick;
static struct { uint32_t inl_park; } gs_pvr_tex_stats;
static void park_put(const upl_t *U, uint32_t s, uint16_t g) { (void)U; (void)s; (void)g; }
static void park_free(int j, int w) { (void)j; (void)w; }
static uint16_t upl_ghosts(upl_t *U, uint32_t *s) { (void)U; (void)s; return 0; }
static void cdat_put(uint32_t *d, uint32_t n, uint32_t a, uint32_t b, uint32_t c) { (void)d; (void)n; (void)a; (void)b; (void)c; }
static void rc_put(const pvtx_rec_t *r, int n) { (void)r; (void)n; }
#include "gs_pvr_us.h"
static void rs_free(unsigned s, int why);
static void upl_release(int i) {   /* the index part of gs_pvr.c's */
    if (ub[i].set) rs_free(ub[i].set - 1u, PF_PARK);
    us_del(i);
    memset(&upl[i], 0, sizeof upl[i]); ub[i].b0 = ub[i].b1 = 0; ub[i].hv = 0;
    while (upl_hi && !ub[upl_hi - 1].b1) upl_hi--;
}
#include "gs_pvr_set.h"
static void rl_put(void) { rl.set = NULL; }
static int take(uint32_t dbp, uint32_t n1, int *kl) {
#ifndef OLD_TAKE
    return upl_take(dbp, n1, kl);
#else
    const int no = us_overlap_k(*kl, dbp, uo), k0 = *kl - no;
    int slot = upl_free_lo();
    us_keep = 1;
    for (int k = 0; k < no; k++)
        if (ub[uo[k]].set) upl_sleep(uo[k]); else { upl_release(uo[k]); if (slot < 0 || uo[k] < slot) slot = uo[k]; }
    us_keep = 0;
    if (slot < 0 && upl_hi < UPL_MAX) slot = upl_hi;
    while (slot < 0 && rs_evict(PF_FULL)) slot = upl_free_lo();
    if (no && slot < 0) for (int k = 0; k < no; k++) us_del(uo[k]);
    else if (no) { ub[slot].b0 = (uint16_t)dbp; ub[slot].b1 = (uint16_t)n1; us_run_replace(k0, no, uo, slot); us_repl++; }
    if (no) *kl = -1;
    return slot;
#endif
}
static uint32_t slots(int st) { uint32_t m = 0; for (int i = 0; i < UPL_MAX; i++) if (ub[i].st == st) m |= 1u << i; return m; }
/* rs_wake by the definition: each upload over the ones it overlaps; tables compared after */
static uint16_t rus[UPL_MAX]; static int rnus; static uint32_t ruu, ruz;
static void ref_wake(const rset_t *S1) {
    uint32_t live = slots(US_LIVE), slp = slots(US_ASLEEP);
    for (int k = 0; k < S1->n; k++) {
        const int i = S1->slot[k];
        if (!(slp >> i & 1)) continue;
        for (int j = 0; j < UPL_MAX; j++)
            if (live >> j & 1 && ub[j].b0 < ub[i].b1 && ub[i].b0 < ub[j].b1) { live &= ~(1u << j); if (ub[j].set) slp |= 1u << j; }
        live |= 1u << i; slp &= ~(1u << i);
    }
    rnus = 0; ruu = live; ruz = slp;
    for (uint32_t b = 0; b < 0x10000u && live; b++)
        for (int j = 0; j < UPL_MAX; j++) if (live >> j & 1 && ub[j].b0 == b) { rus[rnus++] = (uint16_t)j; live &= ~(1u << j); }
}
static uint32_t rng;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng % n; }
static const char *check(void) {
    uint32_t live = 0;
    for (int k = 0; k < nus; k++) {
        const int i = us[k];
        if (i >= UPL_MAX || live >> i & 1) return "us[] entry twice";
        live |= 1u << i;
        if (!ub[i].b1) return "us[] holds a freed slot";
        if (k && ub[us[k - 1]].b1 > ub[i].b0) return "us[] out of order";
    }
    if (live != slots(US_LIVE)) return "live is not us[]";
    if (uu[0] != (live | slots(US_ASLEEP))) return "uu is not live or asleep";
    for (int i = 0; i < UPL_MAX; i++) {
        if (!ub[i].b1 != !(uu[0] >> i & 1)) return "slot used and free";
        if (ub[i].b1 && i >= upl_hi) return "slot above upl_hi";
    }
    for (uint32_t b = rnd(300), k = 0; k < 4; k++, b = rnd(300)) {
        int n = 0;
        while (n < nus && ub[us[n]].b1 <= b) n++;
        if (us_from(b) != n) return "us_from";
        if (us_base(b) != us_start(b)) return "us_base";
    }
    return NULL;
}
static int put(uint32_t dbp, uint32_t n1) {     /* an upload; its slot, -1: refused */
    int kl = us_lt(n1);
    us_overlap_k(kl, dbp, uo);
    const int i = take(dbp, n1, &kl);
    if (i < 0) return i;
    ub[i].b0 = (uint16_t)dbp; ub[i].b1 = (uint16_t)n1;
    if (kl >= 0) us_add_at(i, kl);
    if (i >= upl_hi) upl_hi = i + 1;
    return i;
}
int main(int argc, char **argv) {
    const long ops = argc > 1 ? atol(argv[1]) : 2000000;
    rng = argc > 2 ? (uint32_t)atol(argv[2]) : 12345u;
    long full = 0, own = 0, hi = 0, refused = 0, wakes = 0, whole = 0, game = 0;
    for (long op = 0; op < ops; op++) {
        const uint32_t what = rnd(24);
        const char *bad = NULL;
        if (what < 9) {                              /* an upload */
            const uint32_t dbp = rnd(60) * 4, n1 = dbp + 1 + rnd(rnd(4) ? 4 : 24);
            int kl = us_lt(n1);
            const int no = us_overlap_k(kl, dbp, uo);
            int asleep = no > 0;
            for (int k = 0; k < no; k++) asleep &= ub[uo[k]].set != 0;
            const uint32_t lost = rc_s.lost, hi0 = (uint32_t)upl_hi;
            const int was_full = upl_free_lo() < 0 && upl_hi == UPL_MAX && (!no || asleep);
            uint16_t o[UPL_MAX]; memcpy(o, uo, sizeof o);
            const int slot = take(dbp, n1, &kl);
            if (was_full) { full++; if (rc_s.lost != lost) for (int k = 0; k < no; k++) if (!ub[o[k]].b1 || o[k] == slot) { own++; break; } hi += (uint32_t)upl_hi < hi0; }
            if (slot < 0) { refused++; if (nus != UPL_MAX) bad = "refused with a slot not live"; }
            else {
                ub[slot].b0 = (uint16_t)dbp; ub[slot].b1 = (uint16_t)n1;
                if (kl >= 0) us_add_at(slot, kl);
                if (slot >= upl_hi) upl_hi = slot + 1;
            }
        } else if (what < 12) {                      /* a set of live uploads that have none */
            unsigned s = 0; int n = 0;
            while (s < RS_N && rs[s].n) s++;
            if (s == RS_N || !nus) continue;
            rset_t *S1 = &rs[s]; rs_used[s / 32] |= 1u << s % 32; rs_tick[s] = (uint8_t)park_tick;
            memset(S1, 0, sizeof *S1);
            for (int k = (int)rnd((uint32_t)nus), w = 1 + (int)rnd(RS_T); k < nus && n < w; k++) if (!ub[us[k]].set) { S1->slot[n++] = us[k]; ub[us[k]].set = (uint8_t)(s + 1); }
            if (!n) continue;
            S1->n = (uint8_t)n; S1->stub = rnd(1u << 20); S1->nx = sh[SH_H(S1->stub)]; sh[SH_H(S1->stub)] = (uint8_t)(s + 1);
        } else if (what >= 22) {                     /* a texture and its CLUT above it, as the game sends them: one set, few bases */
            unsigned s = 0;
            while (s < RS_N && rs[s].n) s++;
            if (s == RS_N) continue;
            const uint32_t b = rnd(5) * 48, e = b + 1 + rnd(24), g = e + rnd(3) * 5;
            const int c = put(g, g + 1 + rnd(3)), t = put(b, e);
            if (c < 0 || t < 0 || ub[c].b0 != g || ub[c].st != US_LIVE || ub[c].set || c == t) continue;
            rset_t *S1 = &rs[s]; rs_used[s / 32] |= 1u << s % 32; rs_tick[s] = (uint8_t)park_tick;
            memset(S1, 0, sizeof *S1);
            S1->slot[0] = (uint16_t)c; S1->slot[1] = (uint16_t)t; ub[c].set = ub[t].set = (uint8_t)(s + 1);
            S1->n = 2; S1->stub = rnd(1u << 20); S1->nx = sh[SH_H(S1->stub)]; sh[SH_H(S1->stub)] = (uint8_t)(s + 1);
        } else if (what != 15) {                     /* a sleeping set comes back (gs_pvr_upl_run) */
            rset_t *S1 = &rs[rnd(RS_N)];
            if (!S1->n || !S1->nz) continue;
            whole += S1->nz == S1->n && S1->n == 2;
            game += S1->nz == 2 && ub[S1->slot[1]].b0 < ub[S1->slot[0]].b0;
            wakes += S1->nz;
            ref_wake(S1);
            rs_wake(S1);
            if (nus != rnus || slots(US_LIVE) != ruu || slots(US_ASLEEP) != ruz || memcmp(us, rus, (size_t)nus * 2)) bad = "rs_wake is not one by one";
            for (int k = 0; k < S1->n; k++) if (upl_asleep(S1->slot[k])) bad = "still asleep";
        } else if (!rnd(8)) { park_tick++; rs_age(); }
        if (!bad) bad = check();
        if (bad) { printf("upl_full: op %ld: %s: FAIL\n", op, bad); return 1; }
    }
    printf("upl_full: %ld ops, table full %ld (an overlapped one's set ended %ld, top lowered %ld, refused %ld), woken %ld (%ld whole pairs, %ld with the CLUT above): %s\n", ops, full, own, hi, refused, wakes, whole, game,
           full && own && hi && whole && game ? "equal" : "PATH NOT REACHED, FAIL");
    return !(full && own && hi && whole && game);
}
