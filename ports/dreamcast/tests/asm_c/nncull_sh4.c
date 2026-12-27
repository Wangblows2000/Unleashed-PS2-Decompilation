/* On the SH-4 (Flycast): the assembly kernels of src/platform/dc_nncull.c (nc_four, nc_box4) against their C forms, which test_nncull.sh checks
 * against the originals. k.h = the two functions cut out of the file (nncull_sh4.sh).  Prints NNCULL_SH4 PASS / FAIL. */
#include <kos.h>
#include <stdio.h>
#include <math.h>
#define NC_INLINE static inline __attribute__((always_inline))
typedef struct { float x, y, z; } nc_v3;
#define nc_four s_four   /* the assembly */
#define nc_box4 s_box4
#include "k.h"
#undef nc_four
#undef nc_box4
#undef __sh__
#define nc_four c_four   /* the C forms */
#define nc_box4 c_box4
#include "k.h"
#undef nc_four
#undef nc_box4
static uint32_t rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float m) { return m * ((float)(int)(rnd() % 20001) - 10000.0f) * 1e-4f; }
int main(void) {
    static float pl[16] __attribute__((aligned(32))), k[8];
    long bad = 0, seen[2][2][3] = {{{0}}};
    for (int i = 0; i < 400000; i++) {
        for (int j = 0; j < 16; j += 2) { const float t = rf(1.5f); pl[j] = (j & 2 ? -1.0f : 1.0f) / sqrtf(1 + t * t); pl[j + 1] = fabsf(t * pl[j]); }
        if (!(rnd() % 16)) pl[rnd() & 15] = rnd() & 1 ? 0.0f : -0.0f;
        const nc_v3 p = {rf(60), rf(60), -fabsf(rf(100))};
        const float s = i & 1 ? 40.0f : 4.0f, r = rnd() % 64 ? fabsf(rf(s)) : rnd() & 1 ? -rf(s) : 0.0f, az = rf(s), bz = rf(s), cz = rf(s);
        for (int j = 0; j < 8; j++) k[j] = rf(s);
        k[3] = p.y; k[7] = p.x;
        for (int o = 0; o < 2; o++) {
            /* now and then a radius / a distance that is just equal */
            float n = o ? -r : -fabsf(r), q = o ? n : r;
            if (!(rnd() % 8)) { const int w = rnd() & 3; q = p.z * pl[8 * o + 2 * w + 1] + (w < 2 ? p.y : p.x) * pl[8 * o + 2 * w]; if (o || q < 0) n = q; else n = -q; }
            uint32_t a = s_four(pl + 8 * o, p, n, q), b = c_four(pl + 8 * o, p, n, q);
            if (o) { a = !!a; b = !!b; }
            seen[0][o][b]++;
            if (a != b && bad++ < 8) printf("four %d %d: %lu %lu\n", i, o, a, b);
            a = s_box4(pl + 8 * o, k, az, bz, cz, p.z, o); b = c_box4(pl + 8 * o, k, az, bz, cz, p.z, o);
            if (o) { a = !!a; b = !!b; }
            seen[1][o][b]++;
            if (a != b && bad++ < 8) printf("box %d %d: %lu %lu\n", i, o, a, b);
        }
    }
    for (int j = 0; j < 16; j += 2) { pl[j] = j & 2 ? -0.8f : 0.8f; pl[j + 1] = 0.6f; }
    const nc_v3 p = {1, 2, -50};
    for (int j = 0; j < 8; j++) k[j] = 1.0f;
    volatile uint32_t sum = 0;
    uint64_t t[5];
    t[0] = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) sum += c_four(pl, p, -1.0f, 1.0f);
    t[1] = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) sum += s_four(pl, p, -1.0f, 1.0f);
    t[2] = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) sum += c_box4(pl, k, 1, 1, 1, p.z, 0);
    t[3] = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) sum += s_box4(pl, k, 1, 1, 1, p.z, 0);
    t[4] = timer_us_gettime64();
    printf("NNCULL_SH4 cycles a call (all inside): four C %lu asm %lu, box C %lu asm %lu\n", (unsigned long)((t[1] - t[0]) / 100), (unsigned long)((t[2] - t[1]) / 100),
           (unsigned long)((t[3] - t[2]) / 100), (unsigned long)((t[4] - t[3]) / 100));
    int all = 1;
    for (int a = 0; a < 2; a++) for (int o = 0; o < 2; o++) for (int v = 0; v < 3 - o; v++) { printf("%ld ", seen[a][o][v]); if (seen[a][o][v] < 1000) all = 0; }
    printf("\nNNCULL_SH4 %s: %ld different\nNNCULL_SH4 DONE\n", bad || !all ? "FAIL" : "PASS", bad);
    return 0;
}
