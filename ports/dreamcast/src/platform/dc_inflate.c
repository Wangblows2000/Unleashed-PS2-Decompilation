/* RFC 1951 inflate (see dc_inflate.h). Huffman codes decoded with a 10-bit first-level table and a canonical
 * bit-by-bit fallback for longer codes. Input arrives in spans; refill() is called only when a span is used up,
 * so the decoder can run while later spans are still being read from disc (async loader, cri_adxf_dc.c).
 * Stored blocks: the bit buffer is aligned to a byte boundary and the whole bytes still buffered are consumed
 * before the raw input (the previous version dropped them, which corrupts a stored block that follows a
 * Huffman block whose lookahead had already pulled bytes). */
#include "dc_inflate.h"
#include <string.h>

#define FAST 10

typedef struct {
    const uint8_t *in, *end;
    uint32_t bb; int bc;
    dc_inflate_refill refill; void *user;
} BS;

static int more(BS *s) {
    const uint8_t *p; size_t n;
    if (!s->refill || s->refill(s->user, &p, &n) || !n) { s->refill = 0; return -1; }
    s->in = p; s->end = p + n;
    return 0;
}
static inline int need(BS *s, int n) {
    while (s->bc < n) {
        if (s->in >= s->end && more(s)) return -1;
        s->bb |= (uint32_t)*s->in++ << s->bc; s->bc += 8;
    }
    return 0;
}
static inline int bits(BS *s, int n) {
    int v;
    if (n == 0) return 0;
    if (need(s, n)) return -1;
    v = (int)(s->bb & ((1u << n) - 1)); s->bb >>= n; s->bc -= n;
    return v;
}

static int build(dc_inflate_huf *h, const uint8_t *len, int n) {
    /* counts, offsets and table pointers in locals: stores through h (int16 / uint16, they may alias h's own fields)
     * would otherwise reload fbits, count[] and sym[] on every table store. The 7-Zip encoder of the disc's streams
     * cuts ~6 blocks per 40 KiB stream (~1.7k symbols each), so the per-block build is a fifth of the decode. */
    int offs[16], cnt[16] = { 0 }, i, l, left = 1, max = 0, idx;
    unsigned rev;
    for (i = 0; i < n; i++) cnt[len[i]]++;
    cnt[0] = 0;
    for (l = 0; l < 16; l++) h->count[l] = (uint16_t)cnt[l];
    for (l = 1; l < 16; l++) {
        left <<= 1; left -= cnt[l];
        if (left < 0) return -1;                          /* over-subscribed */
        if (cnt[l]) max = l;
    }
    offs[1] = 0;
    for (l = 1; l < 15; l++) offs[l + 1] = offs[l] + cnt[l];
    {
        uint16_t *sym = h->sym;
        for (i = 0; i < n; i++) if (len[i]) sym[offs[len[i]]++] = (uint16_t)i;
    }
    /* The table is indexed by the longest code's bits (at most FAST): the code-length code (<= 7 bits) and most
     * distance codes fill 128..512 entries instead of 1024, and the per-block table build was a quarter of the
     * decode time with the small blocks of the DCZ entries. -1 marks the indices no code of <= fbits bits covers:
     * none when the code is complete and no code is longer. */
    {
        const unsigned fb = (unsigned)(max > FAST ? FAST : max ? max : 1), size = 1u << fb;
        int16_t *fast = h->fast;
        const uint16_t *sym = h->sym;
        h->fbits = (uint16_t)fb;
        h->fmask = (uint16_t)(size - 1);
        if (left || max > FAST) memset(fast, 0xFF, sizeof fast[0] << fb);
        /* canonical codes in order, kept bit-reversed (table index = the next bits of the stream, LSB first): the next
         * code of the same length is a reversed increment; a longer length appends a 0 below the LSB of the code, which
         * leaves the reversed value unchanged */
        for (rev = 0, idx = 0, l = 1; l <= (int)fb; l++) {
            const unsigned step = 1u << l, inc0 = step >> 1;
            for (i = cnt[l]; i > 0; i--, idx++) {
                const int16_t e = (int16_t)((sym[idx] << 4) | l);
                unsigned b, inc = inc0;
                for (b = rev; b < size; b += step) fast[b] = e;
                while (rev & inc) inc >>= 1;
                rev = inc ? (rev & (inc - 1)) + inc : 0;
            }
        }
    }
    return left > 0;   /* 1 = incomplete code (legal for single-code trees) */
}

static inline int decode(BS *s, const dc_inflate_huf *h) {
    int code = 0, first = 0, index = 0, l, cnt, fb = h->fbits;
    if (s->bc < fb) need(s, fb);                      /* may stay short near the end: slow path handles it */
    if (s->bc >= fb) {
        int e = h->fast[s->bb & h->fmask];
        if (e >= 0) { s->bb >>= (e & 15); s->bc -= (e & 15); return e >> 4; }
    }
    for (l = 1; l < 16; l++) {
        if (need(s, 1)) return -1;
        code |= (int)(s->bb & 1); s->bb >>= 1; s->bc--;
        cnt = h->count[l];
        if (code - cnt < first) return h->sym[index + (code - first)];
        index += cnt; first += cnt; first <<= 1; code <<= 1;
    }
    return -1;
}

/* Canonical decode of a code longer than FAST bits from a bit buffer holding >= 15 valid bits. */
static int slow_bb(const dc_inflate_huf *h, uint32_t bb, int *n) {
    int code = 0, first = 0, index = 0, l, cnt;
    for (l = 1; l < 16; l++) {
        code |= (int)(bb & 1); bb >>= 1;
        cnt = h->count[l];
        if (code - cnt < first) { *n = l; return h->sym[index + (code - first)]; }
        index += cnt; first += cnt; first <<= 1; code <<= 1;
    }
    *n = 0;
    return -1;
}
#ifdef __sh__
/* SH-4 fast decode loop (KOS builds). dc_inflate_fast_sh4 runs whole iterations of the C fast loop in codes() while
 * in <= ilim, o <= olim and every code is in the fast tables: bit buffer, table pointers and masks stay in registers,
 * two literals per lookup round, length/distance bases and extra-bit counts in one table, the match copied four
 * bytes at a time in order (an overlapping copy repeats the pattern, as the C does) and byte runs (distance 1, length
 * >= 16) stored a word at a time. No movca/pref: at ~4 output bytes per symbol, allocating each output line costs
 * more instructions than the line fill it saves, and input lines are only 1 in ~10 symbols. It returns at an iteration
 * boundary; the C then runs the one iteration it stopped at (a code longer than the table, end of block, an invalid
 * code or distance, the limits or the yield point). A match it cannot finish restores the input position and bit
 * buffer of the match start (refills only move input bytes into the bit buffer), so the output is byte for byte the
 * C loop's. The refill before the distance extra bits is unconditional (<= 8 input bytes per iteration < FAST_IN).
 * State: in, ilim, o, olim, bb, bc, lit fast, dist fast, lit mask, dist mask, out (offsets 0..40). */
typedef struct { const uint8_t *in, *ilim; uint8_t *o, *olim; uint32_t bb; int32_t bc; const int16_t *lf, *df;
                 uint32_t lm, dm; uint8_t *out; } fast_st;
_Static_assert(sizeof(fast_st) == 44, "dc_inflate_fast_sh4 state offsets");
void dc_inflate_fast_sh4(fast_st *st);
__asm__(
    "\t.pushsection .text.dc_inflate_fast_sh4,\"ax\",@progbits\n"
    "	.align	5\n"
    "	.global	_dc_inflate_fast_sh4\n"
    "	.type	_dc_inflate_fast_sh4,@function\n"
    "_dc_inflate_fast_sh4:\n"
    "	mov.l	r8,@-r15\n"
    "	mov.l	r9,@-r15\n"
    "	mov.l	r10,@-r15\n"
    "	mov.l	r11,@-r15\n"
    "	mov.l	r12,@-r15\n"
    "	mov.l	r13,@-r15\n"
    "	mov.l	r14,@-r15\n"
    "	add	#-20,r15\n"
    "	mov.l	r4,@r15\n"
    "	mov.l	@(40,r4),r0\n"
    "	mov.l	r0,@(16,r15)\n"
    "	mov.l	@(4,r4),r5\n"
    "	mov.l	@(8,r4),r6\n"
    "	mov.l	@(12,r4),r7\n"
    "	mov.l	@(16,r4),r8\n"
    "	mov.l	@(20,r4),r9\n"
    "	mov.l	@(24,r4),r10\n"
    "	mov.l	@(28,r4),r11\n"
    "	mov.l	@(32,r4),r12\n"
    "	mov.l	@(36,r4),r13\n"
    "	mova	.Lifs_tab,r0\n"
    "	mov	r0,r14\n"
    "	bra	.Lifs_top\n"
    "	mov.l	@r4,r4\n"
    ".Lifs_xit:				! short-branch trampoline to the exit\n"
    "	bra	.Lifs_exit\n"
    "	nop\n"
    ".Lifs_top:\n"
    "	cmp/hi	r5,r4			! in > ilim\n"
    "	bt	.Lifs_xit\n"
    "	cmp/hi	r7,r6			! o > olim\n"
    "	bt	.Lifs_xit\n"
    "	mov	#24,r0			! refill: bc > 24\n"
    "	cmp/gt	r0,r9\n"
    "	bt	.Lifs_r1d\n"
    ".Lifs_r1:\n"
    "	mov.b	@r4+,r2\n"
    "	extu.b	r2,r2\n"
    "	shld	r9,r2\n"
    "	or	r2,r8\n"
    "	add	#8,r9\n"
    "	cmp/gt	r0,r9\n"
    "	bf	.Lifs_r1\n"
    ".Lifs_r1d:\n"
    "	mov	r8,r0\n"
    "	and	r12,r0\n"
    "	add	r0,r0\n"
    "	mov.w	@(r0,r10),r1		! e = lit fast[bb & lm]\n"
    "	mov.w	.Lifs_k4096,r2\n"
    "	cmp/pz	r1\n"
    "	bf	.Lifs_xit		! code longer than the table: C (slow_bb)\n"
    "	cmp/ge	r2,r1\n"
    "	bt	.Lifs_nlit		! e >= 256 << 4: length or end of block\n"
    "	mov	r1,r0			! literal\n"
    "	and	#15,r0\n"
    "	neg	r0,r0\n"
    "	shld	r0,r8\n"
    "	add	r0,r9\n"
    "	shlr2	r1\n"
    "	shlr2	r1\n"
    "	mov.b	r1,@r6\n"
    "	add	#1,r6\n"
    "	mov	r8,r0			! second literal (bc >= 10: no refill)\n"
    "	and	r12,r0\n"
    "	add	r0,r0\n"
    "	mov.w	@(r0,r10),r1\n"
    "	cmp/pz	r1\n"
    "	bf	.Lifs_top\n"
    "	cmp/ge	r2,r1\n"
    "	bt	.Lifs_top\n"
    "	mov	r1,r0\n"
    "	and	#15,r0\n"
    "	neg	r0,r0\n"
    "	shld	r0,r8\n"
    "	add	r0,r9\n"
    "	shlr2	r1\n"
    "	shlr2	r1\n"
    "	mov.b	r1,@r6\n"
    "	bra	.Lifs_top\n"
    "	add	#1,r6\n"
    ".Lifs_nlit:\n"
    "	mov	r1,r3\n"
    "	shlr2	r3\n"
    "	shlr2	r3			! sym\n"
    "	mov.w	.Lifs_k256,r0\n"
    "	cmp/eq	r0,r3\n"
    "	bt	.Lifs_xit		! end of block: C\n"
    "	add	#1,r0\n"
    "	sub	r0,r3			! sym - 257\n"
    "	mov	#29,r0\n"
    "	cmp/hs	r0,r3\n"
    "	bt	.Lifs_xit		! invalid length code: C reports it\n"
    "	mov.l	r4,@(4,r15)		! match start: state to restore if C has to take over\n"
    "	mov.l	r8,@(8,r15)\n"
    "	mov.l	r9,@(12,r15)\n"
    "	mov	r1,r0\n"
    "	and	#15,r0\n"
    "	neg	r0,r0\n"
    "	shld	r0,r8\n"
    "	add	r0,r9\n"
    "	mov	r3,r0\n"
    "	shll2	r0\n"
    "	mov.l	@(r0,r14),r1		! (LBASE << 16) | LEXT\n"
    "	mov	r1,r0\n"
    "	and	#15,r0\n"
    "	mov	#1,r2\n"
    "	shld	r0,r2\n"
    "	add	#-1,r2\n"
    "	and	r8,r2\n"
    "	neg	r0,r0\n"
    "	shld	r0,r8\n"
    "	add	r0,r9\n"
    "	shlr16	r1\n"
    "	add	r2,r1\n"
    "	mov	r1,r3			! len\n"
    "	mov	#24,r0\n"
    "	cmp/gt	r0,r9\n"
    "	bt	.Lifs_r2d\n"
    ".Lifs_r2:\n"
    "	mov.b	@r4+,r2\n"
    "	extu.b	r2,r2\n"
    "	shld	r9,r2\n"
    "	or	r2,r8\n"
    "	add	#8,r9\n"
    "	cmp/gt	r0,r9\n"
    "	bf	.Lifs_r2\n"
    ".Lifs_r2d:\n"
    "	mov	r8,r0\n"
    "	and	r13,r0\n"
    "	add	r0,r0\n"
    "	mov.w	@(r0,r11),r1		! e = dist fast[bb & dm]\n"
    "	cmp/pz	r1\n"
    "	bf	.Lifs_bail\n"
    "	mov	r1,r0\n"
    "	and	#15,r0\n"
    "	neg	r0,r0\n"
    "	shld	r0,r8\n"
    "	add	r0,r9\n"
    "	shlr2	r1\n"
    "	shlr2	r1			! dsym\n"
    "	mov	#30,r0\n"
    "	cmp/hs	r0,r1\n"
    "	bt	.Lifs_bail\n"
    "	mov	r1,r0\n"
    "	add	#29,r0\n"
    "	shll2	r0\n"
    "	mov.l	@(r0,r14),r1		! (DBASE << 16) | DEXT\n"
    "	mov	#24,r0			! top up (DEXT <= 13 > bits left after a 15-bit code)\n"
    "	cmp/gt	r0,r9\n"
    "	bt	.Lifs_r3d\n"
    ".Lifs_r3:\n"
    "	mov.b	@r4+,r2\n"
    "	extu.b	r2,r2\n"
    "	shld	r9,r2\n"
    "	or	r2,r8\n"
    "	add	#8,r9\n"
    "	cmp/gt	r0,r9\n"
    "	bf	.Lifs_r3\n"
    ".Lifs_r3d:\n"
    "	mov	r1,r0\n"
    "	and	#15,r0\n"
    "	mov	#1,r2\n"
    "	shld	r0,r2\n"
    "	add	#-1,r2\n"
    "	and	r8,r2\n"
    "	neg	r0,r0\n"
    "	shld	r0,r8\n"
    "	add	r0,r9\n"
    "	shlr16	r1\n"
    "	add	r2,r1			! d\n"
    "	mov.l	@(16,r15),r0		! out\n"
    "	mov	r6,r2\n"
    "	sub	r0,r2			! o - out\n"
    "	cmp/hi	r2,r1\n"
    "	bt	.Lifs_bail		! d > o - out: C reports it\n"
    "	mov	r6,r2\n"
    "	sub	r1,r2			! q = o - d\n"
    "	mov	#1,r0\n"
    "	cmp/eq	r0,r1\n"
    "	bf	.Lifs_cp\n"
    "	mov	#16,r0\n"
    "	cmp/ge	r0,r3\n"
    "	bt	.Lifs_run		! d == 1, len >= 16: byte run, word stores\n"
    ".Lifs_cp:\n"
    "	mov	#4,r1\n"
    ".Lifs_c4:\n"
    "	cmp/hs	r1,r3			! len >= 4: four bytes in order (overlapping copies repeat the pattern)\n"
    "	bf	.Lifs_c1\n"
    "	mov.b	@r2+,r0\n"
    "	mov.b	r0,@r6\n"
    "	mov.b	@r2+,r0\n"
    "	mov.b	r0,@(1,r6)\n"
    "	mov.b	@r2+,r0\n"
    "	mov.b	r0,@(2,r6)\n"
    "	mov.b	@r2+,r0\n"
    "	mov.b	r0,@(3,r6)\n"
    "	add	#-4,r3\n"
    "	bra	.Lifs_c4\n"
    "	add	#4,r6\n"
    ".Lifs_c1:\n"
    "	tst	r3,r3\n"
    "	bf	.Lifs_c1l\n"
    "	bra	.Lifs_top\n"
    "	nop\n"
    ".Lifs_c1l:\n"
    "	mov.b	@r2+,r0\n"
    "	dt	r3\n"
    "	mov.b	r0,@r6\n"
    "	bf/s	.Lifs_c1l\n"
    "	add	#1,r6\n"
    "	bra	.Lifs_top\n"
    "	nop\n"
    ".Lifs_run:				! r2 = o - 1, r3 = len >= 16\n"
    "	mov.b	@r2,r0\n"
    "	extu.b	r0,r0\n"
    "	mov	r0,r1\n"
    "	shll8	r1\n"
    "	or	r1,r0\n"
    "	mov	r0,r1\n"
    "	shll16	r1\n"
    "	or	r1,r0			! the byte x 4\n"
    "	mov	r6,r1\n"
    "	neg	r1,r1\n"
    "	mov	#3,r2\n"
    "	and	r2,r1			! bytes to a 4-byte boundary (0..3)\n"
    "	tst	r1,r1\n"
    "	bt/s	.Lifs_rw\n"
    "	sub	r1,r3\n"
    ".Lifs_rb:\n"
    "	mov.b	r0,@r6\n"
    "	dt	r1\n"
    "	bf/s	.Lifs_rb\n"
    "	add	#1,r6\n"
    ".Lifs_rw:\n"
    "	mov	r3,r1\n"
    "	shlr2	r1			! words: len - 3 >= 13 -> >= 3\n"
    ".Lifs_rwl:\n"
    "	mov.l	r0,@r6\n"
    "	dt	r1\n"
    "	bf/s	.Lifs_rwl\n"
    "	add	#4,r6\n"
    "	and	r2,r3			! tail bytes\n"
    "	tst	r3,r3\n"
    "	bt	.Lifs_rd\n"
    ".Lifs_rt:\n"
    "	mov.b	r0,@r6\n"
    "	dt	r3\n"
    "	bf/s	.Lifs_rt\n"
    "	add	#1,r6\n"
    ".Lifs_rd:\n"
    "	bra	.Lifs_top\n"
    "	nop\n"
    ".Lifs_bail:\n"
    "	mov.l	@(4,r15),r4\n"
    "	mov.l	@(8,r15),r8\n"
    "	mov.l	@(12,r15),r9\n"
    ".Lifs_exit:\n"
    "	mov.l	@r15,r1\n"
    "	mov.l	r4,@r1\n"
    "	mov.l	r6,@(8,r1)\n"
    "	mov.l	r8,@(16,r1)\n"
    "	mov.l	r9,@(20,r1)\n"
    "	add	#20,r15\n"
    "	mov.l	@r15+,r14\n"
    "	mov.l	@r15+,r13\n"
    "	mov.l	@r15+,r12\n"
    "	mov.l	@r15+,r11\n"
    "	mov.l	@r15+,r10\n"
    "	mov.l	@r15+,r9\n"
    "	rts\n"
    "	mov.l	@r15+,r8\n"
    "	.align	1\n"
    ".Lifs_k4096:	.word	4096\n"
    ".Lifs_k256:	.word	256\n"
    "	.align	2\n"
    ".Lifs_tab:\n"
    "	.long	0x00030000,0x00040000,0x00050000,0x00060000,0x00070000,0x00080000\n"
    "	.long	0x00090000,0x000a0000,0x000b0001,0x000d0001,0x000f0001,0x00110001\n"
    "	.long	0x00130002,0x00170002,0x001b0002,0x001f0002,0x00230003,0x002b0003\n"
    "	.long	0x00330003,0x003b0003,0x00430004,0x00530004,0x00630004,0x00730004\n"
    "	.long	0x00830005,0x00a30005,0x00c30005,0x00e30005,0x01020000,0x00010000\n"
    "	.long	0x00020000,0x00030000,0x00040000,0x00050001,0x00070001,0x00090002\n"
    "	.long	0x000d0002,0x00110003,0x00190003,0x00210004,0x00310004,0x00410005\n"
    "	.long	0x00610005,0x00810006,0x00c10006,0x01010007,0x01810007,0x02010008\n"
    "	.long	0x03010008,0x04010009,0x06010009,0x0801000a,0x0c01000a,0x1001000b\n"
    "	.long	0x1801000b,0x2001000c,0x3001000c,0x4001000d,0x6001000d\n"
    "	.size	_dc_inflate_fast_sh4,.-_dc_inflate_fast_sh4\n"
    "\t.popsection\n"
);
#endif
#define FAST_IN 12   /* input bytes the fast loop may consume per iteration (3 refills x 4) */

static const uint16_t LBASE[29] = {3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
static const uint8_t  LEXT[29]  = {0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
static const uint16_t DBASE[30] = {1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
static const uint8_t  DEXT[30]  = {0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};

/* trunc: output full = stop (return 1, *pos = cap) instead of an error (dc_inflate_head) */
static int codes(const dc_inflate_ctx *c, BS *s, uint8_t *out, size_t cap, size_t *pos, const dc_inflate_huf *lit, const dc_inflate_huf *dist, int trunc) {
    size_t p = *pos;
    for (;;) {
        int sym;
        if (s->end - s->in >= FAST_IN && cap - p >= 258) {
            /* fast loop: no input/output bound checks per symbol (>= FAST_IN input bytes, room for a max match) */
            const uint8_t *in = s->in, *ilim = s->end - FAST_IN;
            uint32_t bb = s->bb; int bc = s->bc;
            uint8_t *o = out + p, *olim = out + cap - 258, *ylim = c->yield ? o + c->yield_bytes : out + cap;
            const uint32_t lm = lit->fmask, dm = dist->fmask;
            int r = 1;
            while (in <= ilim && o <= olim) {
                if (o >= ylim) { c->yield(); ylim = o + c->yield_bytes; }
                int e, n, len, d;
                uint8_t *q;
#ifdef __sh__
                {   /* whole iterations in SH-4 asm; the C below runs the one it stopped at */
                    fast_st st = { in, ilim, o, ylim - 1 < olim ? ylim - 1 : olim, bb, bc, lit->fast, dist->fast, lm, dm, out };
                    dc_inflate_fast_sh4(&st);
                    in = st.in; o = st.o; bb = st.bb; bc = st.bc;
                    if (in > ilim || o > olim || o >= ylim) continue;
                }
#endif
                while (bc <= 24) { bb |= (uint32_t)*in++ << bc; bc += 8; }
                e = lit->fast[bb & lm];
                if (e >= 0) { n = e & 15; sym = e >> 4; } else sym = slow_bb(lit, bb, &n);
                bb >>= n; bc -= n;
                if (sym < 256) {
                    if (sym < 0) { r = -1; break; }
                    *o++ = (uint8_t)sym;
                    e = lit->fast[bb & lm];                  /* bc >= 25 - 15: a second literal needs no refill */
                    if (e >= 0 && e < (256 << 4)) { n = e & 15; bb >>= n; bc -= n; *o++ = (uint8_t)(e >> 4); }
                    continue;
                }
                if (sym == 256) { r = 0; break; }
                sym -= 257;
                if (sym >= 29) { r = -1; break; }
                n = LEXT[sym]; len = LBASE[sym] + (int)(bb & ((1u << n) - 1)); bb >>= n; bc -= n;
                while (bc <= 24) { bb |= (uint32_t)*in++ << bc; bc += 8; }
                e = dist->fast[bb & dm];
                if (e >= 0) { n = e & 15; sym = e >> 4; } else sym = slow_bb(dist, bb, &n);
                bb >>= n; bc -= n;
                if (sym < 0 || sym >= 30) { r = -1; break; }
                n = DEXT[sym];
                if (bc < n) while (bc <= 24) { bb |= (uint32_t)*in++ << bc; bc += 8; }
                d = DBASE[sym] + (int)(bb & ((1u << n) - 1)); bb >>= n; bc -= n;
                if (d > o - out) { r = -1; break; }
                q = o - d;
                if (d == 1 && len >= 16) { memset(o, q[0], (size_t)len); o += len; continue; }      /* byte run */
                if (d >= len && len >= 32) { memcpy(o, q, (size_t)len); o += len; continue; }     /* no overlap */
                while (len >= 4) { o[0] = q[0]; o[1] = q[1]; o[2] = q[2]; o[3] = q[3]; o += 4; q += 4; len -= 4; }
                while (len--) *o++ = *q++;
            }
            s->in = in; s->bb = bb; s->bc = bc; p = (size_t)(o - out);
            if (r < 0) return -1;
            if (r == 0) { *pos = p; return 0; }
            continue;                                   /* re-check: careful path near span/output end */
        }
        sym = decode(s, lit);
        if (sym < 256) {
            if (sym < 0) return -1;
            if (p >= cap) { if (!trunc) return -1; *pos = p; return 1; }
            out[p++] = (uint8_t)sym;
        } else if (sym == 256) {
            *pos = p;
            return 0;
        } else {
            int len, d, e;
            uint8_t *o, *q;
            sym -= 257; if (sym >= 29) return -1;
            e = bits(s, LEXT[sym]); if (e < 0) return -1; len = LBASE[sym] + e;
            sym = decode(s, dist); if (sym < 0 || sym >= 30) return -1;
            e = bits(s, DEXT[sym]); if (e < 0) return -1; d = DBASE[sym] + e;
            if ((size_t)d > p) return -1;
            if (p + len > cap) { if (!trunc) return -1; len = (int)(cap - p); }
            o = out + p; q = o - d; p += len;
            while (len >= 4) { o[0] = q[0]; o[1] = q[1]; o[2] = q[2]; o[3] = q[3]; o += 4; q += 4; len -= 4; }
            while (len--) *o++ = *q++;
            /* head: stop when full. Decoding on would check later distances against the truncated position (a
             * valid stream failed when a match crossed cap and a later match reached further back than cap) */
            if (trunc && p == cap) { *pos = p; return 1; }
        }
    }
}

static int stored(BS *s, uint8_t *out, size_t cap, size_t *pos, int trunc) {
    unsigned len, nlen;
    s->bb >>= (s->bc & 7); s->bc &= ~7;               /* align to a byte boundary */
    if ((int)(len = (unsigned)bits(s, 16)) < 0 || (int)(nlen = (unsigned)bits(s, 16)) < 0) return -1;
    if ((len ^ 0xFFFFu) != nlen) return -1;
    if (*pos + len > cap) { if (!trunc) return -1; len = (unsigned)(cap - *pos); }
    while (len && s->bc >= 8) { out[(*pos)++] = (uint8_t)s->bb; s->bb >>= 8; s->bc -= 8; len--; }   /* buffered bytes */
    while (len) {
        size_t n;
        if (s->in >= s->end && more(s)) return -1;
        n = (size_t)(s->end - s->in);
        if (n > len) n = len;
        memcpy(out + *pos, s->in, n); s->in += n; *pos += n; len -= (unsigned)n;
    }
    return 0;
}

/* Block header of a Huffman block (type 1 fixed, 2 dynamic): builds c->lit / c->dist. 0 ok. */
static int tables(dc_inflate_ctx *c, BS *s, int type) {
    if (type == 1) {
        uint8_t l[320]; int i;
        for (i = 0; i < 144; i++) l[i] = 8;
        for (; i < 256; i++) l[i] = 9;
        for (; i < 280; i++) l[i] = 7;
        for (; i < 288; i++) l[i] = 8;
        build(&c->lit, l, 288);
        for (i = 0; i < 30; i++) l[i] = 5;
        build(&c->dist, l, 30);
        return 0;
    } else {
        static const uint8_t ord[19] = {16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
        uint8_t l[320]; int nlen, ndist, ncode, i, idx;
        nlen = bits(s, 5); ndist = bits(s, 5); ncode = bits(s, 4);
        if (nlen < 0 || ndist < 0 || ncode < 0) return -1;
        nlen += 257; ndist += 1; ncode += 4;
        if (nlen > 286 || ndist > 30) return -1;
        memset(l, 0, 19);
        for (i = 0; i < ncode; i++) { int v = bits(s, 3); if (v < 0) return -1; l[ord[i]] = (uint8_t)v; }
        if (build(&c->cl, l, 19) < 0) return -1;
        {   /* code lengths: bit buffer in locals while >= 4 input bytes remain (each uint8 store to l[] would otherwise
             * reload s's fields); a code not in the table or a short input goes through decode() / bits() */
            const int16_t *cf = c->cl.fast;
            const uint32_t cm = c->cl.fmask;
            uint32_t bb = s->bb; int bc = s->bc;
            const uint8_t *in = s->in, *end = s->end;
            for (idx = 0; idx < nlen + ndist;) {
                if (end - in >= 4) {
                    int e, rep, v = 0;
                    while (bc <= 24) { bb |= (uint32_t)*in++ << bc; bc += 8; }
                    e = cf[bb & cm];
                    if (e >= 0) {                         /* <= 7-bit code, then <= 7 extra bits: bc >= 25 - 7 */
                        int sym = e >> 4, nb = e & 15;
                        bb >>= nb; bc -= nb;
                        if (sym < 16) { l[idx++] = (uint8_t)sym; continue; }
                        if (sym == 16) { if (!idx) return -1; v = l[idx - 1]; rep = 3 + (int)(bb & 3); bb >>= 2; bc -= 2; }
                        else if (sym == 17) { rep = 3 + (int)(bb & 7); bb >>= 3; bc -= 3; }
                        else { rep = 11 + (int)(bb & 127); bb >>= 7; bc -= 7; }
                        if (idx + rep > nlen + ndist) return -1;
                        while (rep--) l[idx++] = (uint8_t)v;
                        continue;
                    }
                }
                s->bb = bb; s->bc = bc; s->in = in;
                {
                    int sym = decode(s, &c->cl), rep, v = 0, e;
                    if (sym < 0) return -1;
                    if (sym < 16) l[idx++] = (uint8_t)sym;
                    else {
                        if (sym == 16) { if (!idx) return -1; v = l[idx - 1]; e = bits(s, 2); rep = 3 + e; }
                        else if (sym == 17) { e = bits(s, 3); rep = 3 + e; }
                        else { e = bits(s, 7); rep = 11 + e; }
                        if (e < 0 || idx + rep > nlen + ndist) return -1;
                        while (rep--) l[idx++] = (uint8_t)v;
                    }
                }
                bb = s->bb; bc = s->bc; in = s->in; end = s->end;
            }
            s->bb = bb; s->bc = bc; s->in = in;
        }
        if (build(&c->lit, l, nlen) < 0 || build(&c->dist, l + nlen, ndist) < 0) return -1;
        return 0;
    }
}

static long inflate_lin(dc_inflate_ctx *c, uint8_t *out, size_t cap, const uint8_t *in, size_t in_len,
                        dc_inflate_refill refill, void *user, int trunc) {
    BS s; size_t pos = 0; int last, r;
    s.in = in; s.end = in + in_len; s.bb = 0; s.bc = 0; s.refill = refill; s.user = user;
    do {
        int type;
        if (trunc && pos >= cap) return (long)pos;
        last = bits(&s, 1); type = bits(&s, 2);
        if (last < 0 || type < 0) return -1;
        if (type == 0) r = stored(&s, out, cap, &pos, trunc);
        else if (type == 1 || type == 2) r = tables(c, &s, type) ? -1 : codes(c, &s, out, cap, &pos, &c->lit, &c->dist, trunc);
        else return -1;
        if (r < 0) return -1;
        if (r > 0) return (long)pos;
    } while (!last);
    return (long)pos;
}
long dc_inflate_ex(dc_inflate_ctx *c, uint8_t *out, size_t cap, const uint8_t *in, size_t in_len,
                   dc_inflate_refill refill, void *user) {
    return inflate_lin(c, out, cap, in, in_len, refill, user, 0);
}
long dc_inflate_head(dc_inflate_ctx *c, uint8_t *out, size_t cap, dc_inflate_refill refill, void *user) {
    return inflate_lin(c, out, cap, 0, 0, refill, user, 1);
}

long dc_inflate(uint8_t *out, size_t cap, const uint8_t *in, size_t in_len) {
    dc_inflate_ctx c;
    c.yield = 0;
    return dc_inflate_ex(&c, out, cap, in, in_len, 0, 0);
}
