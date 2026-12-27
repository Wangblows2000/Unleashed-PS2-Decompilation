/* dc_strip.c's vertex loop (SH-4).  void dc_strip_f(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends):
 * batches' records, one behind the other (dc_nnmesh.h DC_NM1_TA: uv, position, PVR ARGB) to TA vertex entries, XMTRX = the TA screen
 * matrix (dc_strip_xm: x y Z w).  ends: a word a batch, bit i set = its entry i ends a strip (its last one always does); 0 behind the last batch.
 * Entry: command, x / w, y / w, 1 / w, u, v, (colour & cm) | co, fog alpha.  Fog: FTRC((fa + fb / w)) saturates at both ends,
 * fa / fb scaled to the top byte less 128, so the clamp to 0..255 costs an XOR.  dc_strip_n: fogmask 0, the word 0.
 * dc_strip_h: dc_strip_n with u v as 16-bit floats in word 4, rounded; words 5 and 7 are not written (the header has no offset colour): 21 cycles a vertex.
 * dc_lit_f / _n: the same for DC_NM1_LIT records, the colour word left to dc_skin_c.
 * 1 / w is FSRRA(w * w) (shz_invf_fsrra; w > 0 on every vertex drawn): within 2^-21, 0.0003 pixels, and no FPU operation waits for a divider.  All four
 * loops do it alike, so layers of one mesh tie in depth.
 * Two vertices a round, FV0 and FV8 in turn, r7 and r14 on every second entry: with one set of registers a vertex cannot start before the one before is through
 * (22 cycles).  A half round: the vertex's second part (from w * w on), the next one's first (uv, FTRV), the fog word of the one before.  The orders are a search's with the
 * manual's stage locks (a FLOAT holds F1 for two cycles): 21.5 / 18 cycles a vertex, 21 / 17 lit, + 5 a strip, + 6 a batch: the next one's first vertex is under way when a batch ends.  The command word is always "goes on";
 * at a strip's end (SHLR's T) the entry gets another, outside the loop.  MOVCA.L comes before every other store to its line: a store in front of it
 * fills the line from memory, and is lost if the line leaves the cache in between.  The loop has read one record more than the batch has when it ends (as DC_NM1_TA / _LIT:
 * 20 / 24 bytes; any bits do no harm).  The first half round has no vertex before it: its fog word goes to entry 0, which gets its own a half later (r12: r14's first step).
 * r0 0xE0000000  r1 uv  r2 fog  r3 colour  r4 records  r5 0xF0000000  r6 ends  r8 cm  r9 x80  r10 co  r11 fogmask  r13 prefetch  fr4 fr5 uv  fr6 fr7 fa fb  fr12-fr15 ua ub va vb */
#if defined(__sh__)
/* every loop in a section of its own, with a size: so tools/prof/order_text.py can give it a fixed place in the instruction cache. In plain .text each link
 * put them elsewhere, for whole discs into the lines of the function that calls them (dc_strip.c runs) */
#define SEC(n) "	.section .text." #n ",\"ax\",@progbits\n	.type _" #n ",@function\n"
#define END(n) "	.size _" #n ",.-_" #n "\n"
__asm__(
    "	.pushsection .text\n"
    ".macro HALF10 a, b, c, q, na, nb, nc, nq, nv, d, e, end, next, two=0\n"
    ".if \\two\n	add	r12,\\d\n.else\n	add	#60,\\d\n.endif\n"
    ".if \\two\n	mov	#60,r12\n.endif\n"
    "	movca.l	r0,@\\d\n	add	#24,\\d\n	shlr	r6\n	fadd	fr15,fr5\n"
    "	mov.w	@r4+,r1\n	fadd	fr13,fr4\n	fmul	\\q,\\q\n	fmov.s	fr5,@-\\d\n"
    "	lds	r1,fpul\n	fadd	fr6,\\nq\n	fmov.s	fr4,@-\\d\n	float	fpul,fr4\n"
    "	mov.w	@r4+,r1\n	and	r8,r3\n	pref	@r13\n	fsrra	\\q\n"
    "	lds	r1,fpul\n	or	r10,r3\n	fmov.s	@r4+,\\na\n	float	fpul,fr5\n"
    "	add	#20,r13\n	fmov.s	\\q,@-\\d\n	ftrc	\\nq,fpul\n	fmov.s	@r4+,\\nb\n"
    "	fmul	\\q,\\a\n	fmov.s	@r4+,\\nc\n	mov.l	r3,@(12,\\d)\n	fmul	\\q,\\b\n"
    "	sts	fpul,r2\n	fmul	fr12,fr4\n	fmov.s	\\b,@-\\d\n	fmul	fr7,\\q\n"
    "	fldi1	\\nq\n	fmul	fr14,fr5\n	xor	r9,r2\n	ftrv	xmtrx,\\nv\n"
    "	and	r11,r2\n	mov.l	@r4+,r3\n	mov.l	r2,@(24,\\e)\n	\\end	\\next\n"
    "	fmov.s	\\a,@-\\d\n"
    ".endm\n"
    ".macro HALF00 a, b, c, q, na, nb, nc, nq, nv, d, e, end, next\n"
    "	add	#60,\\d\n	mov.w	@r4+,r1\n	shlr	r6\n	movca.l	r0,@\\d\n"
    "	add	#24,\\d\n	lds	r1,fpul\n	and	r8,r3\n	fadd	fr15,fr5\n"
    "	mov.w	@r4+,r1\n	fadd	fr13,fr4\n	pref	@r13\n	fmov.s	fr5,@-\\d\n"
    "	fmul	\\q,\\q\n	fmov.s	fr4,@-\\d\n	float	fpul,fr4\n	add	#20,r13\n"
    "	fmov.s	@r4+,\\na\n	lds	r1,fpul\n	fsrra	\\q\n	float	fpul,fr5\n"
    "	fmov.s	@r4+,\\nb\n	or	r10,r3\n	fmov.s	@r4+,\\nc\n	fmul	\\q,\\b\n"
    "	fmov.s	\\q,@-\\d\n	fldi1	\\nq\n	fmul	\\q,\\a\n	fmul	fr14,fr5\n"
    "	mov.l	r11,@(16,\\d)\n	mov.l	r3,@(12,\\d)\n	fmul	fr12,fr4\n	ftrv	xmtrx,\\nv\n"
    "	fmov.s	\\b,@-\\d\n	mov.l	@r4+,r3\n	\\end	\\next\n	fmov.s	\\a,@-\\d\n"
    ".endm\n"
    ".macro HALF11 a, b, c, q, na, nb, nc, nq, nv, d, e, end, next, two=0\n"
    "	mov.w	@r4+,r1\n	fadd	fr15,fr5\n	fadd	fr13,fr4\n"
    ".if \\two\n	add	r12,\\d\n.else\n	add	#60,\\d\n.endif\n"
    "	lds	r1,fpul\n	fmul	\\q,\\q\n	movca.l	r0,@\\d\n	fadd	fr6,\\nq\n"
    "	mov.w	@r4+,r1\n	add	#24,\\d\n	fmov.s	fr5,@-\\d\n	fsrra	\\q\n"
    "	fmov.s	fr4,@-\\d\n	float	fpul,fr4\n"
    ".if \\two\n	mov	#60,r12\n.endif\n"
    "	lds	r1,fpul\n	fmov.s	@r4+,\\na\n	float	fpul,fr5\n	shlr	r6\n"
    "	fmov.s	\\q,@-\\d\n	pref	@r13\n	ftrc	\\nq,fpul\n	fmul	\\q,\\a\n"
    "	fmov.s	@r4+,\\nb\n	fmul	\\q,\\b\n	fmov.s	@r4+,\\nc\n	fmul	fr12,fr4\n"
    "	sts	fpul,r2\n	add	#8,r4\n	fmul	fr14,fr5\n	fmul	fr7,\\q\n"
    "	fldi1	\\nq\n	ftrv	xmtrx,\\nv\n	xor	r9,r2\n	and	r11,r2\n"
    "	fmov.s	\\b,@-\\d\n	mov.l	r2,@(24,\\e)\n	add	#24,r13\n	\\end	\\next\n"
    "	fmov.s	\\a,@-\\d\n"
    ".endm\n"
    ".macro HALF01 a, b, c, q, na, nb, nc, nq, nv, d, e, end, next\n"
    "	add	#60,\\d\n	mov.w	@r4+,r1\n	movca.l	r0,@\\d\n	add	#24,\\d\n"
    "	fadd	fr15,fr5\n	lds	r1,fpul\n	fadd	fr13,fr4\n	mov.w	@r4+,r1\n"
    "	fmov.s	fr5,@-\\d\n	fmul	\\q,\\q\n	fmov.s	fr4,@-\\d\n	float	fpul,fr4\n"
    "	shlr	r6\n	lds	r1,fpul\n	fmov.s	@r4+,\\na\n	fsrra	\\q\n"
    "	fmul	fr12,fr4\n	fldi1	\\nq\n	float	fpul,fr5\n	pref	@r13\n"
    "	fmov.s	@r4+,\\nb\n	add	#24,r13\n	fmul	\\q,\\a\n	fmov.s	@r4+,\\nc\n"
    "	fmov.s	\\q,@-\\d\n	fmul	\\q,\\b\n	fmul	fr14,fr5\n	mov.l	r11,@(16,\\d)\n"
    "	ftrv	xmtrx,\\nv\n	add	#8,r4\n	fmov.s	\\b,@-\\d\n	\\end	\\next\n"
    "	fmov.s	\\a,@-\\d\n"
    ".endm\n"
    ".macro HALFUV a, b, c, q, na, nb, nc, nq, nv, d, e, end, next\n"
    "	add	#60,\\d\n	shlr	r6\n	mov.w	@r4+,r1\n	fadd	fr13,fr4\n"
    "	movca.l	r0,@\\d\n	fldi1	\\nq\n	add	#16,\\d\n	fadd	fr15,fr5\n"
    "	pref	@r13\n	flds	fr4,fpul\n	and	r8,r3\n	fmul	\\q,\\q\n"
    "	sts	fpul,r2\n	flds	fr5,fpul\n	or	r10,r3\n	sts	fpul,r12\n"
    "	add	#20,r13\n	mov.l	r3,@(8,\\d)\n	add	r11,r2\n	shlr16	r2\n"
    "	lds	r1,fpul\n	add	r11,r12\n	fsrra	\\q\n	float	fpul,fr4\n"
    "	mov.w	@r4+,r1\n	fmov.s	@r4+,\\na\n	xtrct	r2,r12\n	lds	r1,fpul\n"
    "	fmul	\\q,\\b\n	fmov.s	@r4+,\\nb\n	float	fpul,fr5\n	fmov.s	@r4+,\\nc\n"
    "	fmul	\\q,\\a\n	mov.l	r12,@\\d\n	fmul	fr12,fr4\n	fmul	fr14,fr5\n"
    "	mov.l	@r4+,r3\n	fmov.s	\\q,@-\\d\n	ftrv	xmtrx,\\nv\n	fmov.s	\\b,@-\\d\n"
    "	\\end	\\next\n	fmov.s	\\a,@-\\d\n"
    ".endm\n"
    ".macro HALF fog, lit, uv, r:vararg\n"
    ".if \\uv\n	HALFUV \\r\n.elseif \\fog\n.if \\lit\n	HALF11 \\r\n.else\n	HALF10 \\r\n.endif\n.else\n.if \\lit\n	HALF01 \\r\n.else\n	HALF00 \\r\n.endif\n.endif\n"
    ".endm\n"
    ".macro STRIP name, fog, lit=0, uv=0\n"
    "	.align 5\n"
    "	.global \\name\n"
    "\\name:\n"
    "	mov.l	r8,@-r15\n	mov	r4,r3\n	mov.l	r9,@-r15\n	mov	r5,r4\n	mov.l	r10,@-r15\n	mov	#-32,r0\n"
    "	mov.l	r11,@-r15\n	mov	#-16,r5\n	mov.l	r12,@-r15\n	shll8	r0\n	mov.l	r13,@-r15\n	shll8	r5\n"
    "	mov.l	r14,@-r15\n	shll16	r0\n	fmov.s	fr12,@-r15\n	shll16	r5\n	fmov.s	fr13,@-r15\n	mov	r4,r13\n"
    "	fmov.s	fr14,@-r15\n	mov	r6,r14\n	fmov.s	fr15,@-r15\n	mov	r7,r1\n"
    "	fmov.s	@r3+,fr6\n	mov	r6,r7\n	fmov.s	@r3+,fr7\n	mov.l	@r1+,r6\n"
    "	fmov.s	@r3+,fr12\n	add	#-60,r7\n	fmov.s	@r3+,fr13\n	mov.l	r1,@-r15\n"
    "	mov.w	@r4+,r1\n	fldi1	fr3\n	mov.w	@r4+,r2\n"
    "	lds	r1,fpul\n	float	fpul,fr4\n	fmov.s	@r3+,fr14\n	fmov.s	@r3+,fr15\n	mov.l	@r3+,r8\n"
    "	lds	r2,fpul\n	float	fpul,fr5\n	mov.l	@r3+,r10\n	fmul	fr12,fr4\n	fmov.s	@r4+,fr0\n"
    "	mov.l	@r3+,r11\n	fmov.s	@r4+,fr1\n	fmul	fr14,fr5\n	fmov.s	@r4+,fr2\n	mov.l	@r3+,r9\n"
    "	ftrv	xmtrx,fv0\n"
    ".if \\lit\n	add	#88,r13\n	add	#8,r4\n.else\n	add	#84,r13\n	mov.l	@r4+,r3\n.endif\n"
    ".if \\fog\n	add	#4,r14\n	mov	#28,r12\n.else\n	add	#-28,r14\n.endif\n"
    ".if \\uv\n	mov	#-128,r11\n	shll8	r11\n	extu.w	r11,r11\n.endif\n"
    "	.align	2\n"
    "1:	HALF \\fog, \\lit, \\uv, fr0, fr1, fr2, fr3, fr8, fr9, fr10, fr11, fv8, r7, r14, bt/s, 3f\n"
    "2:\n"
    ".if \\fog\n	HALF \\fog, \\lit, \\uv, fr8, fr9, fr10, fr11, fr0, fr1, fr2, fr3, fv0, r14, r7, bf/s, 1b, 1\n"
    ".else\n	HALF \\fog, \\lit, \\uv, fr8, fr9, fr10, fr11, fr0, fr1, fr2, fr3, fv0, r14, r7, bf/s, 1b\n.endif\n"
    "	mov.l	r5,@-r14\n	tst	r6,r6\n	bf/s	1b\n	add	#4,r14\n"
    "	mov.l	@r15,r1\n	mov.l	@r1+,r6\n	tst	r6,r6\n	bf/s	1b\n	mov.l	r1,@r15\n"   /* the next batch */
    "4:	add	#4,r15\n"
    ".if \\fog\n"                                             /* the last one's fog word */
    "	fadd	fr6,fr11\n	mov	r14,r7\n	fmov.s	@r15+,fr15\n	fmov.s	@r15+,fr14\n	ftrc	fr11,fpul\n	fmov.s	@r15+,fr13\n	fmov.s	@r15+,fr12\n"
    "	mov.l	@r15+,r14\n	sts	fpul,r2\n	mov.l	@r15+,r13\n	xor	r9,r2\n	mov.l	@r15+,r12\n	and	r11,r2\n	mov.l	r2,@(24,r7)\n"
    ".else\n"
    "	fmov.s	@r15+,fr15\n	fmov.s	@r15+,fr14\n	fmov.s	@r15+,fr13\n	fmov.s	@r15+,fr12\n	mov.l	@r15+,r14\n	mov.l	@r15+,r13\n	mov.l	@r15+,r12\n"
    ".endif\n"
    "	mov.l	@r15+,r11\n	mov.l	@r15+,r10\n	mov.l	@r15+,r9\n	rts\n	mov.l	@r15+,r8\n"
    "3:	mov.l	r5,@-r7\n	tst	r6,r6\n	bf/s	2b\n	add	#4,r7\n"
    "	mov.l	@r15,r1\n	mov.l	@r1+,r6\n	tst	r6,r6\n	bf/s	2b\n	mov.l	r1,@r15\n"
    ".if \\fog\n	fmov	fr3,fr11\n	bra	4b\n	mov	r7,r14\n.else\n	bra	4b\n	nop\n.endif\n"
    ".endm\n"
    SEC(dc_strip_f)
    "	STRIP _dc_strip_f, 1\n"
    END(dc_strip_f)
    SEC(dc_strip_n)
    "	STRIP _dc_strip_n, 0\n"
    END(dc_strip_n)
    SEC(dc_strip_h)
    "	STRIP _dc_strip_h, 0, 0, 1\n"
    END(dc_strip_h)
    SEC(dc_lit_f)
    "	STRIP _dc_lit_f, 1, 1\n"
    END(dc_lit_f)
    SEC(dc_lit_n)
    "	STRIP _dc_lit_n, 0, 1\n"
    END(dc_lit_n)
    SEC(dc_strip_xm)
    "	.align 2\n"
    "	.global _dc_strip_xm\n"
    "_dc_strip_xm:\n"                                         /* XMTRX = m[16] (columns; 8-byte aligned) */
    "	fschg\n"
    "	fmov	@r4+,xd0\n	fmov	@r4+,xd2\n	fmov	@r4+,xd4\n	fmov	@r4+,xd6\n"
    "	fmov	@r4+,xd8\n	fmov	@r4+,xd10\n	fmov	@r4+,xd12\n	fmov	@r4+,xd14\n"
    "	rts\n"
    "	fschg\n"
    END(dc_strip_xm)
    "	.popsection\n"
);
#endif
