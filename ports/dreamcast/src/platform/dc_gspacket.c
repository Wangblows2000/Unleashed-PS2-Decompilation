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
 * func_00537210 (a), func_00537220 (a, qwc, fl), func_00536980 (vu address, a, qwc): next / ref tags.
 * A packet whose length is known from the start is written and closed in one step (gp_shut): the close's sums are short when the packet starts
 * on 64 bytes, as all do that follow another one. Else, and for packets others fill, func_00537960 .. 0x537B60.
 * With their packet in place of the call: func_00536960 (vu address, s, n), 0x536390 / 3A0 / 410 (s), 0x536420 (i), 0x536460 (f), 0x536940, 0x536A10 (s),
 *   0x536CE0 = func_00537D40 of the current context; func_005363C0 / 3D0 (s) = func_00536980; func_00536A60 (kind, m); func_00537EA0 (g),
 *   0x5371F0: MSCAL 0; func_00523B80: STMASK 0; func_00527CE0 (r, g, b): FOGCOL.
 * func_00523060 / 0x52CF60 (a): the program call if the key 0x89C934 with the mesh's bits is not the last one (0x89C954), MSCAL 0, the mesh's packet. */
#include <stdint.h>
#include "dc_nnmesh.h"                    /* dc_nnmesh_is */
#include "dc_gspacket.h"
#include "dc_quad.h"
#include <stddef.h>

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

/* ---- constants VU1 has already ----
 * 60-70 % of the constants a draw sends (materials, matrices, fog, light, PRMODE and Z word) are the words sent last to the same VU1 address: such a packet is left out.
 * dc_gp_at: the channel's tag pointer up to which this file knows every tag behind the constants in gp_vu.  Who adds a tag that leaves them alone moves it along (gp_seen);
 * whatever adds one without saying so (a packet the game fills by itself, another context or buffer, a new chain) leaves it behind, and all are unknown again.
 * The kick of a chain clears it too (dc_ps2hw.c), so only packets of the same chain count.
 * Leave the constants alone: GIF data, a program's upload, MSCAL / MSCNT of any program (docs/VU1.md "Constants sent once"), and native mesh packets, which hold vertices for
 * the double buffer only and leave STCYCL 4/4, as the constants' own packets do; a mesh still in VIF codes does not count.  0x3F0-0x3F7 (environment map) is not kept: programs write there.
 * Test builds (statistics on) send the packet with GP_SAME in its first NOP: dc_vu1.c compares it with VU1 memory. */
__attribute__((weak)) uint32_t dc_gp_at;
static struct { uint32_t ok, prog, w[9][16] __attribute__((aligned(8))), in[32]; } gp_vu __attribute__((aligned(32)));   /* ok: bit = slot, 9: the last product's inputs (in: b, a); w: gp_same's 8-byte moves (another address is an address error on the console, not in the emulator) */
enum { GP_MTX = 3, GP_IN = 1 << 9, GP_PROG = 1 << 10, GP_MASK0 = 1 << 11 };
GP_INLINE void gp_seen(uint32_t t, uint32_t n) { if (dc_gp_at == t) dc_gp_at = t + n; }        /* n bytes of harmless tags at t */
GP_INLINE void gp_gs_off(void);
GP_INLINE void gp_late(void);
GP_INLINE void gp_known(uint32_t t) { if (dc_gp_at != t) { dc_gp_at = t; gp_vu.ok = 0; gp_gs_off(); } }   /* (gp_gs_off: gp_run ends, too) */
GP_INLINE int gp_slot(uint32_t adr, uint32_t n) {
    if (n == 4) {
        if (adr - 0x1F0u < 16 && !(adr & 3) && adr != 0x1F8) return (int)(adr >> 2 & 3);          /* 0, 1, 3 */
        return adr == 0x3F8 ? 5 : adr == 0x3FC ? 6 : -1;
    }
    if (n == 2) return adr == 0x1F8 ? 2 : adr == 0x1FA ? 4 : adr == 0x2DA ? 8 : -1;
    return n == 3 && adr == 0xDA ? 7 : -1;
}
/* n qwords to adr that no slot stands for: may they stay? (another cut of the same addresses: no) */
GP_INLINE void gp_other(uint32_t adr, uint32_t n) {
    if (!((adr >= 0xDD && adr + n <= 0x1F0) || (adr >= 0x3F0 && adr + n <= 0x3F8))) gp_vu.ok = 0;
}
/* 1: slot k has the n qwords at s; else it has them now, for the packet that follows */
static __attribute__((noinline)) uint32_t gp_same(uint32_t k, uint32_t s, uint32_t n) {
    uint32_t *q = gp_vu.w[k], j = n;
    _Static_assert(!(offsetof(__typeof__(gp_vu), w) & 7), "gp_same: fmov pairs");
    const uint32_t bit = 1u << k;
    if (gp_vu.ok & bit) {
        uint32_t x = 0;
        do {
            __builtin_prefetch(q + 8);                            /* (both lie in more than one line, and nearly all are the same to the end) */
            const uint32_t c = GP_W(s), d = GP_W(s + 4), e = GP_W(s + 8), f = GP_W(s + 12);
            x = (q[0] ^ c) | (q[1] ^ d) | (q[2] ^ e) | (q[3] ^ f);
            q += 4; s += 16;
        } while (!x && --j);
        if (!x) return 1;
        q -= 4; s -= 16;   /* those before it are there */
    }
    if (k == GP_MTX) gp_vu.ok &= ~(uint32_t)GP_IN;
    gp_vu.ok |= bit;
#ifdef __sh__
    __asm__ __volatile__(
        "fschg\n"
        "1: fmov @%0+,dr0\n   add #16,%1\n   fmov @%0+,dr2\n   dt %2\n   fmov dr2,@-%1\n   fmov dr0,@-%1\n   bf.s 1b\n   add #16,%1\n"
        "fschg" : "+r"(s), "+r"(q), "+r"(j) : : "fr0", "fr1", "fr2", "fr3", "t", "memory");
#else
    do {
        const uint32_t c = GP_W(s), d = GP_W(s + 4), e = GP_W(s + 8), f = GP_W(s + 12);
        q[0] = c; q[1] = d; q[2] = e; q[3] = f;
        q += 4; s += 16;
    } while (--j);
#endif
    return 0;
}

/* The packet of n qwords that starts at v (on 64 bytes) and is already written: open and close. kind as func_00537960. */
#define GP_FAST(v) __builtin_expect(!((v) & 0xF000003Fu), 1)
uint32_t func_00537AE0(uint32_t, uint32_t, uint32_t);
GP_INLINE uint32_t gp_close(uint32_t g, uint32_t c, uint32_t v, uint32_t n, uint32_t kind, uint32_t code) {   /* code: the tag's second one, for VU1's packets; kind 0: gp_late first */
    const uint32_t t = GP_W(c + 0x24), sz = (n * 16 + 63) & ~63u;
    __builtin_prefetch((const void *)(uintptr_t)(t + 32));
    GP_W(t) = 0x30000000u | n; GP_W(t + 4) = v; GP_W(t + 8) = GP_W(c + 0x48);
    if (kind & 1) GP_W(t + 0xC) = code;
    else { GP_W(t + 0xC) = n | 0x51000000u; GP_W(c + 0x48) = 0; }
    GP_W(c + 0x24) = t + 16;
    gp_seen(t, 16);
    GP_W(c + 0x2C) = v + sz; GP_W(c + 0x30) = v;
    GP_W(c + 0x3C) = GP_W(c + 0x3C) + 1;
    const uint32_t tot = GP_W(c + 0x40) + sz;
    GP_W(c + 0x40) = tot; GP_W(c + 0x44) = 1; GP_W(g + 0x10) = kind;
    if (__builtin_expect(GP_W(g) & 0x80, 0)) return func_00537AE0(g, tot, sz);
    return 0;
}
static __attribute__((noinline)) uint32_t gp_shut(uint32_t g, uint32_t c, uint32_t v, uint32_t nk) {   /* nk = n | kind << 20 */
    return gp_close(g, c, v, nk & 0xFFFFF, nk >> 20, 0);
}
#ifndef GP_NO_REC
/* n qwords for VU address adr, already at v: GP_CONST_CODE */
static __attribute__((noinline)) uint32_t gp_const(uint32_t g, uint32_t c, uint32_t v, uint32_t code) {
    return gp_close(g, c, v, code >> 16 & 0xFF, 1, code);
}
#endif
/* ---- GS registers: only what changes goes into the chain, and that in a tag ----
 * A material sends 6-8 registers in a GIF packet and mostly changes one, TEX0; fog, TEST, PRMODECONT mostly none. gp_gs keeps the value each register was
 * sent last in this chain. A packet of registers (0x538210 and the one-register functions) is taken apart: a value sent already is left out, a new one goes
 * as a record in its DMA tag, without a packet. More than GP_RECS new ones, or a register that is not kept: the packet, as before.
 * Which tags leave the GS registers alone is known as for the VU1 constants above (dc_gp_at); a GIF packet of unknown registers says gp_gs_off, so does a
 * packet the game closes by itself unless it is one tag of vertices (dc_gamefast.c). VU1 sends PRMODE itself (0x1F8): not kept, always sent.
 * Dragon Road (two RAM dumps): of 171 packets of three registers and more 28 send nothing, 126 one to four records, 17 stay; of 279 smaller ones 233 nothing.
 * Forms (ref; word 2 = the pending VIFcode; codes 0x08-0x0A do not exist on the PS2; dc_ps2hw.c's walk gives them to gs_pvr.c in their place in the chain):
 *   {QWC 0, value 0-31, -, 0x08 << 24 | value 32-39 << 16 | pair << 8 | register}: pair: the next register too
 *   {QWC register << 8 | value 56-63, value 0-31, -, 0x09 << 24 | value 32-55}
 *   cnt {QWC n, 0, -, GP_REGS_CODE << 24 | places}, n qwords of values: two registers and more that change together
 *   {QWC 0, sum, -, 0x0A << 24 | kept registers}: test builds (statistics on), at packets that left something out: gs_pvr.c compares its registers.
 * The data pointer stays, the tag count goes on. Every chain of these builders goes to VIF1 with TTE (0x5376A0). ---- */
#ifndef GP_NO_REC   /* (host tests: the packets in full) */
/* A new value is not sent at once: it waits for the next tag that draws.  The game sets TEST, ZBUF and PRMODECONT to their defaults behind every mesh and back for the
 * next one: such a value goes again when the old one comes back, and none of the two is written, walked or set.
 * Everything that draws says gp_late before its tag: GIF data (0x538210), a mesh or another reference (gp_ref), a program start (gp_call), the packets the game closes
 * (0x537B60, dc_gamefast.c) and the end of the chain (0x537650).  Constants, program and texture uploads do not look at these registers. */
dc_gp_gs_t dc_gp_gs __attribute__((aligned(32))) = { 0, { { 0 } }, GP_REG_AT };
#define gp_gs dc_gp_gs
uint32_t dc_gp_late;                                              /* bit = place: waits */
static struct { uint32_t sent, c, was[GP_REGS + 1][2]; } gp_l;   /* sent: was = the value the chain has; c: the channel they wait for */
static const uint8_t gp_reg_of[GP_REGS + 1] = { 0x06, 0x08, 0x14, 0x3B, 0x42, 0x47, 0x4E, 0x3D, 0x1A, 0x48, 0x4F, 0x07, 0x09, 0x15, 0x43, 0x18, 0x19, 0x40, 0x41, 0x4C, 0x4D, 0x1B };
static const uint8_t gp_pair[GP_REGS + 1] = { 11, 12, 13, 0, 14, 9, 10, [15] = 16, [17] = 18, [19] = 20 };   /* place of the same register of the second context, always a later one */
static struct { uint32_t at, tag, end, n; } gp_run;                /* the last such tag; at: the chain's end behind it (0: none in this chain) */
GP_INLINE void gp_gs_off(void) { gp_gs.ok = 0; gp_l.sent = 0; gp_run.at = 0; }
GP_INLINE void gp_late(void) { if (dc_gp_late) dc_gp_flush_now(); }
__attribute__((noinline)) void dc_gp_flush_now(void) {
    const uint32_t c = gp_l.c, t0 = GP_W(c + 0x24);
    uint32_t t = t0, p = dc_gp_late, k = 0;
    for (uint32_t q = p; !(q & 1); q >>= 1) k++;
    const uint32_t r = gp_reg_of[k], lo = gp_gs.v[k][0], hi = gp_gs.v[k][1], k2 = gp_pair[k], more = p & (p - 1);
    const uint32_t two = (more != 0) & (more == 1u << k2) & (gp_gs.v[k2][0] == lo) & (gp_gs.v[k2][1] == hi) & (hi <= 0xFF);   /* both contexts in one (place 0 is no pair's second) */
    GP_W(t + 8) = 0;                                              /* (a waiting VIFcode stays with the tag that draws) */
    if (more && !two) {
        uint32_t d = t + 16;
        GP_W(t + 4) = 0; GP_W(t + 0xC) = GP_REGS_CODE << 24 | p;
        const uint32_t *w = gp_gs.v[k];
        for (uint32_t q = p >> k;; ) {                            /* 2-4 of 21 places wait: a shift by one a place left out */
            GP_W(d) = w[0]; GP_W(d + 4) = w[1]; d += 8;
            if (!(q >>= 1)) break;
            for (w += 2; !(q & 1); q >>= 1) w += 2;
        }
        if (d & 8) { GP_W(d) = 0; GP_W(d + 4) = 0; d += 8; }
        GP_W(t) = 0x10000000u | (d - t - 16) >> 4;
        t = d;
    } else {
        GP_W(t + 4) = lo;
        if (hi <= 0xFF) { GP_W(t) = 0x30000000u; GP_W(t + 0xC) = 0x08000000u | hi << 16 | two << 8 | r; }
        else { GP_W(t) = 0x30000000u | r << 8 | hi >> 24; GP_W(t + 0xC) = 0x09000000u | (hi & 0xFFFFFFu); }
        t += 16;
    }
    gp_gs.ok |= dc_gp_late; dc_gp_late = 0;                       /* (forgotten since: the chain has them now) */
    gp_gs.ok &= ~(1u << GP_REGS);                                 /* PRMODE: VU1 sends it too */
#ifndef DC_NOSTATS
    {   uint32_t x = 0;
        for (uint32_t i = 0; i < GP_REGS; i++) if (gp_gs.ok >> i & 1) x = GP_SUM(x, gp_gs.v[i][0], gp_gs.v[i][1]);
        GP_W(t) = 0x30000000u; GP_W(t + 4) = x; GP_W(t + 8) = 0; GP_W(t + 0xC) = 0x0A000000u | gp_gs.ok;
        t += 16;
    }
#endif
    gp_seen(t0, t - t0);
    GP_W(c + 0x24) = t; GP_W(c + 0x3C) = GP_W(c + 0x3C) + ((t - t0) >> 4);
    GP_W(c + 0x44) = 1;
    if (__builtin_expect(c != gp_chan(GP_CTX), 0)) gp_gs_off();    /* the channel changed since: another chain, nothing is known of it */
    __builtin_prefetch((const void *)(uintptr_t)(t + 32));
}
/* ---- a mesh that differs from the one before it in its texture alone: an entry of a GP_MESHES_CODE tag ----
 * The registers that wait and the mesh, in one; the next one goes into the same tag while nothing else has been added to the chain. */
static __attribute__((noinline)) uint32_t gp_mesh_add(uint32_t c, uint32_t a) {
    const uint32_t t0 = GP_W(c + 0x24);
    uint32_t p = dc_gp_late, d = gp_run.end, n = gp_run.n + 1;
    if (gp_run.at != t0) {
        gp_run.tag = t0; d = t0 + 16; n = 1;
        GP_W(t0 + 4) = 0; GP_W(t0 + 8) = GP_W(c + 0x48);
    }
    __builtin_prefetch((const void *)(uintptr_t)(d + 32));
    dc_gp_late = 0;
    gp_gs.ok = (gp_gs.ok | p) & ~(1u << GP_REGS);                 /* (as dc_gp_flush_now) */
#ifndef DC_NOSTATS
    GP_W(d) = p | 0x80000000u;
#else
    GP_W(d) = p;
#endif
    GP_W(d + 4) = a; d += 8;
    for (const uint32_t *w = gp_gs.v[0]; p; p >>= 1, w += 2) if (p & 1) { GP_W(d) = w[0]; GP_W(d + 4) = w[1]; d += 8; }
#ifndef DC_NOSTATS
    {   uint32_t x = 0;
        for (uint32_t i = 0; i < GP_REGS; i++) if (gp_gs.ok >> i & 1) x = GP_SUM(x, gp_gs.v[i][0], gp_gs.v[i][1]);
        GP_W(d) = gp_gs.ok; GP_W(d + 4) = x; d += 8;
    }
#endif
    gp_run.end = d; gp_run.n = n;
    if (d & 8) { GP_W(d) = 0; GP_W(d + 4) = 0; d += 8; }
    GP_W(gp_run.tag) = 0x10000000u | (d - gp_run.tag - 16) >> 4;
    GP_W(gp_run.tag + 0xC) = GP_MESHES_CODE << 24 | n;
    dc_gp_at = gp_run.at = d;
    GP_W(c + 0x24) = d; GP_W(c + 0x3C) = GP_W(c + 0x3C) + ((d - t0) >> 4);
    GP_W(c + 0x48) = 0x11000000u;
    return 0;
}
/* a value other than the last one given */
__attribute__((noinline)) void dc_gp_new(uint32_t what, uint32_t lo, uint32_t hi) {
    const uint32_t c = gp_chan(GP_CTX), k = what >> 8, b = 1u << k;
    uint32_t *const w = gp_gs.v[k], *const o = gp_l.was[k];
    if (gp_l.c != c) { gp_late(); gp_l.c = c; }
    if (!(dc_gp_late & b)) {
        dc_gp_late |= b;
        if (gp_gs.ok & b) { o[0] = w[0]; o[1] = w[1]; gp_l.sent |= b; } else gp_l.sent &= ~b;
    } else if ((gp_l.sent & b) && o[0] == lo && o[1] == hi) dc_gp_late &= ~b;
    w[0] = lo; w[1] = hi; gp_gs.ok |= b;
}
GP_INLINE void gp_start(uint32_t c) {
    gp_known(GP_W(c + 0x24));
    if (__builtin_expect(GP_W(0x0089EE10u) | GP_W(0x0089EF08u), 0)) { gp_late(); gp_gs_off(); }   /* 0x528A10 may still turn an earlier tag into a packet of registers (nothing in the game sets these) */
    const uint32_t t = GP_W(c + 0x24), v = GP_W(c + 0x48);
    if (__builtin_expect(v != 0 && v != 0x11000000u, 0)) {                                  /* a waiting code other than FLUSH: now, once */
        GP_W(t) = 0x30000000u; GP_W(t + 4) = 0; GP_W(t + 8) = v; GP_W(t + 0xC) = 0;
        gp_seen(t, 16);
        GP_W(c + 0x24) = t + 16; GP_W(c + 0x3C) = GP_W(c + 0x3C) + 1; GP_W(c + 0x48) = 0;
    }
}
__attribute__((noinline)) void dc_gp_begin(void) { gp_start(gp_chan(GP_CTX)); }
/* the n registers at p {value, register, -}: 1: done, nothing is left to send; 0: the caller sends them all */
static __attribute__((noinline)) uint32_t gp_regs(uint32_t g, uint32_t p, uint32_t n) {
    gp_start(gp_chan(g));
    uint32_t all = 0;
    for (; n; n--, p += 16) {
        const uint32_t r = GP_W(p + 8) & 0xFF, lo = GP_W(p), hi = GP_W(p + 4), a = r < 0x50 ? r == 0x1B ? GP_REGS + 1 : gp_gs.at[r] : 0;
        if (a) {
            if (!all) dc_gp_put(a - 1, r, lo, hi);
            else if (a <= GP_REGS) { gp_gs.v[a - 1][0] = lo; gp_gs.v[a - 1][1] = hi; gp_gs.ok |= 1u << (a - 1); }   /* (the packet sends it) */
        } else if (r != 0x3F) {                                                             /* TEXFLUSH: nothing here waits for it */
            if (!all) gp_late();                                                            /* what stands before it in the packet, and before the packet */
            all = 1;
            if (r - 0x16 < 2) gp_gs_off();                                                  /* TEX2 writes a part of TEX0 */
        }
    }
    return !all;
}
#else
GP_INLINE void gp_gs_off(void) { }
GP_INLINE void gp_late(void) { }
#endif
void dc_gp_flush(void) { gp_late(); }
void dc_gp_gs_off(void) { gp_gs_off(); }
/* n qwords (0 too) from s to the cache line at d; the source is not in the packet buffer's free part. The lines are taken without reading them
 * from memory; behind an odd last qword that leaves the rest of its line undefined: padding up to the next packet, in no tag's count. */
GP_INLINE void gp_fill(uint32_t d, uint32_t s, uint32_t n) {
    s &= ~15u;
#ifdef __sh__
    uint32_t m = n >> 1;
    n &= 1;
    __asm__ __volatile__(
        "fschg\n tst %2,%2\n bt 2f\n"
        "1: fmov @%1+,dr0\n fmov @%1+,dr2\n fmov @%1+,dr4\n dt %2\n fmov @%1+,dr6\n"
        "movca.l r0,@%0\n add #32,%0\n fmov dr6,@-%0\n fmov dr4,@-%0\n fmov dr2,@-%0\n fmov dr0,@-%0\n bf.s 1b\n add #32,%0\n"
        "2: tst %3,%3\n bt 3f\n fmov @%1+,dr0\n fmov @%1+,dr2\n movca.l r0,@%0\n add #16,%0\n fmov dr2,@-%0\n fmov dr0,@-%0\n"
        "3: fschg"
        : "+r"(d), "+r"(s), "+r"(m), "+r"(n) : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "t", "memory");
#else
    for (; n; d += 16, s += 16, n--) {
        if (!(d & 31) && n > 1) gp_line((volatile uint32_t *)(uintptr_t)d);
        for (int k = 0; k < 16; k += 4) GP_W(d + k) = GP_W(s + k);
    }
#endif
}
static __attribute__((noinline)) uint32_t gp_unpack_open(uint32_t g, uint32_t adr, uint32_t s, uint32_t n) {
    const uint32_t d = gp_open(g, 1), q = d & ~15u;
    GP_W(q) = 0; GP_W(q + 4) = 0; GP_W(q + 8) = 0; GP_W(q + 0xC) = 0;
    GP_W(d) = 0x01000404u;
    GP_W(d + 0xC) = adr | (n << 16) | 0x6C000000u;
    GP_W(g + 0x14) = d + 16;
    gp_copy(d + 16, s, n);
    return __wrap_func_00537B60(g, d + 16 + 16 * n);
}
/* STCYCL + UNPACK V4-32 of n qwords at s to VU address adr */
static __attribute__((noinline)) uint32_t gp_unpack(uint32_t g, uint32_t adr, uint32_t s, uint32_t n) {
    const uint32_t c = gp_chan(g), v = GP_W(c + 0x2C);
    if (GP_FAST(v) && n - 1 < 0x7FFF) {
        const uint32_t d = v | 0x30000000u;
        const int k = gp_slot(adr, n);
        uint32_t same = 0;
        s &= ~15u;
        gp_known(GP_W(c + 0x24));
        if (k < 0) gp_other(adr, n);
        else if (gp_same((uint32_t)k, s, n)) {
#ifdef DC_NOSTATS
            return 0;
#endif
            same = GP_SAME;
        }
#ifndef GP_NO_REC
        if (__builtin_expect((n > 255) | (adr + n > 0x400), 0)) {
            const uint32_t t = GP_W(c + 0x24), r = gp_unpack_open(g, adr, s, n);
            gp_seen(t, 16);
            return r;
        }
        GP_W(g + 0x14) = d;
        gp_fill(d, s, n);
        return gp_const(g, c, v, GP_CONST_CODE << 24 | n << 16 | adr | (same ? GP_CONST_SAME : 0));
#else
        const uint32_t x = GP_W(s), y = GP_W(s + 4), z = GP_W(s + 8), w = GP_W(s + 12);
        gp_line((volatile uint32_t *)(uintptr_t)d);
        GP_W(d) = 0x01000404u; GP_W(d + 4) = same; GP_W(d + 8) = 0; GP_W(d + 0xC) = adr | (n << 16) | 0x6C000000u;
        GP_W(d + 0x10) = x; GP_W(d + 0x14) = y; GP_W(d + 0x18) = z; GP_W(d + 0x1C) = w;
        GP_W(g + 0x14) = d + 16;
        gp_fill(d + 32, s + 16, n - 1);
        return gp_shut(g, c, v, (n + 1) | 1 << 20);
#endif
    }
    return gp_unpack_open(g, adr, s, n);
}
/* a packet of one or two qwords */
GP_INLINE uint32_t gp_words(uint32_t g, uint32_t kind, uint32_t n, uint32_t a, uint32_t b, uint32_t e, uint32_t f, uint32_t h, uint32_t i, uint32_t j, uint32_t k) {
    const uint32_t c = gp_chan(g), v = GP_W(c + 0x2C);
    if (GP_FAST(v)) {
        const uint32_t d = v | 0x30000000u;
#ifdef __sh__
        gp_line((volatile uint32_t *)(uintptr_t)d);
#endif
        GP_W(d) = a; GP_W(d + 4) = b; GP_W(d + 8) = e; GP_W(d + 12) = f;
        if (n == 2) { GP_W(d + 16) = h; GP_W(d + 20) = i; GP_W(d + 24) = j; GP_W(d + 28) = k; }
        return gp_shut(g, c, v, n | kind << 20);
    }
    const uint32_t d = gp_open(g, kind);
    GP_W(d) = a; GP_W(d + 4) = b; GP_W(d + 8) = e; GP_W(d + 12) = f;
    if (n == 2) { GP_W(d + 16) = h; GP_W(d + 20) = i; GP_W(d + 24) = j; GP_W(d + 28) = k; }
    return __wrap_func_00537B60(g, d + 16 * n);
}

uint32_t __wrap_func_00537960(uint32_t g, uint32_t kind) { return gp_open(g, kind); }
uint32_t __wrap_func_005371A0(uint32_t kind) { return gp_open(GP_CTX, kind); }
uint32_t __wrap_func_005371B0(uint32_t end) { return __wrap_func_00537B60(GP_CTX, end); }

static __attribute__((noinline)) uint32_t gp_send_open(uint32_t g, uint32_t s, uint32_t n) {
    const uint32_t d = gp_open(g, 0);
    gp_copy(d, s, n);
    return __wrap_func_00537B60(g, d + 16 * n);
}
uint32_t __wrap_func_00538210(uint32_t s) {
    const uint32_t n = (GP_W(s) & 0x7FFF) + 1, g = GP_CTX, c = gp_chan(g), v = GP_W(c + 0x2C);
#ifndef GP_NO_REC
    if (n - 2 < 15 && GP_W(s + 4) == 0x10000000u && (GP_W(s + 8) & 15) == 0xE) {       /* registers and nothing else, no PRIM */
        if (gp_regs(g, (s & ~15u) + 16, n - 1)) return 0;
    } else { gp_known(GP_W(c + 0x24)); gp_late(); gp_gs_off(); }
#endif
    if (GP_FAST(v)) {
        gp_fill(v | 0x30000000u, s, n);
        return gp_shut(g, c, v, n);
    }
    return gp_send_open(g, s, n);
}

uint32_t __wrap_func_00537D40(uint32_t g, uint32_t adr, uint32_t s, uint32_t n) { return gp_unpack(g, adr, s, n); }
uint32_t __wrap_func_00536960(uint32_t adr, uint32_t s, uint32_t n) { return gp_unpack(GP_CTX, adr, s, n); }
uint32_t __wrap_func_00536B00(uint32_t m) { return gp_unpack(GP_CTX, 0x1FC, m, 4); }
uint32_t __wrap_func_00536390(uint32_t s) { return gp_unpack(GP_CTX, 0x1F0, s, 4); }
uint32_t __wrap_func_005363A0(uint32_t s) { return gp_unpack(GP_CTX, 0x1F4, s, 4); }
/* func_00536390 / 0x5363A0 and what 0x52AF30 then does to the packet at func_005363B0: sent as it is meant.  (With a constant that is left out there is no packet: that
 * pointer is an older one's, and what VU1 has is not what the game sent.) */
void dc_gp_lit(uint32_t layer, uint32_t m) {
    static uint32_t q[16] __attribute__((aligned(32)));
    m &= ~15u;
    q[0] = q[1] = q[2] = 0; q[3] = GP_W(m + 12);
    for (uint32_t i = 0; i < 3; i++) q[4 + i] = GP_W(m + 4 * i);
    for (uint32_t i = 7; i < 16; i++) q[i] = GP_W(m + 4 * i);
    gp_unpack(GP_CTX, 0x1F0 + 4 * layer, (uint32_t)(uintptr_t)q, 4);
}
uint32_t __wrap_func_00536410(uint32_t s) { return gp_unpack(GP_CTX, 0x1F8, s, 2); }
/* func_005363E0 (state words x, y) + func_00536410 (dc_nnmat.c nm_gs): the game sends it again for every model, mostly as it is there */
void dc_gp_state(uint32_t x, uint32_t y) {
    static uint32_t q[8] __attribute__((aligned(32))) = { 0x8001u, 0x10000000u, 0xE, 0, 0, 0, 0x1B, 0 };
    q[4] = x; q[5] = y;
#ifdef DC_NOSTATS
    const uint32_t *const w = gp_vu.w[2];
    gp_known(GP_W(gp_chan(GP_CTX) + 0x24));
    if ((gp_vu.ok & 1u << 2) && !((w[4] ^ x) | (w[5] ^ y) | (w[0] ^ q[0]) | (w[1] ^ q[1]) | (w[2] ^ q[2]) | w[3] | (w[6] ^ q[6]) | w[7])) return;
#endif
    gp_unpack(GP_CTX, 0x1F8, (uint32_t)(uintptr_t)q, 2);
}
uint32_t __wrap_func_00536420(uint32_t i) {   /* the Z write state's constant into the row at 0x76BA10 */
    GP_W(0x0076BA18u) = GP_W(0x0076BA30u + 4 * (i & 0xFF));
    return gp_unpack(GP_CTX, 0x1FA, 0x0076BA10u, 2);
}
uint32_t __wrap_func_00536460(float f) {
    *(volatile float *)(uintptr_t)0x0076BA1Cu = f;
    return gp_unpack(GP_CTX, 0x1FA, 0x0076BA10u, 2);
}
uint32_t __wrap_func_00536940(void) { return gp_unpack(GP_CTX, 0x3FC, 0x008A41A0u, 4); }
uint32_t __wrap_func_00536CE0(void) { return gp_unpack(GP_CTX, 0xDA, 0x008A4300u, 3); }
uint32_t __wrap_func_00536A60(uint32_t kind, uint32_t m) {
    kind &= 0xFF;
    if (kind - 1 < 3) return gp_unpack(GP_CTX, kind == 1 ? 0x1FC : kind == 2 ? 0x3F0 : 0x3F4, m, 4);
    m &= ~15u;
    uint32_t w[16];
    for (int k = 0; k < 16; k++) w[k] = GP_W(m + 4 * k);
    for (int k = 0; k < 16; k++) GP_W(0x008A4220u + 4 * k) = w[k];
    return 0;
}
/* camera or projection product a * b straight into the packet of func_00536B00 (dc_meshcull.c) */
#include "dc_mat4.h"
static __attribute__((noinline)) uint32_t gp_in(uint32_t a, uint32_t b) {   /* the last product's inputs? else they are now (b's last row differs first) */
    const volatile uint32_t *const p = (const volatile uint32_t *)(uintptr_t)(b & ~15u), *const q = (const volatile uint32_t *)(uintptr_t)(a & ~15u);
    uint32_t *const w = gp_vu.in, y = !(gp_vu.ok & GP_IN);
    for (int i = 15; !y && i >= 0; i--) y = p[i] ^ w[i];
    for (int i = 15; !y && i >= 0; i--) y = q[i] ^ w[16 + i];
    if (!y) return 1;
    for (int i = 0; i < 16; i++) { w[i] = p[i]; w[16 + i] = q[i]; }
    gp_vu.ok = (gp_vu.ok & ~(1u << GP_MTX)) | GP_IN;
    return 0;
}
uint32_t dc_gp_mvp(uint32_t a, uint32_t b) {
    const uint32_t g = GP_CTX, c = gp_chan(g), v = GP_W(c + 0x2C), d = v | 0x30000000u;
    if (__builtin_expect(v & 0xF000003Fu, 0)) {
        const uint32_t q = gp_open(g, 1), l = q & ~15u;   /* as gp_unpack_open */
        GP_W(l) = 0; GP_W(l + 4) = 0; GP_W(l + 8) = 0; GP_W(l + 0xC) = 0;
        GP_W(q) = 0x01000404u; GP_W(q + 0xC) = 0x6C0401FCu;
        GP_W(g + 0x14) = q + 16;
        dc_mat4_x(l + 16, a, b);
        return __wrap_func_00537B60(g, q + 80);
    }
    uint32_t same = 0;
    gp_known(GP_W(c + 0x24));
    if (gp_in(a, b)) {
#ifdef DC_NOSTATS
        return 0;
#endif
        same = GP_SAME;
    }
    gp_line((volatile uint32_t *)(uintptr_t)d); gp_line((volatile uint32_t *)(uintptr_t)(d + 32));
#ifndef GP_NO_REC
    GP_W(g + 0x14) = d;
    dc_mat4_x(d, a, b);
    return gp_const(g, c, v, GP_CONST_CODE << 24 | 4 << 16 | 0x1FC | (same ? GP_CONST_SAME : 0));
#else
#ifdef __sh__   /* its second half is padding */
    gp_line((volatile uint32_t *)(uintptr_t)(d + 64));
#endif
    GP_W(d) = 0x01000404u; GP_W(d + 4) = same; GP_W(d + 8) = 0; GP_W(d + 0xC) = 0x6C0401FCu;
    GP_W(g + 0x14) = d + 16;
    dc_mat4_x(d + 16, a, b);
    return gp_shut(g, c, v, 5 | 1 << 20);
#endif
}
GP_INLINE uint32_t gp_reg(uint32_t v, uint32_t reg) {   /* a register gp_gs keeps */
#ifndef GP_NO_REC
    static uint32_t q[4] __attribute__((aligned(32)));
    q[0] = v; q[2] = reg;
    gp_regs(GP_CTX, (uint32_t)(uintptr_t)q, 1);
    return 0;
#else
    return gp_words(GP_CTX, 0, 2, 0x8001u, 0x10000000u, 0xE, 0, v, 0, reg, 0);
#endif
}
/* func_005371C0 (GS register, 0): PRMODECONT (dc_meshcull.c) */
uint32_t dc_gp_reg0(uint32_t reg) { return gp_reg(0, reg); }
/* func_00537E30 / func_005371C0 (one register) stay translated: their value is a 64-bit argument (argmask column 5) */
/* func_005381A0 (p, room, n): the tag of n registers at p; 0 if they do not fit */
uint32_t __wrap_func_005381A0(uint32_t p, uint32_t room, uint32_t n) {
    if (room < (n << 4) + 16) return 0;
    GP_W(p) = n | 0x8000u; GP_W(p + 4) = 0x10000000u | (uint32_t)((int32_t)n >> 31);
    GP_W(p + 8) = 0xE; GP_W(p + 12) = 0;
    return p;
}
/* func_00522E50 (matrices, index list, n): the matrices of a skin part to VU address 0x180 */
#define GP_QW(d, s) do { const uint32_t s_ = (s), x_ = GP_W(s_), y_ = GP_W(s_ + 4), z_ = GP_W(s_ + 8), w_ = GP_W(s_ + 12); \
    GP_W(d) = x_; GP_W((d) + 4) = y_; GP_W((d) + 8) = z_; GP_W((d) + 12) = w_; } while (0)
extern uint32_t __real_func_00522E50(uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_00522E50(uint32_t m, uint32_t l, uint32_t n) {
    const uint32_t g = GP_CTX, c = gp_chan(g), v = GP_W(c + 0x2C);
    if (!GP_FAST(v) || n - 1 >= 0x1FFF) return __real_func_00522E50(m, l, n);
    if (n > 28) gp_vu.ok = 0;                                     /* (0x180 + 4 n: into the constants) */
    uint32_t d = v | 0x30000000u, k = n, s = (m + (GP_W(l) << 6)) & ~15u;
    gp_line((volatile uint32_t *)(uintptr_t)d);
    GP_W(d) = 0x01000404u; GP_W(d + 4) = 0; GP_W(d + 8) = 0; GP_W(d + 0xC) = n << 18 | 0x6C000180u;
    GP_W(g + 0x14) = d + 16;
    GP_QW(d + 16, s);
    for (;;) {   /* a line each: rows 1 and 2; row 3 and row 0 of the next */
        d += 32; gp_line((volatile uint32_t *)(uintptr_t)d);
        GP_QW(d, s + 16); GP_QW(d + 16, s + 32);
        d += 32;
#ifndef __sh__
        if (k > 1)   /* host test: the last line's second half is the padding up to 64 bytes, free as after gp_fill */
#endif
        gp_line((volatile uint32_t *)(uintptr_t)d);
        GP_QW(d, s + 48);
        if (!--k) break;
        l += 4; s = (m + (GP_W(l) << 6)) & ~15u;
        GP_QW(d + 16, s);
    }
    return gp_shut(g, c, v, (n * 4 + 1) | 1 << 20);
}
/* func_00523300 / func_0052BAA0 (matrix): the light matrix by the game's function of the draw kind, to VU address 0x3F8 */
void *mips_resolve(uint32_t);
typedef uint32_t (*gp_fn3)(uint32_t, uint32_t, uint32_t);
/* func_00523180 (d, l, m), det: func_0052B900: the three light directions l turned into the space of m and made unit vectors, as the columns of d.  With A B C the
 * cross products of m's rows, a direction becomes (A.l, B.l, C.l), in 0x52B900 times m's determinant (a mirrored matrix: the other way round).
 * The original adds in another order and divides: the last bits differ.  Uses XMTRX (dc_mat4.h).  About 80 a picture, 550 cycles each there */
typedef float __attribute__((may_alias)) gp_f;
__attribute__((noinline)) void dc_gp_light3(uint32_t d_, uint32_t l_, uint32_t m_, uint32_t det) {
    gp_f *const d = (gp_f *)(uintptr_t)d_;
    const gp_f *l = (const gp_f *)(uintptr_t)l_, *const m = (const gp_f *)(uintptr_t)m_;
    float X[16] __attribute__((aligned(8)));                      /* columns: x of A B C, y, z, and a length's least value */
    {
        const float a0 = m[0], a1 = m[1], a2 = m[2], b0 = m[4], b1 = m[5], b2 = m[6], c0 = m[8], c1 = m[9], c2 = m[10];
        float A0 = b1 * c2 - c1 * b2, A1 = c0 * b2 - b0 * c2, A2 = b0 * c1 - c0 * b1;
        const int neg = det && !(A0 * a0 + A1 * a1 + A2 * a2 >= 0.0f);
        X[1] = c1 * a2 - a1 * c2; X[5] = c2 * a0 - a2 * c0; X[9] = a1 * c0 - c1 * a0;
        X[2] = b2 * a1 - a2 * b1; X[6] = a2 * b0 - b2 * a0; X[10] = b1 * a0 - a1 * b0;
        X[0] = A0; X[4] = A1; X[8] = A2;
        X[3] = X[7] = X[11] = X[12] = X[13] = X[14] = 0.0f; X[15] = 1.0e-15f;
        if (neg) for (int i = 0; i < 11; i++) X[i] = -X[i];
    }
#ifdef __sh__
    {
        const float *x = X;
        __asm__ __volatile__("frchg\n fmov.s @%0+,fr0\n fmov.s @%0+,fr1\n fmov.s @%0+,fr2\n fmov.s @%0+,fr3\n fmov.s @%0+,fr4\n fmov.s @%0+,fr5\n fmov.s @%0+,fr6\n fmov.s @%0+,fr7\n"
                             " fmov.s @%0+,fr8\n fmov.s @%0+,fr9\n fmov.s @%0+,fr10\n fmov.s @%0+,fr11\n fmov.s @%0+,fr12\n fmov.s @%0+,fr13\n fmov.s @%0+,fr14\n fmov.s @%0+,fr15\n frchg"
                             : "+r"(x) : "m"(X));
    }
#endif
    for (int i = 0; i < 3; i++, l += 4) {
#ifdef __sh__
        register float x __asm__("fr0") = l[0], y __asm__("fr1") = l[1], z __asm__("fr2") = l[2], w __asm__("fr3") = 1.0f;
        __asm__ __volatile__("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w));
        const float vx = x, vy = y, vz = z;
        __asm__ __volatile__("fipr fv0,fv0\n fsrra fr3" : "+f"(w) : "f"(x), "f"(y), "f"(z));
        const float q = w;
#else
        const float a = l[0], b = l[1], c = l[2], vx = X[0] * a + X[4] * b + X[8] * c, vy = X[1] * a + X[5] * b + X[9] * c, vz = X[2] * a + X[6] * b + X[10] * c;
        const float q = 1.0f / __builtin_sqrtf(vx * vx + vy * vy + vz * vz + 1.0e-30f);
#endif
        d[i] = vx * q; d[4 + i] = vy * q; d[8 + i] = vz * q; d[12 + i] = l[3];
    }
    d[3] = d[7] = d[11] = 0.0f; d[15] = 1.0f;
}
extern uint32_t func_00523180(void) __attribute__((weak)), func_0052B900(void) __attribute__((weak));   /* (weak: not in the host tests) */
static uint32_t gp_light(uint32_t fn, uint32_t m) {
    const uint32_t f = GP_W(fn), a = (uint32_t)(uintptr_t)func_00523180, b = (uint32_t)(uintptr_t)func_0052B900;
    if (__builtin_expect((a && f == a) || (b && f == b), 1)) dc_gp_light3(0x008A4160u, 0x008A41E0u, m, f == b);
    else ((gp_fn3)mips_resolve(f))(0x008A4160u, 0x008A41E0u, m);
    const uint32_t r = gp_unpack(GP_CTX, 0x3F8, 0x008A4160u, 4);
    GP_W(0x0089C698u) = 0;
    return r;
}
uint32_t __wrap_func_00523300(uint32_t m) { return gp_light(0x00872894u, m); }
uint32_t __wrap_func_0052BAA0(uint32_t m) { return gp_light(0x00872898u, m); }
/* The two packets of one quadword that never differ, as the second code of a tag (GP_CALL_CODE): no packet to write, to close and to read again. About
 * 136 program starts and 26 masks an update at Dragon Road. The channel is left as gp_shut leaves it, but for the data pointer and the byte count. */
#ifndef GP_NO_REC
GP_INLINE void gp_called(uint32_t g, uint32_t c, uint32_t kind) { GP_W(c + 0x30) = GP_W(c + 0x2C); GP_W(c + 0x44) = 1; GP_W(g + 0x10) = kind; }
static uint32_t gp_call(uint32_t g, uint32_t kind, uint32_t what) {
    if (!what) gp_late();
    const uint32_t c = gp_chan(g);
    gp_tag(c, 0x3000, 0, 0, GP_W(c + 0x48), GP_CALL_CODE << 24 | what);
    gp_seen(GP_W(c + 0x24), 16);
    gp_next(c);
    gp_called(g, c, kind);
    return 0;
}
uint32_t __wrap_func_00537EA0(uint32_t g) { return gp_call(g, 9, 0); }
#else
uint32_t __wrap_func_00537EA0(uint32_t g) { return gp_words(g, 9, 1, 0x03000000u, 0x02000200u, 0x14000000u, 0, 0, 0, 0, 0); }
#endif
uint32_t __wrap_func_005371F0(void) { return __wrap_func_00537EA0(GP_CTX); }
/* STMASK 0, behind every model: it is 0 since the last one while every tag is known (none of those sets a mask).  A waiting VIFcode stays for the next tag, as with this one */
uint32_t __wrap_func_00523B80(void) {
    const uint32_t g = GP_CTX, c = gp_chan(g);
    gp_known(GP_W(c + 0x24));
    const uint32_t same = gp_vu.ok & GP_MASK0;
#ifdef DC_NOSTATS
    if (same) { GP_W(c + 0x30) = GP_W(c + 0x2C); GP_W(c + 0x44) = 1; GP_W(g + 0x10) = 1; return 0; }
#endif
    gp_vu.ok |= GP_MASK0;
#ifndef GP_NO_REC
    return gp_call(g, 1, same ? 1 | GP_CALL_SAME : 1);
#else
    return gp_words(g, 1, 1, 0x20000000u, 0, 0, 0, 0, 0, 0, 0);
#endif
}
uint32_t __wrap_func_00527CE0(float r, float g, float b) {
    const uint32_t x = (uint32_t)(int32_t)(r * 255.0f) & 0xFF, y = (uint32_t)(int32_t)(g * 255.0f) & 0xFF, z = (uint32_t)(int32_t)(b * 255.0f) & 0xFF;
    return gp_reg(x | y << 8 | z << 16, 0x3D);
}

uint32_t __wrap_func_005380D0(uint32_t i) {   /* its length is only known at the end */
    static uint32_t b[22 * 4] __attribute__((aligned(32)));
    uint32_t s = 0x008A4350u + (i & 0xFF) * 0x160u, n = 0, o = (uint32_t)(uintptr_t)b;
    const uint32_t e = s + 0x160;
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
#ifndef GP_NO_REC
    if (n && gp_regs(GP_CTX, (uint32_t)(uintptr_t)b, n)) return 0;
#endif
    const uint32_t d = gp_open(GP_CTX, 0);
    o = d + 16 + 16 * n;
    for (uint32_t j = 0; j < 4 * n; j++) GP_W(d + 16 + 4 * j) = b[j];                       /* (not gp_copy: that rounds the address, 0x5380D0 does not) */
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
    /* The game asks for its program again for every model (it forgets the number, 0x89C954).  VU1 has it if it is the last one uploaded in this chain and every tag since is
     * known: such tags are no uploads (test builds send it with GP_SAME: dc_vu1.c dc_vu1_prog_check). */
    uint32_t same = 0;
    gp_known(GP_W(c + 0x24));
    if ((gp_vu.ok & GP_PROG) && gp_vu.prog == p) {
#ifdef DC_NOSTATS
        return 0;
#endif
        same = GP_SAME;
    }
    gp_vu.prog = p; gp_vu.ok |= GP_PROG;
    gp_tag(c, 0x3000, GP_H(p), p + 16, 0x11000000u, same);
    gp_seen(GP_W(c + 0x24), 16);
    gp_next(c);
    return 0;
}

uint32_t __wrap_func_00537210(uint32_t a) {
    const uint32_t c = gp_chan(GP_CTX);
    gp_tag(c, 0x5000, 0, a, GP_W(c + 0x48), 0);                   /* (its only callers send pictures: 0x538EC0) */
    gp_seen(GP_W(c + 0x24), 16);
    GP_W(c + 0x48) = 0;
    gp_next(c);
    return 0;
}
GP_INLINE uint32_t gp_ref(uint32_t c, uint32_t a, uint32_t qwc, uint32_t fl, uint32_t call) {   /* call: the second code of data for VU1 */
    gp_late();
    const uint32_t t = GP_W(c + 0x24);
    gp_tag(c, 0x3000, qwc, a, GP_W(c + 0x48), fl & 1 ? call : qwc | 0x51000000u);
    if (!(fl & 1)) gp_gs_off();                                   /* a GIF packet nobody has read */
    if (dc_gp_at == t && (!(fl & 1) || dc_nnmesh_is((const uint32_t *)(uintptr_t)a, (qwc & 0xFFFF) * 4))) dc_gp_at = t + 16;
    gp_next(c);
    GP_W(c + 0x48) = 0x11000000u;
    return 0;
}
uint32_t __wrap_func_00537220(uint32_t a, uint32_t qwc, uint32_t fl) { return gp_ref(gp_chan(GP_CTX), a, qwc, fl, 0); }
uint32_t __wrap_func_00536980(uint32_t adr, uint32_t a, uint32_t qwc) {
    const uint32_t c = gp_chan(GP_CTX);
    gp_tag(c, 0x3000, qwc, a, 0x11000000u, adr | (qwc << 16) | 0x6C000000u);
    const int k = gp_slot(adr, qwc);                               /* read when the chain runs: unknown now */
    if (k < 0) gp_other(adr, qwc); else gp_vu.ok &= ~(k == GP_MTX ? GP_IN | 1u << GP_MTX : 1u << k);
    gp_seen(GP_W(c + 0x24), 16);
    GP_W(c + 0x48) = 0;
    gp_next(c);
    return 0;
}
/* A material by reference (0x1F0 / 0x1F4, its only callers): the game's own choice for one that stays as it is (a changing one it copies: 0x536390 / 0x5363A0).  The chain reads it at
 * the kick, the comparison here is earlier: right only while nobody writes to it in between.  Test builds send every one, with a sum of its words now in the FLUSH's unused half, and
 * look at the kick (dc_vu1_ref_check). */
static __attribute__((noinline)) uint32_t gp_material(uint32_t k, uint32_t s) {
    const uint32_t c = gp_chan(GP_CTX);
    uint32_t code = 0x11000000u;
    gp_known(GP_W(c + 0x24));
    if ((s & 0xF000000Fu) != 0) gp_vu.ok &= ~(1u << k);             /* (not plain memory: unknown) */
    else {
        const uint32_t same = gp_same(k, s, 4);
#ifdef DC_NOSTATS
        if (same) { GP_W(c + 0x48) = 0; return 0; }
#else
        code |= same << 15 | gp_ref_sum((const uint32_t *)(uintptr_t)s, 4);
#endif
    }
    gp_tag(c, 0x3000, 4, s, code, (0x1F0 + 4 * k) | 0x6C040000u);
    gp_seen(GP_W(c + 0x24), 16);
    GP_W(c + 0x48) = 0;
    gp_next(c);
    return 0;
}
uint32_t __wrap_func_005363C0(uint32_t s) { return gp_material(0, s); }
uint32_t __wrap_func_005363D0(uint32_t s) { return gp_material(1, s); }

/* func_000DF3A0 (fog): fog of the next draws. +0: on; +0xC colour; +0x1C, +0x20 strength at the far and near distances +0x28, +0x24. Its state words
 * 0x873E24 / 28, the ramp (func_00527E60, func_00536BF0) into the block 0x8A4300, sent, and the colour. The same fog comes back about 20 times an
 * update: the ramp and the colour word of the last one are kept. */
static inline __attribute__((always_inline)) float gp_div(float a, float b) {   /* mips2c dc_ee_divf */
    union { float f; uint32_t u; } x = { a }, y = { b }, q;
    if (!(y.u & 0x7F800000u)) { q.u = ((x.u ^ y.u) & 0x80000000u) | 0x7F7FFFFFu; return q.f; }
    q.f = a / b;
    if ((q.u & 0x7F800000u) == 0x7F800000u) q.u = (q.u & 0x80000000u) | 0x7F7FFFFFu;
    return q.f;
}
static struct { uint32_t set, k[8]; float v[3]; uint32_t col; } gp_fog;
static __attribute__((noinline)) void gp_fog_make(void) {
    const union { uint32_t u[8]; float f[8]; } k = { { gp_fog.k[0], gp_fog.k[1], gp_fog.k[2], gp_fog.k[3], gp_fog.k[4], gp_fog.k[5], gp_fog.k[6], gp_fog.k[7] } };
    const float r = k.f[0], g = k.f[1], b = k.f[2], n = k.f[5], f = k.f[6];
    const float hi = 255.0f * (1.0f - k.f[4]), lo = 255.0f * (1.0f - k.f[3]), w = f - n;
    const float s = gp_div((hi - lo) * (f + n), w), z = gp_div((hi + lo) + s, 2.0f), m = gp_div((f * n) * (lo - hi), w);
    float e = z + gp_div(m, k.f[7]);
    if (e < 0.0f) e = 0.0f;
    if (!(e <= 255.0f)) e = 255.0f;
    gp_fog.v[0] = z; gp_fog.v[1] = m; gp_fog.v[2] = e;
    gp_fog.col = ((uint32_t)(int32_t)(r * 255.0f) & 0xFF) | ((uint32_t)(int32_t)(g * 255.0f) & 0xFF) << 8 | ((uint32_t)(int32_t)(b * 255.0f) & 0xFF) << 16;
    gp_fog.set = 1;
}
uint32_t __wrap_func_000DF3A0(uint32_t o) {
    if (!GP_W(o)) { GP_W(0x00873E24u) = 0; GP_W(0x00873E28u) = 0xFFFFFFDFu; return 0; }
    static const uint8_t at[7] = { 0xC, 0x10, 0x14, 0x1C, 0x20, 0x24, 0x28 };
    uint32_t d = !gp_fog.set;
    for (uint32_t i = 0; i < 7; i++) { const uint32_t x = GP_W(o + at[i]); d |= x ^ gp_fog.k[i]; gp_fog.k[i] = x; }
    {   const uint32_t x = GP_W(0x0076BA1Cu); d |= x ^ gp_fog.k[7]; gp_fog.k[7] = x; }
    if (d) gp_fog_make();
    volatile float *const q = (volatile float *)(uintptr_t)0x008A4300u;
    q[7] = gp_fog.v[1]; q[3] = gp_fog.v[0]; q[11] = gp_fog.v[2];
    gp_unpack(GP_CTX, 0xDA, 0x008A4300u, 3);
    gp_reg(gp_fog.col, 0x3D);
    GP_W(0x00873E24u) = 0x20; GP_W(0x00873E28u) = 0xFFFFFFFFu;
    return 1;
}

/* ---- the textures of a model: a call tag per picture to its upload packet, then the reference to the list's end packet ----
 * (Two and more: one tag with their addresses, GP_TEX_CODE.  A picture of late 0x42 has 403 of them, a third of its chain's tags.)
 * func_00528A10 (list): pictures +0 (count) and +0xC (their pointers), its texture memory +4 (start), +8 (size): marks when it meets that of
 *   the two buffers named below. In one go: 0x538EC0 / 0x537210 a picture, 0x5381F0 / 0x537220 at the end; 0x525210, 0x5341E0, 0x5341A0 read
 *   in place. The mode *0x873E48 == 1 (packets by the other path) stays the original.
 * func_00509D80 (set, i): the list (+0x20) of the set's kind (+0xC: 0 the first, 1 number i). func_0051EDE0 (names): the current names, no
 *   texture known. */
#define GP_BIT16(a) (*(volatile uint16_t *)(uintptr_t)(a))
extern uint32_t __real_func_00528A10(uint32_t);
uint32_t __wrap_func_00528A10(uint32_t l) {
    if (__builtin_expect(GP_W(0x00873E48u) == 1, 0)) return __real_func_00528A10(l);
    const uint32_t e = GP_W(0x00873E80u), q = (GP_W(e) & 0x7FFFu) + 1;
    const uint32_t only = q == 2 && GP_W(e + 24) == 0x3F && GP_W(e + 4) == 0x10000000u && (GP_W(e + 8) & 15) == 0xE;   /* the end packet: TEXFLUSH alone (always, so far) */
    if (__builtin_expect(!only, 0)) gp_late();
    const uint32_t n = GP_W(l), lo = GP_W(l + 4), hi = lo + GP_W(l + 8) - 1, c = gp_chan(GP_CTX);
    const volatile uint32_t *pic = (const volatile uint32_t *)(uintptr_t)GP_W(l + 0xC);
    const uint32_t t0 = GP_W(c + 0x24);
    uint32_t t = t0, v = GP_W(c + 0x48);
#ifndef GP_NO_REC
    if (n - 2 < 0xFFFEu) {
        GP_W(t) = 0x10000000u | (n + 3) >> 2; GP_W(t + 4) = 0; GP_W(t + 8) = v; GP_W(t + 0xC) = GP_TEX_CODE << 24 | n;
        t += 16; v = 0;
        for (uint32_t i = 0; i < n; i++) GP_W(t + 4 * i) = pic[i] + 0x20;
        t += (n + 3) >> 2 << 4;
    } else
#endif
    for (uint32_t i = 0; i < n; i++, t += 16, v = 0) {
        __builtin_prefetch((const void *)(uintptr_t)(t + 32));
        GP_W(t) = 0x50000000u; GP_W(t + 4) = *pic++ + 0x20; GP_W(t + 8) = v; GP_W(t + 0xC) = 0;
    }
    if (n) {
        if ((GP_W(0x0089CAC0u) & 3u) && hi >= GP_W(0x0089CAC4u) && GP_W(0x0089CACCu + 4u * *(volatile uint8_t *)(uintptr_t)0x0089CAE4u) >= lo)
            GP_BIT16(0x0089CAEAu) = 1;
        if (GP_W(0x0089EE10u)) {
            const uint32_t a = GP_W(0x0089EEECu);
            if (hi >= a && a + GP_W(0x0089EEF0u) - 1 >= lo) {
                GP_W(0x0089EF04u) = 1;
                const uint32_t p = GP_W(0x0089EF08u);
                if (p) { GP_W(p) = 0x30000005u; GP_W(p + 4) = 0x0089EF10u; GP_W(p + 0xC) = 0; }
            }
        }
    }
#ifndef GP_NO_REC   /* nothing here waits for a TEXFLUSH: no tag */
    if (only && (!v || v == 0x11000000u)) {
        gp_seen(t0, t - t0);
        GP_W(c + 0x24) = t;
        GP_W(c + 0x3C) = GP_W(c + 0x3C) + ((t - t0) >> 4);
    } else
#endif
    {
        GP_W(t) = 0x30000000u | (q & 0xFFFFu); GP_W(t + 4) = e; GP_W(t + 8) = v; GP_W(t + 0xC) = q | 0x51000000u;
        gp_seen(t0, t + 16 - t0);
        if (!only) gp_gs_off();
        GP_W(c + 0x24) = t + 16;
        GP_W(c + 0x3C) = GP_W(c + 0x3C) + ((t - t0) >> 4) + 1;
    }
    GP_W(c + 0x48) = 0x11000000u;
    return 0;
}
uint32_t __wrap_func_00509D80(uint32_t s, uint32_t i) {
    if (!GP_W(s + 0x24)) return 0;
    const uint32_t k = GP_W(s + 0xC);
    if (k == 1) { if (i >= GP_W(s + 0x1C)) return 0; } else if (k) return 0; else i = 0;
    return __wrap_func_00528A10(GP_W(GP_W(s + 0x20) + 4 * i));
}
uint32_t __wrap_func_0051EDE0(uint32_t names) {
    GP_W(0x0089C964u) = 0xFFFFFFFFu; GP_W(0x00873CC8u) = names; GP_W(0x0089C968u) = 0xFFFFFFFFu; GP_W(0x00873D90u) = 1;
    return 1;
}

/* ---- the kick of one rigid mesh: a+4 = {flags, qwords, address of its packet} ---- */
static __attribute__((noinline)) uint32_t gp_kick(uint32_t a, uint32_t next) {
    const uint32_t s = GP_W(a + 4), n0 = GP_W(s);
    uint32_t k = GP_W(0x0089C934u);
    if ((k & 0x1C000u) != 0x1C000u) {
        if (GP_W(0x0089C900u) && GP_W(0x0089C940u)) GP_W(0x0089C934u) = k |= 0x2000u;
        k |= (n0 & 3) << 11 | (n0 & 8) << 28;
        if (GP_W(0x0089C954u) != k) {
            GP_W(0x0089C954u) = k; next = 0;
            const uint32_t t = k & 0x80000000u ? GP_W(0x0076AF30u + 4 * ((k & 0x3FF00u) >> 8)) : GP_W(0x0076A2B0u + 4 * (k >> 8));
            __wrap_func_00536110(GP_W(t + 4 * (k & 0x7F)));
        }
    }
#ifndef GP_NO_REC
    {   /* the program's start in the mesh's own tag; a waiting code other than FLUSH went out in front of both */
        const uint32_t g = GP_CTX, c = gp_chan(g), v = GP_W(c + 0x48);
        if (__builtin_expect(!v || v == 0x11000000u, 1)) {
            const uint32_t p = GP_W(s + 8), q = GP_W(s + 4);
            gp_called(g, c, 9);
            if (next == GP_CALL_NEXT && dc_gp_at == GP_W(c + 0x24) && !(dc_gp_late && gp_l.c != c) && dc_nnmesh_is((const uint32_t *)(uintptr_t)p, (q & 0xFFFF) * 4)) return gp_mesh_add(c, p);
            return gp_ref(c, p, q, 1, GP_CALL_CODE << 24 | next);
        }
    }
#endif
    __wrap_func_00537EA0(GP_CTX);
    return __wrap_func_00537220(GP_W(s + 8), GP_W(s + 4), 1);
}
uint32_t __wrap_func_00523060(uint32_t a) { return gp_kick(a, 0); }
uint32_t dc_gp_kick_next(uint32_t a, uint32_t mark) { return gp_kick(a, mark); }   /* 0x523060 / 0x52CF60 in the ordinary mode, for a mesh with the constants of the one before (dc_meshcull.c mc_again) */
/* Small rings behind the ring drawn last with the matrix last: the n matrices of the list (pointers), the same but for their place, as one tag (dc_quad.h DC_RINGS).  a: as gp_kick's */
void dc_gp_rings(uint32_t a, uint32_t last, uint32_t list, uint32_t n) {
    const uint32_t g = GP_CTX, s = GP_W(a + 4);
    const float *const m = (const float *)(uintptr_t)last;
    float r[3];                                                   /* the way into the model's axes: along each row, over its square (a rotation and one scale) */
    for (int i = 0; i < 3; i++) r[i] = 1.0f / (m[4 * i] * m[4 * i] + m[4 * i + 1] * m[4 * i + 1] + m[4 * i + 2] * m[4 * i + 2]);
    while (n) {
        const uint32_t k = n < DC_RINGS_MAX ? n : DC_RINGS_MAX, d = gp_open(g, 1), c = gp_chan(g);
        uint32_t o = d + 16;
        GP_W(d) = DC_QUADS; GP_W(d + 4) = k; GP_W(d + 8) = DC_RINGS; GP_W(d + 12) = GP_W(s + 8) & 0x0FFFFFF0u;
        for (uint32_t i = 0; i < k; i++, o += 16, list += 4) {
            const float *const p = (const float *)(uintptr_t)GP_W(list), x = p[12] - m[12], y = p[13] - m[13], z = p[14] - m[14];
            volatile float *const f = (volatile float *)(uintptr_t)o;
            for (int j = 0; j < 3; j++) f[j] = (x * m[4 * j] + y * m[4 * j + 1] + z * m[4 * j + 2]) * r[j];
            f[3] = 0.0f;
        }
        GP_W(c + 0x44) = 0; GP_W(c + 0x48) = 0x11000000u;
        __wrap_func_00537B60(g, o);
        n -= k;
    }
}
extern uint32_t __real_func_0052CF60(uint32_t);
uint32_t __wrap_func_0052CF60(uint32_t a) {   /* the draw modes 0x89C924 & 0xFC (shadow, silhouette and others): the original */
    return __builtin_expect(GP_W(0x0089C924u) & 0xFC, 0) ? __real_func_0052CF60(a) : gp_kick(a, 0);
}

/* func_00537650 (context, flags): the chain gets its end and is kicked: what still waits belongs to it */
#ifdef __DREAMCAST__   /* (host tests: they call dc_gp_flush) */
#define GP_ARGS(T, F) T a0, T a1, T a2, T a3, T t0, T t1, T t2, T t3, F f12, F f13, F f14, F f15, F f16, F f17, F f18, F f19   /* its row in the argument masks: all */
extern uint32_t __real_func_00537650(GP_ARGS(uint32_t, float));
uint32_t __wrap_func_00537650(GP_ARGS(uint32_t, float)) {
    gp_late();
    return __real_func_00537650(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
#endif

/* ---- Werehog radar: scissor to its window ----
 * func_004E5E40 (ClassRadarMap's draw) calls in order the ring, func_004E4930 (only call), the streets, the icons. func_004E4930 first draws
 * the window mask: ten quads of alpha 0, test ALWAYS, depth written, over the whole screen but for the window, so that all radar parts
 * that follow (GEQUAL, behind it) show in the window only. On the PVR that is a whole screen of shaded translucent pixels (3 ms) in every
 * picture with the radar (night stages). The same cut as a GS scissor (a PVR user clip, tiles rounded outward: the mask still does the exact edge) from the mask to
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
