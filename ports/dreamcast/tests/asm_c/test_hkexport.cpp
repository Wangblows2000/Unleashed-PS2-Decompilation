/* harness of test_hkexport.sh: random schemas (the generator of test_hksolver.cpp, with room for the results and real chains) to the
 * translated 0x5B71C8 and to the native, same memory before, all of it compared after */
#define main solver_main
#include "test_hksolver.cpp"
#undef main
#include <signal.h>
#include <unistd.h>
static long at_; static int side = -1;
static void crash(int, siginfo_t *i, void *) { printf("test_hkexport: call %ld: %s crashes at %p\n", at_, side < 0 ? "the harness" : side ? "the native" : "the original", i->si_addr); fflush(stdout); _exit(4); }
extern "C" {
const dc_vu1_prog_t dc_vu0_progs[1] = {}; const unsigned dc_vu0_nprogs = 0;
u32 func_005B3F70(u32, u32, u32, u32, u32, u32, u32, u32, FF) { return 0; } u32 orig_005B3F70(u32, u32, u32, u32, u32, u32, u32, u32, FF) { return 0; }
u32 orig_005B71C8(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005B71C8(u32, u32, u32, u32);
}
enum { OUT = HEAP + 0x10000, ALL = 0x14000 };
static u32 op, noout; static unsigned char before[ALL], res[2][ALL];
static void put16(u32 a, u32 v) { *(uint16_t *)PT(a) = v; }
static void header(u32 h) { *(unsigned char *)PT(h + 1) = rnd() % 4 ? 8 : 8 * (1 + rnd() % 3); M32(h + 8) = rnd() % 4 ? OUT + 16 * (rnd() % 0x200) : 0; noout = !M32(h + 8); M32(h + 12) = rnd(); }
static int chain_schema(int t, int nb) {
    const int n = rnd() % 4, ids = t == 0x1A ? 0x10 + n * 0x40 + 4 : t == 0x1B ? 0x10 + n * 0x130 + 16 : 0x20 + n * 0x4F0 + 0x20, m = t == 0x1B ? 3 * n : n;
    const int size = (t == 0x1C ? 0x20 + n * 0x4F4 + 0x24 + 64 * n : ids + 4 * (m + 1)) + 15 & ~15; const u32 s = sp;
    for (int j = 0; j < size; j += 4) MF(s + j) = rf(3);
    head(t); if (t == 0x1C) { put16(s + 4, n); M32(s + 8) = OUT + 0x2400 + rnd() % 64; M32(s + 16) = size; } else { put16(s + 2, n); M32(s + 4) = size; }
    for (int i = 0; i <= m; i++) M32(s + ids + 4 * i) = 0x80 * (rnd() % nb);
    if (t == 0x1C) for (int i = 0; i < n; i++) M32(s + 0x20 + n * 0x4F4 + 0x24 + 64 * i) = rnd();
    sp = s + size; return t == 0x1C ? 6 * n : m;
}
int main(int argc, char **argv) {
    const long N = atol(argv[1]); long listed = 0, differ = 0, change = 0;
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x76D000), 0x138000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    FILE *f = fopen(argv[2], "rb"); if (!f) return 2; static u32 ph[13]; fread(ph, 4, 13, f); fseek(f, ph[7], 0); fread(ph, 4, 8, f);
    fseek(f, ph[1] + 0x76D000 - ph[2], 0); fread(PT(0x76D000), 1, 0xB4000, f); if (M32(0x8206F0) != 0x5B7F10) return 2;
    fesetround(FE_TOWARDZERO); { struct sigaction x = {}; x.sa_sigaction = crash; x.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &x, 0); }
    for (long it = 0; it < N && differ < 3; it++) {
        at_ = it; side = -1; _mm_setcsr(it & 1 ? _mm_getcsr() | 0x8040 : _mm_getcsr() & ~0x8040u);
        static const int W[] = {0, 4, 30, 300}; wild = W[(it >> 4) % 4]; still = rnd() % 16 == 0; memset(PT(HEAP), 0, ALL); const int nb = 2 + rnd() % 6;
        for (int i = 0; i < 0x124; i += 4) MF(INFO + i) = rp(1); M32(INFO + 0x114) = rnd() % 8;
        for (int i = 0; i < nb * 0x80; i += 4) MF(ACC + i) = rf(2);
        for (int i = 0; i < 0x1000; i += 4) MF(EL + i) = rf(2);
        sp = SCH; pair(1, nb); header(SCH); int e = 0;
        for (int i = 0, m = rnd() % 24; i < m && e < 300 && sp < SCH + 0x2000; i++) {
            static const unsigned char T[] = {1, 1, 1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 15, 16, 17, 17, 18, 19, 20, 21, 22, 23, 24, 24, 26, 27, 28};
            const int t = T[rnd() % sizeof T]; const u32 at = sp; if (t == 3 && noout) continue;   /* a step from no memory: never */
            if (noout && (t == 2 || t >= 26)) { if (t >= 26) e += chain_schema(t, nb); else one_schema(t, nb); const u32 h = sp; pair(1, nb); header(h); continue; }   /* the rows behind one of these are not skipped */
            if (t >= 26) { e += chain_schema(t, nb); continue; }
            e += one_schema(t, nb);
            for (u32 a = at; a < sp; ) {   /* what the solver's generator leaves random */
                const int u = *(signed char *)PT(a);
                if (u == 1) header(a);
                if (u == 3) M32(a + 4) = rnd() % 4;
                if (u == 0x15) M32(a + 0x68) = OUT + 0x2000 + 16 * (rnd() % 32);
                if (u == 0x16) M32(a + 0x8C) = OUT + 0x2000 + 16 * (rnd() % 32);
                a += u == 2 ? M32(a + 4) : SZ[u];
            }
        }
        types[0]++; M32(sp) = 0; memcpy(before, PT(HEAP), ALL); u32 r[2];
        for (int p = 0; p < 2; p++) { memcpy(PT(HEAP), before, ALL); side = p; r[p] = p ? func_005B71C8(INFO, EL, SCH, ACC) : orig_005B71C8(INFO, EL, SCH, ACC, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); memcpy(res[p], PT(HEAP), ALL); }
        listed += r[0]; change += memcmp(before, res[0], ALL) != 0;
        if (r[0] != r[1] || memcmp(res[0], res[1], ALL)) {
            differ++; printf("call %ld: result %u %u\n", it, r[0], r[1]);
            for (u32 j = 0, k = 0; j < ALL && k < 6; j += 4) if (memcmp(res[0] + j, res[1] + j, 4)) { k++; f32 a, b; memcpy(&a, res[0] + j, 4); memcpy(&b, res[1] + j, 4); printf("  +%X: %a %a\n", j, a, b); }
            memcpy(PT(HEAP), before, ALL); printf("  types:"); for (u32 a = SCH; a < sp; ) { const int t = *(signed char *)PT(a); printf(" %x", t); a += t == 2 || t == 26 || t == 27 ? M32(a + 4) : t == 28 ? M32(a + 16) : SZ[t]; } printf("\n");
        }
    }
    printf("test_hkexport: %ld calls, %ld change memory, %ld differ, %ld contacts listed; schemas:", N, change, differ, listed); for (int t = 0; t < 29; t++) if (types[t]) printf(" %x:%ld", t, types[t]); printf("\n");
    return differ != 0;
}
