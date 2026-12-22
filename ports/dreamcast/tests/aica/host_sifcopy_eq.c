/* Host test: the SNDFI status-block SIF copy (src/aica/iop_env.c sif_copy, shadow compare). tests/aica/host_eq.sh
 * extracts the function (from "#define SH_MIN" to "IMP(sifman_7)") of each iop_env.c version into SIFCOPY_SRC; a seeded
 * sequence of copies runs on it: sparse IOP-side changes to the source (none, single words, bursts), EE-side writes to
 * the mirror (group 0 and elsewhere: what the EE sees afterwards depends on which groups the copy stores), shadow drops
 * (an SNDF RPC), other buffers / sizes / alignments (the plain-copy path). Printed after every copy: a hash of the EE
 * mirror. Two versions must print the same. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
typedef uint32_t u32;
static struct { u32 *img; u32 dst, src, n; int ok; } shw;
/* the store log: every change of the source below marks its 32-byte group */
typedef uint8_t u8;
static u8 iop_dm[1216] __attribute__((aligned(32)));
#define DM_OF(s, n) ((n) == 12416 ? iop_dm : NULL)
static void chg(u32 w) { if (w / 8 < sizeof iop_dm) iop_dm[w / 8] = 1; }
#include SIFCOPY_SRC

static uint64_t rs;
static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static uint64_t fnv(const void *p, size_t n) {
    const uint8_t *b = p; uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < n; i++) { h ^= b[i]; h *= 1099511628211ull; }
    return h;
}
int main(int argc, char **argv) {
    long steps = argc > 1 ? atol(argv[1]) : 20000; rs = argc > 2 ? strtoull(argv[2], 0, 0) : 1;
    enum { BIG = 12416 + 64 };
    uint8_t *sb = memalign(32, 2 * BIG), *db = memalign(32, 2 * BIG);
    for (int i = 0; i < 2 * BIG; i++) { sb[i] = (uint8_t)rnd(256); db[i] = 0; }
    u32 n = 12416, so = 0, dof = 0;
    unsigned long words = 0;
    for (long s = 0; s < steps; s++) {
        if (!rnd(200)) {   /* another transfer shape: size (others than the status block: plain copies) and alignment */
            static const u32 sizes[] = { 12416, 12416, 12416, 12416, 12416, 12416, 12416, 1024, 12400, 64 };
            n = sizes[rnd(10)]; so = rnd(8) ? 0 : 4 * rnd(8) + (rnd(4) ? 0 : 2); dof = rnd(8) ? 0 : 4 * rnd(8);
            memset(iop_dm, 1, sizeof iop_dm);
        }
        u32 *src = (u32 *)(sb + so), *dst = (u32 *)(db + dof), nw = n / 4;
        int m = (int)rnd(10);
        if (m < 3) {}                                                     /* nothing changed but the copy runs */
        else if (m < 8) for (int k = 1 + (int)rnd(3); k; k--) { u32 a = rnd(nw); u32 b = 1u << rnd(32); src[a] ^= b; chg(a); }
        else if (m < 9) { u32 a = rnd(nw), l = 1 + rnd(64); for (u32 i = a; i < nw && i < a + l; i++) { src[i] = (u32)rnd(0x7FFFFFFF) * 2u + 1u; chg(i); } }
        else { u32 a = nw - 1 - rnd(8); src[a] += 1; chg(a); }                                   /* near the end (odd group tail) */
        if (!rnd(4)) dst[rnd(8)] = 0xEE000000u | (u32)s;                  /* the EE's status word area (group 0) */
        if (!rnd(9)) dst[8 + rnd(nw - 8)] = 0xEF000000u | (u32)s;         /* an EE write elsewhere */
        if (!rnd(150)) shw.ok = 0;                                        /* SNDF RPC: shadow dropped */
        sif_copy(dst, src, n);
        words += nw;
        printf("%ld %u %u %u %016llx\n", s, n, so, dof, (unsigned long long)fnv(dst, n));
    }
    fprintf(stderr, "host_sifcopy_eq: %ld copies, %lu words\n", steps, words);
    return 0;
}
