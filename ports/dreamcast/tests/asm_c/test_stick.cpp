/* driver of test_stick.sh */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint8_t u8;
extern "C" u32 ref_00503D20(u32, u32, u32, u32, u32, u32, u32, u32); extern "C" void func_00503D20(u32);
static u8 *stk; static u32 sp;
extern "C" unsigned char *h_frame(unsigned n) { sp = (sp + n + 15) & ~15u; if (sp > 0xF0000) sp = (n + 15) & ~15u; return stk + sp - n; }
extern "C" { volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32]; }
extern "C" void *mips_resolve(u32 a) { exit(3); }
extern "C" void *mips_resolve_w(u32 a, u32, u32, u32) { exit(3); }
extern "C" void *dc_ic_miss(void *, u32) { exit(3); }
extern "C" void *dc_ic_miss_w(void *, u32, u32, u32, u32) { exit(3); }
extern "C" void mips_bad_jump(const char *, u32) { exit(3); }
extern "C" void mips_trap_insn(const char *, const char *) { exit(3); }

extern "C" u32 func_0067B738(u32) { exit(3); }
#define P(x) ((u32)(uintptr_t)(x))
#define DEG (180 / M_PI)
static double turn(double a, double b) { double d = fabs(a - b); return d > 180 ? 360 - d : d; }
int main(int, char **argv) {
    FILE *f = fopen(argv[1], "rb"); static u8 d[16 << 20]; if (!f || !fread(d, 1, sizeof d, f)) return 1; fclose(f);
    const u32 *ph = (u32 *)(d + *(u32 *)(d + 28)); const u32 lo = ph[2] & ~0xFFFu, end = (ph[2] + ph[5] + 0xFFF) & ~0xFFFu;
    if (mmap((void *)(uintptr_t)lo, end - lo, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { puts("mmap"); return 1; }
    memcpy((void *)(uintptr_t)ph[2], d + ph[1], ph[4]);
    stk = (u8 *)mmap((void *)0x30000000, 1 << 21, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0); if (stk == MAP_FAILED) return 1;
    u8 *a = stk + (1 << 20), *b = a + 0x1000;
    long bad = 0, n = 0; double worst[2] = {0, 0}, axis = 0, len_max = 0; u32 *bend = (u32 *)(uintptr_t)0x871348;
    if (*bend != 512) { puts("0x871348 is not 512"); bad++; }
    for (int i = 0; i < 0x300; i++) a[i] = b[i] = rand();
    a[0x284] = b[0x284] = 0; memcpy(b, a, 0x300); ref_00503D20(P(a), 0, 0, 0, 0, 0, 0, 0); func_00503D20(P(b)); bad += memcmp(a, b, 0x300) != 0;   /* no sticks: nothing */
    a[0x284] = b[0x284] = 1;
    for (int x = 0; x < 256; x++) for (int y = 0; y < 256; y++, n++) {
        a[0x246] = b[0x246] = x; a[0x247] = b[0x247] = y; a[0x244] = b[0x244] = n % 3 ? 0x80 : rand(); a[0x245] = b[0x245] = n % 3 ? 0x80 : rand();
        ref_00503D20(P(a), 0, 0, 0, 0, 0, 0, 0); func_00503D20(P(b));
        float *p = (float *)a, *q = (float *)b;
        for (int i = 0; i < 0x300 / 4; i++) {
            const int o = 4 * i; if (o == 0xA8 || o == 0xAC || o == 0xC4) continue;
            if (o >= 0xA0 && o < 0xD0 ? !(fabsf(p[i] - q[i]) <= 1e-6f) : ((u32 *)a)[i] != ((u32 *)b)[i]) { if (bad++ < 8) printf("stick %d %d right %d %d: +%X %g, native %g\n", x, y, a[0x244], a[0x245], o, p[i], q[i]); }
        }
        const float px = p[0xA8 / 4], py = p[0xAC / 4], qx = q[0xA8 / 4], qy = q[0xAC / 4];
        if (q[0xC4 / 4] != -qy) bad++;
        if (x == 128 || y == 128) { axis = fmax(axis, fmax(fabs(px - qx), fabs(py - qy))); continue; }
        const double l = hypot(qx, qy), want = atan2(-(y - 128), x - 128) * DEG, r = hypot(x - 128, y - 128) / 128;
        len_max = fmax(len_max, l);
        if ((r <= 0.1499 && l != 0) || (r > 0.1501 && !(l > 0)) || (r >= 0.7501 && fabs(l - 1) > 1e-6)) bad++;
        if (l > 0) worst[1] = fmax(worst[1], turn(atan2(qy, qx) * DEG, want));
        if (r > 0.75 && (px || py)) worst[0] = fmax(worst[0], turn(atan2(py, px) * DEG, want));
    }
    if (*bend != 0) bad++;
    printf("test_stick: %ld positions, %ld bad; along the axes %.1e apart; longest %.6f; direction off by at most: original %.2f, native %.4f degrees\n", n, bad, axis, len_max, worst[0], worst[1]);
    const int ok = !bad && axis <= 1e-6 && len_max < 1.000001 && worst[1] < 0.001; puts(ok ? "PASS" : "FAIL"); return !ok;
}
