/* harness of test_restcast.sh: casts of capsules at stage meshes, over and over with now and then one thing changed, through 0x55C830 with its
 * kept answers and through the plain search. Stand-ins for the tree, the filter and the capsule-triangle cast answer from everything they are
 * given; the collectors write down every call. */
#include <initializer_list>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
#define M(a) (*(u32 *)(uintptr_t)(a))
#define FA(a) (*(f32 *)(uintptr_t)(a))
#define H 0x30000000u
extern "C" void func_0055C830(u32, u32, u32, u32, u32), plain_0055C830(u32, u32, u32, u32, u32);
extern "C" void *dc_ic_miss(void *, u32 a) { printf("resolve %#x\n", a); exit(1); }
static u32 lg[2][4096], nl[2], who, work[2], layer;
static void say(u32 x) { if (nl[who] < 4096) lg[who][nl[who]++] = x; }
static u32 mix(u32 h, u32 x) { h ^= x; h *= 0x9E3779B1u; return h ^ h >> 15; }
extern "C" void func_0054D210(u32 o, u32 b, u32 a) { memset((void *)(uintptr_t)o, 0, 64); for (int i = 0; i < 16; i++) FA(o + 4 * i) = FA(a + 4 * i) - FA(b + 4 * i); }
extern "C" void func_00552AF0(u32, u32, u32, u32) {}
static f32 pt(u32 m, u32 p, int k) { return FA(m + 48 + 4 * k) + (FA(p) * FA(m + 4 * k) + FA(p + 4) * FA(m + 16 + 4 * k) + FA(p + 8) * FA(m + 32 + 4 * k)); }
static u32 fu(f32 f) { f += 0.0f; u32 u; memcpy(&u, &f, 4); return u; }
static void s_box(u32 s, u32 m, u32 o, u32, u32, u32, u32, u32, f32 g) {
    for (int k = 0; k < 3; k++) { const f32 a = pt(m, s + 0x20, k), b = pt(m, s + 0x30, k), r = g + FA(s + 0x10); FA(o + 4 * k) = fminf(a, b) - r; FA(o + 16 + 4 * k) = fmaxf(a, b) + r; }
    FA(o + 12) = FA(o + 28) = 0;
}
static void s_tree(u32 s, u32 box, u32 arr) {   /* 0-15 triangles, by the box and the mesh */
    work[who]++;
    u32 h = 7; for (int i = 0; i < 8; i++) h = mix(h, fu(FA(box + 4 * i)));
    for (int i = 0; i < 4; i++) h = mix(h, M(M(s + 0x10) + 16 + 4 * i));
    u32 n = h >> 28; if (n > 5 && h & 0x700) n &= 3;
    for (u32 i = 0; i < n; i++) M(M(arr) + 4 * i) = (h >> i & 1023) | ((h >> 9 & 31) == 3 ? 0x80000000u : 0);
    M(arr + 4) = n;
}
static u32 s_con(u32 s, u32, u32) { return M(s + 0x34); }
static u32 c_shape(u32, u32 key, u32 buf) { M(buf + 0xC) = 0; M(buf + 0x20) = key; return buf; }
static void f_ok(u32 ok, u32, u32, u32 a, u32 b, u32, u32 key) { *(uint8_t *)(uintptr_t)ok = (key * 7 + layer + M(a + 0x1C) + M(b + 0x1C)) % 5 != 0; }
static void agent(u32 a, u32 body, u32 in, u32 col, u32 start) {
    const u32 s = M(a), m = M(a + 8), key = M(body + 4); u32 h = mix(3, key), n;
    for (int k = 0; k < 3; k++) h = mix(mix(h, fu(pt(m, s + 0x20, k))), fu(pt(m, s + 0x30, k)));
    h = mix(h, M(s + 0x10)); h = mix(h, M(in)); h = mix(h, M(in + 4)); h = mix(h, M(in + 8)); h = mix(h, M(in + 0x68)); h = mix(h, M(col + 4));
    for (int k = 20; k < 26; k++) h = mix(h, M(in + 4 * k));
    for (int k = 0; k < 16; k++) if (k % 4 != 3) h = mix(h, M(M(body + 8) + 4 * k));
    if (M(body) == 0 || M(body + 12) == 0) { puts("body"); exit(1); }
    static u32 ev[10]; n = (h >> 5 & 7) < 3 ? h >> 8 & 3 : 0;
    for (u32 i = 0; i < n; i++) {
        for (int k = 0; k < 8; k++) ev[k] = mix(h + i, k); ev[8] = a; ev[9] = body;
        const u32 to = h >> (12 + i) & 1 && start ? start : col;
        ((void (*)(u32, u32))(uintptr_t)M(M(to) + 0xC))(to, P(ev));
    }
}
static void hear(u32 c, u32 ev) {
    say(c); for (int k = 0; k < 9; k++) say(M(ev + 4 * k));
    const u32 b = M(ev + 0x24); say(M(b + 4)); say(M(b + 8)); say(M(b + 12));
    if (M(c + 0x40) && --M(c + 0x44) == 0) FA(c + 4) *= 0.5f;   /* a collector that asks for nearer ones only */
}
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 2000001) - 1000000) * 1e-6f * s; }
#define NA 14
#define AT(i) (H + 0x1000 + 0x400 * (i))   /* +0 body a, +0x40 its shape, +0x100 motion, +0x180 input */
int main(int ac, char **av) {
    if (mmap((void *)(uintptr_t)H, 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 v : { 0x850000u, 0x85F000u, 0x872000u }) if (mmap((void *)(uintptr_t)v, 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    M(0x85F7D0 + 0x24) = P(s_box); M(0x85F620 + 0x30) = P(s_tree); M(0x85F620 + 0x1C) = P(s_con); M(0x8501B0 + 0xC) = P(hear);
    M(0x85F900 + 0x24) = P(s_box); M(0x850300 + 0xC) = P(hear);   /* another shape, another collector */
    const u32 F = H + 0x100, FV = H + 0x140, CV = H + 0x180, D = H + 0x8000;
    M(F) = FV; M(FV + 8) = P(f_ok); M(CV + 0x1C) = P(c_shape); for (int t = 0; t < 256; t++) M(D + t * 20 + 0x9AC) = P(agent);
    const u32 B = H + 0x20000;   /* two meshes: body, shape +0x40, code +0x80, container +0xC0, motion +0x100 */
    for (u32 b = B; b < B + 0x400; b += 0x200) { M(b) = b + 0x40; M(b + 8) = b + 0x100; M(b + 0x40) = 0x85F620; M(b + 0x50) = b + 0x80; M(b + 0x74) = b + 0xC0; M(b + 0xC0) = CV;
        for (int k = 0; k < 4; k++) FA(b + 0x90 + 4 * k) = rf(9); for (int k = 0; k < 16; k++) FA(b + 0x100 + 4 * k) = k % 5 ? 0 : 1; }
    const u32 C = H + 0x30000, S = C + 0x100;
    for (u32 i = 0; i < NA; i++) {
        const u32 a = AT(i), in = a + 0x180; M(a) = a + 0x40; M(a + 8) = a + 0x100; M(a + 0x40) = i == 0 ? 0x85F900 : 0x85F7D0; FA(a + 0x50) = 0.3f;
        for (int k = 0; k < 3; k++) { FA(a + 0x60 + 4 * k) = k == 1 || i % 5 == 0 ? rf(1) : 0; FA(a + 0x70 + 4 * k) = k == 1 || i % 5 == 0 ? rf(1) : 0; }
        for (int k = 0; k < 16; k++) FA(a + 0x100 + 4 * k) = k < 12 ? (k % 5 ? 0 : 1) : rf(100);
        M(in) = D; FA(in + 4) = 0.1f; M(in + 8) = F; M(in + 0x68) = H + 0x700; for (int k = 20; k < 26; k++) FA(in + 4 * k) = rf(1);
    }
    const long N = ac > 1 ? atol(av[1]) : 60000; long bad = 0, told = 0;
    for (long n = 0; n < N; n++) {
        const u32 i = rnd() % NA, a = AT(i), in = a + 0x180, b = B + 0x200 * (rnd() % 12 == 0), w = rnd() % 300, k = rnd() % 3, bit = 1u << rnd() % 23;
        switch (w) {
        case 0: M(a + 0x13C - 0xC + 4 * k) ^= bit; break;                             /* a step */
        case 1: FA(a + 0x100) = cosf(n), FA(a + 0x108) = sinf(n), FA(a + 0x120) = -sinf(n), FA(a + 0x128) = cosf(n); break;   /* a turn */
        case 2: M(in + 0x50 + 4 * (rnd() % 6)) ^= bit; break;
        case 3: M(in + 4) ^= bit; break;
        case 4: layer = rnd() % 5; break;
        case 5: M(a + 0x50) ^= bit; break;
        case 6: M(a + (rnd() & 1 ? 0x64 : 0x74)) ^= bit; break;
        case 7: M(b + 0x130 + 4 * k) ^= bit; break;
        case 8: M(b + 0x90 + 4 * (rnd() % 4)) ^= bit; break;
        case 9: M(a + 0x110 + 4 * k) ^= bit; break;                                  /* tilt */
        case 10: M(in + 0x68) ^= 4; break;
        case 11: M(a + 0x1C) = rnd() % 5; break;
        case 12: M(b + 0x100 + 16 * k + 4 * (rnd() % 3)) ^= bit; break;
        }
        const u32 last = rnd() % 20 ? S : 0, cv = rnd() % 30 ? 0x8501B0 : 0x850300, odd = rnd() % 25 == 0, e0 = rnd() % 30 ? 0x7F7FFFEE : 0x3F800000;
        for (who = 0; who < 2; who++) {
            nl[who] = 0; M(C) = cv; M(S) = 0x8501B0; M(C + 4) = e0; M(S + 4) = 0x7F7FFFEE; M(C + 0x40) = odd && cv != 0x8501B0; M(C + 0x44) = 2;
            (who ? func_0055C830 : plain_0055C830)(a, b, in, C, last);
        }
        told += nl[0] != 0;
        if (nl[0] != nl[1] || memcmp(lg[0], lg[1], 4 * nl[0])) { if (bad++ < 5) printf("DIFFERS case %ld: proxy %u, change %u, %u / %u words\n", n, i, w, nl[0], nl[1]); }
    }
    printf("test_restcast: %ld casts, %ld with contacts, %u / %u searches, %ld differ\n", N, told, work[0], work[1], bad);
    return bad || work[1] * 3 > work[0] * 2;
}
