/* MPG upload regression: the game's microcode uploads (the MPG codes of the mesh corpus' library and program streams)
 * in random order with repeats (the same upload again, as the game re-sends a program per model), plus uploads of
 * unknown code at random addresses and sizes, through dc_vu1_vifcode; after every upload the micro-address -> program
 * map (dc_vu1.c seg_at, read by including dc_vu1.c) and the MPG counters are hashed.  TEST ONLY.  Build against two
 * dc_vu1.c versions with the corpus' translated chunks (tests/vu1/Makefile $(GENO)) and diff the outputs:
 *   cc -O1 -w -DDC_VU1_NO_TRACE -IDIR -Itests/vu1 tests/vu1/mpg_eq.c $(GENO) -lm -o mpg_eq     (DIR: a dc_vu1.c)
 *   mpg_eq build-vu1/meshes/corpus.vmc [N] > out.txt */
#include <stdio.h>
#include <stdlib.h>
#include "dc_vu1.c"
#include "vmc.h"

const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { (void)p; (void)qwc; }

static uint32_t rs = 1234567u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
#define MAXU 4096
static const uint32_t *up[MAXU]; static unsigned nup;
static uint32_t junk[2 + 512] __attribute__((aligned(16)));

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: mpg_eq CORPUS.vmc [N]\n"); return 2; }
    FILE *f = fopen(argv[1], "rb"); if (!f) { perror(argv[1]); return 2; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *blob = aligned_alloc(16, (size_t)(sz + 15) & ~(size_t)15);
    if (fread(blob, 1, (size_t)sz, f) != (size_t)sz) return 2;
    fclose(f);
    const int n = argc > 2 ? atoi(argv[2]) : 20000;
    vmc_t v = { 0 };
    v.base = blob; v.h = (const vmc_hdr_t *)blob;
    v.m = (const vmc_mesh_t *)(blob + v.h->off_mesh); v.s = (const vmc_stream_t *)(blob + v.h->off_stream);
    for (uint32_t si = 0; si < v.h->nstream; si++) {              /* every MPG code of the microcode streams */
        if (v.s[si].kind != VMC_LIB && v.s[si].kind != VMC_PROG) continue;
        uint32_t nw; const uint32_t *w = vmc_stream(&v, si, &nw);
        while (nw) {
            const uint32_t code = *w, cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF;
            uint32_t pay = cmd == 0x4A ? (num ? num : 256) * 2 : cmd == 0x20 ? 1 : cmd == 0x30 || cmd == 0x31 ? 4 : 0;
            if (cmd >= 0x60 || cmd == 0x50 || cmd == 0x51 || 1 + pay > nw) break;
            if (cmd == 0x4A && nup < MAXU) up[nup++] = w;
            w += 1 + pay; nw -= 1 + pay;
        }
    }
    printf("MPG uploads in the corpus: %u\n", nup);
    if (!nup) return 2;
    dc_vu1_init();
    const uint32_t *last = up[0];
    for (int i = 0; i < n; i++) {
        uint32_t r = rnd() % 10;
        const uint32_t *w;
        if (r < 6) w = up[rnd() % nup];                           /* a game upload */
        else if (r < 9) w = last;                                 /* the same upload again */
        else {                                                    /* unknown code: random address and size */
            uint32_t num = 1 + rnd() % 256, addr = rnd() & 0x7FF;
            junk[0] = 0x4A000000u | ((num & 0xFF) << 16) | addr;
            for (uint32_t k = 0; k < 2 * num; k++) junk[1 + k] = rnd();
            w = junk;
        }
        if (w != junk) last = w;
        const uint32_t num = (w[0] >> 16) & 0xFF, words = (num ? num : 256) * 2;
        dc_vu1_vifcode(w[0], w + 1, words);
        uint32_t h = 2166136261u;
        for (unsigned a = 0; a < 2048; a++) h = (h ^ seg_at[a]) * 16777619u;
        printf("%d %08x %08lx %u %u %08lx\n", i, (unsigned)w[0], (unsigned long)h, dc_vu1_stats.mpg, dc_vu1_stats.mpg_unknown,
               (unsigned long)dc_vu1_stats.last_unknown_key);
    }
    return 0;
}
