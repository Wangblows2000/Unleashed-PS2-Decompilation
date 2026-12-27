/* On the SH-4 (Flycast): the pair moves of put_const (dc_vu1.c) and gp_same (dc_gspacket.c) against their C forms: memory, kept old words, counters, results.
 * The functions are cut out of the sources by const_sh4.sh, once with the assembly (A_), once without (C_).  The destinations' alignment is tested too: the emulator
 * does not fault on it.  A changed word (control) must be seen.   prints CONST_SH4 PASS / FAIL */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#define GP_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define DC_STAT(x) ((void)0)
#define NOTE_UNDO 32
typedef union { float f[4]; uint32_t u[4]; uint64_t q[2]; } dc_vq_t;
typedef struct { dc_vq_t mem[1024] __attribute__((aligned(32))); } vu_t;
typedef struct { uint32_t kgen, noted, cnew, undo_n; } glue_t;
typedef struct { dc_vq_t q[NOTE_UNDO]; uint32_t a[NOTE_UNDO]; } nu_t;
static vu_t vua, vuc;
static glue_t gla, glc;
static nu_t nua __attribute__((aligned(32))), nuc __attribute__((aligned(32)));
static uint32_t chk;
static void mvp_check(dc_vq_t *m) { chk += m->u[0]; }
#include "const_part.h"
static uint32_t rs = 0x2545F491u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t src[64] __attribute__((aligned(32)));
static int differ(void) {
    return memcmp(&vua, &vuc, sizeof vua) || memcmp(&gla, &glc, sizeof gla) || memcmp(&nua, &nuc, sizeof nua) || memcmp(&A_gp_vu, &C_gp_vu, sizeof A_gp_vu);
}
int main(void) {
    static const uint16_t at[8] = { 208, 218, 496, 500, 504, 506, 508, 730 };
    long bad = 0;
    if (((uintptr_t)A_gp_vu.w | (uintptr_t)nua.q | (uintptr_t)vua.mem) & 7) { printf("CONST_SH4 a table is not on 8 bytes\n"); bad++; }
    for (int i = 0; i < 200000; i++) {
        const uint32_t ad = at[rnd() & 7], n = 1 + rnd() % 8, k = rnd() % 9, m = 1 + rnd() % 4;
        for (uint32_t j = 0; j < 4 * n; j++) src[j] = rnd() & 7 ? vuc.mem[ad].u[j] : rnd();      /* mostly the words that are there */
        gla.noted = glc.noted = rnd() & 1;
        A_put_const(ad, src, n); C_put_const(ad, src, n);
        for (uint32_t j = 0; j < 4 * m; j++) src[j] = rnd() & 7 ? C_gp_vu.w[k][j] : rnd();
        if (!(rnd() & 15)) A_gp_vu.ok = C_gp_vu.ok = rnd();
        const uint32_t s = (uint32_t)(uintptr_t)src;
        if (A_gp_same(k, s, m) != C_gp_same(k, s, m)) bad++;
        if ((i & 63) == 0 && differ()) { if (bad++ < 5) printf("CONST_SH4 differs at %d\n", i); break; }
    }
    if (differ()) bad++;
    vua.mem[511].u[3] ^= 1;
    const int seen = differ();
    printf("CONST_SH4 %s (200000 rounds; control %s)\nCONST_SH4 DONE\n", bad || !seen ? "FAIL" : "PASS", seen ? "seen" : "NOT seen");
    return 0;
}
