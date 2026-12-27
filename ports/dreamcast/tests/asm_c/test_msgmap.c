/* test_msgmap.sh: the originals (translated) and dc_msgmap.c on the same memory, one operation at a time: snapshot, original, snapshot
 * back, native; the log of all calls, the result and the memory must agree. The memo lives through the whole run. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define B(a) (*(uint8_t *)(uintptr_t)(a))
#define P(p) ((u32)(uintptr_t)(p))
enum { LO = 0x760000, HI = 0x8E0000, SZ = HI - LO };
/* main program: types 0x780000, names 0x790000, handler vtables 0x7A0000, state machine vtables 0x7A8000; bss: the maps, objects 0x8A0000,
 * nodes and handlers 0x8B0000; overlay from 0x8CEA00: types, names, vtables, a map */
enum { TY = 0x780000, NM = 0x790000, HV = 0x7A0000, SV = 0x7A8000, OB = 0x8A0000, ND = 0x8B0000, OV = 0x8CEA00, RNG = 0x8A8000 };
static const u32 maps[7] = { 0x880270, 0x87FDB0, 0x87FD50, 0x880210, 0x8806D0, 0x890C50, OV + 0x800 };
static const u32 grd[3] = { 0x872EFC, 0x872E40, 0x872E0C };
#define NT 40   /* 28 main types (every seventh shares a name), 12 in the overlay */
static u32 type_at(int i) { return i < 28 ? TY + 24 * i : OV + 0x100 + 24 * (i - 28); }
static u32 rnd(void) { u32 x = W(RNG); x ^= x << 13; x ^= x >> 17; x ^= x << 5; return W(RNG) = x; }   /* in the compared memory */
static u32 xr = 77; static u32 ext(void) { xr = xr * 1103515245u + 12345u; return xr >> 8; }

static u32 lg[2][4096]; static int ln[2], w;   /* w: 0 original, 1 native */
static void put(u32 a) { if (ln[w] < 4096) lg[w][ln[w]] = a; ln[w]++; }
static uint8_t fr[1 << 16] __attribute__((aligned(16))); static u32 fp;
unsigned char *h_frame(unsigned n) { fp = (fp + 256) & 0x7FFF; return fr + fp; }
u32 dc_mips_argsp;

extern u32 func_0010C1A0(u32, u32, u32), func_001BC3A0(u32, u32, u32), func_00178AA0(u32, u32, u32), func_00169BE0(u32, u32, u32);
extern u32 __wrap_func_0010C1A0(u32, u32, u32), __wrap_func_001BC3A0(u32, u32), __wrap_func_00178AA0(u32, u32), __wrap_func_00169BE0(u32, u32), __wrap_func_000FAF80(u32);
u32 func_00681890(u32 a, u32 b) { return (u32)strcmp((char *)(uintptr_t)a, (char *)(uintptr_t)b); }
u32 func_00539B80(u32 p, u32 off) { put(0x539B80); put(p); if (!p) return type_at(3); u32 t = W(W(p + off)); if (w) put(1); else { ln[0] -= 2; } return t ? t : 0x76C580; }

u32 __real_func_000FAF80(u32 m) { put(0xFAF80); put(m); W(m + 4) = 0; W(m + 0xC) = m + 4; W(m) = 0; return m; }
u32 func_000FAF80(u32 m) { return __real_func_000FAF80(m); }   /* the original's calls */
static u32 clear(u32 m) { return w ? __wrap_func_000FAF80(m) : func_000FAF80(m); }
static int mi(u32 m) { for (int i = 0; i < 7; i++) if (maps[i] == m) return i; abort(); }
static void insert(u32 m, int slot, u32 type) {   /* the map's own node slots: the same addresses after every clear */
    const u32 n = ND + mi(m) * 0x1000 + slot * 0x40, h = n + 0x20; u32 *at = (u32 *)(uintptr_t)(m + 4);
    while (*at) { const int c = strcmp((char *)(uintptr_t)W(type), (char *)(uintptr_t)W(W(*at + 0xC))); if (!c) return; at = (u32 *)(uintptr_t)(*at + (c < 0 ? 0 : 4)); }
    W(n) = W(n + 4) = 0; W(n + 0xC) = type; W(n + 0x10) = h; W(h) = rnd() % 5 ? HV + 32 * (rnd() % 6) : OV + 0x400 + 32 * (rnd() % 2); W(h + 4) = rnd(); *at = n;
}
static void build(u32 m) { put(0xB0); put(m); const int n = rnd() % 14; for (int i = 0; i < n; i++) insert(m, i, type_at(rnd() % (m < OV ? 28 : NT))); }   /* a map of the main program holds its types only */
u32 func_001BC4E0(u32 s, u32 m) { put(s); build(m); return 0; }
u32 func_00178BE0(u32 s, u32 m) { put(s + 1); build(m); return 0; }
u32 func_00169D10(u32 s, u32 m) { put(s + 2); build(m); return 0; }

static int depth;
static u32 msg_of(int i) { return OB + 0x4000 + 32 * i; }
static u32 dispatch(int k, u32 s, u32 g, u32 m) {
    if (w) return k == 0 ? __wrap_func_0010C1A0(s, g, m) : k == 1 ? __wrap_func_001BC3A0(s, g) : k == 2 ? __wrap_func_00178AA0(s, g) : __wrap_func_00169BE0(s, g);
    return k == 0 ? func_0010C1A0(s, g, m) : k == 1 ? func_001BC3A0(s, g, 0) : k == 2 ? func_00178AA0(s, g, 0) : func_00169BE0(s, g, 0);
}
static void kill(int i) { clear(maps[i]); if (i < 3) B(grd[i]) = 0; else build(maps[i]); }   /* the class's last object is gone */
static u32 hand(int id, u32 h, u32 s, u32 g) {
    put(id); put(h); put(s); put(g); put(W(h + 4));
    if (depth < 2 && rnd() % 6 == 0) { depth++; put(dispatch(rnd() % 4, OB + 0x400 * (rnd() % 3), msg_of(rnd() % NT), maps[rnd() % 7])); depth--; }
    if (rnd() % 40 == 0) kill(rnd() % 7);
    return rnd() & 1;
}
#define H(n) static u32 h##n(u32 h, u32 s, u32 g) { return hand(0x100 + n, h, s, g); }
H(0) H(1) H(2) H(3) H(4) H(5) H(6) H(7)
static u32 (*const hs[8])(u32, u32, u32) = { h0, h1, h2, h3, h4, h5, h6, h7 };
static u32 st0(u32 o, u32 g) { put(0x200); put(o); put(g); return rnd() % 5 == 0; }
static u32 st1(u32 o, u32 g) { put(0x201); put(o); put(g); return 0; }
void *mips_resolve(u32 a) { if (a >= 0x40000000u) return (void *)(uintptr_t)a; if (a >= 0x100000 && a < 0x100080) return (void *)hs[(a - 0x100000) / 16]; printf("resolve %x\n", a); abort(); }
void *mips_resolve_w(u32 a, u32 h1, u32 h2, u32 h3) { return mips_resolve(a); }
void *dc_ic_miss(void *ic, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *ic, u32 a, u32 h1, u32 h2, u32 h3) { return mips_resolve(a); }
void mips_bad_jump(const char *f, u32 t) { abort(); }
void mips_trap_insn(const char *i, const char *f) { abort(); }

static int irq_map = -1, irqs; void h_irq(void) { if (irq_map >= 0) { const int i = irq_map; irq_map = -1; irqs++; kill(i); } }

static void name_put(u32 a, int i) { static const char *pre[4] = { "Q24Game4Msg", "Q24Game4MsgA", "7Message", "" }; sprintf((char *)(uintptr_t)a, "%s%d", pre[i & 3], i * 37 % 101); }
static void overlay(void) {   /* another overlay is loaded: types, names, vtables and map at the same addresses */
    for (int i = 28; i < NT; i++) { W(type_at(i)) = OV + 0x1000 + 32 * i; name_put(OV + 0x1000 + 32 * i, rnd() % 28); }
    for (int i = 0; i < 2; i++) W(OV + 0x400 + 32 * i + 12) = P(hs[rnd() % 8]);
    for (int i = 0; i < 7; i++) kill(i);   /* no class of the old overlay lives on in a map ... */
}
static void overlay_quiet(void) {   /* ... and the same without a clear: only what the overlay's memory holds changes */
    for (int i = 0; i < 2; i++) W(OV + 0x400 + 32 * i + 12) = P(hs[rnd() % 8]);
    const u32 t = type_at(28 + rnd() % 12), u = type_at(28 + rnd() % 12), x = W(t); W(t) = W(u); W(u) = x;
    W(OV + 0x804) = 0; for (int i = 0; i < 6; i++) insert(maps[6], i, type_at(rnd() % 28));
}
static uint8_t s0[SZ], s1[SZ];
int main(int ac, char **av) {
    const int runs = ac > 1 ? atoi(av[1]) : 4000; uint8_t *M = mmap((void *)LO, SZ, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    if (M == MAP_FAILED) { perror("mmap"); return 2; }
    long calls = 0, hits = 0;
    W(RNG) = 12345; W(0x76C580) = 0x76C5A0; strcpy((char *)0x76C5A0, "v");
    for (int i = 0; i < 28; i++) { W(type_at(i)) = NM + 32 * i; name_put(NM + 32 * i, i % 7 == 6 ? i - 3 : i); }
    for (int i = 0; i < 6; i++) W(HV + 32 * i + 12) = i < 4 ? P(hs[i]) : 0x100000 + 16 * i;
    W(SV + 8) = P(st0); W(SV + 40) = P(st1);
    for (int i = 0; i < NT; i++) { const u32 g = msg_of(i), v = OB + 0x6000 + 16 * i; W(g + 0xC) = v; W(v) = i == 5 ? 0 : type_at(i); }
    for (int i = 0; i < 3; i++) W(OB + 0x400 * i + 0x178) = SV + 32 * (i & 1);
    w = 1; overlay(); ln[1] = 0;
    for (int r = 0; r < runs; r++) {
        const u32 op = ext() % 100, a = ext(), b = ext(), c = ext(); u32 res[2] = { 0, 0 }; const int n = 1 + ext() % 12;
        memcpy(s0, M, SZ);
        for (w = 0; w < 2; w++) {
            if (w) { memcpy(s1, M, SZ); memcpy(M, s0, SZ); }
            ln[w] = 0; depth = 0;
            if (op < 3) kill(a % 7);
            else if (op < 4) overlay();
            else if (op < 6) overlay_quiet();
            else if (op < 8) { const u32 o = OB + 0x400 * (a % 3); B(o + 0x390) = B(o + 0x370) = B(o + 0x110) = 0; B(o) = b % 4 == 0; B(o + 0x20) = c % 6 == 0; }
            else for (int k = 0; k < n; k++) { const u32 x = a * 7 + k * b; res[w] = res[w] * 3 + dispatch(x >> 3 & 3, OB + 0x400 * (x >> 5 & 1), x % 97 == 0 ? 0 : msg_of((x >> 6) % NT), x % 89 == 0 ? 0 : maps[(x >> 12) % 7]); calls += w; }
        }
        w = 1;
        if (res[0] != res[1] || ln[0] != ln[1] || memcmp(lg[0], lg[1], 4 * (ln[0] < 4096 ? ln[0] : 4096)) || memcmp(s1, M, SZ)) {
            printf("DIFF run %d op %u: result %x %x, log %d %d", r, op, res[0], res[1], ln[0], ln[1]);
            for (int i = 0; i < ln[0]; i++) if (lg[0][i] != lg[1][i]) { printf(", at %d: %x %x", i, lg[0][i], lg[1][i]); break; }
            for (int i = 0; i < SZ; i++) if (s1[i] != M[i]) { printf(", memory %x", LO + i); break; }
            puts(""); return 1;
        }
        if (r % 8 == 0) {   /* an interrupt clears and builds the map just walked, before the answer is kept: the next call sees the new map */
            const int i = 3 + ext() % 3; const u32 g = msg_of(ext() % 28); u32 q[2]; depth = 2;
            clear(maps[i]); build(maps[i]); irq_map = i; __wrap_func_0010C1A0(OB + 0x800, g, maps[i]); irq_map = -1; ln[1] = 0;
            memcpy(s0, M, SZ); w = 0; ln[0] = 0; q[0] = dispatch(0, OB + 0x800, g, maps[i]); memcpy(M, s0, SZ); w = 1; q[1] = dispatch(0, OB + 0x800, g, maps[i]);
            if (q[0] != q[1] || ln[0] != ln[1] || memcmp(lg[0], lg[1], 4 * ln[0])) { printf("DIFF after an interrupted walk, run %d\n", r); return 1; }
        }
    }
    printf("runs %d, dispatches %ld, interrupted walks %d: 0 different\n", runs, calls, irqs);
    return 0;
}
