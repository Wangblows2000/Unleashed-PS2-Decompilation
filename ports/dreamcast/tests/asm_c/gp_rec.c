/* see gp_rec.sh: random calls of the packet builders, then the chain walked to the list of what it does, on stdout */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define G 0x008A4260u
uint32_t __wrap_func_00538210(uint32_t), __wrap_func_00536B00(uint32_t), __wrap_func_00537220(uint32_t, uint32_t, uint32_t), __wrap_func_00537210(uint32_t), __wrap_func_000DF3A0(uint32_t),
    __wrap_func_00528A10(uint32_t), __wrap_func_00527CE0(float, float, float), dc_gp_reg0(uint32_t), __wrap_func_005371F0(void);
uint32_t __real_func_00522E50(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t __real_func_00528A10(uint32_t a) { abort(); } uint32_t __real_func_0052CF60(uint32_t a) { abort(); }
uint32_t __real_func_004E4930(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t __real_func_004E5E40(uint32_t a) { abort(); } uint32_t func_00222AB0(uint32_t a) { abort(); }
uint32_t func_00537AE0(uint32_t a, uint32_t b, uint32_t c) { abort(); } uint32_t func_005184C0(uint32_t a, uint32_t b, uint32_t c) { abort(); } void *mips_resolve(uint32_t a) { abort(); }
float dc_vu0_vf[32][4]; extern uint32_t dc_gp_at;
static uint64_t rs; static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }
static void ad(uint32_t r, uint64_t v) { if (r != 0x3F) printf("reg %02x %016llx\n", r, (unsigned long long)v); }   /* TEXFLUSH: nothing */
static void packet(uint32_t p, uint32_t q) {
    const uint32_t n = W(p) & 0x7FFF;
    if (W(p + 4) != 0x10000000u || W(p + 8) != 0xE || n + 1 != q) { printf("packet"); for (uint32_t i = 0; i < 4 * q; i++) printf(" %08x", W(p + 4 * i)); puts(""); return; }
    for (uint32_t i = 1; i <= n; i++) ad(W(p + 16 * i + 8), W(p + 16 * i) | (uint64_t)W(p + 16 * i + 4) << 32);
}
int main(int argc, char **argv) {
    const int fd = memfd_create("m", 0); const uint32_t lo = 0x00700000, sz = 0x00800000; ftruncate(fd, sz);
    if (mmap((void *)(uintptr_t)lo, sz, 3, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED || mmap((void *)(uintptr_t)(lo | 0x30000000u), sz, 3, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED) return 2;
    static const uint8_t regs[] = { 0x3F, 0x3D, 0x47, 0x47, 0x4E, 0x4E, 0x1A, 0x1B, 0x42, 0x06, 0x14, 0x40, 0x49, 0x00, 0x50, 0x53, 0x3B, 0x18, 0x4C, 0x08, 0x61, 0x48, 0x4F, 0x4B, 0x16 };
    static const uint8_t ok[] = { 0x14, 0x15, 0x18, 0x19, 0x1A, 0x1B, 0x3B, 0x3D, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x47, 0x48, 0x4C, 0x4D, 0x4E, 0x4F };   /* what a record may name */
    uint32_t nt = 0, nr = 0;
    for (uint32_t run = 0; run < 3000; run++) {
        rs = run + 77; memset((void *)(uintptr_t)lo, 0, sz); dc_gp_at = 0;   /* a new chain: as the kick does */
        const uint32_t c = G + 64 * rnd(2), T = 0x00900000, B = 0x00A00000, S = 0x00B00000;
        W(0x00873F48u) = G; W(G) = 2; W(G + 4) = (c != G); W(c + 0x24) = T; const uint32_t un = !rnd(8); W(c + 0x2C) = B + 16 * un;
        W(0x00873E80u) = 0x0089EB40u; W(0x0076BA1Cu) = 0x3F800000u;
        const uint32_t odd = !rnd(6);      /* the end packet of the textures: TEXFLUSH, or another one */
        W(0x0089EB40u) = 0x8001 + (odd && rnd(2)); W(0x0089EB44u) = 0x10000000u; W(0x0089EB48u) = 0xE; W(0x0089EB58u) = odd ? 0x3D : 0x3F; W(0x0089EB68u) = 0x47;
        for (uint32_t i = 0; i < 64; i++) W(S + 0x4000 + 4 * i) = rnd(1u << 31);
        for (uint32_t k = 0, n = 1 + rnd(40); k < n; k++) {
            const uint32_t s = S + 0x100 * k;
            switch (rnd(9)) {
            case 0: case 1: case 2: {
                const uint32_t m = 1 + rnd(rnd(3) ? 2 : 6), r = regs[rnd(sizeof regs)], v = rnd(4) ? 0x5000D : rnd(1u << 31), hi = rnd(3) ? rnd(3) : rnd(1024);
                W(s) = m | (rnd(2) ? 0x8000 : 0); W(s + 4) = rnd(12) ? 0x10000000u : 0x10004000u; W(s + 8) = 0xE;
                for (uint32_t i = 0; i < m; i++) { W(s + 16 + 16 * i) = v ^ !rnd(12); W(s + 20 + 16 * i) = hi ^ !rnd(12); W(s + 24 + 16 * i) = r + (rnd(12) ? i : 0); }
                __wrap_func_00538210(s); break; }
            case 3: __wrap_func_00536B00(S + 0x4000); break;
            case 4: __wrap_func_00537220(S + 0x4000, 4, rnd(2)); break;
            case 5: for (uint32_t i = 0; i < 9; i++) W(s + 0xC + 4 * i) = 0; W(s) = rnd(5) != 0;
                    { float *f = (float *)(uintptr_t)(s + 0xC); const float z = rnd(3) * 0.25f; f[0] = z; f[1] = 0.5f; f[2] = 0.8f; f[4] = 0.1f; f[5] = 0.7f; f[6] = 1.0f; f[7] = 100.0f + z; } __wrap_func_000DF3A0(s); break;
            case 6: W(s) = rnd(4); W(s + 0xC) = s + 0x20; for (uint32_t i = 0; i < 4; i++) W(s + 0x20 + 4 * i) = S + 0x5000 + 0x100 * rnd(5); __wrap_func_00528A10(s); break;
            case 7: __wrap_func_00527CE0(rnd(5) * 0.25f, 0.5f, 1.0f); break;
            default: if (rnd(2)) dc_gp_reg0(0x1A); else __wrap_func_005371F0(); break;
            }
        }
        const uint32_t e = W(c + 0x24);
        if (W(c + 0x3C) * 16 != e - T) { printf("run %u: tag count\n", run); return 1; }
        printf("run %u open %u kind %u\n", run, W(c + 0x44), W(c + 0x44) ? W(G + 0x10) & 0 : 0);
        for (uint32_t t = T; t < e; t += 16) {
            const uint32_t q = W(t) & 0xFFFF, id = W(t) >> 28, a = W(t + 4), c0 = W(t + 8), c1 = W(t + 12);
            nt++;
            if (c0 & 0x80FFFFFFu || !(0xB00C1u >> (c0 >> 24) & 1)) { printf("first code %08x\n", c0); return 1; }
            if (c1 >> 24 == 0x08) { if (id != 3 || q) return 1; nr++; for (uint32_t k = 0; k <= (c1 >> 8 & 1); k++) if (!memchr(ok, (c1 & 0xFF) + k, sizeof ok)) { printf("record of register %02x\n", (c1 & 0xFF) + k); return 1; } else ad((c1 & 0xFF) + k, (uint64_t)(c1 >> 16 & 0xFF) << 32 | a); }
            else if (id == 5) printf("call %08x\n", a);
            else if (c1 >> 24 == 0x51) { if ((c1 & 0xFFFF) != q) return 1; packet(a, q); }
            else { printf("ref %u code %08x", q, c1); /* the mark "VU1 has these already": a start off 64 bytes (the game has none) is aligned by the first packet, not by a record, and until then the slow way marks nothing */
                   for (uint32_t i = 0; i < 4 * q; i++) printf(" %08x", un && i == 1 && W(a + 4) == 0x5A4D ? 0 : W(a + 4 * i)); puts(""); }
        }
    }
    fprintf(stderr, "%u tags, %u records\n", nt, nr);
    return 0;
}
