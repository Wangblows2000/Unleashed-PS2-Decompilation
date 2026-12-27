/* test_emitnew.sh: orig_00106E70 (translated, with all its helpers) and the native on the same random effect data. Compared: calls and
 * arguments, the set, every word of the records except the ones the original leaves unwritten (heap contents; gap()). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "elf.h"
typedef uint32_t u32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(float *)(uintptr_t)(a))
enum { SET = 0x910000, DAT = 0x920000, TEXL = 0x918000, HEAP = 0x1000000, HSZ = 0x40000 };
#define FILLW 0xEEEEEEEEu
u32 dc_mips_argsp;
static uint8_t fr[1 << 22] __attribute__((aligned(16))); static u32 fp;   /* frames of one run: none is given back */
unsigned char *h_frame(unsigned n) { if (fp < n + 256) { puts("test: out of frames"); exit(2); } return fr + (fp = (fp - n - 128) & ~15u); }
static u32 lg[2][1 << 16]; static int ln[2], w;
static void put(u32 v) { if (ln[w] < 1 << 16) lg[w][ln[w]] = v; ln[w]++; }
static u32 al, nal, failat, rs;
static u32 rr(void) { rs = rs * 1103515245u + 12345u; return rs >> 8; }   /* what callees answer: the same on both sides */
u32 func_000D6BE0(u32 n) { put(1); put(n); if (++nal == failat) return 0; const u32 a = al; al += (n + 31) & ~15u; return a; }
u32 func_000D6C10(u32 p) { put(2); put(p); return 0; }
u32 func_001084F0(u32 p) { put(3); return 0; }
u32 func_000FF120(u32 l, u32 n, u32 a, u32 b) { put(4); put(l); put(n); put(a); put(b); return rr() % 6 - 1; }
u32 func_000FF320(u32 l, u32 n) { put(5); put(l); put(n); return rr() % 6 - 1; }
u32 func_00100AD0(u32 l, u32 n) { put(6); put(l); put(n); return rr() % 6 - 1; }
u32 func_00680488(void) { put(7); return rr() << 9 ^ rr(); }
u32 func_00106580(u32 p, u32 r, u32 c, u32 n) { put(8); put(p); put(r); put(n); for (int i = 0; i < 45; i++) put(W(c + 4 * i)); W(r + 0x18) = n; W(r + 0x20) = rr(); return 0; }
static u32 v30(u32 x) { put(9); put(x); return rr() % 3 == 0; }
static u32 v2c(u32 x) { put(10); put(x); return rr() % 4 != 0; }
void *mips_resolve(u32 a) { if (a >= 0x40000000u) return (void *)(uintptr_t)a; printf("resolve %x\n", a); abort(); }
void *mips_resolve_w(u32 a, u32 b, u32 c, u32 d) { return mips_resolve(a); }
void *dc_ic_miss(void *ic, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *ic, u32 a, u32 b, u32 c, u32 d) { return mips_resolve(a); }
void mips_bad_jump(const char *f, u32 t) { printf("bad jump\n"); abort(); }
void mips_trap_insn(const char *i, const char *f) { abort(); }
extern u32 orig_00106E70(u32, u32), func_00106E70(u32, u32);

static u32 xr = 99; static u32 x(u32 n) { xr = xr * 1103515245u + 12345u; return (xr >> 10) % n; }
static u32 at;   /* the data is written here */
static u32 block(u32 kind, u32 size) {   /* random floats of moderate size and whole numbers */
    const u32 b = at; W(b) = kind; W(b + 4) = x(9); W(b + 8) = size; W(b + 12) = x(9);
    for (u32 i = 0; i < size; i += 4) if (x(5)) F(b + 16 + i) = ((int)x(2000001) - 1000000) / 977.f; else W(b + 16 + i) = xr ^ xr << 13;
    at = b + 16 + size; return b;
}
/* a float where the code converts to int: kept in range (outside, the host's conversion is undefined) */
static u32 ranged(u32 b, const int *o, int n) { for (int i = 0; i < n; i++) F(b + 16 + o[i]) = ((int)x(2000001) - 1000000) / 977.f; return b; }
static void end(void) { block(9, x(3) * 4); }
static const int uv[] = { 0x14, 0x24, 0x28, 0x2C, 0x30, 0xA4, 0xA8 };
static int cut;   /* no more emitters in this data */
static void emitter(int depth) {
    if (cut) return;
    static const int cv[] = { 0x20C, 0x210, 0x214, 0x218, 0x228, 0x27C, 0x280, 0x284, 0x288, 0x28C, 0x290, 0x294, 0x298, 0x29C, 0x2A0, 0x2A4, 0x2A8 }, c2[] = { 8, 0x10, 0x18 };
    const u32 b = ranged(block(1, 0x2D8 + 4 * x(4)), cv, 17); if (!x(3)) W(b + 0x118) = xr << 8;
    if (x(2)) W(b + 16 + 0x230) = 2 + x(4);    /* the word the 0x10 flag looks at */
    for (int k = x(7); k > 0; k--) switch (x(6)) {
        case 0: ranged(block(2, 0x20), c2, 3); end(); break;
        case 1: block(3, 0x200); end(); break;
        case 2: block(4, 0x2A0); end(); break;
        case 3: block(5, 0x2A0); end(); break;
        case 4: block(6, 0x180); end(); break;
        default: if (depth < 2) { ranged(block(0, 0xE0), uv, 7); for (int j = x(2); j >= 0; j--) emitter(depth + 1); end(); } }
    /* the original steps over these two kinds but not over their end, which then ends the list they stand in: an emitter after that
     * would be read one level too high, at the top without a block above it */
    if (cut) ; else if (!x(9)) { block(7, 0xD0); end(); cut = 1; } else if (!x(30)) { block(10 + x(3), 4 * x(20)); end(); cut = 1; }
    end();
}
static int gap(u32 o) {   /* never written by the original */
    return (o >= 0x0C && o < 0x14) || (o >= 0x1C && o < 0x160) || o == 0x1A8 || o == 0x1AC || o == 0x218 || o == 0x21C || o == 0x288 || o == 0x28C
        || (o >= 0x2B4 && o < 0x2C0) || (o >= 0x344 && o < 0x350) || o == 0xA48 || o == 0xA4C || o == 0xA58 || o == 0xA5C;
}
static uint8_t H[2][HSZ]; static u32 S[2][16];
int main(int ac, char **av) {
    if (mmap((void *)0x700000, 0x2000000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    FILE *f = fopen(av[1], "rb"); fseek(f, ELF_OFF, 0); if (!fread((void *)0x700000, 1, 0x172AFC, f)) return 2; fclose(f);
    if (F(0x870A28) != 30.f) { puts("not the 30 at gp - 0x7548"); return 2; }
    const int runs = atoi(av[2]); long recs = 0, gaps = 0; u32 nmax = 0;
    for (int i = 0; i < 5; i++) { W(TEXL + 0x40 + 4 * i) = i == 3 ? 0 : TEXL + 0x100 + 0x40 * i; W(TEXL + 0x100 + 0x40 * i + 0x24) = TEXL + 0x400; }
    W(TEXL + 4) = 4; W(TEXL + 8) = TEXL + 0x40; W(TEXL + 0x430) = (u32)(uintptr_t)v30; W(TEXL + 0x42C) = (u32)(uintptr_t)v2c;
    for (int r = 0; r < runs; r++) {
        at = DAT; cut = 0; block(0, 0);
        for (int k = x(4); k > 0; k--) { ranged(block(0, 0xE0 + 4 * x(3)), uv, 7); for (int j = x(3); j > 0; j--) emitter(0); end(); }
        end(); block(9, 0);
        W(0x872D80) = TEXL; W(0x872D84) = x(6) ? TEXL + 0x20 : 0;
        u32 s0[16]; for (int i = 0; i < 16; i++) s0[i] = x(1000); s0[4] = x(3) ? HEAP - 64 : 0; s0[6] = x(3) ? HEAP - 32 : 0; s0[7] &= ~0x30u;
        const u32 seed = x(1 << 20), fail = x(20) ? 0 : 1 + x(2);
        for (w = 0; w < 2; w++) {
            memcpy((void *)SET, s0, 64); for (u32 a = HEAP; a < HEAP + HSZ; a += 4) W(a) = FILLW;
            al = HEAP; nal = 0; failat = fail; rs = seed; ln[w] = 0; fp = sizeof fr;
            if (w) func_00106E70(SET, DAT); else orig_00106E70(SET, DAT);
            if (al > HEAP + HSZ || ln[w] > 1 << 16) { puts("test too large"); return 2; }
            memcpy(H[w], (void *)HEAP, HSZ); memcpy(S[w], (void *)SET, 64);
        }
        const u32 n = S[0][3]; if (n > nmax) nmax = n; if (!fail) recs += n;
        if (ln[0] != ln[1] || memcmp(lg[0], lg[1], 4 * ln[0]) || memcmp(S[0], S[1], 64)) {
            printf("DIFF run %d: log %d %d", r, ln[0], ln[1]); for (int i = 0; i < ln[0]; i++) if (lg[0][i] != lg[1][i]) { printf(", at %d: %x %x", i, lg[0][i], lg[1][i]); break; }
            for (int i = 0; i < 16; i++) if (S[0][i] != S[1][i]) printf(", set +%X: %x %x", 4 * i, S[0][i], S[1][i]); puts(""); return 1; }
        for (u32 o = 0; o < HSZ; o += 4) {
            const u32 a = *(u32 *)(H[0] + o), b = *(u32 *)(H[1] + o); if (a == b) continue;
            if (o < n * 0xBE0 && gap(o % 0xBE0) && a == FILLW) { gaps++; continue; }
            printf("DIFF run %d record %u +%X: %x %x\n", r, o / 0xBE0, o % 0xBE0, a, b); return 1;
        }
    }
    printf("runs %d, records %ld, at most %u in a set: 0 different (words cleared that the original leaves unwritten: %ld)\n", runs, recs, nmax, gaps);
    return 0;
}
