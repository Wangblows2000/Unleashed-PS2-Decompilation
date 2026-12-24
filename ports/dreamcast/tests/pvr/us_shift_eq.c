/* Host test of src/pvr/gs_pvr_us.h (the live-upload index of gs_pvr.c): random IMAGE uploads done the way xfer_start
 * does them (overlapped uploads released with us_keep set, then us_run_replace, or us_add when nothing overlapped)
 * and plain releases (us_del), against a reference kept with memmove (the b93 us_del-each + us_add result). us[0..nus),
 * nus and uu must be equal after every operation; also us_at / us_start / upl_free_lo against full scans.
 *   cc -O2 -Wall -Isrc/pvr tests/pvr/us_shift_eq.c -o build-rh/us_shift_eq && build-rh/us_shift_eq [ops] [seed]
 * Exit 0: equal. A negative control (-DUS_BAD: run replace without the tail shift) must fail. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UPL_MAX 512
typedef struct { uint16_t b0, b1; uint8_t set, hv, st, rsv; } ub_t;
static ub_t ub[UPL_MAX];
enum { US_FREE = 0, US_LIVE, US_ASLEEP };
static uint16_t us[UPL_MAX], uo[UPL_MAX];
static int nus, upl_hi, us_keep;
static uint32_t us_gen;
static uint32_t uu[UPL_MAX / 32];
#include "gs_pvr_us.h"

/* reference: the b93 operations with memmove */
static uint16_t rs[UPL_MAX];
static int rn;
static uint32_t ru[UPL_MAX / 32];
static int r_le(uint32_t b) { int k = 0; while (k < rn && ub[rs[k]].b0 <= b) k++; return k; }
static void r_add(int i) {
    int k = r_le(ub[i].b0);
    memmove(&rs[k + 1], &rs[k], (size_t)(rn - k) * 2); rs[k] = (uint16_t)i; rn++; ru[i / 32] |= 1u << (i % 32);
}
static void r_del(int i) {
    int k = 0;
    while (k < rn && rs[k] != i) k++;
    if (k == rn) return;
    memmove(&rs[k], &rs[k + 1], (size_t)(rn - k - 1) * 2); rn--; ru[i / 32] &= ~(1u << (i % 32));
}
static uint32_t rng = 1;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }
static void release(int i) {                       /* upl_release's index part */
    us_del(i);
    ub[i].b0 = ub[i].b1 = 0;
    while (upl_hi && !ub[upl_hi - 1].b1) upl_hi--;
}
static long fails;
static void check(long op, const char *what) {
    int bad = nus != rn || memcmp(us, rs, (size_t)nus * 2) || memcmp(uu, ru, sizeof uu);
    for (uint32_t b = rnd() % 0x400; !bad && op % 64 == 0 && b < 0x4000; b += 1 + rnd() % 997) {   /* lookups against scans */
        int at = -1, st = -1;
        for (int i = 0; i < upl_hi; i++) if (ub[i].b1 && ub[i].b0 <= b && b < ub[i].b1) at = i;
        for (int i = 0; i < upl_hi; i++) if (ub[i].b1 && ub[i].b0 == b) st = i;
        if (us_at(b) != at || us_start(b) != st || us_base(b) != st) bad = 1;
    }
    int lo = -1;
    for (int i = 0; i < upl_hi; i++) if (!ub[i].b1) { lo = i; break; }
    if (op % 16 == 0 && upl_free_lo() != lo) bad = 1;
    if (bad && fails++ < 5) printf("us_shift_eq: op %ld (%s): nus %d ref %d\n", op, what, nus, rn);
}
int main(int argc, char **argv) {
    long ops = argc > 1 ? atol(argv[1]) : 1000000;
    rng = argc > 2 ? (uint32_t)atol(argv[2]) : 12345u;
    long repl = 0, multi = 0, adds = 0, dels = 0;
    for (long op = 0; op < ops; op++) {
        if (rnd() % 8 == 0 && nus) {                 /* a release from elsewhere (target overwrite, pack detach) */
            int i = us[rnd() % nus];
            r_del(i); release(i); dels++;
            check(op, "del");
            continue;
        }
        /* xfer_start: IMAGE upload [dbp, n1) */
        uint32_t span = rnd() % 4 ? 1 + rnd() % 16 : 1 + rnd() % 256;
        uint32_t dbp = rnd() % 2 && nus ? ub[us[rnd() % nus]].b0 : rnd() % 0x3F00;   /* half: same DBP as a live upload */
        uint32_t n1 = dbp + span;
        const int kl = us_lt(n1);                    /* one search, as xfer_begin / xfer_start */
        const int no = us_overlap_k(kl, dbp, uo);
        const int k0 = kl - no;
        {   /* against the scan: every live upload overlapping [dbp, n1), ascending slot */
            int m = 0, bad = 0;
            for (int i = 0; i < upl_hi; i++) if (ub[i].b1 && ub[i].b0 < n1 && dbp < ub[i].b1) { if (m >= no || uo[m] != i) bad = 1; m++; }
            if ((bad || m != no) && fails++ < 5) printf("us_shift_eq: op %ld: overlap run %d, scan %d\n", op, no, m);
        }
        int slot = upl_free_lo();
        if (no && (slot < 0 || uo[0] < slot)) slot = uo[0];
        for (int k = 0; k < no; k++) r_del(uo[k]);
        us_keep = 1;
        for (int k = 0; k < no; k++) release(uo[k]);
        us_keep = 0;
        if (slot < 0 && upl_hi < UPL_MAX) slot = upl_hi;
        if (slot < 0) { check(op, "full"); continue; }
        ub[slot].b0 = (uint16_t)dbp; ub[slot].b1 = (uint16_t)(n1 < 0xFFFF ? n1 : 0xFFFF);
        if (no) {
#ifdef US_BAD
            us[k0] = (uint16_t)slot; nus -= no - 1; for (int k = 0; k < no; k++) uu[uo[k] / 32] &= ~(1u << (uo[k] % 32)); uu[slot / 32] |= 1u << (slot % 32);
#else
            us_run_replace(k0, no, uo, slot);
#endif
            repl++; multi += no > 1;
        } else {
            if (kl != us_le(ub[slot].b0) && fails++ < 5) printf("us_shift_eq: op %ld: add at %d, us_le %d\n", op, kl, us_le(ub[slot].b0));
            us_add_at(slot, kl); adds++;
        }
        r_add(slot);
        if (slot >= upl_hi) upl_hi = slot + 1;
        check(op, no ? "replace" : "add");
    }
    printf("us_shift_eq: %ld ops (replace %ld, of them multi %ld, add %ld, del %ld), live %d: %s\n", ops, repl, multi, adds,
           dels, nus, fails ? "FAIL" : "equal");
    return fails != 0;
}
