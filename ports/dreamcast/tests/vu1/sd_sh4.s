! Stream-direct prelit pass (src/platform/dc_sd.c, docs/VU1.md "Stream-direct batches"): dc_vu1_native.c's pass 2
! (native_sh4.s VU1N_P2, prelit, direct) reading the batch's three VIF streams in place: per vertex clip = MVP *
! (pos, 1), Q, ST, screen, fog, backface (ADC), XYZF2, the RGBA bytes zero-extended (V4-8 USN).  The same float
! operations in the same order (RZ set by the caller), so the packet equals the C pass (sdcmp / the SH-4 asm-vs-C
! check) and the kernel's.  No guard-band test: the caller checked every w first.
! void dc_sd_p2_<v>(dc_sd_p2_t *a): a = { 0 K, 4 pos (V3-32, 12 B / vertex), 8 uv (PI: V2-16 signed, 4 B, ITOF12;
!   P: V2-32, 8 B), 12 out (GIF vertex 0, 48 B / vertex), 16 n, 20 col (V4-8, 4 B), 24 -, 28 -, 32 h[8] (a0 a1 a2 b0
!   b1 b2 cs q, in and out) }; K: dc_vu1_native.c's K2 layout (native_sh4.s header), 8-byte aligned.
! Registers: fr0-3 clip / screen x y z w, fr4-8 temporaries (fr8 = 16.0), fr9 Q, fr11 b1, fr12 b0, fr13 a1, fr14 a0,
!   fr15 cull sign; r4 K cursor start, r5 K, r6 pos, r7 out, r8 count, r9 uv, r10 a2 bits, r11 b2 bits, r12 K cursor,
!   r13 0x8000, r14 col.
.macro SD_P2 name, uv16
	.text
	.align 5
	.global \name
\name:
	mov.l	r8,@-r15
	mov.l	r9,@-r15
	mov.l	r10,@-r15
	mov.l	r11,@-r15
	mov.l	r12,@-r15
	mov.l	r13,@-r15
	mov.l	r14,@-r15
	fmov.s	fr12,@-r15
	fmov.s	fr13,@-r15
	fmov.s	fr14,@-r15
	fmov.s	fr15,@-r15
	mov.l	r4,@-r15
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r9
	mov.l	@(12,r4),r7
	mov.l	@(16,r4),r8
	mov.l	@(20,r4),r14
	add	#32,r4
	fmov.s	@r4+,fr14
	fmov.s	@r4+,fr13
	mov.l	@r4+,r10
	fmov.s	@r4+,fr12
	fmov.s	@r4+,fr11
	mov.l	@r4+,r11
	fmov.s	@r4+,fr15
	fmov.s	@r4+,fr9
	mov	#-128,r13
	shll8	r13
	extu.w	r13,r13
	mov	r5,r4
	add	#16,r4
.Lloop\@:
	mov	r4,r12
	! ---- clip = MVP * (pos, 1): lanes in pairs (x y into DR0, z w into DR2), per lane c = M0 * x, c += M1 * y,
	! c += M2 * z, c += M3
	fmov.s	@r6+,fr4
	fmov.s	@r6+,fr5
	fmov.s	@r6+,fr6
	fschg
	fmov	@r12+,dr0
	fmul	fr4,fr0
	fmul	fr4,fr1
	fmov	@r12+,dr8
	fmul	fr5,fr8
	fmul	fr5,fr9
	fadd	fr8,fr0
	fadd	fr9,fr1
	fmov	@r12+,dr8
	fmul	fr6,fr8
	fmul	fr6,fr9
	fadd	fr8,fr0
	fadd	fr9,fr1
	fmov	@r12+,dr8
	fadd	fr8,fr0
	fadd	fr9,fr1
	fmov	@r12+,dr2
	fmul	fr4,fr2
	fmul	fr4,fr3
	fmov	@r12+,dr8
	fmul	fr5,fr8
	fmul	fr5,fr9
	fadd	fr8,fr2
	fadd	fr9,fr3
	fmov	@r12+,dr8
	fmul	fr6,fr8
	fmul	fr6,fr9
	fadd	fr8,fr2
	fadd	fr9,fr3
	fmov	@r12+,dr8
	fadd	fr8,fr2
	fadd	fr9,fr3
	fschg
	! ---- Q = 1 / clip.w (VU DIV: |w| < FMIN -> +-MAXF)
	fmov	fr3,fr8
	fabs	fr8
	mov	#8,r0
	fmov.s	@(r0,r5),fr9
	fcmp/gt	fr8,fr9
	bf	7f
	mov	#4,r0
	fmov.s	@(r0,r5),fr9
	flds	fr3,fpul
	sts	fpul,r1
	cmp/pz	r1
	bt	9f
	bra	9f
	fneg	fr9
7:	fldi1	fr9
	fdiv	fr3,fr9
9:
	! ---- ST = (uv * VF25 + VF24) * Q, Q, 0 (the V2 UNPACK's lane 3)
.if \uv16
	mov.w	@r9+,r0
	lds	r0,fpul
	float	fpul,fr4
	mov.w	@r9+,r0
	lds	r0,fpul
	float	fpul,fr5
	fmov.s	@r5,fr7
	fmul	fr7,fr4
	fmul	fr7,fr5
.else
	fmov.s	@r9+,fr4
	fmov.s	@r9+,fr5
.endif
	fschg
	fmov	@r12+,dr6
	fmul	fr6,fr4
	fadd	fr7,fr4
	fmul	fr9,fr4
	fmov	@r12+,dr6
	fmul	fr6,fr5
	fadd	fr7,fr5
	fmul	fr9,fr5
	fschg
	mov	r7,r1
	add	#12,r1
	fmov.s	fr9,@-r1
	fmov.s	fr5,@-r1
	fmov.s	fr4,@-r1
	mov	#0,r2
	mov.l	r2,@(12,r7)
	! ---- RGBAQ: the four colour bytes zero-extended
	mov.l	@r14+,r0
	extu.b	r0,r1
	mov.l	r1,@(16,r7)
	shlr8	r0
	extu.b	r0,r1
	mov.l	r1,@(20,r7)
	shlr8	r0
	extu.b	r0,r1
	mov.l	r1,@(24,r7)
	shlr8	r0
	mov.l	r0,@(28,r7)
	! ---- screen x y (z below); the constants as FMOV.D pairs into DR6 (DR4 for the last), the operations as one
	! constant at a time (FPSCR.SZ = 1 throughout); K 28-33 (w and the guard band) skipped
	fschg
	fmov	@r12+,dr6
	fmul	fr6,fr0
	fmul	fr9,fr0
	fadd	fr7,fr0
	fmov	@r12+,dr6
	fmul	fr6,fr1
	fmul	fr9,fr1
	fadd	fr7,fr1
	add	#24,r12
	fmov	@r12+,dr6
	fmul	fr7,fr2
	fmul	fr9,fr2
	fmov	@r12+,dr6
	fadd	fr6,fr2
	fmul	fr9,fr7
	fmov	@r12+,dr4
	fadd	fr4,fr7
	fschg
	! ---- fog = clamp(fr7, 0, 255) (fr5 = 255)
	fldi0	fr4
	fcmp/gt	fr4,fr7
	bt	3f
	fmov	fr4,fr7
3:	fcmp/gt	fr7,fr5
	bt	4f
	fmov	fr5,fr7
4:	fmov.s	@r12+,fr8
	fmul	fr8,fr7
	ftrc	fr7,fpul
	sts	fpul,r3
	! ---- backface: t = ((a0 - b0) * (y - b1) - (x - b0) * (a1 - b1)) * cullsign, ADC when t >= FMIN
	fneg	fr15
	fmov	fr14,fr4
	fsub	fr12,fr4
	fmov	fr1,fr5
	fsub	fr11,fr5
	fmul	fr5,fr4
	fmov	fr0,fr5
	fsub	fr12,fr5
	fmov	fr13,fr6
	fsub	fr11,fr6
	fmul	fr6,fr5
	fsub	fr5,fr4
	fmul	fr15,fr4
	fmov.s	@r12+,fr5
	fcmp/gt	fr4,fr5
	bt	5f
	or	r13,r3
5:
	! ---- XYZF2: FTOI4 x y z (FTRC: saturating), fog | ADC
	fmov	fr0,fr4
	fmul	fr8,fr4
	ftrc	fr4,fpul
	sts	fpul,r0
	mov.l	r0,@(32,r7)
	fmov	fr1,fr4
	fmul	fr8,fr4
	ftrc	fr4,fpul
	sts	fpul,r0
	mov.l	r0,@(36,r7)
	fmov	fr2,fr4
	fmul	fr8,fr4
	ftrc	fr4,fpul
	sts	fpul,r0
	mov.l	r0,@(40,r7)
	mov.l	r3,@(44,r7)
	! ---- cull history: b = a, a = (x, y, z)
	fmov	fr14,fr12
	fmov	fr13,fr11
	fmov	fr0,fr14
	fmov	fr1,fr13
	mov	r10,r11
	flds	fr2,fpul
	sts	fpul,r10
	add	#48,r7
	dt	r8
	bt	.Ldone\@
	bra	.Lloop\@
	nop
.Ldone\@:
	mov.l	@r15,r1
	add	#64,r1
	fmov.s	fr9,@-r1
	fmov.s	fr15,@-r1
	mov.l	r11,@-r1
	fmov.s	fr11,@-r1
	fmov.s	fr12,@-r1
	mov.l	r10,@-r1
	fmov.s	fr13,@-r1
	fmov.s	fr14,@-r1
	add	#4,r15
	fmov.s	@r15+,fr15
	fmov.s	@r15+,fr14
	fmov.s	@r15+,fr13
	fmov.s	@r15+,fr12
	mov.l	@r15+,r14
	mov.l	@r15+,r13
	mov.l	@r15+,r12
	mov.l	@r15+,r11
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	rts
	mov.l	@r15+,r8
.endm
	SD_P2 _dc_sd_p2_PI, 1
	SD_P2 _dc_sd_p2_P, 0
