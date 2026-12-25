/* harness of test_filterkey.sh: random key trees (in the original's order, few bits so that keys share long starts) */
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <algorithm>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M(a) (*(u32 *)PT(a))
#define HEAP 0x30000000u
static u32 lg[2][64], nl[2], sd;
static void L(u32 x) { if (nl[sd] < 64) lg[sd][nl[sd]++] = x; }
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u32 sub(u32 o, u32 k) { L(9); L(o); L(k); return M(o + 4 + 4 * (k & 7)); }
static void *slot(u32 a) { if (a != 0x111006) printf("target %x\n", a); return (void *)sub; }
void *mips_resolve(u32 a) { return slot(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return slot(a); }
void *dc_ic_miss(void *, u32 a) { return slot(a); } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return slot(a); }
#define VIRT(n) u32 orig_##n(u32, u32, u32, u32, u32, u32, u32, u32), func_##n(u32, u32, u32, u32, u32, u32, u32);
VIRT(001F3100) VIRT(001F3320)
u32 orig_001F3200(u32, u32, u32, u32, u32, u32, u32, u32), func_001F3200(u32, u32, u32, u32, u32, u32), orig_001F3350(u32, u32, u32, u32, u32, u32, u32, u32), func_001F3350(u32, u32, u32, u32, u32, u32);
u32 orig_001EFF10(u32, u32), func_001EFF10(u32, u32);
void mips_trap_insn(const char *, const char *) { puts("trap"); } void mips_bad_jump(const char *, u32) { puts("jump"); }
u32 func_0067D008(u32, u32) { puts("abort"); return 0; } u32 func_0067B560(void) { puts("abort"); return 0; }
u32 func_001FF9B0(u32 v, u32 at, u32 n, u32 k) { L(1); L(v); L(at); L(n); for (int i = 0; i < 8; i++) L(M(k + 4 * i)); M(v + 4)++; return 0; }
u32 func_00200220(u32, u32 t, u32 e) { L(2); L(t); for (int i = 0; i < 9; i++) L(M(e + 4 * i)); return 0; }
u32 orig_001FF6F0(u32, u32); u32 func_001FF6F0(u32 v, u32 i) { puts("range"); return orig_001FF6F0(v, i); }
u32 orig_001FEE70(u32, u32), func_001FEE70(u32, u32), orig_001FEF90(u32, u32, u32), func_001FEF90(u32, u32, u32), orig_001F1450(u32, u32), func_001F1450(u32, u32);
u32 func_001FF820(u32, u32, u32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static void set(u32 a) { for (int i = 0; i < 4; i++) M(a + 4 * i) = 0; for (int n = rnd() % 4; n--;) { const u32 b = rnd() % 5 ? rnd() % 8 * 5 : rnd() % 128; M(a + 4 * (b >> 5)) |= 1u << (b & 31); } }
static u32 tree(const u32 *a, int n, u32 up) { if (n <= 0) return 0; const int k = rnd() % n; const u32 r = a[k]; M(r + 8) = up; M(r) = tree(a, k, r); M(r + 4) = tree(a + k + 1, n - k - 1, r); return r; }
static void *run(void *) {
    const u32 V = HEAP, T = HEAP + 0x20, D = HEAP + 0x1000, ND = HEAP + 0x2000, A = HEAP + 0x40, B = HEAP + 0x50; long bad[8] = {}, yes = 0, fresh = 0; const int N = 60000;
    M(0x872F90) = V; M(0x872F8C) = T;
    static uint8_t q[3][0x4000];
    for (int i = 0; i < N; i++) {
        memset(PT(HEAP), 0, 0x4000); const int n = 1 + rnd() % 40; u32 nd[40]; int m = 0;
        M(V + 8) = D; M(V + 4) = n;
        for (int k = 0; k < n; k++) { const u32 e = ND + 0x40 * k; set(D + 32 * k); set(D + 32 * k + 16); memcpy(PT(e + 0x10), PT(D + 32 * k), 32); M(e + 0x30) = k; bool dup = false; for (int j = 0; j < m; j++) dup |= !memcmp(PT(nd[j] + 0x10), PT(e + 0x10), 32); if (!dup) nd[m++] = e; }
        std::sort(nd, nd + m, [](u32 a, u32 b) { return func_001FF820(0, a + 0x10, b + 0x10) != 0; });
        M(T + 4) = tree(nd, m, T + 4);
        set(A); set(B); if (rnd() & 1) { const u32 k = rnd() % n; memcpy(PT(A), PT(D + 32 * k), 32); }
        for (u32 j = 0; j < 32; j++) M(HEAP + 0x100 + 4 * j) = rnd();
        /* shapes: a container, a chain of bodies, an input, a phantom unit */
        const u32 O = HEAP + 0x200, BD = HEAP + 0x240, IN = HEAP + 0x300, PH = HEAP + 0x340, sk = rnd() & 7; M(O) = HEAP + 0x230; M(HEAP + 0x248) = 0x111006;
        for (int j = 1; j < 9; j++) M(O + 4 * j) = rnd() % n;
        const u32 bd[3] = { HEAP + 0x260, HEAP + 0x290, HEAP + 0x2C0 }; const int nb = rnd() % 3; for (int j = 0; j <= nb; j++) { M(bd[j] + 0xC) = j < nb ? bd[j + 1] : 0; M(bd[j] + 0x1C) = rnd() % n; } M(IN + 0x20) = rnd() % n;
        M(PH + 0x20) = HEAP + 0x380; M(HEAP + 0x380 + 0x74) = HEAP + 0x400; const int nl_ = rnd() % 9; M(HEAP + 0x380 + 0x78) = nl_; for (int j = 0; j < 12; j++) M(HEAP + 0x400 + 16 * j) = j; const u32 bi = rnd() % 14;
        const u32 ix = rnd() % n, to = rnd() & 1 ? HEAP + 0x100 : HEAP + 0x180; memcpy(q[0], PT(HEAP), 0x4000);
        for (int f = 0; f < 8; f++) {
            u32 r[2];
            for (sd = 0; sd < 2; sd++) {
                memcpy(PT(HEAP), q[0], 0x4000); nl[sd] = 0;
                if (f == 0) r[sd] = sd ? func_001FEE70(A, B) : orig_001FEE70(A, B);
                if (f == 1) r[sd] = sd ? func_001FEF90(ix, A, B) : orig_001FEF90(ix, A, B);
                if (f == 2) { sd ? func_001F1450(to, HEAP + 0x100) : orig_001F1450(to, HEAP + 0x100); r[sd] = 0; }
                const u32 out = HEAP + 0x1C0;
                if (f == 3) { sd ? func_001F3100(out, 5, 0, bd[0], 0, O, sk) : orig_001F3100(out, 5, 0, bd[0], 0, O, sk, 0); r[sd] = 0; }
                if (f == 4) { sd ? func_001F3320(out, 5, 0, bd[0], 0, O, sk) : orig_001F3320(out, 5, 0, bd[0], 0, O, sk, 0); r[sd] = 0; }
                if (f == 5) { sd ? func_001F3200(out, 5, IN, 0, O, sk) : orig_001F3200(out, 5, IN, 0, O, sk, 0, 0); r[sd] = 0; }
                if (f == 6) { sd ? func_001F3350(out, 5, IN, 0, O, sk) : orig_001F3350(out, 5, IN, 0, O, sk, 0, 0); r[sd] = 0; }
                if (f == 7) r[sd] = sd ? func_001EFF10(PH, bi) : orig_001EFF10(PH, bi);
                if (f > 2 && f < 7) yes += M(out) & 1;
                memcpy(q[1 + sd], PT(HEAP), 0x4000);
            }
            if (nl[0] && f < 2) fresh++;
            if (r[0] != r[1] || nl[0] != nl[1] || memcmp(lg[0], lg[1], 4 * nl[0]) || memcmp(q[1], q[2], 0x4000)) if (!bad[f]++) printf("function %d run %d: %u %u log %u %u\n", f, i, r[0], r[1], nl[0], nl[1]);
        }
    }
    printf("filter key 1FEE70: mismatches %ld, with sets 1FEF90: %ld, matrix 1F1450: %ld of %d each (new keys %ld)\n", bad[0], bad[1], bad[2], N, fresh);
    printf("filter 1F3100: mismatches %ld, 1F3320: %ld, 1F3200: %ld, 1F3350: %ld (collide %ld of %d), body list 1EFF10: %ld\n", bad[3], bad[4], bad[5], bad[6], yes / 2, 4 * N, bad[7]);
    long all = 0; for (long b : bad) all += b;
    return (void *)all;
}
int main() {
    if (mmap(PT(HEAP), 0x4000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x870000), 0x4000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    void *stk = mmap(PT(0x38000000), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0), *r;
    pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at, stk, 0x100000); pthread_t t;
    if (pthread_create(&t, &at, run, 0)) return 2;
    pthread_join(t, &r); return r != 0;
}
