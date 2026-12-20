/* The mesh corpus through vmc_kick (library / program / constant uploads, then the mesh's UNPACK + MSCNT batches) with the
 * native kernels on, as the game sends it: one line per mesh with hashes of the GIF stream and of VU1 data memory,
 * registers and the VU1 counters.  TEST ONLY.  Built twice from the same dc_vu1.c: per code through dc_vu1_vifcode
 * (vmc.c default) and through dc_vu1_vif1_run (-DVMC_VIF1RUN, the game's VIF1 path); the outputs must be identical, and
 * identical to another dc_vu1.c version's:
 *   cc -O1 -w -DDC_VU1_NO_TRACE [-DVMC_VIF1RUN] -Isrc/platform -Itests/vu1 tests/vu1/vif1run_mesh.c tests/vu1/vmc.c \
 *      $(GENO) src/platform/dc_vu1.c src/platform/dc_vu1_native.c -lm -o vif1run_mesh
 *   vif1run_mesh build-vu1/meshes/corpus.vmc [ROUNDS] > out.txt */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
#include "vmc.h"

const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
static uint32_t gh = 2166136261u; static uint64_t gq;
static uint32_t fnv(uint32_t h, const void *p, size_t n) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { gh = fnv(gh, p, (size_t)qwc * 16); gq += qwc; }

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: vif1run_mesh CORPUS.vmc [ROUNDS]\n"); return 2; }
    FILE *f = fopen(argv[1], "rb"); if (!f) { perror(argv[1]); return 2; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *blob = aligned_alloc(16, (size_t)(sz + 15) & ~(size_t)15);
    if (fread(blob, 1, (size_t)sz, f) != (size_t)sz) return 2;
    fclose(f);
    const int rounds = argc > 2 ? atoi(argv[2]) : 2;
    vmc_t v;
    if (vmc_open(&v, blob, (uint32_t)sz)) { fprintf(stderr, "bad corpus\n"); return 2; }
    dc_vu1_init(); memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);
    int bad = 0;
    for (int r = 0; r < rounds; r++)                              /* round 2+: the uploads find the programs in place */
        for (uint32_t i = 0; i < v.h->nmesh; i++) {
            if (vmc_kick(&v, i, VMC_PATH_VIF)) bad++;
            uint32_t h = fnv(2166136261u, dc_vu1.mem, sizeof dc_vu1.mem);
            dc_vu1_sync();
            h = fnv(h, &dc_vu1, offsetof(dc_vu1_t, mem));
            printf("%d %u gif %08lx %llu mem %08lx runs %u native %u unpack %u mscal %u miss %u mpg %u\n", r, (unsigned)i,
                   (unsigned long)gh, (unsigned long long)gq, (unsigned long)h, dc_vu1_stats.runs, dc_vu1_stats.native,
                   dc_vu1_stats.unpack, dc_vu1_stats.mscal, dc_vu1_stats.dispatch_miss, dc_vu1_stats.mpg);
        }
    fprintf(stderr, "vif1run_mesh: %u meshes x %d rounds, %d kick errors, GIF %llu qw, VU1 runs %u (native %u)\n",
            v.h->nmesh, rounds, bad, (unsigned long long)gq, dc_vu1_stats.runs, dc_vu1_stats.native);
    return bad != 0;
}
