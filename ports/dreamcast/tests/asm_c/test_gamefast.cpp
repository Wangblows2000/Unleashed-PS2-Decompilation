/* Host check of src/platform/dc_gamefast.c against the translated originals (tests/asm_c/test_gamefast.sh):
 * every game function here is tools/bin2asm.py + tools/mips2c.py of SLUS_218.46, callees included (the error-path
 * fprintf / abort are traps), so the reference is the original binary's code. Data lives in static arrays (the binary
 * is non-PIE: all addresses below 4 GiB, as the translated code's u32 pointers need); MIPS stack frames come from
 * h_frame (same reason). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef uint8_t u8;
#define Z13 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0   /* the rest of the 8 + 8 call ABI */
#define Z15 0, 0, Z13
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;   /* bump allocator, reset per run */
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
int h_trap;
u32 func_0067D008(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { h_trap++; return 0; }
u32 func_0067B560(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { h_trap++; return 0; }
u32 func_001FF820(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_0028A8B0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_001FF820(u32 self, u32 a, u32 b);
void __wrap_func_0028A8B0(u32 self);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static long bad, n;

/* ---- func_001FF820: two keys of 2 x bitset<128> ---- */
static u32 key[2][8] __attribute__((aligned(16)));
static void cmp_both(void) {
    u32 r0, r1;
    for (int o = 0; o < 2; o++) {   /* both argument orders */
        u32 a = (u32)(uintptr_t)key[o], b = (u32)(uintptr_t)key[o ^ 1];
        h_sp = 0; r0 = func_001FF820(0x00123450u, a, b, Z13); r1 = __wrap_func_001FF820(0x00123450u, a, b);
        n++;
        if (r0 != r1 && bad++ < 8) {
            printf("1FF820 MISMATCH orig %u native %u key", r0, r1);
            for (int i = 0; i < 8; i++) printf(" %08x/%08x", key[o][i], key[o ^ 1][i]);
            printf("\n");
        }
    }
}
static void test_1ff820(void) {
    for (int t = 0; t < 200000; t++) {   /* random, random with an equal first half, sparse (0-3 bits per key) */
        for (int i = 0; i < 8; i++) { key[0][i] = rnd(); key[1][i] = rnd(); }
        if (t % 3 == 1) memcpy(key[1], key[0], 16);
        if (t % 3 == 2) {
            memset(key, 0, sizeof key);
            for (int k = 0; k < 2; k++) for (int m = rnd() % 4; m--;) { u32 p = rnd() & 255; key[k][p >> 5] |= 1u << (p & 31); }
        }
        cmp_both();
    }
    for (int base = 0; base < 3; base++)   /* every one- and two-bit difference over zero, ones, random bases */
        for (int p = 0; p < 256; p++)
            for (int q = p; q < 256; q++) {
                for (int i = 0; i < 8; i++) key[0][i] = base == 0 ? 0 : base == 1 ? ~0u : rnd();
                memcpy(key[1], key[0], 32);
                key[1][p >> 5] ^= 1u << (p & 31);
                if (q != p) key[1][q >> 5] ^= 1u << (q & 31);
                cmp_both();
            }
    memset(key, 0x5A, sizeof key); cmp_both();   /* equal keys */
}

/* ---- func_0028A8B0: CSD colour tint ---- */
static u8 self_[0x100] __attribute__((aligned(16)));
static u8 vsrc[2][20 * 4 * 64 + 64] __attribute__((aligned(16))), vdst[2][20 * 4 * 64 + 64] __attribute__((aligned(16)));
static void w32(u8 *p, u32 off, u32 v) { memcpy(p + off, &v, 4); }
static void tint_case(u32 k, int f94, int quads, int inplace, int sweep) {
    for (unsigned i = 0; i < sizeof vsrc[0]; i++) vsrc[0][i] = vsrc[1][i] = (u8)rnd(), vdst[0][i] = vdst[1][i] = (u8)rnd();
    if (sweep)   /* colour j: lane b = (j + 85 b) & 255, so with k uniform over lanes every lane sees every (c, k) */
        for (u32 j = 0; j < 256; j++) {
            u32 c = (j & 255) | ((j + 85) & 255) << 8 | ((j + 170) & 255) << 16 | ((j + 255) & 255) << 24;
            w32(vsrc[0], j * (f94 ? 20 : 12) + 8, c); w32(vsrc[1], j * (f94 ? 20 : 12) + 8, c);
        }
    u8 pre[0x100]; int wself[2];   /* whether each variant wrote its self block (the pointers in it differ) */
    for (int v = 0; v < 2; v++) {   /* v 0: original, 1: native, from identical states */
        memset(self_, 0xEE, sizeof self_);
        w32(self_, 0x24, k); w32(self_, 0x88, (u32)quads); w32(self_, 0x94, (u32)f94);
        w32(self_, 0x8C, (u32)(uintptr_t)vsrc[v]); w32(self_, 0x90, (u32)(uintptr_t)(inplace ? vsrc[v] : vdst[v]));
        h_sp = 0; memcpy(pre, self_, sizeof pre);
        if (v == 0) func_0028A8B0((u32)(uintptr_t)self_, Z15);
        else __wrap_func_0028A8B0((u32)(uintptr_t)self_);
        wself[v] = memcmp(pre, self_, sizeof pre) != 0;
    }
    n++;
    if ((memcmp(vsrc[0], vsrc[1], sizeof vsrc[0]) || memcmp(vdst[0], vdst[1], sizeof vdst[0]) || wself[0] != wself[1]) &&
        bad++ < 8)
        printf("28A8B0 MISMATCH k %08x f94 %d quads %d inplace %d\n", k, f94, quads, inplace);
}
static void test_28a8b0(void) {
    /* the exact integer form over its full input range: every byte pair */
    for (u32 c = 0; c < 256; c++)
        for (u32 k = 0; k < 256; k++) {
            int p = (int)(c * k), ref = p / 255;
            u32 q = ((u32)p + 1 + ((u32)p >> 8)) >> 8;
            n++;
            if ((u32)ref != q && bad++ < 8) printf("p/255 MISMATCH c %u k %u\n", c, k);
        }
    /* whole function: every (c, k) byte pair in every lane (k = kb in all lanes, 256 colours), both vertex strides */
    for (int f94 = 0; f94 < 2; f94++)
        for (u32 kb = 0; kb < 256; kb++) tint_case(kb * 0x01010101u, f94, 64, 0, 1);
    static const u32 ks[] = {0xFFFFFFFFu, 0x00000000u, 0xFF00FF00u, 0x80808080u, 0xFFFFFF00u, 0x7FFFFFFFu};
    for (int f94 = 0; f94 < 2; f94++)
        for (unsigned i = 0; i < sizeof ks / 4; i++)
            for (int quads = -2; quads <= 64; quads += 3)   /* n88 <= 0: nothing written */
                for (int inplace = 0; inplace < 2; inplace++) tint_case(ks[i], f94, quads, inplace, 0);
    for (int t = 0; t < 4000; t++) tint_case(rnd() | rnd() << 16, (int)(rnd() & 1), (int)(rnd() % 65), (int)(rnd() & 1), (int)(rnd() & 1));
}

int map_window(void), test_task(void), test_ktable(void), test_sap(void), test_sapu(void), test_sapf(void), test_csd(void), test_m4(void), test_sw(void), test_tt(void), test_tx(void), test_hk1(void), test_hk2(void), test_hk3(void), test_cu(void), test_pk(void), test_gp(void), test_po(void), test_rc(void), test_sw3(void), test_nn(void), test_mopp(void), test_ray(void), test_tsm(void), test_cab(void), test_rmi(void), test_bpu(void);   /* test_gamefast_task.cpp */
int main(void) {
    const char *only = getenv("GF_ONLY");   /* negative controls: run only the test of the mutated function */
#define RUN(x) (!only || strstr(only, x))
    if (RUN("1ff820")) test_1ff820();
    long n1 = n, b1 = bad;
    printf("func_001FF820: %ld comparisons, %ld mismatches\n", n1, b1);
    if (RUN("28a8b0")) test_28a8b0();
    printf("func_0028A8B0: %ld checks, %ld mismatches\n", n - n1, bad - b1);
    if (h_trap) printf("range-check trap reached %d times\n", h_trap);
    const int ht = h_trap;
    int tb = map_window();
    if (!tb) tb = (RUN("task") ? test_task() : 0) | (RUN("ktable") ? test_ktable() : 0) | (RUN("sap") ? test_sap() : 0) | (RUN("a860") ? test_sapu() : 0) | (RUN("93c0") ? test_sapf() : 0) | (RUN("csd") ? test_csd() : 0) | (RUN("m4") ? test_m4() : 0) | (RUN("sw") ? test_sw() : 0) | (RUN("tt") ? test_tt() : 0) | (RUN("tx") ? test_tx() : 0) | (RUN("hk1") ? test_hk1() : 0) | (RUN("hk2") ? test_hk2() : 0) | (RUN("hk3") ? test_hk3() : 0) | (RUN("cu") ? test_cu() : 0) | (RUN("pk") ? test_pk() : 0) | (RUN("gp") ? test_gp() : 0) | (RUN("po") ? test_po() : 0) | (RUN("rc") ? test_rc() : 0) | (RUN("axs") ? test_sw3() : 0) | (RUN("nnm") ? test_nn() : 0) | (RUN("mopp") ? test_mopp() : 0) | (RUN("ray") ? test_ray() : 0) | (RUN("tsm") ? test_tsm() : 0) | (RUN("cab") ? test_cab() : 0) | (RUN("rmi") ? test_rmi() : 0) | (RUN("bpu") ? test_bpu() : 0);
    h_trap = ht;   /* test_ktable's out-of-range cases reach the fprintf / abort stubs by design (counted equal there) */
    printf("test_gamefast: %s\n", bad || h_trap || tb ? "FAIL" : "PASS");
    return bad || h_trap || tb;
}
