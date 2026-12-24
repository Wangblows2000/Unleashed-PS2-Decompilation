/* Native, exact replacements of the GS / VIF packet builder leaves (ld --wrap, Makefile GAME_WRAPS) that every draw set-up
 * calls: the same memory writes as the translation, helpers folded in, the packet close 0x537B60 called directly
 * (dc_gamefast.c). Host test tests/asm_c/test_gspacket.sh. EE lq / sq: whole qword read, then written, address & ~15.
 *
 * Builder context g (current one: 0x873F48): u16 g+4 = channel; channel block c = g + 64 * channel: +0x24 DMA tag write
 *   pointer, +0x2C data write pointer, +0x30 start of the open packet, +0x3C tag count, +0x44 open, +0x48 pending VIFcode.
 * func_00537960 (g, kind): opens a packet, returns its data pointer (uncached accelerated alias 0x3xxxxxxx); func_005371A0
 *   (kind) for the current context; func_005371B0 (end): closes it.
 * func_00538210 (s): appends the GIF packet at s ((s[0] & 0x7FFF) + 1 qwords).
 * func_00537D40 (g, vu address, s, n): STCYCL + UNPACK V4-32 of n qwords; func_00536B00 (m): a matrix to VU address 0x1FC.
 * func_005380D0 (i): GIF A+D packet of the registers marked in shadow set i (22 entries, marks cleared).
 * func_00536110 (id): DMA call tag of the VU program with this id (tables from 0x76BC80), 0x537CF0 folded in.
 * func_00537210 (a), func_00537220 (a, qwc, fl), func_00536980 (vu address, a, qwc): next / ref tags. */
#include <stdint.h>

#define GP_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define GP_H(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define GP_CTX  GP_W(0x00873F48u)
#define GP_INLINE static inline __attribute__((always_inline))
uint32_t __wrap_func_00537B60(uint32_t g, uint32_t end);

GP_INLINE uint32_t gp_chan(uint32_t g) { return g + ((uint32_t)GP_H(g + 4) << 6); }
GP_INLINE uint32_t gp_open(uint32_t g, uint32_t kind) {
    const uint32_t c = gp_chan(g), v = GP_W(c + 0x2C);
    GP_W(c + 0x30) = v;
    GP_W(g + 0x10) = kind;
    GP_W(c + 0x44) = 1;
    return (v & 0x0FFFFFFFu) | 0x30000000u;
}
/* a cache line of the packet buffer that is written whole next: taken without reading it from memory (packets start on 64 bytes) */
GP_INLINE void gp_line(volatile uint32_t *q) {
#ifdef __sh__
    register uint32_t r0 __asm__("r0") = 0;
    __asm__ __volatile__("movca.l r0,@%1" : : "z"(r0), "r"(q) : "memory");
#else   /* host test: the rest of an allocated line is undefined */
    q[0] = 0; for (int i = 1; i < 8; i++) q[i] = 0xDEADBEEFu;
#endif
}
GP_INLINE void gp_copy(uint32_t d, uint32_t s, uint32_t n) {   /* n qwords, n == 0 as the original's loop: 2^32 */
    volatile uint32_t *q = (volatile uint32_t *)(uintptr_t)(d & ~15u);
    const volatile uint32_t *p = (const volatile uint32_t *)(uintptr_t)(s & ~15u);
    do {
        const uint32_t a = p[0], b = p[1], c = p[2], e = p[3];
        if (!((uintptr_t)q & 31) && n > 1) gp_line(q);
        q[0] = a; q[1] = b; q[2] = c; q[3] = e;
        p += 4; q += 4;
    } while (--n);
}
/* the tag at the channel's tag pointer: ID / QWC word, address, two VIFcodes */
GP_INLINE void gp_tag(uint32_t c, uint32_t id, uint32_t qwc, uint32_t adr, uint32_t v0, uint32_t v1) {
    const uint32_t t = GP_W(c + 0x24);
    __builtin_prefetch((const void *)(uintptr_t)(t + 32));
    GP_W(t) = id << 16 | (qwc & 0xFFFF);
    GP_W(t + 4) = adr; GP_W(t + 8) = v0; GP_W(t + 0xC) = v1;
}
GP_INLINE void gp_next(uint32_t c) {
    GP_W(c + 0x24) = GP_W(c + 0x24) + 16;
    GP_W(c + 0x3C) = GP_W(c + 0x3C) + 1;
}

uint32_t __wrap_func_00537960(uint32_t g, uint32_t kind) { return gp_open(g, kind); }
uint32_t __wrap_func_005371A0(uint32_t kind) { return gp_open(GP_CTX, kind); }
uint32_t __wrap_func_005371B0(uint32_t end) { return __wrap_func_00537B60(GP_CTX, end); }

uint32_t __wrap_func_00538210(uint32_t s) {
    const uint32_t n = (GP_W(s) & 0x7FFF) + 1, d = gp_open(GP_CTX, 0);
    gp_copy(d, s, n);
    return __wrap_func_00537B60(GP_CTX, d + 16 * n);
}

uint32_t __wrap_func_00537D40(uint32_t g, uint32_t adr, uint32_t s, uint32_t n) {
    const uint32_t d = gp_open(g, 1), q = d & ~15u;
    if (!(d & 31) && n) gp_line((volatile uint32_t *)(uintptr_t)d);
    GP_W(q) = 0; GP_W(q + 4) = 0; GP_W(q + 8) = 0; GP_W(q + 0xC) = 0;
    GP_W(d) = 0x01000404u;
    GP_W(d + 0xC) = adr | (n << 16) | 0x6C000000u;
    GP_W(g + 0x14) = d + 16;
    gp_copy(d + 16, s, n);
    return __wrap_func_00537B60(g, d + 16 + 16 * n);
}
uint32_t __wrap_func_00536B00(uint32_t m) { return __wrap_func_00537D40(GP_CTX, 0x1FC, m, 4); }

uint32_t __wrap_func_005380D0(uint32_t i) {
    uint32_t s = 0x008A4350u + (i & 0xFF) * 0x160u, n = 0;
    const uint32_t d = gp_open(GP_CTX, 0), e = s + 0x160;
    uint32_t o = d + 16;
    do {
        const uint32_t r0 = GP_W(s + 8), r1 = GP_W(s + 12);
        if (r0 | r1) {
            const uint32_t v0 = GP_W(s), v1 = GP_W(s + 4);
            GP_W(o) = v0; GP_W(o + 4) = v1;
            GP_W(o + 8) = r0; GP_W(o + 12) = r1;
            GP_W(s + 8) = 0; GP_W(s + 12) = 0;
            o += 16; n++;
        }
        s += 16;
    } while (s != e);
    if (n) { GP_W(d) = n | 0x8000u; GP_W(d + 4) = 0x10000000u; GP_W(d + 8) = 0xE; GP_W(d + 12) = 0; }
    else o = d;
    return __wrap_func_00537B60(GP_CTX, o);
}

uint32_t __wrap_func_00536110(uint32_t id) {
    const uint32_t hi = id & 0x100000u, one = (id & 0xF000u) == 0x1000u;
    uint32_t t;
    if (id & 0x80000000u) t = hi ? 0x0076C0E0u : 0x0076BF80u;
    else switch (id & 0xF0000u) {
    default:       t = one ? 0x0076BD80u : hi ? 0x0076C240u : 0x0076BC80u; break;
    case 0x10000u: t = hi ? 0x0076C340u : 0x0076BE80u; break;
    case 0x40000u: t = one ? 0x0076C4C0u : hi ? 0x0076C480u : 0x0076C440u; break;
    case 0x50000u: t = hi ? 0x0076C540u : 0x0076C500u; break;
    }
    const uint32_t p = GP_W(t + 4 * (id & 0xFFF)), c = gp_chan(GP_CTX);
    gp_tag(c, 0x3000, GP_H(p), p + 16, 0x11000000u, 0);
    gp_next(c);
    return 0;
}

uint32_t __wrap_func_00537210(uint32_t a) {
    const uint32_t c = gp_chan(GP_CTX);
    gp_tag(c, 0x5000, 0, a, GP_W(c + 0x48), 0);
    GP_W(c + 0x48) = 0;
    gp_next(c);
    return 0;
}
uint32_t __wrap_func_00537220(uint32_t a, uint32_t qwc, uint32_t fl) {
    const uint32_t c = gp_chan(GP_CTX);
    gp_tag(c, 0x3000, qwc, a, GP_W(c + 0x48), fl & 1 ? 0 : qwc | 0x51000000u);
    gp_next(c);
    GP_W(c + 0x48) = 0x11000000u;
    return 0;
}
uint32_t __wrap_func_00536980(uint32_t adr, uint32_t a, uint32_t qwc) {
    const uint32_t c = gp_chan(GP_CTX);
    gp_tag(c, 0x3000, qwc, a, 0x11000000u, adr | (qwc << 16) | 0x6C000000u);
    GP_W(c + 0x48) = 0;
    gp_next(c);
    return 0;
}

/* ---- Werehog radar: scissor to its window ----
 * func_004E5E40 (ClassRadarMap's draw) calls in order the ring, func_004E4930 (only call), the streets, the icons. func_004E4930 first draws
 * the window mask: ten quads of alpha 0, test ALWAYS, depth written, over the whole screen but for the window, so that all radar parts
 * that follow (GEQUAL, behind it) show in the window only. On the PVR that is a whole screen of shaded translucent pixels (3 ms) in every
 * picture with the radar (battles; a night stage hides it between them). The same cut as a GS scissor (a PVR user clip, tiles rounded outward: the mask still does the exact edge) from the mask to
 * the end of the radar: mask and parts reach the window's tiles only; the picture is the same, nothing after the radar reads the mask's
 * depth outside of it. Window (func_00222AB0: wide view): centre (75.1, -45) or (102.5, -49.2), half size 15.96, in GS pixels
 * 256 + kx * x, 224 - 2.98667 * y with kx 2.56 or 1.92; two pixels of margin. The full scissor is the game's only other one: the draw
 * environments' of the size at 0x8159BA. A register packet as func_005371C0 writes it. */
extern uint32_t func_00222AB0(uint32_t);
extern uint32_t __real_func_004E4930(uint32_t, uint32_t, uint32_t);
extern uint32_t __real_func_004E5E40(uint32_t);
static uint8_t radar_cut;
static void gp_scissor(uint32_t x0, uint32_t x1, uint32_t y0, uint32_t y1) {
    const uint32_t d = gp_open(GP_CTX, 0);
    GP_W(d) = 0x8001; GP_W(d + 4) = 0x10000000u; GP_W(d + 8) = 0xE; GP_W(d + 12) = 0;
    GP_W(d + 16) = x0 | x1 << 16; GP_W(d + 20) = y0 | y1 << 16; GP_W(d + 24) = 0x40; GP_W(d + 28) = 0;
    __wrap_func_00537B60(GP_CTX, d + 32);
}
uint32_t __wrap_func_004E4930(uint32_t self, uint32_t mtx, uint32_t model) {
    if (func_00222AB0(GP_W(0x00873080u)) & 0xFF) gp_scissor(420, 486, 321, 421);
    else gp_scissor(405, 491, 308, 408);
    radar_cut = 1;
    return __real_func_004E4930(self, mtx, model);
}
uint32_t __wrap_func_004E5E40(uint32_t self) {
    const uint32_t r = __real_func_004E5E40(self);
    if (radar_cut) { radar_cut = 0; gp_scissor(0, GP_H(0x008159BAu) - 1u, 0, GP_H(0x008159BCu) - 1u); }
    return r;
}
