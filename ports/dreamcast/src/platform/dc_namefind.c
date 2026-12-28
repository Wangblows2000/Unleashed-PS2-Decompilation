/* func_000FE040 (set, name): the index of an animation (of any entry of a resource's list) by its name, -1: none; decomp src/gameplay/t83_func_000FE040.cpp.
 * The game makes a regular expression of the name (its * and ? are wildcards) and for every entry a std::string in small letters, which it matches: some
 * 1 ms a call with 34 entries, and whatever spawns an enemy, a boss, Chip or a gimmick calls it once an animation (late EGB by day: 1.4 ms an update).
 * A name of letters, digits, _ - . and blanks matches what is the same name but for capital letters: compared in place.  Others go to the original.
 * Host test tests/asm_c/test_namefind.sh: against the translated original with its regular expressions. */
#include <stdint.h>
#define NF_W(a) (*(const uint32_t *)(uintptr_t)(a))
#define NF_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define NF_MAX 64u
uint32_t __real_func_000FE040(NF_ARGS);
/* the plain name in small letters; 0: not one, or too long */
static uint32_t nf_plain(uint8_t *const b, const uint8_t *s) {
    for (uint32_t n = 0; n < NF_MAX; n++) {
        uint32_t c = s[n];
        if (!c) { b[n] = 0; return n; }
        if (c - 'A' < 26u) c |= 0x20;
        else if (!((c - 'a' < 26u) | (c - '0' < 10u) | (c == '_') | (c == '-') | (c == '.') | (c == ' '))) return 0;
        b[n] = (uint8_t)c;
    }
    return 0;
}
uint32_t __wrap_func_000FE040(NF_ARGS) {
    uint8_t b[NF_MAX];
    if (a1 && nf_plain(b, (const uint8_t *)(uintptr_t)a1)) {
        const int32_t n = (int32_t)NF_W(a0 + 0x1C);
        uint32_t e = NF_W(a0 + 0x20) + 8;                        /* entries of 0x2C bytes, the name at + 8 */
        for (int32_t i = 0; ; i++, e += 0x2C) {
            if (i >= n) return 0xFFFFFFFFu;
            const uint8_t *q = (const uint8_t *)(uintptr_t)NF_W(e), *p = b;
            if (!q) break;
            uint32_t c;
            for (;; p++) {
                c = *q++;
                if (c - 'A' < 26u) c |= 0x20;
                if (c != *p) break;
                if (!c) return (uint32_t)i;
            }
            if (c & 0x80) break;                                  /* (what the game's tables make of it: its business) */
        }
    }
    return __real_func_000FE040(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
