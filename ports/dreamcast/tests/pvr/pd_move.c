/* Host test of the texture packets put off (src/pvr/gs_pvr_set.h: pd, pd_live, pd_off, pd_pack, pd_sync): random packets of known sets, most to another address
 * than last time, against the plain rule: a packet's uploads are live, whatever they touch is not.  Asked after every packet: pd_live never says yes
 * wrongly, a set moves exactly when its texture is not live (its CLUT may be, no other upload); at every look-up (pd_sync): us[] = the live ones, in order.
 *   cc -O2 -Wall -Isrc/pvr tests/pvr/pd_move.c -o build-rh/pd_move && build-rh/pd_move [ops] [seed] */
#include <stdint.h>
#define PVR_HOT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DC_NOSTATS 1
#define DC_STAT(...) ((void)0)
#define UPL_MAX 160
#define VIEW_MAX 256
#define RC_MAX 384
#define RS_N 76u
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
static uint32_t rng;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng % n; }
static uint8_t live[UPL_MAX]; static uint16_t at[UPL_MAX][2];      /* the rule's: live, and where */
static void rule_put(uint32_t i, uint32_t b0, uint32_t b1) {
    for (uint32_t j = 0; j < UPL_MAX; j++) if (live[j] && at[j][0] < b1 && b0 < at[j][1]) live[j] = 0;
    live[i] = 1; at[i][0] = (uint16_t)b0; at[i][1] = (uint16_t)b1;
}
static int both(const rset_t *S1) { return live[S1->slot[0]] && live[S1->slot[S1->n - 1]]; }
static const pvtx_rec_t clut = { .kind = PVTX_CLUT }, texture = { .kind = 1 };
static int none(const rset_t *S1) { return (!live[S1->slot[0]] || (S1->n == 2 && upl[S1->slot[0]].r0 == &clut)) && !live[S1->slot[S1->n - 1]]; }   /* free to move */
static const char *check(void) {
    int n = 0;
    for (int i = 0; i < UPL_MAX; i++) { n += live[i]; if (live[i] != (ub[i].st == US_LIVE)) return "live is not the rule's"; if (live[i] && (ub[i].b0 != at[i][0] || ub[i].b1 != at[i][1])) return "another place"; }
    if (n != nus) return "us[]: number";
    for (int k = 0; k < nus; k++) if (ub[us[k]].st != US_LIVE || (k && ub[us[k - 1]].b1 > ub[us[k]].b0)) return "us[]: order";
    for (uint32_t s = 0; s < RS_N; s++) if (rs[s].n && rs[s].nz != (uint32_t)(!live[rs[s].slot[0]]) + (rs[s].n == 2 && !live[rs[s].slot[1]])) return "nz";
    return NULL;
}
int main(int argc, char **argv) {
    const long ops = argc > 1 ? atol(argv[1]) : 300000;
    rng = argc > 2 ? (uint32_t)atol(argv[2]) : 12345u;
    uint32_t u = 0; const char *bad = NULL; long moves = 0, off = 0, no = 0, syncs = 0, yes = 0, packs = 0, w0 = 0;
    for (uint32_t s = 0; s < RS_N; s++) {                  /* CLUT below its texture; some with a gap, some the other way round, some alone */
        rset_t *S1 = &rs[s]; const uint32_t c = 1 + 3 * (rnd(3) == 0), t = 1 + rnd(rnd(3) ? 33 : 129), g = rnd(8) ? 0 : 1 + rnd(9);
        S1->n = rnd(8) ? 2 : 1; S1->nz = S1->n; rs_used[s / 32] |= 1u << s % 32;
        for (uint32_t k = 0; k < S1->n; k++, u++) { const uint32_t z = S1->n == 1 || k ? t : c, b = k ? c + g : 0; S1->slot[k] = (uint16_t)u; ub[u].b0 = (uint16_t)b; ub[u].b1 = (uint16_t)(b + z); ub[u].set = (uint8_t)(s + 1); ub[u].st = US_ASLEEP; uu[u / 32] |= 1u << u % 32; }
        if (S1->n == 2) upl[S1->slot[0]].r0 = rnd(4) ? &clut : &texture;
        rs_span(S1);
    }
    upl_hi = (int)u;
    uint32_t bump = 0;
    for (long op = 0; op < ops && !bad; op++) {
        const uint32_t s = rnd(40) ? (uint32_t)op % RS_N : rnd(RS_N); rset_t *const S1 = &rs[s];
        uint32_t to = S1->lo;
        if (rnd(12)) { const uint32_t z = (uint32_t)(S1->hi - S1->lo); if (bump + z > 420) bump = rnd(40); to = rnd(30) ? bump : rnd(420); if (to == bump) bump += z; }
        const int d = (int)to - S1->lo;
        if (d && op >> 13 & 1 && !none(S1)) continue;      /* (a long list: nothing brings it up to date) */
        if (d) {                                           /* gs_pvr_upl_run, a known packet that names another place */
            moves++;
            const int was = none(S1); uint32_t ok = S1->nz == S1->n; 
            if (!ok) { ok = pd_off(S1); off += ok && pd_n; }
            if (ok != (uint32_t)was) { bad = "pd_off"; break; }
            if (!ok) { no++; continue; }
            live[S1->slot[0]] = 0;
            for (uint32_t k = 0; k < S1->n; k++) { ub_t *const A = &ub[S1->slot[k]]; A->b0 = (uint16_t)(A->b0 + d); A->b1 = (uint16_t)(A->b1 + d); }   /* rs_shift */
            S1->lo = (uint16_t)(S1->lo + d); S1->hi = (uint16_t)(S1->hi + d);
        }
        if (pd_n ? pd[pd_n - 1].s != s : S1->nz) {                 /* run_take */
            if (pd_n == PD_N) { pd_pack(); packs++; w0 += pd_n; }
            pd[pd_n].lo = S1->lo; pd[pd_n].hi = S1->hi; pd[pd_n++].s = (uint16_t)s; S1->nz |= PD_BIT;
        } else if (!both(S1)) { bad = "pd_live: yes, wrongly (packet)"; break; }
        for (uint32_t k = 0; k < S1->n; k++) rule_put(S1->slot[k], ub[S1->slot[k]].b0, ub[S1->slot[k]].b1);
        for (uint32_t k = 0; k < 3; k++) { const uint32_t x = rnd(RS_N); if (pd_live(x, rs[x].lo, rs[x].hi)) { yes++; if (!both(&rs[x])) bad = "pd_live: yes, wrongly"; } }
        if (!rnd(op >> 13 & 1 ? 4000 : 12)) { pd_sync(); syncs++; if (!bad) bad = check(); if (!rnd(9)) park_tick++; }
    }
    if (bad) { printf("pd_move: %s: FAIL\n", bad); return 1; }
    printf("pd_move: %ld packets, %ld to another place (%ld with others still put off, %ld while live), %ld look-ups, list full %ld times (%ld left), pd_live yes %ld: %s\n", ops, moves, off, no, syncs, packs, packs ? w0 / packs : 0, yes, off && no && packs && yes ? "equal" : "PATH NOT REACHED, FAIL");
    return !(off && no && packs && yes);
}
