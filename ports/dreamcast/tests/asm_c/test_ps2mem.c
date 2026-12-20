/* Host part of tests/asm_c/test_ps2mem.sh: src/platform/dc_ps2mem.c dc_ps2_memcpy against the translated original
 * func_0067EB10 (bin2asm + mips2c of SLUS_218.46), PS2 window 0x00700000.. mapped at its own address. Cases: counts
 * 0-80 and up to 4 KiB, both pointers 16-aligned (the lq/sq and ld/sd blocks) or any byte offset, disjoint and
 * overlapping both ways (distance 0, 1-40, multiples of 16). Compared: the whole region and the return value. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define WLO 0x00700000u
#define WSZ 0x00100000u
#define RG  0x00710000u   /* compared region */
#define RSZ 0x00004000u
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); }
void dc_mips_cache_line(u32 a) { (void)a; }
u32 func_0067EB10(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
void *dc_ps2_memcpy(void *, const void *, size_t);
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static uint8_t s0[RSZ], s1[RSZ];
int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_ps2mem: cannot map the PS2 window\n"); return 2; }
    long fails = 0, cases = 0, ov = 0, blk = 0;
    for (u32 seed = 1; seed <= 200000; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull + 11;
        const u32 k = rnd() % 8;
        u32 n = k < 5 ? rnd() % 81 : k < 7 ? rnd() % 600 : rnd() % 4097;
        const int al = rnd() % 3 == 0;
        u32 dst = RG + 0x40 + (rnd() % (RSZ - 0x1200 - 0x80)), src;
        if (al) dst &= ~15u;
        switch (rnd() % 4) {
        case 0: src = RG + 0x40 + (rnd() % (RSZ - 0x1200 - 0x80)); break;                 /* anywhere */
        case 1: src = dst + (rnd() % 2 ? 1 : -1) * (int)(rnd() % 41); break;               /* close overlap */
        case 2: src = dst + (rnd() % 2 ? 1 : -1) * (int)(16 * (rnd() % 9)); break;         /* block-distance overlap */
        default: src = dst + (rnd() % 2 ? 1 : -1) * (int)(rnd() % (n + 1)); break;         /* overlap at any distance */
        }
        if (al && rnd() % 2) src &= ~15u;
        if (src < RG + 0x20 || src + n > RG + RSZ - 0x20 || dst + n > RG + RSZ - 0x20) continue;
        for (u32 i = 0; i < RSZ; i += 4) { u32 v = rnd(); memcpy(s0 + i, &v, 4); }
        memcpy((void *)(uintptr_t)RG, s0, RSZ);
        const u32 pz = rnd() | 0x80808080u;
        u32 r0 = func_0067EB10(dst, src, n, pz, pz, ~pz, pz, pz, 0, 0, 0, 0, 0, 0, 0, 0);
        memcpy(s1, (void *)(uintptr_t)RG, RSZ);
        memcpy((void *)(uintptr_t)RG, s0, RSZ);
        u32 r1 = (u32)(uintptr_t)dc_ps2_memcpy((void *)(uintptr_t)dst, (const void *)(uintptr_t)src, n);
        cases++; ov += (dst < src ? src - dst : dst - src) < n; blk += n >= 32 && !((dst | src) & 15);
        if (r0 != r1 || memcmp(s1, (void *)(uintptr_t)RG, RSZ)) {
            if (fails++ < 8) printf("test_ps2mem: MISMATCH seed %u dst %08x src %08x n %u v0 %08x / %08x\n", seed, dst, src, n, r0, r1);
        }
    }
    printf("test_ps2mem: 0067EB10 %ld copies (%ld overlapping, %ld through the 16-byte blocks), %s (%ld mismatches)\n",
           cases, ov, blk, fails ? "FAIL" : "PASS", fails);
    return fails != 0;
}
