/* Host part of tests/asm_c/test_fxlate.sh.  Every effect (1-3 emitters with random parameters) is updated 20 to 80 times, first by the
 * translated original, then by the native; between the updates the place, the two vectors, the rate and the drawing (never .. always) change.
 * Compared after every update: result, random generator, rate, calls, list, ages and lifetimes; at every draw and at the end also the whole
 * content of all nodes.  Memory is new and empty for every node but its word 0x5C (free for the native: rubbish); freed emitters are
 * overwritten.  Every texture track has a key (without one the original reads on into whatever follows).  Left out of the comparison: that word and the four words of a particle that nothing writes or reads. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
#include <initializer_list>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(volatile u32 *)PT(a))
#define MF(a) (*(volatile f32 *)PT(a))
#define WLO 0x00700000u
#define WSZ 0x00200000u
#define RLO 0x01000000u
#define RSZ 0x01000000u
#define FX RLO
#define HEADS (RLO + 0x40u)
#define REENT (RLO + 0x100u)
#define STK (RLO + 0x300u)          /* {cap, count, -, top}; matrices behind it */
#define VEC (RLO + 0x800u)
#define EMIT (RLO + 0x1000u)        /* 3 x 0xBE0 */
#define POOL (RLO + 0x8000u)
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 2001) - 1000) * 1e-3f * s; }
static u32 pool, calls, births;
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) h_sp = n; return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *f, u32 t) { printf("bad jump %s %08x\n", f, t); _exit(3); }
void mips_trap_insn(const char *i, const char *f) { printf("trap %s %s\n", i, f); _exit(3); }
void dc_mips_cache_line(u32) {}
#define F8 f32, f32, f32, f32, f32, f32, f32, f32
u32 func_001054A0(u32, u32, u32, u32); u32 __wrap_func_001054A0(u32, u32, u32, u32); u32 __wrap_func_00101E20(u32);
u32 func_00518850(u32, u32, f32, f32, f32); u32 __wrap_func_00518850(u32 a, u32 b, f32 x, f32 y, f32 z) { return func_00518850(a, b, x, y, z); }
static u32 get(u32 n) { const u32 p = POOL + pool; pool += (n + 31) & ~15u; if (POOL + pool > RLO + RSZ) { printf("memory\n"); _exit(3); } return p; }
u32 func_000D6BD0(u32 n) { calls = calls * 31 + n; const u32 p = get(n); M32(p + 0x5C) = 0x3F800000u; births++; return p; }
u32 func_00108500(u32 n) { calls = calls * 31 + n + 1; return get(n); }
u32 func_000D6C10(u32 p) { calls = calls * 31 + p; if (p == EMIT) memset(PT(EMIT), 0x7F, 3 * 0xBE0); return 0; }
u32 h_delete(u32 n, u32 a, u32, u32, u32, u32, u32, u32, F8) { calls = calls * 31 + n + a; return 0; }
u32 func_00680488(void) { volatile u64 *s = (volatile u64 *)PT(M32(0x77F760) + 0xA8); *s = *s * 0x5851F42D4C957F2Dull + 1; return (u32)(*s >> 32) & 0x7FFFFFFFu; }
f32 func_00516E00(f32 x) { return sqrtf(fabsf(x)); }
f32 func_0067B358(f32 x) { return tanf(x); }
f32 func_0067B4B8(f32 y, f32 x) { return atan2f(y, x); }
static f32 f_cos(u32 a) { return cosf((a & 0xFFFF) * 9.58738e-05f); }
static f32 f_sin(u32 a) { return sinf((a & 0xFFFF) * 9.58738e-05f); }
void *mips_resolve(u32 t) { if (t == 0x00104D30) return (void *)h_delete; if (t == 0x5189C0) return (void *)f_cos; if (t == 0x518920) return (void *)f_sin; printf("target %x\n", t); _exit(3); }
void *mips_resolve_w(u32 t, u32, u32, u32) { return mips_resolve(t); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
u32 __real_func_00101E20(u32) { return 0; }
/* the draw's callees: not reached here */
#define NO(r, f, ...) r f(__VA_ARGS__) { abort(); }
NO(u32, __real_func_00101890, u32, u32, u32, u32) NO(u32, __real_func_00101610, u32, u32, u32, u32) NO(u32, __real_func_00101AB0, u32, u32, u32, u32) NO(u32, __real_func_00101120, u32, u32, u32, u32, u32, u32, u32, u32) NO(u32, func_000FFD20, u32)
NO(u32, func_000FF6E0, u32, u32, u32, u32) NO(u32, __wrap_func_00537B60, u32, u32) NO(u32, Matrix4_Multiply, u32, u32, u32) NO(u32, func_005184C0, u32, u32, u32)
}
static void emitter(u32 P, u32 id, u32 kind) {
    for (u32 a = P; a < P + 0xBE0; a += 4) MF(a) = rnd() % 8 ? rf(4) : 0;
    M32(P) = id; M32(P + 0xC) = rnd() % 4; M32(P + 0x10) = rnd() % 4 ? 100 : rnd() % 30; M32(P + 0x14) = 1 + rnd() % 30; M32(P + 0x18) = 0;
    MF(P + 0x264) = 1 + rnd() % 60; M32(P + 0x274) = 1 + rnd() % 8;
    for (u32 o : {0x210u, 0x214u, 0x26Cu, 0x270u, 0x364u, 0x36Cu, 0x178u, 0x188u, 0x18Cu, 0x190u, 0x194u, 0x2E0u, 0x2E4u, 0x2E8u, 0x2ECu, 0x2F0u, 0x2F4u, 0x2F8u, 0x2FCu, 0x300u, 0x304u, 0x308u, 0x30Cu}) M32(P + o) = rnd() % 721 - 360;
    M32(P + 0x26C) = rnd() % 50;
    for (int j = 0; j < 40; j++) { M32(P + 0x428 + 4 * j) = rnd() % 32000 - 16000; M32(P + 0x6D0 + 4 * j) = rnd() % 32000 - 16000; if (j < 30) M32(P + 0x94C + 4 * j) = rnd() % 32000 - 16000; }
    M32(P + 0x168) = rnd() % 5 ? 1 : 0; M32(P + 0x16C) = M32(P + 0x168) + rnd() % 5; M32(P + 0x164) = rnd() % 3; M32(P + 0x170) = rnd() & 1; M32(P + 0x174) = rnd() & 1; M32(P + 0x184) = rnd() % 3;
    MF(P + 0x17C) = (rnd() % 100) * 0.05f; MF(P + 0x180) = (rnd() % 100) * 0.05f;
    M32(P + 0x278) = 1 + rnd() % 4; M32(P + 0x27C) = rnd(); M32(P + 0x338) = 1 + rnd() % 3;
    for (u32 o : {0x240u, 0x248u, 0x324u}) { M32(P + o) = rnd() % 8; M32(P + o + 4) = M32(P + o) + rnd() % 32; }
    M32(P + 0x2B0) = rnd(); M32(P + 0x35C) = rnd() & 0xFFFF; MF(P + 0x268) = (rnd() % 100) * 0.01f; if (rnd() % 3 == 0) M32(P + 0x8C0) = 0;
    M32(P + 0x310) = rnd() & 1; M32(P + 0x32C) = rnd() % 5; M32(P + 0x330) = rnd() % 5; M32(P + 0x334) = rnd() & 1; MF(P + 0xBDC) = rnd() % 4 ? (rnd() % 60) * 1.0f : 0.005f; M32(P + 0xBD8) = 1 + rnd() % 10;
    struct { u32 time, count, n; } C[3] = {{0x568, 0x608, 4}, {0x810, 0x8B0, 4}, {0x9C4, 0xA3C, 3}};
    for (auto &c : C) for (u32 j = 0; j < c.n; j++) { M32(P + c.count + 4 * j) = rnd() % 11; f32 t = 0; for (int k = 0; k < 10; k++) { MF(P + c.time + 40 * j + 4 * k) = t; t += (1 + rnd() % 15) * (1 / 64.0f); } }
    for (int k = 1; k < 10; k++) MF(P + 0xBB0 + 4 * k) = k * 0.1f + (rnd() % 100) * 0.0009f;
}
static u32 *lg[2], ln[2]; static long nodes, drawn, checked;
enum { LG = 1 << 22 };
static void put(int w, u32 x) { if (ln[w] < LG) lg[w][ln[w]++] = x; }
static void block(int w, u32 a, u32 e, u32 skip) { for (; a < e; a += 4) put(w, a == skip ? 0 : M32(a)); }
static int run(int argc, char **argv) {
    char nm[] = "/tmp/tfXXXXXX"; int fd = mkstemp(nm); unlink(nm); if (ftruncate(fd, WSZ)) return 2;
    if (mmap(PT(WLO), WSZ, 3, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0) != PT(WLO)) { printf("map\n"); return 2; }
    lg[0] = (u32 *)malloc(4 * LG); lg[1] = (u32 *)malloc(4 * LG);
    FILE *elf = fopen("../../orig/SLUS_218.46", "rb");   /* the constants of the image: its data segment as it is */
    if (!elf) return 2;
    u8 eh[52]; if (fread(eh, 52, 1, elf) != 1) return 2;
    for (int i = 0; i < *(uint16_t *)(eh + 44); i++) {
        u32 ph[8]; fseek(elf, *(u32 *)(eh + 28) + 32 * i, SEEK_SET); if (fread(ph, 32, 1, elf) != 1) return 2;
        for (u32 k = 0; ph[0] == 1 && k < ph[4]; k += 4096) { const u32 v = ph[2] + k, n = ph[4] - k < 4096 ? ph[4] - k : 4096; if (v < WLO || v + n > WLO + WSZ) continue; fseek(elf, ph[1] + k, SEEK_SET); if (fread(PT(v), 1, n, elf) != n) return 2; }
    }
    fclose(elf);
    dc_vu0_vf[0][3] = 1.0f;
    M32(0x77F760) = REENT; M32(0x872D78) = STK;
    M32(0x870A1C) = 0x5189C0; M32(0x870A20) = 0x518920;
    const u32 N = argc > 1 ? atoi(argv[1]) : 3000; long bad = 0;
    for (u32 seed = 1; seed <= N; seed++) {
        
        for (int w = 0; w < 2; w++) {
            rs = seed * 0x9E3779B97F4A7C15ull; ln[w] = 0; h_sp = 0; pool = 0; calls = 0;
            if (mmap(PT(RLO), RSZ, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
            const u32 em = 1 + rnd() % 3, ups = 20 + rnd() % 60, draw = rnd() % 4;
            M32(FX + 8) = rnd() % 3 ? 1 + rnd() % 40 : 0xFFFFFFFFu; M32(FX + 0xC) = em; M32(FX + 0x10) = EMIT; M32(FX + 0x18) = HEADS; M32(FX + 0x1C) = 0x03 | (rnd() & 1) << 7;
            for (u32 i = 0; i < em; i++) emitter(EMIT + 0xBE0 * i, i, 0);
            *(volatile u64 *)PT(REENT + 0xA8) = (u64)rnd() << 32 | rnd();
            u32 rate = rnd() & 1 ? 30 : 60;
            M32(STK) = 16; M32(STK + 4) = 1; M32(STK + 0xC) = STK + 0x40;
            for (u32 u = 0; u < ups; u++) {
                for (int k = 0; k < 16; k++) MF(STK + 0x40 + 4 * k) = k % 5 ? k > 11 ? rf(50) : rf(0.3f) : k == 15 ? 1.0f : 1.0f + rf(0.2f);
                for (int k = 0; k < 16; k++) MF(VEC + 4 * k) = rnd() % 6 ? rf(2) : 0;
                if (rnd() % 16 == 0) rate = 10 + rnd() % 51;
                const u32 a1 = VEC, a2 = VEC + 0x20;
                put(w, w ? __wrap_func_001054A0(FX, a1, a2, rate) : func_001054A0(FX, a1, a2, rate));
                put(w, M32(REENT + 0xA8)); put(w, M32(REENT + 0xAC)); put(w, calls); put(w, pool);
                for (u32 k = 0; k < 0x28; k += 4) put(w, M32(FX + k));
                for (u32 k = 0; k < 3; k++) put(w, M32(HEADS + 4 * k));
                for (u32 n = M32(FX + 0x14); n; n = M32(n + 0x13C)) { nodes += w; for (u32 o : {0u, 4u, 8u, 0xCu, 0x10u, 0x11Cu, 0x128u, 0x12Cu, 0x130u, 0x13Cu, 0x140u, 0x144u, 0x148u}) put(w, M32(n + o)); }
                const u32 d = rnd();
                if (u + 1 == ups || (draw == 1 ? d % 20 == 0 : draw == 2 ? d % 3 == 0 : draw == 3)) {
                    /* the draw: another matrix, another rate */
                    MF(STK + 0x40 + 48) = 7.0f; M32(0x870A24) = 77; MF(0x870A28) = 77.0f; MF(0x870A2C) = 0.5f;
                    if (w) __wrap_func_00101E20(FX);
                    drawn += w; put(w, M32(STK + 0xC)); put(w, M32(STK + 4)); block(w, STK + 0x40, STK + 0x80, 0); block(w, 0x870A1C, 0x870A30, 0);
                    put(w, M32(REENT + 0xA8)); put(w, M32(REENT + 0xAC));
                    for (u32 n = M32(FX + 0x14); n; n = M32(n + 0x13C)) {
                        checked += w; block(w, n, n + 0x150, n + 0x5C);
                        const u32 tab = M32(n + 0x148), q = M32(n + 0x12C);
                        for (u32 a = tab; a < tab + 0x4000 && a < q; a += 4) put(w, M32(a));   /* its tables lie before its particles */
                        for (u32 i = 0; i < M32(n + 0x128); i++) for (u32 o = 0; o < 0xC0; o += 4) if (o != 0x4C && o != 0x5C && o != 0x68 && o != 0x6C) put(w, M32(q + 0xC0 * i + o));
                    }
                }
                put(w, M32(0x870A24)); put(w, M32(0x870A28));
            }
        }
        if (ln[0] == LG || ln[1] == LG) { printf("log\n"); return 2; }
        if (ln[0] != ln[1] || memcmp(lg[0], lg[1], 4 * ln[0])) {
            u32 k = 0; while (k < ln[0] && k < ln[1] && lg[0][k] == lg[1][k]) k++;
            if (bad++ < 5) printf("effect %u: %u / %u words, first difference at %u: %08x %08x\n", seed, ln[0], ln[1], k, lg[0][k], lg[1][k]);
        }
        
    }
    printf("test_fxlate: %s, %u effects (%u nodes made, %ld node updates, %ld draws with %ld nodes compared), %ld differ\n", bad ? "FAIL" : "OK", N, births / 2, nodes, drawn, checked, bad);
    return bad != 0;
}
static ucontext_t uc0, uc1; static int gc, rc; static char **gv;
static void entry(void) { rc = run(gc, gv); }
int main(int argc, char **argv) {
    void *st = mmap(0, 1 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0); gc = argc; gv = argv;
    getcontext(&uc1); uc1.uc_stack.ss_sp = st; uc1.uc_stack.ss_size = 1 << 20; uc1.uc_link = &uc0; makecontext(&uc1, entry, 0); swapcontext(&uc0, &uc1); return rc;
}
