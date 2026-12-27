/* Exact memcpy/memset for the whole link (docs/SH4ZAM_ADOPTION.md P2). -Wl,--wrap=memcpy,--wrap=memset (Makefile
 * GAME_WRAPS) routes every reference here: game, platform, KOS and newlib callers. Bulk RAM copies and fills that pass
 * dc_memfast.h run SH4ZAM's movca.l + FMOV.D block routines (third_party/sh4zam: shz_memcpy -> memcpy32/memcpy128_sh4_
 * /memcpy4, shz_memset8); everything else, and any call made with FPSCR.PR, SZ or FR set, runs newlib (__real_*).
 * Exactness: the SH4ZAM paths only move bits (FMOV.D under SZ=1 is a 64-bit copy, no FPU arithmetic); every line that
 * movca.l allocates is fully rewritten before return (also across an interrupt or a page evict/restore); each fschg is
 * paired; memcpy128 saves XD0-14 and DR12/DR14, the other clobbers are caller-saved. Verified byte for byte against
 * newlib by tests/mem/memfast_eq.c (SH-4) and tests/mem/memfast_pred.c (host).
 * Built -fno-builtin -fno-tree-loop-distribute-patterns -DNDEBUG (Makefile): no compiler-made memcpy/memset call (it
 * would re-enter the wrap) and no SH4ZAM asserts. The __wrap_* symbols are weak: WATCH= builds (dc_watchsw.c) define
 * their own and call dc_memfast_cpy/dc_memfast_set. */
#define memcpy __real_memcpy   /* SH4ZAM's small/unaligned "(memcpy)(...)" fallback must reach newlib, not the wrap */
#define memset __real_memset
#include <string.h>
#include <sh4zam/shz_mem.h>
#undef memcpy
#undef memset
#include "dc_memfast.h"

#define FPSCR_FR_SZ_PR 0x00380000u    /* SH4ZAM block moves need FR=0, SZ=0, PR=0 (game 0x00040001, KOS handlers 0) */

/* The block routines sit in their own functions, so the dispatch below has no frame: a newlib call costs only the
 * predicate and a tail jump, and the samples of a fast copy keep the original caller in PR (tools/prof). */
static __attribute__((noinline)) void *fast_cpy(void *dst, const void *src, size_t n) { return shz_memcpy(dst, src, n); }
static __attribute__((noinline)) void *fast_set(void *dst, int c, size_t n) {
    uint32_t v = (uint8_t)c * 0x01010101u;
    return shz_memset8(dst, (uint64_t)v << 32 | v, n);
}
void *dc_memfast_cpy(void *dst, const void *src, size_t n) {
    if (dc_memfast_cpy_ok((uint32_t)dst, (uint32_t)src, n) && !(__builtin_sh_get_fpscr() & FPSCR_FR_SZ_PR))
        return fast_cpy(dst, src, n);
    return __real_memcpy(dst, src, n);
}
void *dc_memfast_set(void *dst, int c, size_t n) {
    if (dc_memfast_set_ok((uint32_t)dst, n) && !(__builtin_sh_get_fpscr() & FPSCR_FR_SZ_PR))
        return fast_set(dst, c, n);
    return __real_memset(dst, c, n);
}
/* memcpy entry (hw-game: ~900-1500 calls an update, nearly all < 256 B and word aligned; the dispatch above plus newlib's
 * size / alignment / Duff prologue cost more than the copy): n < 256 with dst, src and n 4-aligned is copied here,
 * whole words from the end down as newlib does; the rest goes to dc_memfast_cpy. */
__asm__(".section .text.__wrap_memcpy,\"ax\",@progbits\n"
"	.align 5\n"
"	.weak ___wrap_memcpy\n"
"	.type ___wrap_memcpy,@function\n"
"___wrap_memcpy:\n"
"	mov	r4,r0\n"
"	or	r5,r0\n"
"	or	r6,r0\n"
"	extu.b	r6,r1\n"
"	tst	#3,r0\n"
"	bf.s	5f\n"
"	cmp/eq	r1,r6\n"
"	bf	5f\n"
"	add	r6,r5\n"
"	add	r6,r4\n"
"	shlr2	r6\n"
"	shlr	r6\n"            /* one word */
"	bf	1f\n"
"	add	#-4,r5\n"
"	mov.l	@r5,r1\n"
"	mov.l	r1,@-r4\n"
"1:	shlr	r6\n"            /* two words */
"	bf	2f\n"
"	add	#-8,r5\n"
"	mov.l	@(4,r5),r1\n"
"	mov.l	@r5,r2\n"
"	mov.l	r1,@-r4\n"
"	mov.l	r2,@-r4\n"
"2:	tst	r6,r6\n"
"	bt	4f\n"
"3:	add	#-16,r5\n"       /* four words a pass */
"	mov.l	@(12,r5),r1\n"
"	dt	r6\n"
"	mov.l	@(8,r5),r2\n"
"	mov.l	@(4,r5),r3\n"
"	mov.l	@r5,r7\n"
"	mov.l	r1,@-r4\n"
"	mov.l	r2,@-r4\n"
"	mov.l	r3,@-r4\n"
"	bf.s	3b\n"
"	mov.l	r7,@-r4\n"
"4:	rts\n"
"	mov	r4,r0\n"
"5:	mov.l	6f,r0\n"
"	jmp	@r0\n"
"	nop\n"
"	.align 2\n"
"6:	.long	_dc_memfast_cpy\n"
"	.size ___wrap_memcpy,.-___wrap_memcpy\n"
"	.previous\n");
/* memset entry (0x2E: 357 calls an update, 220 of them under 64 B, 110 cycles each through the dispatch and newlib, which stores bytes one by
 * one below 12 B): n < 64 with dst and n 4-aligned is filled here in words, from the end down; other small ones go to newlib at once
 * (dc_memfast_set_ok wants 64), the rest to dc_memfast_set. */
__asm__(".section .text.__wrap_memset,\"ax\",@progbits\n"
"	.align 5\n"
"	.weak ___wrap_memset\n"
"	.type ___wrap_memset,@function\n"
"___wrap_memset:\n"
"	mov	#63,r1\n"
"	mov	r4,r0\n"
"	cmp/hi	r1,r6\n"
"	or	r6,r0\n"
"	bt.s	5f\n"
"	tst	#3,r0\n"
"	bf.s	4f\n"
"	extu.b	r5,r1\n"
"	swap.b	r1,r2\n"
"	mov	r4,r0\n"            /* the result */
"	or	r2,r1\n"
"	shlr2	r6\n"
"	mov	r1,r2\n"
"	shll16	r2\n"
"	mov	r6,r3\n"
"	or	r2,r1\n"            /* r1: the byte four times */
"	shll2	r3\n"
"	shlr	r6\n"            /* one word */
"	bf.s	1f\n"
"	add	r3,r4\n"
"	mov.l	r1,@-r4\n"
"1:	tst	r6,r6\n"
"	bt	3f\n"
"2:	dt	r6\n"               /* two words a pass */
"	mov.l	r1,@-r4\n"
"	bf.s	2b\n"
"	mov.l	r1,@-r4\n"
"3:	rts\n"
"	nop\n"
"4:	mov.l	7f,r0\n"
"	jmp	@r0\n"
"	nop\n"
"5:	mov.l	6f,r0\n"
"	jmp	@r0\n"
"	nop\n"
"	.align 2\n"
"6:	.long	_dc_memfast_set\n"
"7:	.long	___real_memset\n"
"	.size ___wrap_memset,.-___wrap_memset\n"
"	.previous\n");
