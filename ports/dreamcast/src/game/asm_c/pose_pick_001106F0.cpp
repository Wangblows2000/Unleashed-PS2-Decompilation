/* func_001106F0 (s, b, out): the 32 words at s + 0x8C4 (position, up to 3 entries of 36 bytes, their count) to out, single entries replaced
 * by the ones the search 0x363200 selects (record at s + 0xA0: a signed index per entry, one for the position). func_003631C0 (clears the
 * search's hit list) and func_00363190 are inside. Test: tests/ee_ref/run.sh calls 001106F0 -- 003631C0 00363190. */
#include <stdint.h>
typedef uint32_t u32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define SB(a) ((int32_t)*(int8_t *)(uintptr_t)(a))
extern "C" u32 func_00363200(u32 p, u32 b, u32 r);
static inline __attribute__((always_inline)) void words(u32 d, u32 s, int n) { do { W(d) = W(s); d += 4; s += 4; } while (--n); }
static u32 rest(u32 s, u32 out, u32 r) { __builtin_prefetch((void *)(uintptr_t)(s + 0x8C4 + 32)); words(out, s + 0x8C4, 32); return r; }
extern "C" u32 func_001106F0(u32 s, u32 b, u32 out) {   /* argmask: 3 0 0 - */
    if (!W(s + 0xEC)) return rest(s, out, 0);
    const u32 p = s + 0x870;
    if (W(p)) {
        u32 h = W(p + 28);
        for (int32_t n = (int32_t)W(W(p + 4) + 8); n > 0; n--, h += 8) W(h) = 0;
    }
    W(s + 0xA0) = 0;
    const u32 hit = W(p) ? func_00363200(p, b, s + 0x8AC) : 0, q = W(s + 0xA0);
    if (!hit || !q) return rest(s, out, q);
    W(out + 124) = W(s + 0x940);
    u32 o = 0;
    for (int32_t i = 0; i < (int32_t)W(out + 124); i++, o += 36) {
        const int32_t k = SB(q + 8 + i);
        words(out + 16 + o, k != -1 ? W(s + 0x488) + 36u * (u32)k : s + 0x8D4 + o, 9);
    }
    const int32_t k = SB(W(s + 0xA0) + 15);
    words(out, k != -1 ? W(s + 0x488) + 36u * (u32)k + 4 : s + 0x8C4, 4);
    return W(s + 0xA0);
}
