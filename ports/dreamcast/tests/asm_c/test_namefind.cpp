/* src/platform/dc_namefind.c == the translated original of 0xFE040 with its strings and regular expressions (tests/asm_c/test_namefind.sh), on lists of names that
 * share beginnings, differ in capital letters or one character, are prefixes of each other or empty; names with wildcards, signs, bytes above 0x7F and long ones too. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <elf.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint8_t u8; typedef float f32; typedef uint64_t u64;
#define A16 u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define P(a) ((void *)(uintptr_t)(a))
#define HEAP 0x20000000u
#define DATA 0x21000000u
static u32 hp, real, mallocs;
extern "C" {
volatile u32 dc_mips_argsp; int dc_mips_ljval;
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) h_sp = n + 15 & ~15u; return h_stack + sizeof h_stack - h_sp; }
static void no(const char *s) { fprintf(stderr, "test_namefind: %s called\n", s); abort(); }
void *mips_resolve_w(u32, u32, u32, u32) { no("computed call"); return 0; } void *mips_resolve(u32) { no("computed call"); return 0; }
void mips_bad_jump(const char *, u32) { no("bad jump"); } void mips_trap_insn(const char *, const char *) { no("trap"); }
u32 func_0013EAD0(A16) { mallocs++; u32 p = hp; hp += (a0 + 31) & ~15u; if (hp > HEAP + 0xF00000) no("out of heap"); return p; }
u32 func_000D6550(A16) { return func_0013EAD0(a0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
u32 func_0013EAE0(A16) { u32 p = func_0013EAD0(a2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); memcpy(P(p), P(a0), a1 < a2 ? a1 : a2); return p; }
u32 func_0013EB70(A16) { return 0; } u32 func_000D54F0(A16) { return 0; }
u32 func_0067EB10(A16) { memcpy(P(a0), P(a1), a2); return a0; } u32 func_0067EBC0(A16) { memmove(P(a0), P(a1), a2); return a0; } u32 func_0067ECC8(A16) { memset(P(a0), (int)a1, a2); return a0; }
u32 func_00680D18(A16) { no("regular expression error"); return 0; } u32 func_00680FD0(A16) { no("abort"); return 0; } u32 func_000D0218(A16) { no("exit"); return 0; } u32 func_006839F0(A16) { no("printf"); return 0; }
u32 func_000FE040(A16); u32 __wrap_func_000FE040(A16);
u32 __real_func_000FE040(A16) { real++; return func_000FE040(a0, a1, a2, a3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
}
static u64 rs = 88172645463325252ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 20); }
static void name(char *d, int wild, int key) {
    static const char *const w[] = { "enm_", "ENM_", "Bow_", "run", "RUN", "Run", "_l", "-", ".", " ", "a", "A", "z", "Z", "0", "9", "_", "loop", "chr_sonic_", "@", "`", "#", "/", ":", "[", "{" };   /* (the last two are no expression) */
    static const char *const x[] = { "*", "?", "$", "^", "*a", "?_" };
    *d = 0; const u32 n = rnd() % 6;
    for (u32 i = 0; i < n; i++) strcat(d, wild && !(rnd() % 3) ? x[rnd() % 6] : w[rnd() % (wild ? 19 : key ? 24 : 26)]);
    if (!(rnd() % 40)) strcat(d, "a_name_that_is_longer_than_any_the_game_has_and_goes_to_the_original_0123456789");
}
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "rb"); Elf32_Ehdr h; if (!f || !fread(&h, sizeof h, 1, f)) return 2;       /* the game's tables (ctype) */
    const u32 LO = 0x000D0000u, SZ = 0x00930000u; int seg = 0;
    if (mmap(P(LO), SZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != P(LO) || mmap(P(HEAP), 0x02000000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != P(HEAP)) return 2;
    for (int i = 0; i < h.e_phnum; i++) { Elf32_Phdr p; fseek(f, h.e_phoff + i * h.e_phentsize, SEEK_SET); if (!fread(&p, sizeof p, 1, f)) return 2;
        if (p.p_type == PT_LOAD && p.p_vaddr >= LO && p.p_vaddr + p.p_filesz <= LO + SZ) { fseek(f, p.p_offset, SEEK_SET); if (fread(P(p.p_vaddr), 1, p.p_filesz, f) != p.p_filesz) return 2; seg++; } }
    if (!seg) { printf("test_namefind: no tables\n"); return 2; }
    fclose(f);
    long bad = 0, found = 0, none = 0, inplace = 0; const long N = argc > 2 ? atol(argv[2]) : 20000;
    for (long c = 0; c < N; c++) {
        const u32 n = rnd() % 12, S = DATA, E = DATA + 0x100, K = DATA + 0x1000; char *key = (char *)P(K); u32 np = K + 0x100;
        *(u32 *)P(S + 0x1C) = c % 50 == 49 ? (u32)-1 : n; *(u32 *)P(S + 0x20) = E;
        const int kind = rnd() % 8; name(key, kind == 0, 1);
        for (u32 i = 0; i < n; i++, np += 0x100) {
            char *d = (char *)P(np); *(u32 *)P(E + i * 0x2C + 8) = np;
            if (rnd() % 3) name(d, 0, 0);
            else { strcpy(d, key); const u32 l = strlen(d), k = rnd() % 5;                      /* the name itself, or nearly */
                if (k == 1 && l) d[rnd() % l] ^= 0x20; else if (k == 2 && l) d[l - 1] = 0; else if (k == 3) strcat(d, "a"); else if (k == 4 && l) d[rnd() % l] = (char)(rnd() % 12 ? 'a' + rnd() % 26 : 0x80 + rnd() % 128); }
        }
        hp = HEAP; h_sp = 0; const u32 a = func_000FE040(S, K, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        hp = HEAP; h_sp = 0; real = 0; const u32 b = __wrap_func_000FE040(S, K, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if ((int)a >= 0) found++; else none++;
        inplace += !real;
        if (a != b && bad++ < 8) printf("case %ld '%s' of %u: original %d, native %d\n", c, key, n, (int)a, (int)b);
    }
    printf("test_namefind: %ld cases, %ld found, %ld not, %ld answered in place; %ld wrong\n", N, found, none, inplace, bad);
    return bad || inplace < N / 3 || found < N / 8;
}
