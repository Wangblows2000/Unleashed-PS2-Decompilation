/* dc_zram: LZ codec + slot allocator for the compressed ANON page store. See dc_zram.h.
 *
 * Codec (word LZ, two streams): a page is 16384 32-bit words. All literal / match lengths and offsets count WORDS.
 * Compressed block of n bytes (n a multiple of 4, block 4-byte aligned):
 *   [literal words, ascending] [pad 0-3 bytes] [control bytes, read from the block's END downwards]
 * Control = sequences, each read as: token (hi nibble literal words, 15 = +ext; lo nibble match words - 2 (matches are >= 2 words), 15 = +ext),
 * literal ext bytes (LZ4 style: 255 = more), then -- unless the page is complete after the literals -- the match offset
 * in words (1 byte < 128, else 2 bytes: (b0 & 0x7F) << 8 | b1) and match ext bytes. Literal copies are aligned word
 * copies, matches word copies (offset >= 1 word, forward, so overlapping runs replicate).
 * The hash table is never cleared: a candidate is used only when it lies before the current position and its word
 * equals the current one, so stale entries from an earlier page cost hit rate, never correctness.
 * Incompressible pages (textures, ADX, DCZ1 data) are rejected by a 512-word probe spread over the page before any LZ. */
#include "dc_zram.h"
#include "../pvr/dc_stats.h"
#include <string.h>
#ifdef _arch_dreamcast
#include <stdio.h>
#include <arch/timer.h>
#include <kos/thread.h>
#include <kos/irq.h>
#endif

#define N_W (DC_ZR_PAGE / 4u)
#define HB 12
static uint16_t ht[1u << HB];   /* byte offset in the page of the last position with this hash (stale across pages: validated) */
/* hash of a word pair: one multiply; (v2 << 16 | v2 >> 16) is a single swap.w on SH-4 */
static inline uint32_t hsh(uint32_t v, uint32_t v2) { return ((v ^ (v2 << 16 | v2 >> 16)) * 2654435761u) >> (32 - HB); }

#if defined(__SH4__) || defined(__SH4_SINGLE__) || defined(__SH4_SINGLE_ONLY__)
#define ZR_SH4 1
#define PREF(p) __asm__ volatile("pref @%0" :: "r"(p))
#else
#define PREF(p) ((void)0)
#endif

/* ---- incompressibility probe: 16 windows of 32 words spread over the page; per window a 32-entry table of the words
 * seen in it. Counts words that repeat an earlier word of their window (zero runs, fills, pointer / float patterns).
 * A page that halves under LZ has redundancy everywhere it is sampled; random-looking data (ADX, textures, DCZ1) scores
 * ~0. Threshold calibrated by tests/mem/zram_rt.c over real assets: no page that fits DC_ZR_MAXLEN is refused. */
#define PROBE_WIN 16u
#define PROBE_LEN 32u
#define PROBE_MIN 8u    /* repeats needed over all 512 probed words (corpus: lowest page that fits scores 11) */
#ifdef DC_ZR_TEST
int dc_zr_noprobe;   /* host test: compress every page, to calibrate the probe */
#endif
static int probe_ok(const uint32_t *w) {
#ifdef DC_ZR_TEST
    if (dc_zr_noprobe) return 1;
#endif
    uint32_t hits = 0;
    for (uint32_t s = 0; s < PROBE_WIN; s++) {
        const uint32_t *p = w + s * (N_W / PROBE_WIN) + (N_W / PROBE_WIN - PROBE_LEN) / 2;
        uint32_t tab[32];
        for (uint32_t k = 0; k < 32; k++) tab[k] = 0x5A5A5A5Bu ^ k;   /* never equal to a word that hashes to k? cheap */
        for (uint32_t k = 0; k < PROBE_LEN; k++) {
            uint32_t v = p[k], h = (v * 2654435761u) >> 27;
            hits += tab[h] == v;
            tab[h] = v;
        }
        if (hits >= PROBE_MIN) return 1;
    }
    return 0;
}

#define EMIT_EXT(n) do { uint32_t n_ = (n); while (n_ >= 255) { *--cp = 255; n_ -= 255; } *--cp = (uint8_t)n_; } while (0)
/* word copies, every group loaded before it is stored: valid for disjoint buffers, for d < s (compaction) and, as the
 * decoder uses them, for a match source >= 8 (wcopy8) / >= 4 (wcopy4) words behind d */
static inline uint32_t *wtail(uint32_t *d, const uint32_t *s, uint32_t n) {
    if (n & 4) { uint32_t a = s[0], b = s[1], c = s[2], e = s[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; d += 4; s += 4; }
    if (n & 2) { uint32_t a = s[0], b = s[1]; d[0] = a; d[1] = b; d += 2; s += 2; }
    if (n & 1) *d++ = *s;
    return d;
}
static inline uint32_t *wcopy8(uint32_t *d, const uint32_t *s, uint32_t n) {
    for (; n >= 8; n -= 8, d += 8, s += 8) {
        uint32_t a = s[0], b = s[1], c = s[2], e = s[3], f = s[4], g = s[5], h = s[6], k = s[7];
        d[0] = a; d[1] = b; d[2] = c; d[3] = e; d[4] = f; d[5] = g; d[6] = h; d[7] = k;
    }
    return wtail(d, s, n);
}
static inline uint32_t *wcopy4(uint32_t *d, const uint32_t *s, uint32_t n) {
    for (; n >= 4; n -= 4, d += 4, s += 4) { uint32_t a = s[0], b = s[1], c = s[2], e = s[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
    if (n & 2) { uint32_t a = s[0], b = s[1]; d[0] = a; d[1] = b; d += 2; s += 2; }
    if (n & 1) *d++ = *s;
    return d;
}

/* hot loops as leaf functions: SH-4 has 15 usable registers, and inlined into lz_compress they spill to the stack */
/* first position in [ip, lim) whose word pair occurred earlier in the page (*mpo = there); lim if none. Skips faster
 * the longer the current literal run (from anc). */
static inline __attribute__((always_inline)) const uint32_t *search(const uint32_t *ip, const uint32_t *anc, const uint32_t *lim, const uint8_t *src, const uint32_t **mpo) {
    uint16_t *const t = ht;
    for (; ip < lim; ip = (const uint32_t *)((const uint8_t *)ip + 4 + (((const uint8_t *)ip - (const uint8_t *)anc) >> 5 & ~3u))) {
        uint32_t v = ip[0], v2 = ip[1];
        uint16_t *e = &t[hsh(v, v2)];
        const uint32_t *mp = (const uint32_t *)(src + *e);
        *e = (uint16_t)((const uint8_t *)ip - src);
        PREF(ip + 16);
        if (mp < ip && mp[0] == v && mp[1] == v2) { *mpo = mp; return ip; }
    }
    return lim;
}
#ifdef ZR_SH4
/* The compressor's main loop between two output checks in SH-4 assembly: search, backward extension, match_end, room
 * check, literal copy, token and extension bytes, table update, exactly as lz_compress_t's C (same bytes written in the
 * same order, same table writes; tests/mem/zrtest.c compares it with the C twin page by page). Returns 0: no match
 * before lim (ip = lim), 2: a match ended at or past chk (ip = anc = its end), 1: no room (the caller refuses the page).
 * The search keeps ip as both pointer and offset and recomputes the skip step only when the distance from anc crosses
 * a multiple of 128 bytes (step = 4 + 4 * floor(d / 128) is constant in between): 19 instructions per probe whose
 * table entry is stale, 23 when the first word differs (C: 29 / 32), and no call per search. */
struct lzs { const uint32_t *ip, *anc, *lim, *chk, *last; uint32_t *lp; uint8_t *cp; const uint8_t *src; uint16_t *ht; };
uint32_t lz_seg_sh4(struct lzs *s);
_Static_assert(__builtin_offsetof(struct lzs, ht) == 32, "lz_seg_sh4 reads struct lzs at fixed offsets");
__asm__(
"    .section .text.lz_seg_sh4,\"ax\"\n"
"    .align 5\n"
"    .global _lz_seg_sh4\n"
"_lz_seg_sh4:\n"
"    mov.l   r8,@-r15\n"
"    mov.l   r9,@-r15\n"
"    mov.l   r10,@-r15\n"
"    mov.l   r11,@-r15\n"
"    mov.l   r12,@-r15\n"
"    mov.l   r13,@-r15\n"
"    mov.l   r14,@-r15\n"
"    mov.l   r4,@-r15\n"          /* @r15: s */
"    mov.l   @(28,r4),r12\n"      /* r12 src (= w) */
"    mov.l   @(32,r4),r10\n"      /* r10 ht */
"    mov.l   @(8,r4),r14\n"
"    sub     r12,r14\n"           /* r14 L = lim - src */
"    mov.l   @r4,r4\n"            /* r4 ip */
"    mov     r4,r5\n"
"    sub     r12,r5\n"            /* r5 o = ip - src */
"    mov.l   .Lzc_k,r11\n"        /* r11 hash multiplier */
"    mov     #-20,r13\n"          /* r13 >> (32 - HB) */
".Lzc_seg:\n"                     /* step for d = o - (anc - src): 4 + 4k, k = d >> 7; r8 bound = where k changes (<= L) */
"    mov.l   @r15,r3\n"
".Lzc_seg1:\n"
"    cmp/hs  r14,r5\n"
"    bt/s    .Lzc_nom\n"
"    mov.l   @(4,r3),r3\n"
"    sub     r12,r3\n"
"    mov     r5,r8\n"
"    sub     r3,r8\n"
"    mov     #-7,r0\n"
"    shld    r0,r8\n"
"    mov     r8,r7\n"
"    shll2   r7\n"
"    add     #4,r7\n"             /* r7 step */
"    add     #1,r8\n"
"    mov     #7,r0\n"
"    shld    r0,r8\n"
"    add     r3,r8\n"
"    cmp/hs  r14,r8\n"
"    bf      .Lzc_s1\n"
"    mov     r14,r8\n"
".Lzc_s1:\n"
"    mov     r4,r9\n"
"    add     #64,r9\n"           /* r9 prefetch pointer: ip + 16 words */
".Lzc_loop:\n"
"    mov.l   @r4,r1\n"            /* v */
"    mov.l   @(4,r4),r2\n"        /* v2 */
"    swap.w  r2,r0\n"
"    xor     r1,r0\n"
"    mul.l   r11,r0\n"
"    pref    @r9\n"
"    sts     macl,r0\n"
"    shld    r13,r0\n"
"    add     r0,r0\n"
"    mov.w   @(r0,r10),r6\n"      /* e: last position with this hash */
"    mov.w   r5,@(r0,r10)\n"      /* the table takes o */
"    extu.w  r6,r6\n"
"    cmp/hs  r5,r6\n"             /* e >= o: stale */
"    bt      .Lzc_next\n"
"    mov     r6,r0\n"
"    mov.l   @(r0,r12),r3\n"
"    cmp/eq  r3,r1\n"
"    bt      .Lzc_cand\n"
".Lzc_next:\n"
"    add     r7,r4\n"
"    add     r7,r5\n"
"    cmp/hs  r8,r5\n"
"    bf/s    .Lzc_loop\n"
"    add     r7,r9\n"
"    bra     .Lzc_seg1\n"
"    mov.l   @r15,r3\n"
".Lzc_nom:\n"                     /* no match before lim: ip = lim */
"    mov.l   @r15,r9\n"
"    mov     r14,r0\n"
"    add     r12,r0\n"
"    mov.l   r0,@r9\n"
"    bra     .Lzc_ret\n"
"    mov     #0,r0\n"
".Lzc_cand:\n"
"    add     #4,r0\n"
"    mov.l   @(r0,r12),r3\n"
"    cmp/eq  r3,r2\n"
"    bf      .Lzc_next\n"
                                  /* match at ip (r4) with mp = src + e (r6); r9 s, r1 anc */
"    add     r12,r6\n"
"    mov.l   @r15,r9\n"
"    mov.l   @(4,r9),r1\n"
"    mov.l   @(16,r9),r5\n"          /* r5 last */
"    mov     #-4,r0\n"
".Lzc_bx:\n"                      /* backward: while ip > anc && mp > w && ip[-1] == mp[-1] */
"    cmp/hi  r1,r4\n"
"    bf      .Lzc_bxd\n"
"    cmp/hi  r12,r6\n"
"    bf      .Lzc_bxd\n"
"    mov.l   @(r0,r4),r2\n"
"    mov.l   @(r0,r6),r3\n"
"    cmp/eq  r2,r3\n"
"    bf      .Lzc_bxd\n"
"    add     #-4,r4\n"
"    bra     .Lzc_bx\n"
"    add     #-4,r6\n"
".Lzc_bxd:\n"                     /* r7 a = ip + 2; if a < last && *a == mp[2]: match_end(a + 1, mp + 3, last) */
"    mov     r4,r7\n"
"    add     #8,r7\n"
"    mov.l   @r7,r2\n"           /* (a <= last: ip < lim <= send = last - 1) */
"    mov.l   @(8,r6),r3\n"
"    cmp/hs  r5,r7\n"
"    bt      .Lzc_med\n"
"    cmp/eq  r2,r3\n"
"    bf      .Lzc_med\n"
"    add     #4,r7\n"
"    mov     r6,r8\n"
"    add     #12,r8\n"
"    mov     r5,r3\n"
"    add     #-32,r3\n"           /* e8 = last - 8 */
"    cmp/hi  r3,r7\n"
"    bt      .Lzc_mt\n"
".Lzc_m8:\n"                      /* 8 words per block (one branch): r9 = OR of the XORs. A loaded word is used two loads later; r11 and r13 help out */
"    mov.l   @r7,r0\n"
"    mov.l   @r8,r9\n"
"    mov.l   @(4,r7),r2\n"
"    mov.l   @(4,r8),r11\n"
"    xor     r0,r9\n"
"    mov.l   @(8,r7),r0\n"
"    xor     r2,r11\n"
"    mov.l   @(8,r8),r13\n"
"    or      r11,r9\n"
"    mov.l   @(12,r7),r2\n"
"    xor     r0,r13\n"
"    mov.l   @(12,r8),r11\n"
"    or      r13,r9\n"
"    mov.l   @(16,r7),r0\n"
"    xor     r2,r11\n"
"    mov.l   @(16,r8),r13\n"
"    or      r11,r9\n"
"    mov.l   @(20,r7),r2\n"
"    xor     r0,r13\n"
"    mov.l   @(20,r8),r11\n"
"    or      r13,r9\n"
"    mov.l   @(24,r7),r0\n"
"    xor     r2,r11\n"
"    mov.l   @(24,r8),r13\n"
"    or      r11,r9\n"
"    mov.l   @(28,r7),r2\n"
"    xor     r0,r13\n"
"    mov.l   @(28,r8),r11\n"
"    or      r13,r9\n"
"    add     #32,r8\n"
"    xor     r2,r11\n"
"    mov     r7,r0\n"
"    or      r11,r9\n"
"    add     #96,r0\n"
"    tst     r9,r9\n"
"    bf      .Lzc_m8d\n"
"    add     #32,r7\n"
"    pref    @r0\n"
"    cmp/hi  r3,r7\n"
"    bf      .Lzc_m8\n"
"    bra     .Lzc_m8e\n"
"    nop\n"
".Lzc_m8d:\n"
"    add     #-32,r8\n"
".Lzc_m8e:\n"
"    mov     #-20,r13\n"
"    mov.l   .Lzc_k,r11\n"
".Lzc_mt:\n"                      /* the first differing word of this group, or last */
"    cmp/hs  r5,r7\n"
"    bt      .Lzc_me\n"
"    mov.l   @r7,r0\n"
"    mov.l   @r8,r2\n"
"    cmp/eq  r0,r2\n"
"    bf      .Lzc_me\n"
"    add     #4,r7\n"
"    bra     .Lzc_mt\n"
"    add     #4,r8\n"
".Lzc_me:\n"
"    mov.l   @r15,r9\n"
".Lzc_med:\n"                     /* r2 lit, r3 ml, r5 off (words); r8 lp, r6 cp, r4 lp + lit */
"    mov     r4,r2\n"
"    sub     r1,r2\n"
"    shlr2   r2\n"
"    mov     r7,r3\n"
"    sub     r4,r3\n"
"    shlr2   r3\n"
"    mov     r4,r5\n"
"    sub     r6,r5\n"
"    shlr2   r5\n"
"    mov.l   @(20,r9),r8\n"
"    mov.l   @(24,r9),r6\n"
"    mov     r2,r4\n"
"    shll2   r4\n"
"    add     r8,r4\n"
"    mov     r2,r0\n"
"    add     r3,r0\n"
"    shlr2   r0\n"
"    shlr2   r0\n"
"    shlr2   r0\n"
"    shlr    r0\n"
"    add     r4,r0\n"
"    add     #16,r0\n"
"    cmp/hi  r6,r0\n"             /* lp + lit + 16 + (lit + ml) / 128 > cp: no room */
"    bt      .Lzc_full\n"
".Lzc_lc:\n"                      /* literals in groups of 4, at least one group */
"    mov.l   @r1+,r0\n"
"    mov.l   @r1+,r9\n"
"    mov.l   r0,@r8\n"
"    mov.l   r9,@(4,r8)\n"
"    mov.l   @r1+,r0\n"
"    mov.l   @r1+,r9\n"
"    mov.l   r0,@(8,r8)\n"
"    mov.l   r9,@(12,r8)\n"
"    add     #16,r8\n"
"    cmp/hs  r4,r8\n"
"    bf      .Lzc_lc\n"
"    mov.l   @r15,r9\n"
"    mov.l   r4,@(20,r9)\n"       /* lp += lit */
"    mov     #127,r0\n"
"    cmp/hi  r0,r5\n"             /* off >= 128: 2 offset bytes */
"    movt    r8\n"                /* r8 big */
"    bf/s    .Lzc_b0\n"
"    mov     r5,r1\n"             /* r1 b0 = off */
"    shlr8   r1\n"
"    mov     #-128,r0\n"
"    or      r0,r1\n"             /* b0 = 0x80 | off >> 8 */
".Lzc_b0:\n"
"    mov     #14,r0\n"
"    cmp/hi  r0,r2\n"
"    bt      .Lzc_ext\n"          /* lit >= 15 */
"    mov     #16,r0\n"
"    cmp/hi  r0,r3\n"
"    bt      .Lzc_ext\n"          /* ml >= 17 */
"    mov     r6,r4\n"
"    add     #-3,r4\n"
"    mov     r2,r0\n"
"    shll2   r0\n"
"    shll2   r0\n"
"    add     #-2,r3\n"
"    or      r3,r0\n"
"    mov.b   r0,@(2,r4)\n"        /* cp[-1] = lit << 4 | (ml - 2) */
"    mov     r1,r0\n"
"    mov.b   r0,@(1,r4)\n"        /* cp[-2] = b0 */
"    mov.b   r5,@r4\n"            /* cp[-3] = off */
"    add     #1,r4\n"
"    sub     r8,r4\n"
"    bra     .Lzc_tok\n"
"    mov     r4,r6\n"             /* cp -= 2 + big */
".Lzc_ext:\n"                     /* *--cp = min(lit, 15) << 4 | min(ml - 2, 15) */
"    mov     #15,r4\n"
"    mov     r2,r0\n"
"    cmp/hi  r4,r0\n"
"    bf      .Lzc_e1\n"
"    mov     r4,r0\n"
".Lzc_e1:\n"
"    shll2   r0\n"
"    shll2   r0\n"
"    add     #-2,r3\n"
"    cmp/hi  r4,r3\n"
"    bt      .Lzc_e2\n"
"    bra     .Lzc_e3\n"
"    or      r3,r0\n"
".Lzc_e2:\n"
"    or      r4,r0\n"
".Lzc_e3:\n"
"    mov.b   r0,@-r6\n"
"    mov     #14,r0\n"
"    cmp/hi  r0,r2\n"
"    bf      .Lzc_e5\n"
"    add     #-15,r2\n"           /* EMIT_EXT(lit - 15) */
"    mov     #-1,r0\n"
"    extu.b  r0,r4\n"
".Lzc_e4:\n"
"    cmp/hs  r4,r2\n"
"    bf      .Lzc_e4d\n"
"    mov.b   r0,@-r6\n"
"    bra     .Lzc_e4\n"
"    sub     r4,r2\n"
".Lzc_e4d:\n"
"    mov.b   r2,@-r6\n"
".Lzc_e5:\n"                      /* cp[-1] = b0; cp[-2] = off; cp -= 1 + big */
"    mov     r6,r4\n"
"    add     #-2,r4\n"
"    mov     r1,r0\n"
"    mov.b   r0,@(1,r4)\n"
"    mov.b   r5,@r4\n"
"    add     #1,r4\n"
"    sub     r8,r4\n"
"    mov     r4,r6\n"
"    mov     #14,r0\n"
"    cmp/hi  r0,r3\n"
"    bf      .Lzc_tok\n"
"    add     #-15,r3\n"           /* EMIT_EXT(ml - 17) */
"    mov     #-1,r0\n"
"    extu.b  r0,r4\n"
".Lzc_e6:\n"
"    cmp/hs  r4,r3\n"
"    bf      .Lzc_e6d\n"
"    mov.b   r0,@-r6\n"
"    bra     .Lzc_e6\n"
"    sub     r4,r3\n"
".Lzc_e6d:\n"
"    mov.b   r3,@-r6\n"
".Lzc_tok:\n"                     /* ht[hsh(a[-2], a[-1])] = a - 2; ip = anc = a */
"    mov.l   r6,@(24,r9)\n"
"    mov     r7,r4\n"
"    add     #-8,r4\n"
"    mov.l   @r4,r1\n"
"    mov.l   @(4,r4),r2\n"
"    swap.w  r2,r0\n"
"    xor     r1,r0\n"
"    mul.l   r11,r0\n"
"    sub     r12,r4\n"
"    sts     macl,r0\n"
"    shld    r13,r0\n"
"    add     r0,r0\n"
"    mov.w   r4,@(r0,r10)\n"
"    mov.l   r7,@(4,r9)\n"
"    mov.l   @(12,r9),r0\n"
"    mov     r7,r4\n"
"    mov     r7,r5\n"
"    sub     r12,r5\n"
"    cmp/hs  r0,r7\n"
"    bt      .Lzc_chk\n"
"    bra     .Lzc_seg1\n"
"    mov     r9,r3\n"
".Lzc_chk:\n"
"    mov.l   r7,@r9\n"            /* a >= chk: back to the output check */
"    bra     .Lzc_ret\n"
"    mov     #2,r0\n"
".Lzc_full:\n"
"    mov     #1,r0\n"
".Lzc_ret:\n"
"    add     #4,r15\n"
"    mov.l   @r15+,r14\n"
"    mov.l   @r15+,r13\n"
"    mov.l   @r15+,r12\n"
"    mov.l   @r15+,r11\n"
"    mov.l   @r15+,r10\n"
"    mov.l   @r15+,r9\n"
"    rts\n"
"    mov.l   @r15+,r8\n"
"    .align 2\n"
".Lzc_k:  .long   0x9E3779B1\n"
"    .previous\n");
#endif
/* end of the run where a[k] == b[k], a < e */
static __attribute__((noinline)) const uint32_t *match_end(const uint32_t *a, const uint32_t *b, const uint32_t *e) {
    const uint32_t *const e8 = e - 8;
    while (a <= e8) {
        if ((a[0] ^ b[0]) | (a[1] ^ b[1]) | (a[2] ^ b[2]) | (a[3] ^ b[3]) | (a[4] ^ b[4]) | (a[5] ^ b[5]) | (a[6] ^ b[6]) | (a[7] ^ b[7])) break;
        a += 8; b += 8;
        PREF(a + 16);
    }
    while (a < e && *a == *b) { a++; b++; }
    return a;
}

int (*dc_lz_yield)(void);
int dc_lz_aborted;
static uint32_t yq;   /* input words since the last dc_lz_yield call */
uint8_t dc_lz_why;    /* last refusal: 1 = no word repeats in the probe, 2 = over the cap (dc_lz_est: projected KiB) */
uint16_t dc_lz_est;
/* nw words of src (a page, or one 4 KiB sub-block of a page patch: dc_vmem.c); matches stay inside [src, src + nw) */
static inline __attribute__((always_inline)) uint32_t lz_compress_t(const uint8_t *src, uint32_t nw, uint8_t *dst, uint32_t cap, int fast) {
    const uint32_t *const w = (const uint32_t *)src, *const wend = w + nw, *const last = wend - 1, *const send = wend - 2;
    uint32_t *lp = (uint32_t *)dst;
    uint8_t *const ce = dst + (cap & ~3u);
    uint8_t *cp = ce;
    const uint32_t *ip = w, *anc = w, *chk = w, *lim = w;
#ifdef ZR_SH4
    struct lzs zs = { .last = last, .src = src, .ht = ht };
#endif
    for (;;) {
        const uint32_t *mp;
        if (ip >= chk) {   /* every nw/16 words: output so far (pending literals included) ahead of the cap line by more than cap/4 -> give up */
            uint32_t i = (uint32_t)(ip - w), out = (uint32_t)((uint8_t *)lp - dst) + (uint32_t)(ce - cp) + (uint32_t)((const uint8_t *)ip - (const uint8_t *)anc);
            if (i && out * nw > cap * i + (cap * nw >> 2)) { dc_lz_why = 2; dc_lz_est = (uint16_t)((uint64_t)out * nw / i >> 10); return 0; }
            int (*const yf)(void) = *(int (*volatile *)(void))&dc_lz_yield;   /* read once: the evictor clears it when done, maybe between a look and
                                                                                 * a call of another thread's compress (dc_vmem.c ad_work) */
            if (yf && (yq += nw / 16) >= 1024u) { yq = 0; if (yf()) { dc_lz_aborted = 1; return 0; } }
            chk = ip + nw / 16;
            lim = chk < send ? chk : send;   /* a match found before send ends by last */
        }
#ifdef ZR_SH4
        if (fast) {   /* the rest of this loop, repeated until the next output check, in SH-4 assembly (lz_seg_sh4) */
            zs.ip = ip; zs.anc = anc; zs.lim = lim; zs.chk = chk; zs.lp = lp; zs.cp = cp;
            uint32_t r = lz_seg_sh4(&zs);
            ip = zs.ip; anc = zs.anc; lp = zs.lp; cp = zs.cp;
            if (r == 1) { dc_lz_why = 2; dc_lz_est = (uint16_t)((cap >> 10) + 1u); return 0; }
            if (!r && ip >= send) break;
            continue;
        }
#else
        (void)fast;
#endif
        ip = search(ip, anc, lim, src, &mp);
        if (ip >= lim) { if (ip >= send) break; continue; }
        if ((ip > anc) & (mp > w) && ip[-1] == mp[-1]) { do { ip--; mp--; } while ((ip > anc) & (mp > w) && ip[-1] == mp[-1]); }
        /* matches end before the last word: the final literal run is never empty (the decoder copies in word pairs) */
        const uint32_t *a = ip + 2;
        if (a < last && *a == mp[2]) a = match_end(a + 1, mp + 3, last);   /* about half the matches are exactly 2 words */
        uint32_t lit = (uint32_t)(ip - anc), ml = (uint32_t)(a - ip), off = (uint32_t)(ip - mp);
        /* room: literals rounded up to 4 words + token + ext bytes (n/255 <= n/128) + offset (2) */
        if ((uint8_t *)(lp + lit) + 16 + ((lit + ml) >> 7) > cp) { dc_lz_why = 2; dc_lz_est = (uint16_t)((cap >> 10) + 1u); return 0; }
        {   /* literals in groups of 4: up to 3 words past the run are copied (free space, overwritten later) */
            uint32_t *d = lp; const uint32_t *s = anc;
            lp += lit;
            do { uint32_t x0 = s[0], x1 = s[1], x2 = s[2], x3 = s[3]; d[0] = x0; d[1] = x1; d[2] = x2; d[3] = x3; d += 4; s += 4; } while (d < lp);
        }
        uint32_t big = off >= 128, b0 = off ^ ((off ^ (0x80 | off >> 8)) & -big);   /* offset: 1 byte, or 2 when >= 128 */
        if ((lit >= 15) | (ml >= 17)) {   /* extension bytes */
            *--cp = (uint8_t)((lit >= 15 ? 15 : lit) << 4 | (ml - 2 >= 15 ? 15 : ml - 2));
            if (lit >= 15) EMIT_EXT(lit - 15);
            cp[-1] = (uint8_t)b0; cp[-2] = (uint8_t)off; cp -= 1 + big;
            if (ml >= 17) EMIT_EXT(ml - 17);
        } else {
            cp[-1] = (uint8_t)(lit << 4 | (ml - 2)); cp[-2] = (uint8_t)b0; cp[-3] = (uint8_t)off; cp -= 2 + big;
        }
        ht[hsh(a[-2], a[-1])] = (uint16_t)((const uint8_t *)(a - 2) - src);
        ip = anc = a;
    }
    {
        uint32_t lit = (uint32_t)(wend - anc);
        if ((uint8_t *)(lp + lit) + 2 + (lit >> 7) > cp) { dc_lz_why = 2; dc_lz_est = (uint16_t)((cap >> 10) + 1u); return 0; }
        *--cp = (uint8_t)((lit >= 15 ? 15 : lit) << 4);
        if (lit >= 15) EMIT_EXT(lit - 15);
        lp = wcopy8(lp, anc, lit);
    }
    /* compact: control bytes (from the word below cp) down behind the literals */
    uint32_t *cs = (uint32_t *)((uintptr_t)cp & ~(uintptr_t)3), *ct = lp;
    uint32_t cw = (uint32_t)((uint32_t *)ce - cs);
    if (ct != cs) wcopy8(ct, cs, cw);
    return (uint32_t)((uint8_t *)(ct + cw) - dst);
}
static __attribute__((noinline)) uint32_t lz_compress_n(const uint8_t *src, uint32_t nw, uint8_t *dst, uint32_t cap) { return lz_compress_t(src, nw, dst, cap, 1); }
/* the same compressor all in C (tests/mem/zrtest.c: lz_seg_sh4 must give the same bytes and table) */
static __attribute__((noinline, unused)) uint32_t lz_compress_n_c(const uint8_t *src, uint32_t nw, uint8_t *dst, uint32_t cap) { return lz_compress_t(src, nw, dst, cap, 0); }
static uint32_t lz_compress(const uint8_t *src, uint8_t *dst, uint32_t cap) {
    if (probe_ok((const uint32_t *)src)) return lz_compress_n(src, N_W, dst, cap);
    dc_lz_why = 1;
    return 0;
}

#ifdef ZR_SH4
/* allocate (movca.l, no line fill) every destination cache line below p not yet allocated: the decoder writes each
 * page byte exactly once in ascending order and only reads below its output pointer */
#define ALLOC_TO(p) do { while (al < (uint8_t *)(p)) { register uint32_t r0_ __asm__("r0") = 0; \
    __asm__ volatile("movca.l %1,@%0" :: "r"(al), "z"(r0_) : "memory"); al += 32; } } while (0)
#else
#define ALLOC_TO(p) ((void)0)
#endif
#ifdef ZR_SH4
__attribute__((unused))   /* reference (host builds, tests/mem/zrtest.c); the DC uses lz_dec_sh4 below */
#endif
static void lz_decompress(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t out) {   /* out: bytes to write (page / sub-block) */
    const uint32_t *lp = (const uint32_t *)src;
    const uint8_t *cp = src + n;
    uint32_t *op = (uint32_t *)dst, *const end = op + out / 4;
#ifdef ZR_SH4
    uint8_t *al = dst;
#endif
    for (;;) {
        uint32_t t = *--cp, lit = t >> 4;
        if (lit) {
            if (lit == 15) { uint32_t b; do { b = *--cp; lit += b; } while (b == 255); }
            ALLOC_TO(op + lit); PREF(lp + 8);
            op = wcopy8(op, lp, lit); lp += lit;
        }
        if (op >= end) break;
        uint32_t b0 = cp[-1], big = b0 >> 7, off = b0 ^ ((b0 ^ ((b0 & 0x7F) << 8 | cp[-2])) & -big);
        cp -= 1 + big;
        uint32_t ml = (t & 15) + 2;
        if (ml == 17) { uint32_t b; do { b = *--cp; ml += b; } while (b == 255); }
        ALLOC_TO(op + ml);
        const uint32_t *m = op - off;
        if (off >= 8) op = wcopy8(op, m, ml);
        else if (off == 1) {
            uint32_t v = *m;
            for (; ml >= 8; ml -= 8, op += 8) { op[0] = v; op[1] = v; op[2] = v; op[3] = v; op[4] = v; op[5] = v; op[6] = v; op[7] = v; }
            while (ml--) *op++ = v;
        } else if (off >= 4) op = wcopy4(op, m, ml);
        else { while (ml--) { *op = *m++; op++; } }
    }
}

#ifdef ZR_SH4
/* SH-4 word-LZ decoder (format: dc_zram.c header). Included by dc_zram.c under ZR_SH4.
 * void lz_dec_sh4(const uint8_t *src (r4), uint32_t n (r5), uint8_t *dst (r6), uint32_t out (r7): bytes written, a multiple of 32)
 * Same output as lz_decompress. Fast path, taken by every sequence without extension bytes that ends at least 12 bytes
 * before the output end: the token's two lengths come from lz_dec_lut (bytes, -1 = extension), one bounds check covers
 * the whole sequence, its destination lines are allocated once (movca.l, no line fill), literals and matches move in
 * 4-word groups past their end ("wild", LZ4 style: the extra words are rewritten by the next sequence and never read
 * first -- a match reads only below the output pointer, offsets 1-3 are copied exactly), the literal stream is prefetched
 * a line ahead. Control bytes are read with displacements from r5 (token at r5 + 2). Anything else (extension bytes, the
 * last sequences, the final literal run) takes the exact slow path.
 * Registers: r4 lp, r5 control, r6 op, r7 end, r8 literal LUT, r9 literal bytes, r10 offset, r11 alloc pointer,
 * r12 match LUT, r13 match bytes, r14 end - 12, r0-r3 scratch. */
#define LZL(t) (((t) >> 4) == 15 ? 0xFF : ((t) >> 4) * 4)          /* literal bytes of token t, 0xFF = extension bytes */
#define LZM(t) (((t) & 15) == 15 ? 0xFF : (((t) & 15) + 2) * 4)    /* match bytes */
#define LZ4X(f, b) f(b), f((b) + 1), f((b) + 2), f((b) + 3)
#define LZ16X(f, b) LZ4X(f, b), LZ4X(f, (b) + 4), LZ4X(f, (b) + 8), LZ4X(f, (b) + 12)
#define LZ64X(f, b) LZ16X(f, b), LZ16X(f, (b) + 16), LZ16X(f, (b) + 32), LZ16X(f, (b) + 48)
#define LZ256X(f) LZ64X(f, 0), LZ64X(f, 64), LZ64X(f, 128), LZ64X(f, 192)
__attribute__((used, aligned(32))) const uint8_t lz_dec_lut[512] = { LZ256X(LZL), LZ256X(LZM) };
__asm__(
"    .section .text.lz_dec_sh4,\"ax\"\n"
"    .align 5\n"
"    .global _lz_dec_sh4\n"
"_lz_dec_sh4:\n"
"    mov.l   r8,@-r15\n"
"    mov.l   r9,@-r15\n"
"    mov.l   r10,@-r15\n"
"    mov.l   r11,@-r15\n"
"    mov.l   r12,@-r15\n"
"    mov.l   r13,@-r15\n"
"    mov.l   r14,@-r15\n"
"    mov.l   .Lzd_plut,r8\n"
"    mov     #1,r12\n"
"    shll8   r12\n"
"    add     r8,r12\n"
"    add     r4,r5\n"
"    add     #-3,r5\n"
"    add     r6,r7\n"
"    mov     r7,r14\n"
"    add     #-12,r14\n"
"    mov     r6,r11\n"
/* ---- fast path ---- */
".Lzd_tok:\n"
"    mov.b   @(2,r5),r0\n"
"    extu.b  r0,r0\n"
"    mov.b   @(r0,r8),r9\n"
"    mov.b   @(r0,r12),r13\n"
"    mov     r9,r0\n"
"    or      r13,r0\n"
"    cmp/pz  r0\n"
"    bf      .Lzd_slow\n"
"    mov     r6,r2\n"
"    add     r9,r2\n"
"    add     r13,r2\n"
"    cmp/hi  r14,r2\n"
"    bt      .Lzd_slow\n"
".Lzd_fa:\n"
"    cmp/hs  r2,r11\n"
"    bt      .Lzd_fad\n"
"    movca.l r0,@r11\n"
"    bra     .Lzd_fa\n"
"    add     #32,r11\n"
".Lzd_fad:\n"
"    tst     r9,r9\n"
"    bt/s    .Lzd_fm\n"
"    mov     r6,r1\n"
"    add     r9,r1\n"
".Lzd_fl:\n"
"    mov.l   @r4+,r0\n"
"    mov.l   @r4+,r3\n"
"    mov.l   @r4+,r10\n"
"    mov.l   @r4+,r13\n"
"    pref    @r4\n"
"    mov.l   r0,@r6\n"
"    mov.l   r3,@(4,r6)\n"
"    mov.l   r10,@(8,r6)\n"
"    mov.l   r13,@(12,r6)\n"
"    add     #16,r6\n"
"    cmp/hs  r1,r6\n"
"    bf      .Lzd_fl\n"
"    sub     r1,r6\n"
"    sub     r6,r4\n"
"    mov     r1,r6\n"
".Lzd_fm:\n"
"    mov.b   @(1,r5),r0\n"
"    cmp/pz  r0\n"
"    bf      .Lzd_fo2\n"
"    add     #-2,r5\n"
"    tst     #124,r0\n"
"    bt/s    .Lzd_fsm\n"
"    shll2   r0\n"
".Lzd_fo:\n"
"    mov     r6,r3\n"
"    sub     r0,r3\n"
".Lzd_fm4:\n"
"    mov.l   @r3+,r0\n"
"    mov.l   @r3+,r1\n"
"    mov.l   @r3+,r9\n"
"    mov.l   @r3+,r10\n"
"    mov.l   r0,@r6\n"
"    mov.l   r1,@(4,r6)\n"
"    mov.l   r9,@(8,r6)\n"
"    mov.l   r10,@(12,r6)\n"
"    add     #16,r6\n"
"    cmp/hs  r2,r6\n"
"    bf      .Lzd_fm4\n"
"    bra     .Lzd_tok\n"
"    mov     r2,r6\n"
".Lzd_fo2:\n"
"    and     #127,r0\n"
"    shll8   r0\n"
"    mov     r0,r10\n"
"    mov.b   @r5,r0\n"
"    extu.b  r0,r0\n"
"    or      r10,r0\n"
"    add     #-3,r5\n"
"    bra     .Lzd_fo\n"
"    shll2   r0\n"
".Lzd_fsm:\n"
"    mov     r6,r3\n"
"    sub     r0,r3\n"
"    cmp/eq  #4,r0\n"
"    bf      .Lzd_fw\n"
"    mov.l   @r3,r0\n"
".Lzd_ff:\n"
"    mov.l   r0,@r6\n"
"    mov.l   r0,@(4,r6)\n"
"    mov.l   r0,@(8,r6)\n"
"    mov.l   r0,@(12,r6)\n"
"    add     #16,r6\n"
"    cmp/hs  r2,r6\n"
"    bf      .Lzd_ff\n"
"    bra     .Lzd_tok\n"
"    mov     r2,r6\n"
".Lzd_fw:\n"
"    mov.l   @r3+,r0\n"
"    mov.l   r0,@r6\n"
"    add     #4,r6\n"
"    cmp/hs  r2,r6\n"
"    bf      .Lzd_fw\n"
"    bra     .Lzd_tok\n"
"    nop\n"
/* ---- slow path: one sequence with extension bytes or near the output end (r9 / r13: LUT lengths, -1 = extension
 * bytes follow). Copies are wild 4-word groups while the sequence ends at least 12 bytes before the end, else exact. ---- */
".Lzd_slow:\n"
"    add     #2,r5\n"
"    cmp/pz  r9\n"
"    bt      .Lzs_l\n"
"    mov     #15,r9\n"
".Lzs_lx:\n"
"    add     #-1,r5\n"
"    mov.b   @r5,r0\n"
"    cmp/eq  #-1,r0\n"
"    extu.b  r0,r0\n"
"    bt/s    .Lzs_lx\n"
"    add     r0,r9\n"
"    shll2   r9\n"
".Lzs_l:\n"
"    mov     r6,r1\n"
"    add     r9,r1\n"
".Lzs_la:\n"
"    cmp/hs  r1,r11\n"
"    bt      .Lzs_lad\n"
"    movca.l r0,@r11\n"
"    bra     .Lzs_la\n"
"    add     #32,r11\n"
".Lzs_lad:\n"
"    cmp/hi  r14,r1\n"
"    bt      .Lzs_lx4\n"
"    tst     r9,r9\n"
"    bt      .Lzs_off\n"
".Lzs_lw:\n"
"    mov.l   @r4+,r0\n"
"    mov.l   @r4+,r2\n"
"    mov.l   @r4+,r9\n"
"    mov.l   @r4+,r10\n"
"    pref    @r4\n"
"    mov.l   r0,@r6\n"
"    mov.l   r2,@(4,r6)\n"
"    mov.l   r9,@(8,r6)\n"
"    mov.l   r10,@(12,r6)\n"
"    add     #16,r6\n"
"    cmp/hs  r1,r6\n"
"    bf      .Lzs_lw\n"
"    sub     r1,r6\n"
"    sub     r6,r4\n"
"    bra     .Lzs_off\n"
"    mov     r1,r6\n"
".Lzs_lx4:\n"
"    mov     r1,r3\n"
"    add     #-16,r3\n"
".Lzs_lg:\n"
"    cmp/hi  r3,r6\n"
"    bt      .Lzs_lt\n"
"    mov.l   @r4+,r0\n"
"    mov.l   @r4+,r2\n"
"    mov.l   @r4+,r9\n"
"    mov.l   @r4+,r10\n"
"    pref    @r4\n"
"    mov.l   r0,@r6\n"
"    mov.l   r2,@(4,r6)\n"
"    mov.l   r9,@(8,r6)\n"
"    mov.l   r10,@(12,r6)\n"
"    bra     .Lzs_lg\n"
"    add     #16,r6\n"
".Lzs_lt:\n"
"    cmp/hs  r1,r6\n"
"    bt      .Lzs_le\n"
"    mov.l   @r4+,r0\n"
"    mov.l   r0,@r6\n"
"    bra     .Lzs_lt\n"
"    add     #4,r6\n"
".Lzs_le:\n"
"    cmp/hs  r7,r6\n"
"    bf      .Lzs_off\n"
"    bra     .Lzd_done\n"
"    nop\n"
".Lzs_off:\n"
"    add     #-1,r5\n"
"    mov.b   @r5,r0\n"
"    cmp/pz  r0\n"
"    bt/s    .Lzs_o1\n"
"    extu.b  r0,r10\n"
"    and     #127,r0\n"
"    shll8   r0\n"
"    add     #-1,r5\n"
"    mov.b   @r5,r10\n"
"    extu.b  r10,r10\n"
"    or      r0,r10\n"
".Lzs_o1:\n"
"    shll2   r10\n"
"    cmp/pz  r13\n"
"    bt      .Lzs_m\n"
"    mov     #17,r13\n"
".Lzs_mx:\n"
"    add     #-1,r5\n"
"    mov.b   @r5,r0\n"
"    cmp/eq  #-1,r0\n"
"    extu.b  r0,r0\n"
"    bt/s    .Lzs_mx\n"
"    add     r0,r13\n"
"    shll2   r13\n"
".Lzs_m:\n"
"    mov     r6,r2\n"
"    add     r13,r2\n"
"    mov     #96,r0\n"
"    cmp/hs  r0,r13\n"
"    bt      .Lzg\n"
".Lzs_ma:\n"
"    cmp/hs  r2,r11\n"
"    bt      .Lzs_mad\n"
"    movca.l r0,@r11\n"
"    bra     .Lzs_ma\n"
"    add     #32,r11\n"
".Lzs_mad:\n"
"    mov     r6,r3\n"
"    sub     r10,r3\n"
"    add     #-3,r5\n"
"    mov     r10,r0\n"
"    cmp/hi  r14,r2\n"
"    bt      .Lzs_xm\n"
"    cmp/eq  #4,r0\n"
"    bt      .Lzs_wf\n"
"    mov     #16,r1\n"
"    cmp/hs  r1,r0\n"
"    bf      .Lzs_mw\n"
".Lzs_wm:\n"
"    mov.l   @r3+,r0\n"
"    mov.l   @r3+,r1\n"
"    mov.l   @r3+,r9\n"
"    mov.l   @r3+,r10\n"
"    mov.l   r0,@r6\n"
"    mov.l   r1,@(4,r6)\n"
"    mov.l   r9,@(8,r6)\n"
"    mov.l   r10,@(12,r6)\n"
"    add     #16,r6\n"
"    cmp/hs  r2,r6\n"
"    bf      .Lzs_wm\n"
"    bra     .Lzd_tok\n"
"    mov     r2,r6\n"
".Lzs_wf:\n"
"    mov.l   @r3,r0\n"
".Lzs_wf4:\n"
"    mov.l   r0,@r6\n"
"    mov.l   r0,@(4,r6)\n"
"    mov.l   r0,@(8,r6)\n"
"    mov.l   r0,@(12,r6)\n"
"    add     #16,r6\n"
"    cmp/hs  r2,r6\n"
"    bf      .Lzs_wf4\n"
"    bra     .Lzd_tok\n"
"    mov     r2,r6\n"
".Lzs_xm:\n"
"    mov     r2,r1\n"
"    add     #-16,r1\n"
"    cmp/eq  #4,r0\n"
"    bt      .Lzs_xf\n"
"    mov     #16,r9\n"
"    cmp/hs  r9,r0\n"
"    bf      .Lzs_mw\n"
".Lzs_xg:\n"
"    cmp/hi  r1,r6\n"
"    bt      .Lzs_mw\n"
"    mov.l   @r3+,r0\n"
"    mov.l   @r3+,r9\n"
"    mov.l   @r3+,r10\n"
"    mov.l   @r3+,r13\n"
"    mov.l   r0,@r6\n"
"    mov.l   r9,@(4,r6)\n"
"    mov.l   r10,@(8,r6)\n"
"    mov.l   r13,@(12,r6)\n"
"    bra     .Lzs_xg\n"
"    add     #16,r6\n"
".Lzs_xf:\n"
"    mov.l   @r3,r0\n"
".Lzs_xf4:\n"
"    cmp/hi  r1,r6\n"
"    bt      .Lzs_xft\n"
"    mov.l   r0,@r6\n"
"    mov.l   r0,@(4,r6)\n"
"    mov.l   r0,@(8,r6)\n"
"    mov.l   r0,@(12,r6)\n"
"    bra     .Lzs_xf4\n"
"    add     #16,r6\n"
".Lzs_xft:\n"
"    cmp/hs  r2,r6\n"
"    bt      .Lzs_end\n"
"    mov.l   r0,@r6\n"
"    bra     .Lzs_xft\n"
"    add     #4,r6\n"
".Lzs_mw:\n"
"    cmp/hs  r2,r6\n"
"    bt      .Lzs_end\n"
"    mov.l   @r3+,r0\n"
"    mov.l   r0,@r6\n"
"    bra     .Lzs_mw\n"
"    add     #4,r6\n"
".Lzs_end:\n"
"    bra     .Lzd_tok\n"
"    nop\n"
/* ---- a match of 96 bytes or more: line by line, each line allocated right before its words (allocated all at once, a match
 * longer than the cache pushed its own lines out again before they were written: 97,000 of 420,000 cycles in 0x4E). The words up to
 * the first line boundary lie in a line that is allocated already. r13 end of the whole lines, r2 end of the match ---- */
".Lzg:\n"
"    add     #-3,r5\n"
"    mov     r6,r3\n"
"    sub     r10,r3\n"
".Lzg_h:\n"
"    mov     r6,r0\n"
"    tst     #31,r0\n"
"    bt      .Lzg_a\n"
"    mov.l   @r3+,r1\n"
"    mov.l   r1,@r6\n"
"    bra     .Lzg_h\n"
"    add     #4,r6\n"
".Lzg_a:\n"
"    mov     #-32,r13\n"
"    and     r2,r13\n"  /* the end of the last whole line: two of them at least */
"    mov     r10,r0\n"
"    cmp/eq  #12,r0\n"
"    bt      .Lzg_3\n"
"    mov     #16,r1\n"
"    cmp/hs  r1,r0\n"
"    bt      .Lzg_c\n"
"    mov.l   @r3+,r0\n"  /* one or two words again and again: the pair in dr0 */
"    movca.l r0,@r6\n"
"    mov.l   @r3,r1\n"
"    mov.l   r1,@(4,r6)\n"
"    fschg\n"
"    fmov.d  @r6,dr0\n"
".Lzg_p:\n"
"    movca.l r0,@r6\n"
"    add     #32,r6\n"
"    fmov.d  dr0,@-r6\n"
"    fmov.d  dr0,@-r6\n"
"    fmov.d  dr0,@-r6\n"
"    fmov.d  dr0,@-r6\n"
"    add     #32,r6\n"
"    cmp/hs  r13,r6\n"
"    bf      .Lzg_p\n"
"    fschg\n"
"    mov     r6,r3\n"
"    bra     .Lzg_t\n"
"    sub     r10,r3\n"
".Lzg_3:\n"
"    movca.l r0,@r6\n"  /* three words: a line of them, from there on the same as six */
"    mov     #8,r1\n"
".Lzg_3l:\n"
"    mov.l   @r3+,r0\n"
"    mov.l   r0,@r6\n"
"    dt      r1\n"
"    bf/s    .Lzg_3l\n"
"    add     #4,r6\n"
"    mov     r6,r3\n"
"    add     #-24,r3\n"
".Lzg_c:\n"
"    mov.l   @r3+,r0\n"
"    mov.l   @r3+,r1\n"
"    mov.l   @r3+,r9\n"
"    mov.l   @r3+,r10\n"
"    movca.l r0,@r6\n"
"    mov.l   r1,@(4,r6)\n"
"    mov.l   r9,@(8,r6)\n"
"    mov.l   r10,@(12,r6)\n"
"    mov.l   @r3+,r0\n"
"    mov.l   @r3+,r1\n"
"    mov.l   @r3+,r9\n"
"    mov.l   @r3+,r10\n"
"    mov.l   r0,@(16,r6)\n"
"    mov.l   r1,@(20,r6)\n"
"    mov.l   r9,@(24,r6)\n"
"    mov.l   r10,@(28,r6)\n"
"    add     #32,r6\n"
"    cmp/hs  r13,r6\n"
"    bf      .Lzg_c\n"
".Lzg_t:\n"
"    mov     r6,r11\n"  /* the words behind the last whole line */
"    cmp/hs  r2,r6\n"
"    bt      .Lzg_e\n"
"    movca.l r0,@r11\n"
"    add     #32,r11\n"
".Lzg_tl:\n"
"    mov.l   @r3+,r0\n"
"    mov.l   r0,@r6\n"
"    add     #4,r6\n"
"    cmp/hs  r2,r6\n"
"    bf      .Lzg_tl\n"
".Lzg_e:\n"
"    bra     .Lzd_tok\n"
"    nop\n"
".Lzd_done:\n"
"    mov.l   @r15+,r14\n"
"    mov.l   @r15+,r13\n"
"    mov.l   @r15+,r12\n"
"    mov.l   @r15+,r11\n"
"    mov.l   @r15+,r10\n"
"    mov.l   @r15+,r9\n"
"    rts\n"
"    mov.l   @r15+,r8\n"
"    .align 2\n"
".Lzd_plut:\n"
"    .long   _lz_dec_lut\n"
"    .previous\n"
);
void lz_dec_sh4(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t out);
#endif

/* ---- rate line: "zram: rate" every ~2 s while the codec is in use (thread context; stats updated in any context) ---- */
static uint32_t zv_out, zv_back;           /* VRAM zframes yielded / added back (i25, block store below) */
#ifdef _arch_dreamcast
static struct { uint32_t c, cref, d, p; uint64_t cns, dns, cout, pns; } zt;
#ifndef DC_NOSTATS
static typeof(zt) zt_last;
static char *put_s(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u(char *p, const char *label, uint32_t v) {   /* label + decimal; no stdio formatting (2 KiB stack) */
    p = put_s(p, label);
    char t[10]; int n = 0;
    do { t[n++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (n) *p++ = t[--n];
    return p;
}
static void *zr_rate_thread(void *a) {
    (void)a;
    static char line[224];
    uint64_t t_last = timer_ns_gettime64();
    for (;;) {
        thd_sleep(2000);
        int o = irq_disable();
        typeof(zt) s = zt;
        irq_restore(o);
        uint64_t now = timer_ns_gettime64();
        uint32_t ms = (uint32_t)((now - t_last) / 1000000u);
        uint32_t c = s.c - zt_last.c, r = s.cref - zt_last.cref, d = s.d - zt_last.d, pc = s.p - zt_last.p;
        uint64_t cns = s.cns - zt_last.cns, dns = s.dns - zt_last.dns, cout = s.cout - zt_last.cout, pns = s.pns - zt_last.pns;
        zt_last = s; t_last = now;
        if (!(c | d | pc) || !ms) continue;
        char *p = put_u(line, "zram: rate ", ms);
        p = put_u(p, " ms: store ", c * 1000u / ms);
        p = put_u(p, "/s ", c ? (uint32_t)(cns / 1000u / c) : 0);
        p = put_u(p, " us avg (refused ", r);
        p = put_u(p, ", out ", c > r ? (uint32_t)(cout / (c - r)) : 0);
        p = put_u(p, " B avg), restore ", d * 1000u / ms);
        p = put_u(p, "/s ", d ? (uint32_t)(dns / 1000u / d) : 0);
        p = put_u(p, " us avg; patch sub-blocks ", pc * 1000u / ms);
        p = put_u(p, "/s ", pc ? (uint32_t)(pns / 1000u / pc) : 0);
        p = put_u(p, " us avg; cpu ", (uint32_t)((cns + dns + pns) / 1000u / ms));
        p = put_s(p, " ms/s");
        {   /* VRAM zframes (src/mem/dc_zvram.c): KiB of 2 KiB blocks in use / all (RAM zframes: the anon store line) */
            uint32_t vt;
            int o2 = irq_disable();
            uint32_t vu = dc_zr_vblocks(&vt);
            irq_restore(o2);
            if (vt || zv_out) {
                p = put_u(p, "; vram ", vu * 2u); p = put_u(p, " of ", vt * 2u);
                p = put_u(p, " KiB (yielded ", zv_out); p = put_u(p, ", back ", zv_back); p = put_u(p, ", lent ", dc_zr_vlent()); p = put_s(p, ")");
            }
        }
        p = put_s(p, "\n"); *p = 0;
        fputs(line, stdout); fflush(stdout);
    }
    return NULL;
}
__attribute__((constructor)) static void zr_rate_ctor(void) {
    static kthread_attr_t at = { .create_detached = true, .stack_size = 2048, .prio = PRIO_DEFAULT, .label = "zram-rate", .disable_tls = true };
    thd_create_ex(&at, zr_rate_thread, NULL);
}
#endif
uint32_t dc_lz_compress(const uint8_t *src, uint8_t *dst, uint32_t cap) {
    uint64_t t0 = DC_STAT_NS();
    uint32_t n = lz_compress(src, dst, cap);
    zt.cns += DC_STAT_NS() - t0; zt.c++;
    if (n) zt.cout += n; else if (!dc_lz_aborted) zt.cref++;
    return n;
}
void dc_lz_decompress(const uint8_t *src, uint32_t n, uint8_t *dst) {
    uint64_t t0 = DC_STAT_NS();
    lz_dec_sh4(src, n, dst, DC_ZR_PAGE);
    zt.dns += DC_STAT_NS() - t0; zt.d++;
}
uint32_t dc_lz_compress_n(const uint8_t *src, uint32_t bytes, uint8_t *dst, uint32_t cap) {
    uint64_t t0 = DC_STAT_NS();
    uint32_t n = lz_compress_n(src, bytes / 4, dst, cap);
    zt.pns += DC_STAT_NS() - t0; zt.p++;
    return n;
}
void dc_lz_decompress_n(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t bytes) {
    uint64_t t0 = DC_STAT_NS();
    lz_dec_sh4(src, n, dst, bytes);
    zt.dns += DC_STAT_NS() - t0;
}
#else
uint32_t dc_lz_compress(const uint8_t *src, uint8_t *dst, uint32_t cap) { return lz_compress(src, dst, cap); }
void dc_lz_decompress(const uint8_t *src, uint32_t n, uint8_t *dst) { lz_decompress(src, n, dst, DC_ZR_PAGE); }
uint32_t dc_lz_compress_n(const uint8_t *src, uint32_t bytes, uint8_t *dst, uint32_t cap) { return lz_compress_n(src, bytes / 4, dst, cap); }
void dc_lz_decompress_n(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t bytes) { lz_decompress(src, n, dst, bytes); }
#endif

void dc_lz_decompress_bad(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t bytes) {   /* lz_decompress, every step bounded */
    const uint8_t *lp = src, *cp = src + n;
    uint32_t *const base = (uint32_t *)(void *)dst, *op = base, *const end = base + bytes / 4;
#define NEXTB() (cp > lp ? *--cp : (stop = 1, 0u))
    for (int stop = 0; !stop && op < end; ) {
        uint32_t t = NEXTB(), b, lit = t >> 4;
        if (lit == 15) do { b = NEXTB(); lit += b; } while (b == 255);
        for (; lit && op < end && cp - lp >= 4; lit--, lp += 4) *op++ = *(const uint32_t *)(const void *)lp;
        if (lit || op >= end || stop) break;
        uint32_t off = NEXTB(), ml = (t & 15) + 2;
        if (off & 0x80) off = (off & 0x7F) << 8 | NEXTB();
        if (ml == 17) do { b = NEXTB(); ml += b; } while (b == 255);
        if (!off || off > (uint32_t)(op - base)) break;
        for (; ml && op < end; ml--, op++) *op = op[-(int32_t)off];
    }
#undef NEXTB
    while (op < end) *op++ = 0;
}
/* ---- block store ----
 * A compressed page is a chain of 2 KiB blocks in "zframes" (pool frames cut into 32 blocks); the chain links and the
 * handle table live in the metadata area given to dc_zr_init (the unused half of dc_vmem's compress scratch frame, so
 * no KOS heap). Waste is under one block per page (the slab of equal slots per frame class it replaces left 31% of its
 * zframes unused in the Dragon Road load: 2158 KiB packed in 49 zframes). Blocks are taken from the fullest zframes
 * first, so a zframe empties out (dc_zr_reap gives it back to the pool) instead of every zframe staying part used.
 * VRAM zframes (src/mem/dc_zvram.c, registered by dc_zr_init) are filled before any pool zframe, are never reaped (they
 * are not pool frames) and are only reached through zb_put / zb_get: no direct pointer (dc_zr_ptr NULL). i25: under
 * texture pressure one leaves the store (dc_zr_vyield: emptied into the others first) and comes back later (dc_zr_vadd). */
#define ZB DC_ZR_BLOCK
#define ZBPF 32u
#define NZF 192
#define NENT DC_ZR_NENT
#define BEND 0xFFFFu
static uint32_t zfp[NZF], zfm[NZF];        /* zframe P1 address (0 = unused); free-block mask (bit set = free) */
static uint8_t zfn[NZF];                   /* free blocks */
static uint8_t zfv[NZF];                   /* 1 = VRAM zframe (src/mem/dc_zvram.c), 2 = lent VRAM zframe (dc_zr_vlend) */
#include "dc_zvram.h"                      /* DC_ZV_MAX; the functions are weak below */
extern uint32_t dc_zvram_frames(uint32_t *a) __attribute__((weak));               /* src/mem/dc_zvram.c (absent in */
extern int dc_zvram_write(void *vdst, const void *src, uint32_t n) __attribute__((weak));   /* tests: no VRAM zframes) */
extern void dc_zvram_read(void *dst, const void *vsrc, uint32_t n) __attribute__((weak));
extern void dc_zvram_read2(void *dst, const void *vsrc, uint32_t n) __attribute__((weak));
#include "dc_coldsum.h"                    /* sum_run */
#include "../platform/dc_hwwatch.h"        /* dc_perf_vf */
static uint32_t esum[DC_ZR_NENT];          /* handle -> sum of its bytes as given to dc_zr_put */
static uint32_t evr[DC_ZR_NENT / 32];      /* handles with bytes that were in VRAM since their last check (dc_zr_data) */
static uint16_t *bnext;                    /* [NZF * ZBPF] next block of the chain, BEND = last */
static struct zent { uint16_t len, first; } *ent;   /* [NENT] handle -> length, first block; len 0 = unused */
static uint32_t nzf_used, nzv, nzl, bfree, vfree, efree_hint = 1;   /* vfree: free blocks in VRAM zframes; nzl: lent ones */
static int zf_add(uint32_t a, int vram) {
    int z = 0;
    while (z < NZF && zfp[z]) z++;
    if (z == NZF) return 0;
    zfp[z] = a; zfm[z] = 0xFFFFFFFFu; zfn[z] = ZBPF; zfv[z] = (uint8_t)vram;
    nzf_used++; bfree += ZBPF; nzv += vram != 0; nzl += vram == 2; vfree += vram ? ZBPF : 0u;
    return 1;
}
_Static_assert(NZF * ZBPF * 2 + NENT * sizeof(struct zent) == DC_ZR_META, "DC_ZR_META");
int dc_zr_init(void *meta, uint32_t bytes) {
    if (bytes < NZF * ZBPF * 2 + NENT * sizeof *ent) return -1;
    bnext = (uint16_t *)meta; ent = (struct zent *)(void *)((uint8_t *)meta + NZF * ZBPF * 2);
    memset(ent, 0, NENT * sizeof *ent);
    uint32_t va[DC_ZV_MAX], vn = !nzv && dc_zvram_frames ? dc_zvram_frames(va) : 0;
    for (uint32_t k = 0; k < vn; k++) zf_add(va[k], 1);   /* the store's own zframes (dc_zr_vyield: under texture pressure) */
    return 0;
}
static inline uint8_t *blk_p(uint32_t b) { return (uint8_t *)(uintptr_t)zfp[b >> 5] + (b & 31u) * ZB; }
static inline int zb_put(uint32_t b, const uint8_t *src, uint32_t n) {   /* n bytes to block b's start; 0 = VRAM did not take them */
    if (zfv[b >> 5]) return dc_zvram_write(blk_p(b), src, n);
    memcpy(blk_p(b), src, n);
    return 1;
}
static inline void zb_get(uint8_t *dst, uint32_t b, uint32_t off, uint32_t n) {   /* bytes [off, off + n) of block b */
    if (zfv[b >> 5]) dc_zvram_read(dst, blk_p(b) + off, n); else memcpy(dst, blk_p(b) + off, n);
}
static inline uint32_t zrank(int z) { return zfn[z] + (zfv[z] ? 0u : 64u); }   /* lower = filled first: VRAM, then fullest */
int dc_zr_fits(uint32_t len) { return (len + ZB - 1) / ZB <= bfree; }
void dc_zr_addframe(uint32_t p1) { zf_add(p1, 0); }
static int zexcl = -1;                     /* zframe dc_zr_compact is emptying: no new blocks there */
/* a chain of nb blocks; BEND = no room. While the VRAM zframes have nb free blocks, any of theirs (consecutive blocks buy
 * nothing there: dc_zr_ptr is NULL for VRAM). Else nb consecutive free blocks in the fullest zframe that has them (one
 * copy, and dc_zr_ptr needs no gather; a VRAM zframe cannot have nb then), else blocks from VRAM, then from the fullest
 * pool zframes. */
static uint32_t blk_alloc(uint32_t nb) {
    if (nb > bfree - (zexcl >= 0 ? zfn[zexcl] : 0u)) return BEND;
    int best = -1;
    uint32_t bs = 0, first = BEND, prev = BEND;
    if (nb > vfree) for (int z = 0; z < NZF; z++) {
        if (!zfp[z] || z == zexcl || zfn[z] < nb || (best >= 0 && zfn[z] >= zfn[best])) continue;
        uint32_t m = zfm[z], run = m;
        for (uint32_t k = 1; k < nb && run; k++) run &= m >> k;   /* bit s: blocks s .. s + nb - 1 free */
        if (run) { best = z; bs = (uint32_t)__builtin_ctz(run); }
    }
    if (best >= 0) {
        uint32_t b0 = ((uint32_t)best << 5) | bs;
        zfm[best] &= ~(((nb == 32 ? 0u : 1u << nb) - 1u) << bs); zfn[best] -= (uint8_t)nb; bfree -= nb;
        for (uint32_t k = 0; k + 1 < nb; k++) bnext[b0 + k] = (uint16_t)(b0 + k + 1);
        bnext[b0 + nb - 1] = BEND;
        return b0;
    }
    for (uint32_t k = 0; k < nb; k++) {
        best = -1;
        for (int z = 0; z < NZF; z++) if (zfp[z] && zfn[z] && z != zexcl && (best < 0 || zrank(z) < zrank(best))) best = z;
        uint32_t sb = (uint32_t)__builtin_ctz(zfm[best]), b = ((uint32_t)best << 5) | sb;
        zfm[best] &= ~(1u << sb); zfn[best]--; bfree--; vfree -= zfv[best] != 0;
        bnext[b] = BEND;
        if (prev == BEND) first = b; else bnext[prev] = (uint16_t)b;
        prev = b;
    }
    return first;
}
static inline void blk_free1(uint32_t b) { zfm[b >> 5] |= 1u << (b & 31u); zfn[b >> 5]++; bfree++; vfree += zfv[b >> 5] != 0; }
static void blk_free(uint32_t b, uint32_t len) {
    for (uint32_t o = 0; o < len; o += ZB) {
        uint32_t nx = bnext[b];
        blk_free1(b);
        b = nx;
    }
}
uint16_t dc_zr_put(const uint8_t *src, uint32_t len) {
    uint32_t nb = (len + ZB - 1) / ZB, e;
    if (!len || len > 0xFFFFu || nb > bfree) return 0;
    for (e = efree_hint; e < NENT && ent[e].len; e++) ;
    if (e >= NENT) for (e = 1; e < NENT && ent[e].len; e++) ;
    if (e >= NENT) return 0;
    uint32_t b = blk_alloc(nb);
    if (b == BEND) return 0;
    efree_hint = e + 1;
    ent[e].first = (uint16_t)b; ent[e].len = (uint16_t)len;
    evr[e >> 5] &= ~(1u << (e & 31u));
    uint32_t sa = 0, sb = 0, hold = BEND;            /* hold: blocks that did not take the data, taken until the end */
    uint16_t *lk = &ent[e].first;                    /* the link to the current block */
    for (uint32_t o = 0; o < len; o += ZB, lk = &bnext[*lk]) {
        const uint32_t n = len - o < ZB ? len - o : ZB;
        while (!zb_put(b = *lk, src + o, n)) {       /* this block's VRAM does not keep the data: another block */
            const uint32_t b2 = blk_alloc(1);
            if (b2 == BEND) { blk_free(ent[e].first, len); ent[e].len = 0; e = 0; goto out; }
            bnext[b2] = bnext[b]; *lk = (uint16_t)b2;
            bnext[b] = (uint16_t)hold; hold = b;
        }
        if (zfv[b >> 5]) evr[e >> 5] |= 1u << (e & 31u);
        sum_run(&sa, &sb, src + o, n);               /* (in the cache now) */
    }
    esum[e] = sum_fin(sa, sb);
out:
    for (uint32_t nx; hold != BEND; hold = nx) { nx = bnext[hold]; blk_free1(hold); }
    return (uint16_t)e;
}
/* Compaction (anon_evict, idle time): the blocks in use in the pool zframe with the fewest blocks in use move to free
 * blocks of the other zframes (blk_alloc: VRAM first), so it empties and dc_zr_reap gives it back to the pool. Holes left
 * by freed copies otherwise keep whole zframes (b52 DR: 1.64 MiB of copies and deltas in 32 zframes = 2 MiB). Only when
 * the other zframes have room for all of its blocks. A handle whose blocks are all in that zframe moves whole (blk_alloc
 * may give it consecutive blocks); in a chain that also has blocks elsewhere (VRAM, other zframes) only the blocks in
 * that zframe move. Compaction never empties a VRAM zframe (they are not pool frames); dc_zr_vyield does, with the same
 * moves (zf_empty: a VRAM source block is read over the 64-bit bus, VRAM to VRAM through 256 B on the stack).
 * 1 = a zframe emptied. IRQs off. */
uint32_t dc_zr_free_blocks(void) { return bfree; }
static __attribute__((noinline)) int blk_vv(uint8_t *d, const uint8_t *s, uint32_t n) {   /* VRAM -> VRAM (yield only: */
    uint8_t t[256] __attribute__((aligned(32)));                                          /* not on the fault path stack) */
    int ok = 1;
    for (uint32_t o = 0; o < n && ok; o += sizeof t) {
        uint32_t k = n - o < sizeof t ? n - o : (uint32_t)sizeof t;
        dc_zvram_read2(t, s + o, k);
        ok = dc_zvram_write(d + o, t, k);
    }
    return ok;
}
/* n bytes from block ob's start -> block b of handle e; 0 = VRAM did not take them (ob is as it was). Read twice from
 * VRAM: a misread copied on would be damage. The handle's sum stays the one of the bytes put, so damage already there
 * is still found (evr). */
static inline int blk_move(uint32_t e, uint32_t b, uint32_t ob, uint32_t n) {
    if (zfv[b >> 5]) evr[e >> 5] |= 1u << (e & 31u);
    if (!zfv[ob >> 5]) return zb_put(b, blk_p(ob), n);
    if (zfv[b >> 5]) return blk_vv(blk_p(b), blk_p(ob), n);
    dc_zvram_read2(blk_p(b), blk_p(ob), n);
    return 1;
}
static void zf_empty(int z) {                            /* zexcl == z: its blocks in use to free blocks elsewhere */
    for (uint32_t e = 1; e < NENT && zfn[z] < ZBPF; e++) {
        uint32_t len = ent[e].len, ob = ent[e].first, in = 0, all = 1;
        if (!len) continue;
        for (uint32_t o = 0; o < len; o += ZB, ob = bnext[ob]) { uint32_t i = (ob >> 5) == (uint32_t)z; in |= i; all &= i; }
        if (!in) continue;
        if (all) {
            uint32_t nb = blk_alloc((len + ZB - 1) / ZB), b = nb;
            int ok = 1;
            if (nb == BEND) break;
            ob = ent[e].first;
            for (uint32_t o = 0; o < len && ok; o += ZB, ob = bnext[ob], b = bnext[b]) ok = blk_move(e, b, ob, len - o < ZB ? len - o : ZB);
            if (!ok) { blk_free(nb, len); continue; }        /* it stays: the zframe is not empty, the callers try again */
            blk_free(ent[e].first, len);
            ent[e].first = (uint16_t)nb;
            continue;
        }
        uint16_t *lk = &ent[e].first;                    /* the link to the current block */
        for (uint32_t o = 0; o < len; o += ZB, lk = &bnext[*lk]) {
            uint32_t ob1 = *lk, b;
            if ((ob1 >> 5) != (uint32_t)z) continue;
            if ((b = blk_alloc(1)) == BEND) { e = NENT; break; }
            if (!blk_move(e, b, ob1, len - o < ZB ? len - o : ZB)) { blk_free1(b); continue; }
            bnext[b] = bnext[ob1]; *lk = (uint16_t)b;
            blk_free1(ob1);
        }
    }
}
int dc_zr_excl(void) { return zexcl >= 0; }
int dc_zr_compact(void) {                 /* never inside a yield's exclusion: its blocks would move into the leaving zframe */
    int z = -1;
    if (zexcl >= 0) return 0;
    for (int k = 0; k < NZF; k++) if (zfp[k] && !zfv[k] && zfn[k] < ZBPF && (z < 0 || zfn[k] > zfn[z])) z = k;
    if (z < 0 || bfree - zfn[z] < ZBPF - zfn[z]) return 0;
    zexcl = z;
    zf_empty(z);
    zexcl = -1;
    return zfn[z] == ZBPF;
}
/* VRAM yield (i25; src/mem/dc_vmem.c dc_vm_zv_yield for src/mem/dc_zvram.c dc_zvram_release, IRQs off): the VRAM zframe
 * with the fewest blocks in use takes no new blocks (zexcl) and is emptied into free blocks of the others (blk_alloc:
 * other VRAM zframes first, then pool zframes), then leaves the store. Returns its VRAM address; 0 with *need = blocks
 * still missing elsewhere (the caller adds pool zframes and asks again: the zframe stays excluded until it leaves or
 * dc_zr_vabort); 0 with *need = 0: no VRAM zframe left. dc_zr_vadd: a VRAM zframe (back) into the store, 0 = no slot. */
static uint32_t zv_leave(int z, uint32_t *need) {      /* zexcl == z (VRAM): its blocks elsewhere, then out of the store */
    uint32_t used = ZBPF - zfn[z], room = bfree - zfn[z];
    if (room < used) { *need = used - room; return 0; }
    zf_empty(z);
    if (zfn[z] != ZBPF) { *need = ZBPF - zfn[z]; return 0; }
    uint32_t a = zfp[z];
    nzl -= zfv[z] == 2;
    zfp[z] = 0; zfm[z] = 0; zfn[z] = 0; zfv[z] = 0;
    nzf_used--; nzv--; bfree -= ZBPF; vfree -= ZBPF;
    zexcl = -1;
    return a;
}
uint32_t dc_zr_vyield(uint32_t *need) {                 /* texture pressure: zvram zframes only, never a lent one */
    int z = zexcl >= 0 && zfv[zexcl] == 1 ? zexcl : -1;
    if (z < 0) for (int k = 0; k < NZF; k++) if (zfp[k] && zfv[k] == 1 && (z < 0 || zfn[k] > zfn[z])) z = k;
    *need = 0;
    if (z < 0) return 0;
    zexcl = z;
    uint32_t a = zv_leave(z, need);
    zv_out += a != 0;
    return a;
}
/* Lent VRAM (plan item A, src/mem/dc_cold.c play_watch): the L2-head slots of code pages pinned in RAM for stage play
 * join the store as zframes (zfv 2) that texture pressure never takes (dc_zr_vyield). dc_zr_vtake(a): that zframe out
 * again, the same protocol as dc_zr_vyield (0 with *need = blocks missing elsewhere: add pool frames and ask again, or
 * dc_zr_vabort). IRQs off. */
int dc_zr_vlend(uint32_t a) { return zf_add(a, 2); }
static uint32_t zv_take(uint32_t a, uint8_t kind, uint32_t *need) {   /* the zframe at a of this kind out (vyield protocol) */
    int z = -1;
    for (int k = 0; k < NZF; k++) if (zfp[k] == a && zfv[k] == kind) { z = k; break; }
    *need = 0;
    if (z < 0 || (zexcl >= 0 && zexcl != z)) return 0;
    zexcl = z;
    return zv_leave(z, need);
}
uint32_t dc_zr_vtake(uint32_t a, uint32_t *need) { return zv_take(a, 2, need); }
/* A run of adjacent zvram zframes for one large VRAM request (src/mem/dc_zvram.c dc_zvram_release_run): vused = blocks in
 * use in the zvram zframe at a (~0u: a is not one), vyield_at = dc_zr_vyield for that zframe. */
uint32_t dc_zr_vused(uint32_t a) {
    for (int k = 0; k < NZF; k++) if (zfp[k] == a && zfv[k] == 1) return ZBPF - zfn[k];
    return ~0u;
}
uint32_t dc_zr_vyield_at(uint32_t a, uint32_t *need) { uint32_t r = zv_take(a, 1, need); zv_out += r != 0; return r; }
uint32_t dc_zr_vlent(void) { return nzl; }
void dc_zr_vabort(void) { if (zexcl >= 0 && zfv[zexcl]) zexcl = -1; }
int dc_zr_vadd(uint32_t a) { int ok = zf_add(a, 1); zv_back += (uint32_t)ok; return ok; }
uint32_t dc_zr_len(uint16_t h) { return ent[h].len; }
void dc_zr_read(uint16_t h, uint32_t off, uint8_t *dst, uint32_t n) {
    uint32_t b = ent[h].first, o = 0;
    for (; o + ZB <= off; o += ZB) b = bnext[b];
    while (n) {
        uint32_t s = off - o, k = ZB - s < n ? ZB - s : n;
        zb_get(dst, b, s, k);
        dst += k; n -= k; off += k; o += ZB; b = bnext[b];
    }
}
const uint8_t *dc_zr_ptr(uint16_t h) {
    uint32_t len = ent[h].len, b = ent[h].first;
    if (zfv[b >> 5]) return NULL;                       /* VRAM: callers gather (dc_zr_get) or read (dc_zr_read) */
    for (uint32_t o = ZB; o < len; o += ZB, b++) if (bnext[b] != b + 1 || ((b + 1) & 31u) == 0) return NULL;
    return blk_p(ent[h].first);
}
uint32_t dc_zr_get(uint16_t h, uint8_t *dst) {
    uint32_t len = ent[h].len, b = ent[h].first;
    for (uint32_t o = 0; o < len; o += ZB, b = bnext[b]) zb_get(dst + o, b, 0, len - o < ZB ? len - o : ZB);
    return len;
}
const uint8_t *dc_zr_data(uint16_t h, uint8_t *tmp, int *bad) {
    const uint8_t *p = dc_zr_ptr(h);
    const uint32_t len = ent[h].len, m = 1u << (h & 31u);
    *bad = 0;
    if (!(evr[h >> 5] & m)) {                        /* never in VRAM since it was put or checked */
        if (!p) dc_zr_get(h, tmp);
        return p ? p : tmp;
    }
    for (int t = 0; ; t++) {
        uint32_t a = 0, b = 0, vr = 0;
        if (p) sum_run(&a, &b, p, len);
        else for (uint32_t o = 0, k = ent[h].first; o < len; o += ZB, k = bnext[k]) {
            const uint32_t n = len - o < ZB ? len - o : ZB;
            vr |= zfv[k >> 5];
            zb_get(tmp + o, k, 0, n);
            sum_run(&a, &b, tmp + o, n);
        }
        if (sum_fin(a, b) == esum[h]) {
            if (t) dc_perf_vf[DCV_ANRD]++;
            if (!vr) evr[h >> 5] &= ~m;              /* all in RAM now */
            break;
        }
        if (t) { dc_perf_vf[DCV_ANBAD]++; *bad = 1; break; }
    }
    return p ? p : tmp;
}
void dc_zr_free(uint16_t h) {
    blk_free(ent[h].first, ent[h].len);
    ent[h].len = 0;
    if (h < efree_hint) efree_hint = h;
}
uint32_t dc_zr_reap(void) {
    for (int z = 0; z < NZF; z++) if (zfp[z] && !zfv[z] && zfn[z] == ZBPF) {   /* pool zframes only */
        uint32_t f = zfp[z];
        zfp[z] = 0; zfn[z] = 0; nzf_used--; bfree -= ZBPF;
        return f;
    }
    return 0;
}
uint32_t dc_zr_frames(void) { return nzf_used - nzv; }   /* pool frames (main RAM); the VRAM ones are dc_zr_vblocks */
uint32_t dc_zr_vblocks(uint32_t *total) { *total = nzv * ZBPF; return nzv * ZBPF - vfree; }
