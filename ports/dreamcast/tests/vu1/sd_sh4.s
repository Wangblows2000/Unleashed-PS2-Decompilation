! Stream-direct prelit pass (src/platform/dc_sd.c, docs/VU1.md "Stream-direct batches"): dc_vu1_native.c's pass 2
! (native_sh4.s VU1N_P2, prelit, direct) reading the batch's three VIF streams in place: per vertex clip = MVP *
! (pos, 1), Q, ST, screen, fog, backface (ADC), XYZF2, the RGBA bytes zero-extended (V4-8 USN).  The same float
! operations in the same order (RZ set by the caller), so the packet equals the C pass (sdcmp / the SH-4 asm-vs-C
! check) and the kernel's.  No guard-band test: the caller checked every w first.
! void dc_sd_p2_<v>(dc_sd_p2_t *a): a = { 0 K, 4 pos (V3-32, 12 B / vertex), 8 uv (PI: V2-16 signed, 4 B, ITOF12;
!   P: V2-32, 8 B), 12 out (GIF vertex 0, 48 B / vertex), 16 n, 20 col (V4-8, 4 B), 24 -, 28 -, 32 h[8] (a0 a1 a2 b0
!   b1 b2 cs q, in and out) }; K: dc_vu1_native.c's K2 layout (native_sh4.s header), 8-byte aligned.
! iv 1 (dc_sd_p2_<v>v): out is the compact packet (dc_vu1.h "Compact packet": 32 B / vertex T Q S Z X Y RGBA F, the
!   colour word as read: V4-8 USN).
! Registers: fr0-3 clip / screen x y z w (fr3 the clamped fog after Q), fr4-8 temporaries (fr8 = 16.0), fr9 Q, fr10 FMIN,
!   fr11 b1, fr12 b0, fr13 a1, fr14 a0, fr15 cull sign; r4 K cursor start, r5 K, r6 pos, r7 out, r8 count, r9 uv, r10 a2 bits, r11 b2 bits,
!   r12 K cursor, r13 0x8000, r14 col.  The fog clamps' blocks without memory ops, the ADC bit without a branch (flycast:
!   a block's first 3 memory ops 5 cycles each with the MMU).
.macro SD_P2 name, uv16, iv=0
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
	mov	r4,r1
	add	#120,r1
	add	#28,r1
	fmov.s	@r1,fr10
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
	! ---- Q = 1 / clip.w (VU DIV: |w| < FMIN -> +-MAXF); fog's K 37 / 38 / 39 (255) loaded first, so the blocks of
	! the Q guard and of the fog clamps after it have no memory op (flycast)
	mov	r4,r1
	add	#120,r1
	add	#12,r1
	fmov.s	@r1+,fr7
	fmov.s	@r1+,fr6
	fmov.s	@r1,fr5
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
	! ---- fog = clamp(K38 + K37 * Q, 0, 255) into fr3 (clip.w not read after Q)
	fmul	fr9,fr7
	fmov	fr6,fr3
	fadd	fr7,fr3
	fldi0	fr4
	fcmp/gt	fr4,fr3
	bt	3f
	fmov	fr4,fr3
3:	fcmp/gt	fr3,fr5
	bt	4f
	fmov	fr5,fr3
4:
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
.if \iv
	add	#12,r1
	fmov.s	fr4,@-r1
	fmov.s	fr9,@-r1
	fmov.s	fr5,@-r1
.else
	add	#12,r1
	fmov.s	fr9,@-r1
	fmov.s	fr5,@-r1
	fmov.s	fr4,@-r1
	mov	#0,r2
	mov.l	r2,@(12,r7)
.endif
	! ---- RGBAQ: the four colour bytes zero-extended
	mov.l	@r14+,r0
.if \iv
	mov.l	r0,@(24,r7)
.else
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
.endif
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
	add	#8,r12
	fschg
	fmov.s	@r12+,fr8
	! ---- F = FTOI4(fog)
	fmul	fr8,fr3
	ftrc	fr3,fpul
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
	fcmp/gt	fr4,fr10
	movt	r1
	add	#-1,r1
	and	r13,r1
	or	r1,r3
	! ---- XYZF2: FTOI4 x y z (FTRC: saturating), fog | ADC
	fmov	fr0,fr4
	fmul	fr8,fr4
	ftrc	fr4,fpul
	sts	fpul,r0
.if \iv
	mov.l	r0,@(16,r7)
.else
	mov.l	r0,@(32,r7)
.endif
	fmov	fr1,fr4
	fmul	fr8,fr4
	ftrc	fr4,fpul
	sts	fpul,r0
.if \iv
	mov.l	r0,@(20,r7)
.else
	mov.l	r0,@(36,r7)
.endif
	fmov	fr2,fr4
	fmul	fr8,fr4
	ftrc	fr4,fpul
	sts	fpul,r0
.if \iv
	mov.l	r0,@(12,r7)
.else
	mov.l	r0,@(40,r7)
.endif
.if \iv
	mov.l	r3,@(28,r7)
.else
	mov.l	r3,@(44,r7)
.endif
	! ---- cull history: b = a, a = (x, y, z)
	fmov	fr14,fr12
	fmov	fr13,fr11
	fmov	fr0,fr14
	fmov	fr1,fr13
	mov	r10,r11
	flds	fr2,fpul
	sts	fpul,r10
.if \iv
	add	#32,r7
.else
	add	#48,r7
.endif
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
! ---- Compact-packet prelit pass, software-pipelined (dc_sd_p2_PIv / dc_sd_p2_Pv; SD_P2's operations per value with
! its operands, the packet and h[] equal), as native_sh4.s VU1N_P2S.  Per iteration, one flycast block:
!   X(k)   (XF bank): pos of vertex k (through FPUL: the stream is 4-byte aligned), clip = MVP * (pos, 1), FDIV;
!          lag 1: the colour word of vertex k - 1 into its record (out, after the add);
!   F(k-1) (FR bank): vertex k - 1 from its clip / Q: ST, screen, fog, FTOI4, backface, the record as T Q / S Z /
!          X Y pairs (FPSCR.SZ = 1 in the whole loop); fog word clamped to [0, 4080] in integers (= SD_P2's float
!          clamp to [0, 255] before FTOI4: x 16 is exact, FTRC saturates, NaN -> 0 both ways);
!   T(k):  clip and Q of vertex k into the FR bank, then the guard |w| < FMIN (it replaces Q: the division is
!          unconditional, FPSCR enables are 0).
! Registers: XF bank: pos fr8 fr9 fr0, clip x y dr4, z w dr2, Q fr13.  FR bank: fr0-3 clip / screen, dr4 uv then S and
!   the Z word, the X Y words, backface terms; dr6 the constant pair; fr8 T, fr9 Q (then backface terms); fr10 cull
!   sign, fr11 fog, dr12 b0 b1, dr14 a0 a1.  r1 mask, r3 fog word, r4 col, r5 K, r6 pos, r7 out (vertex k - 1 after X(k)),
!   r8 count, r9 uv, r10 a2 bits, r11 b2 bits, r12 K cursor, r13 0x8000, r14 4080.
.macro SDPX uv16, lag
	frchg
	mov.l	@r6+,r0
	add	#32,r7
	mov.l	@r6+,r3
	mov	r5,r12
	lds	r0,fpul
	add	#16,r12
	fsts	fpul,fr8
	fmov	@r12+,dr4
	lds	r3,fpul
	fmul	fr8,fr4
	fsts	fpul,fr9
	fmul	fr8,fr5
	mov.l	@r6+,r0
	fmov	@r12+,dr6
	fmul	fr9,fr6
	lds	r0,fpul
	fmul	fr9,fr7
	fsts	fpul,fr0
	fmov	@r12+,dr10
	fmul	fr0,fr10
	fmov	@r12+,dr12
	fmul	fr0,fr11
	fmov	@r12+,dr2
	fadd	fr6,fr4
	fmov	@r12+,dr14
	fadd	fr7,fr5
	fmov	@r12+,dr6
	fmul	fr8,fr2
.if \lag
	mov.l	@r4+,r0
.endif
	fmul	fr8,fr3
.if \lag
	mov.l	r0,@(24,r7)
.endif
	fadd	fr10,fr4
	fadd	fr11,fr5
	fmov	@r12+,dr10
	fmul	fr9,fr14
	fmul	fr9,fr15
	fadd	fr12,fr4
	fadd	fr13,fr5
	fldi1	fr13
	fmul	fr0,fr6
	fmul	fr0,fr7
	fadd	fr14,fr2
	fadd	fr15,fr3
	fadd	fr6,fr2
	fadd	fr7,fr3
	fadd	fr10,fr2
	fadd	fr11,fr3
	fdiv	fr3,fr13
	frchg
.endm
.macro SDPF uv16, xfer
	! ---- uv (PI: ITOF12); ST = (uv * VF25 + VF24) * Q; screen x y; T beside Q, the record's T Q
.if \uv16
	mov.w	@r9+,r0
	mov.w	@r9+,r2
	lds	r0,fpul
	float	fpul,fr4
	lds	r2,fpul
	float	fpul,fr5
	fmov	@r5,dr6
	fmul	fr6,fr4
	mov	r10,r11
	fmul	fr6,fr5
.else
	mov.l	@r9+,r0
	mov.l	@r9+,r2
	lds	r0,fpul
	fsts	fpul,fr4
	lds	r2,fpul
	fsts	fpul,fr5
	mov	r10,r11
.endif
	fmov	@r12+,dr6
	fmul	fr6,fr4
	fadd	fr7,fr4
	fmov	@r12+,dr6
	fmul	fr6,fr5
	fneg	fr10
	fadd	fr7,fr5
	fmov	@r12+,dr6
	fmul	fr9,fr4
	fmul	fr9,fr5
	fmul	fr6,fr0
	flds	fr5,fpul
	fmul	fr9,fr0
	fsts	fpul,fr8
	fadd	fr7,fr0
	fmov	@r12+,dr6
	fmul	fr6,fr1
	fmov	dr8,@r7
	fmul	fr9,fr1
	add	#24,r12
	fadd	fr7,fr1
	! ---- screen z; fog = K38 + K37 * Q (fr11)
	fmov	@r12+,dr6
	fmul	fr7,fr2
	fmul	fr9,fr2
	fmov	@r12+,dr6
	fadd	fr6,fr2
	flds	fr7,fpul
	fsts	fpul,fr11
	fmul	fr9,fr11
	fmov	@r12+,dr6
	fadd	fr6,fr11
	fmov	@r12+,dr6
	! ---- FTOI4 (FTRC: saturating): fog, z (its bits: a2), the record's S Z; x y, the record's X Y
	fmul	fr6,fr11
	flds	fr2,fpul
	mov	#8,r0
	fsts	fpul,fr5
	fmul	fr6,fr5
	sts	fpul,r10
	ftrc	fr11,fpul
	sts	fpul,r3
	ftrc	fr5,fpul
	fsts	fpul,fr5
	cmp/pz	r3
	fmov	dr4,@(r0,r7)
	subc	r1,r1
	fmov	dr0,dr4
	and	r1,r3
	fmul	fr6,fr4
	sub	r14,r3
	fmul	fr6,fr5
	cmp/pl	r3
	ftrc	fr4,fpul
	movt	r1
	fsts	fpul,fr4
	ftrc	fr5,fpul
	fsts	fpul,fr5
	add	#-1,r1
	mov	#16,r0
	fmov	dr4,@(r0,r7)
	and	r1,r3
	! ---- backface: t = ((a0 - b0) * (y - b1) - (x - b0) * (a1 - b1)) * cullsign, ADC when t >= FMIN; history
	fmov	dr14,dr4
	fsub	fr12,fr4
	add	r14,r3
	fsub	fr13,fr5
	fmov	dr0,dr8
	fsub	fr12,fr8
	fsub	fr13,fr9
	fmov	dr14,dr12
	fmul	fr9,fr4
	fmov	dr0,dr14
	fmul	fr5,fr8
.if \xfer
	fmov	xd4,dr0
.endif
	fsub	fr8,fr4
.if \xfer
	fmov	xd2,dr2
.endif
	fmul	fr10,fr4
.if \xfer
	fmov	xd12,dr8
.endif
	fcmp/gt	fr4,fr7
	movt	r1
.if \xfer
	fmov	dr2,dr4
.endif
	add	#-1,r1
.if \xfer
	fabs	fr5
.endif
	and	r13,r1
.if \xfer
	mov	#8,r0
	fmov	@(r0,r5),dr6
.endif
	or	r1,r3
	mov.l	r3,@(28,r7)
.if \xfer
	fcmp/gt	fr5,fr6
.endif
.endm
.macro SDPRARE back
	mov.l	@(4,r5),r0
	lds	r0,fpul
	fsts	fpul,fr9
	flds	fr3,fpul
	sts	fpul,r1
	cmp/pz	r1
	bt	\back
	bra	\back
	fneg	fr9
.endm
.macro SDPT
	fmov	xd4,dr0
	fmov	xd2,dr2
	mov	#8,r0
	fmov	xd12,dr8
	fmov	@(r0,r5),dr6
	fmov	dr2,dr4
	fabs	fr5
	fcmp/gt	fr5,fr6
.endm
.macro SD_P2V name, uv16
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
	mov.l	@(20,r4),r1
	add	#32,r4
	fmov.s	@r4+,fr14
	fmov.s	@r4+,fr15
	mov.l	@r4+,r10
	fmov.s	@r4+,fr12
	fmov.s	@r4+,fr13
	mov.l	@r4+,r11
	fmov.s	@r4+,fr10
	mov	r1,r4
	mov	#-128,r13
	shll8	r13
	extu.w	r13,r13
	mov	#-1,r14
	extu.b	r14,r14
	shll2	r14
	shll2	r14
	add	#-64,r7
	fschg
	SDPX	\uv16, 0
	SDPT
	bf	.Lb0\@
	SDPRARE	.Lb0\@
.Lb0\@:
	dt	r8
	bf	.Ltop\@
	bra	.Llast\@
	nop
.Ltop\@:
	SDPX	\uv16, 1
	SDPF	\uv16, 1
	bt	.Lr1\@
.Lb1\@:
	dt	r8
	bt	.Llast\@
	bra	.Ltop\@
	nop
.Lr1\@:
	SDPRARE	.Lb1\@
.Llast\@:
	mov	r5,r12
	add	#80,r12
	add	#32,r7
	mov.l	@r4+,r0
	mov.l	r0,@(24,r7)
	SDPF	\uv16, 0
	fschg
	mov.l	@(4,r7),r0
	mov.l	@r15,r1
	add	#64,r1
	mov.l	r0,@-r1
	fmov.s	fr10,@-r1
	mov.l	r11,@-r1
	fmov.s	fr13,@-r1
	fmov.s	fr12,@-r1
	mov.l	r10,@-r1
	fmov.s	fr15,@-r1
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
	SD_P2V _dc_sd_p2_PIv, 1
	SD_P2V _dc_sd_p2_Pv, 0
! No-clip prelit batch (6acba9e3 / c515657b, dc_vu1_native2.c nc_batch with sb): per vertex the input written to VU
! memory as the UNPACKs write it (pos x y z 0; RGBA bytes zero-extended; uv V2-16 sign-extended / V2-32, lanes 2 3 = 0)
! and the packet: c = MVP * (pos, 1) (lanes in pairs, ((k0 x + k1 y) + k2 z) + k3), Q = 1 / c.w (VU DIV), RGBAQ = the
! colour words, F = min(max(fa + fb * Q, 0), 255), ST = (uv (PI: ITOF12) * Q, Q, w27), XYZF2 = FTOI4(c.xyz * Q, F).
! void dc_sd_nc_<v>(dc_sd_nc_t *a): a = { 0 KP (MVP pairs, 8-byte aligned), 4 pos, 8 uv, 12 out (packet vertex 0),
!   16 n, 20 col, 24 in (VU memory TOP+2), 28 c (fa fb 255 16 FMIN MAXF 2^-12 w27), 32 r[8] (out: Q X Y Z F S T) }.
!   iv 1 (dc_sd_nc_<v>v): out is the compact packet (dc_vu1.h "compact packet"), the input as above.
! Two blocks per vertex, every float operation and its operands as before (the packet, the input and r[] are equal):
!   A (.Lntop .. the w guard): every memory operation.  The previous vertex's packet words (kept in registers by B) are
!     stored first, then this vertex's loads, input copy and transform, FDIV as soon as w is complete (the x y lanes,
!     the uv conversion and the constant loads run under its latency; the guard |w| < FMIN replaces its result, so the
!     division is unconditional: FPSCR enables are 0, nothing reads the flags).
!   B (no memory operation): fog, clamps, ST, FTOI4 into r1-r4 / fr4 fr5 fr13; the last vertex is stored by the tail.
!   Each FPU instruction (FE group) sits beside a load / store / integer instruction (LS / EX / MT): the SH-4 issues
!   the pair in one cycle, and so does flycast's cycle model (sh4_cycles.cpp; its first 3 memory operations of a
!   block cost 5 cycles each with the MMU on, hence one block with memory).  Lanes alternate (z w products, then the
!   x y products under the z w sums) so that an operation's operands are 3 cycles old where the order allows.
! Registers: fr0-3 clip, fr4-6 pos then S T |w|, fr7 0.0 (the input's lane 3), fr8-11 products / k3 then fa fb 2^-12,
!   fr12 16.0, fr13 Q, fr14 255, fr15 FMIN; r0 colour word, r1-r4 colour bytes / uv / 0 then X Y Z F words, r5 KP x y
!   cursor, r6 pos, r7 out + 12, r8 pos end, r9 uv, r10 in + 16 (in - 48 at the top), r11 w27 (iv: colour shift),
!   r12 KP z w cursor, r13 c, r14 col.
.macro SD_NC name, uv16, iv=0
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
	mov.l	@(24,r4),r10
	mov.l	@(28,r4),r13
.if \iv
.else
	mov.l	@(28,r13),r11
.endif
	mov	#12,r0
	fmov.s	@(r0,r13),fr12
	mov	#8,r0
	fmov.s	@(r0,r13),fr14
	mov	#16,r0
	fmov.s	@(r0,r13),fr15
	! r8 = pos + 12 n; cursors and biases as at .Lnfirst
	shll2	r8
	mov	r8,r0
	add	r8,r8
	add	r0,r8
	add	r6,r8
	mov	r5,r12
	add	#64,r12
	add	#32,r5
	add	#16,r10
	! the first vertex's colour bytes (the loop top extracts them beside the previous vertex's stores)
	mov.l	@r14+,r0
	extu.b	r0,r3
.if \iv
	add	#-32,r7
	mov	r0,r11
	shlr8	r11
	extu.b	r11,r1
	shlr8	r11
	extu.b	r11,r2
	bra	.Lnfirst\@
	shlr8	r11
.else
	add	#-48,r7
	shlr8	r0
	extu.b	r0,r1
	shlr8	r0
	extu.b	r0,r2
	bra	.Lnfirst\@
	shlr8	r0
.endif
	.align 2
.Lntop\@:
	! ---- block A: the previous vertex's packet words; this vertex's colour word and bytes
	mov.l	@r14+,r0
	add	#64,r10
.if \iv
	mov.l	r3,@r7
	extu.b	r0,r3
	mov.l	r1,@(4,r7)
	mov	r0,r11
	mov.l	r2,@(8,r7)
	shlr8	r11
	mov.l	r4,@(16,r7)
	extu.b	r11,r1
	fmov.s	fr4,@-r7
	shlr8	r11
	fmov.s	fr13,@-r7
	extu.b	r11,r2
	fmov.s	fr5,@-r7
	shlr8	r11
.Lnfirst\@:
	fmov.s	@r6+,fr4
	add	#44,r7
.else
	mov.l	r3,@(28,r7)
	extu.b	r0,r3
	mov.l	r1,@(20,r7)
	shlr8	r0
	mov.l	r2,@(24,r7)
	extu.b	r0,r1
	mov.l	r4,@(32,r7)
	shlr8	r0
	mov.l	r11,@r7
	extu.b	r0,r2
	fmov.s	fr13,@-r7
	shlr8	r0
	fmov.s	fr5,@-r7
	fmov.s	fr4,@-r7
.Lnfirst\@:
	fmov.s	@r6+,fr4
	add	#60,r7
.endif
	! ---- pos
	fmov.s	@r6+,fr5
	mov	#0,r4
	fmov.s	@r6+,fr6
	add	#-32,r12
	! ---- clip = MVP * (pos, 1): z w (DR2), then x y (DR0); the colour / uv input copies beside it
	fschg
	fmov	@r12+,dr2
	fmov	@r12+,dr8
	fmul	fr4,fr2
	fmul	fr4,fr3
	fmov	@r12+,dr10
	fmul	fr5,fr8
	mov.l	r3,@r10
	fmul	fr5,fr9
	mov.l	r1,@(4,r10)
	fmul	fr6,fr10
	mov.l	r2,@(8,r10)
	fmul	fr6,fr11
.if \iv
	mov.l	r11,@(12,r10)
	fadd	fr8,fr2
	add	#-32,r5
	fadd	fr9,fr3
	fmov	@r5+,dr0
	fmul	fr4,fr0
	mov.l	r0,@(12,r7)
.else
	mov.l	r0,@(12,r10)
	fadd	fr8,fr2
	add	#-32,r5
	fadd	fr9,fr3
	fmov	@r5+,dr0
	fmul	fr4,fr0
	mov.l	r3,@(4,r7)
	mov.l	r1,@(8,r7)
	mov.l	r2,@(12,r7)
	mov.l	r0,@(16,r7)
.endif
	fmul	fr4,fr1
	fmov	@r5+,dr8
	fadd	fr10,fr2
.if \uv16
	mov.w	@r9+,r1
.else
	mov.l	@r9+,r1
.endif
	fadd	fr11,fr3
	fmov	@r12+,dr10
	fmul	fr5,fr8
	mov.l	r1,@(16,r10)
	fmul	fr5,fr9
.if \uv16
	mov.w	@r9+,r2
.else
	mov.l	@r9+,r2
.endif
	fadd	fr10,fr2
	mov.l	r2,@(20,r10)
	fadd	fr11,fr3
	fmov	@r5+,dr10
	fmul	fr6,fr10
	mov.l	r4,@(24,r10)
	fmul	fr6,fr11
	mov.l	r4,@(28,r10)
	fadd	fr8,fr0
	fldi0	fr7
	fadd	fr9,fr1
	fmov	@r5+,dr8
	! ---- Q = 1 / c.w, replaced after the guard when |w| < FMIN; the pos input copy (x y, z 0)
	fldi1	fr13
	fdiv	fr3,fr13
	fadd	fr10,fr0
	fmov	dr6,@-r10
	fadd	fr11,fr1
	fmov	dr4,@-r10
	! ---- uv -> S T (fr4, fr5); fa, fb (fr8, fr9)
.if \uv16
	lds	r1,fpul
	float	fpul,fr4
	fadd	fr8,fr0
	lds	r2,fpul
	fadd	fr9,fr1
	mov	#24,r0
	float	fpul,fr5
	fmov	@r13,dr8
	fmov	@(r0,r13),dr10
	fschg
	fmul	fr10,fr4
	fmov	fr3,fr6
	fmul	fr10,fr5
	fabs	fr6
.else
	lds	r1,fpul
	fadd	fr8,fr0
	fsts	fpul,fr4
	fadd	fr9,fr1
	lds	r2,fpul
	fschg
	fsts	fpul,fr5
	fmov.s	@r13,fr8
	mov	#4,r0
	fmov.s	@(r0,r13),fr9
	fmov	fr3,fr6
	fabs	fr6
.endif
	fcmp/gt	fr6,fr15
	bt	.Lnrare\@
.Lnq\@:
	! ---- block B: F = min(max(fa + fb * Q, 0), 255) (fr9); c.xyz * Q; ST * Q; FTOI4 (FTRC: saturating)
	fmul	fr13,fr9
	fldi0	fr6
	fmul	fr13,fr0
	fmul	fr13,fr1
	fmul	fr13,fr2
	fadd	fr8,fr9
	fmov	fr0,fr7
	fmul	fr12,fr7
	fmov	fr1,fr10
	fmul	fr12,fr10
	fmov	fr2,fr11
	fmul	fr12,fr11
	fcmp/gt	fr6,fr9
	bt	3f
	fmov	fr6,fr9
3:	fcmp/gt	fr9,fr14
	bt	4f
	fmov	fr14,fr9
4:	ftrc	fr7,fpul
	fmov	fr9,fr3
	fmul	fr12,fr3
	sts	fpul,r1
	ftrc	fr10,fpul
	fmul	fr13,fr4
	sts	fpul,r2
	ftrc	fr11,fpul
	cmp/eq	r6,r8
	fmul	fr13,fr5
	sts	fpul,r3
	ftrc	fr3,fpul
	bt	.Lndone\@
	bra	.Lntop\@
	sts	fpul,r4
.Lnrare\@:
	! VU DIV: |w| < FMIN -> +-MAXF
	mov	#20,r0
	fmov.s	@(r0,r13),fr13
	flds	fr3,fpul
	sts	fpul,r1
	cmp/pz	r1
	bt	.Lnq\@
	bra	.Lnq\@
	fneg	fr13
.Lndone\@:
	! ---- the last vertex's packet words; r[] = Q X Y Z F S T
	sts	fpul,r4
.if \iv
	mov.l	r3,@r7
	mov.l	r1,@(4,r7)
	mov.l	r2,@(8,r7)
	mov.l	r4,@(16,r7)
	fmov.s	fr4,@-r7
	fmov.s	fr13,@-r7
	fmov.s	fr5,@-r7
.else
	mov.l	r3,@(28,r7)
	mov.l	r1,@(20,r7)
	mov.l	r2,@(24,r7)
	mov.l	r4,@(32,r7)
	mov.l	r11,@r7
	fmov.s	fr13,@-r7
	fmov.s	fr5,@-r7
	fmov.s	fr4,@-r7
.endif
	mov.l	@r15,r1
	add	#60,r1
	fmov.s	fr5,@-r1
	fmov.s	fr4,@-r1
	fmov.s	fr9,@-r1
	fmov.s	fr2,@-r1
	fmov.s	fr1,@-r1
	fmov.s	fr0,@-r1
	fmov.s	fr13,@-r1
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
	SD_NC _dc_sd_nc_PI, 1
	SD_NC _dc_sd_nc_P, 0
	SD_NC _dc_sd_nc_PIv, 1, 1
	SD_NC _dc_sd_nc_Pv, 0, 1
! Fused no-clip prelit batch (dc_vu1_native2.c nc_fuse; dc_vu1_ta.h "Fused strip packets"): SD_NC's vertex (the input
! written to VU memory, the same VU operations in the same order) with the TA entry written in the same loop
! (VU1N_TAIV's STQ conversion, native_sh4.s: same operations) and the packet's scan (ta_iv_run: A minimum, the first
! vertices with the smallest / largest Q > 0 and their Z words, their count).  No compact record.
! F word = FTRC((fa + fb Q) * 16) clamped to 0 .. 4080 in integers (dc_vu1_native2.c ftoi4f).
! void dc_sd_ncf_<v>(dc_sd_ncf_t *a), a (dc_vu1_native2.c; 8-byte aligned, as KP and in: FMOV pairs) =
!   0 KP, 4 pos (out: the last F word), 8 uv (out: the last colour word), 12 d (TA entries, 32-byte aligned), 16 n,
!   20 col, 24 in, 28 MAXF, 32 2^-12, 36 FMIN, 40 fa, 44 fb, 48 ZMIN, 52 ub, 56 ua, 60 vb, 64 va, 68 ofx, 72 kx, 76 ofy,
!   80 ky, 84 16.0, 88 4080, 92 PVR_CMD_VERTEX, 96 0x80808080, 100 0x00FF00FF, 104 cm, 108 co, 112 fogmask,
!   116 zlo word, 120 zhi word, 124 Q X Y Z S T of the last vertex, 148 amin, 152 npos, 156 qlo, 160 qhi (out).
! Software-pipelined as native_sh4.s VU1N_P2S (every float operation and its operands per value as before; the
! entries, the input, the scan and the outputs are equal).  Per iteration, one flycast block up to the ZMIN branch:
!   X(k)   (XF bank, FPSCR.SZ = 1): pos / uv / colour of vertex k into the input (pos through integer registers: the
!          streams are 4-byte aligned), its entry's command word (MOVCA.L: the line's first touch) and colour word,
!          the A minimum (in a + 148), clip = MVP * (pos, 1), FDIV, uv ITOF12, r11 = |w| < FMIN;
!   F(k-1) (FR bank, SZ = 0): the F word, S T X Y Z * Q, the entry's x y z u v and fog words, then the scan;
!   T(k):  clip, Q, S, T of vertex k into the FR bank as pairs; r11 -> Q = +-MAXF (the division is unconditional:
!          FPSCR enables are 0).
! Registers: r4 a, r5 KP cursor, r6 pos, r7 d (entry k after X(k)), r8 n, r9 uv, r10 in, r11 the guard flag, r12 npos,
!   r13 a + 88, r14 col, r3 the constant cursor (F); XF bank: pos fr8 fr9 fr0, clip x y dr4, z w dr2, Q fr12, S fr13,
!   T fr15; FR bank: fr0-3 clip (fr3 X after the conversion), fr10 Q, fr11 S, fr13 T, fr12 16, fr14 qlo, fr15 qhi.
! T (flag): the Q > ZMIN compare is the last T write before its branch.
.macro NCFX
	frchg
	mov.l	@r6+,r0
	add	#32,r7
	mov.l	@r6+,r1
	mov.l	r0,@r10
	lds	r0,fpul
	mov.l	@r6+,r2
	fsts	fpul,fr8
	mov.l	r1,@(4,r10)
	lds	r1,fpul
	mov.l	r2,@(8,r10)
	fsts	fpul,fr9
	fmov	@r5+,dr4
	lds	r2,fpul
	fmul	fr8,fr4
	fsts	fpul,fr0
	fmul	fr8,fr5
	fmov	@r5+,dr6
	fmul	fr9,fr6
	mov	#0,r2
	fmul	fr9,fr7
	mov.l	r2,@(12,r10)
	fmov	@r5+,dr10
	fmul	fr0,fr10
	mov.l	r2,@(40,r10)
	fmul	fr0,fr11
	mov.l	r2,@(44,r10)
	fmov	@r5+,dr12
	fadd	fr6,fr4
	fmov	@r5+,dr2
	fadd	fr7,fr5
	fmov	@r5+,dr14
	fmul	fr8,fr2
	fmov	@r5+,dr6
	fmul	fr8,fr3
	fadd	fr10,fr4
	mov.l	@(4,r13),r0
	fadd	fr11,fr5
	fmov	@r5+,dr10
	fmul	fr9,fr14
	movca.l	r0,@r7
	fmul	fr9,fr15
	mov.l	@r14+,r1
	fadd	fr12,fr4
	mov.l	r1,@(8,r4)
	extu.b	r1,r0
	mov.l	r0,@(16,r10)
	mov	r1,r0
	shlr8	r0
	fadd	fr13,fr5
	extu.b	r0,r2
	mov.l	r2,@(20,r10)
	shlr8	r0
	extu.b	r0,r2
	mov.l	r2,@(24,r10)
	shlr8	r0
	mov.l	r0,@(28,r10)
	mov.l	@(60,r13),r3
	sub	r3,r0
	mov	r0,r2
	shll	r2
	subc	r2,r2
	and	r2,r0
	add	r0,r3
	mov.l	r3,@(60,r13)
	mov.l	@(8,r13),r2
	and	r1,r2
	fmul	fr0,fr6
	xor	r2,r1
	fmul	fr0,fr7
	add	r1,r1
	mov	r2,r0
	shlr2	r0
	fadd	fr14,fr2
	shlr2	r0
	fadd	fr15,fr3
	shlr2	r0
	fadd	fr6,fr2
	shlr	r0
	fadd	fr7,fr3
	add	r2,r2
	fadd	fr10,fr2
	sub	r0,r2
	fadd	fr11,fr3
	or	r2,r1
	fldi1	fr12
	swap.w	r1,r2
	fdiv	fr3,fr12
	xor	r1,r2
	mov.l	@(12,r13),r0
	and	r0,r2
	xor	r2,r1
	mov.l	@(16,r13),r0
	and	r0,r1
	mov.l	@(20,r13),r0
	or	r0,r1
	mov.l	r1,@(24,r7)
	mov.w	@r9+,r3
	mov.l	r3,@(32,r10)
	mov.w	@r9+,r11
	mov.l	r11,@(36,r10)
	mov	#32,r0
	flds	fr3,fpul
	fmov	@(r0,r4),dr6
	fsts	fpul,fr0
	add	#-64,r5
	fabs	fr0
	add	#48,r10
	fcmp/gt	fr0,fr7
	lds	r3,fpul
	float	fpul,fr13
	lds	r11,fpul
	float	fpul,fr15
	movt	r11
	fmul	fr6,fr13
	fmul	fr6,fr15
	frchg
.endm
.macro NCFF
	fschg
	mov	#84,r0
	fmov.s	@(r0,r4),fr12
	mov	r4,r3
	fmul	fr10,fr11
	add	#40,r3
	fmul	fr10,fr13
	fmov.s	@r3+,fr8
	fmul	fr10,fr0
	fmov.s	@r3+,fr9
	fmul	fr10,fr9
	fmul	fr10,fr1
	fadd	fr8,fr9
	fmul	fr10,fr2
	fmul	fr12,fr9
	ftrc	fr9,fpul
	sts	fpul,r2
	fmov	fr0,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	float	fpul,fr4
	fmov	fr1,fr8
	fmul	fr12,fr8
	mov	r2,r1
	ftrc	fr8,fpul
	shll	r1
	float	fpul,fr5
	fmov.s	@r3+,fr7
	fmov	fr0,fr3
	subc	r1,r1
	fmov	fr10,fr6
	fmul	fr6,fr6
	fsrra	fr6
	fmov	fr11,fr0
	fmul	fr6,fr0
	fmov.s	@r3+,fr8
	fmov.s	@r3+,fr9
	fmac	fr0,fr9,fr8
	fmov	fr13,fr9
	fmul	fr6,fr9
	fmov.s	@r3+,fr6
	not	r1,r1
	fmov.s	@r3+,fr0
	fmac	fr0,fr9,fr6
	fmov.s	@r3+,fr9
	fsub	fr9,fr4
	and	r1,r2
	mov.l	@r13,r1
	cmp/gt	r1,r2
	movt	r0
	fmov.s	@r3+,fr9
	neg	r0,r0
	fmul	fr9,fr4
	xor	r2,r1
	fmov.s	@r3+,fr9
	and	r0,r1
	fsub	fr9,fr5
	xor	r1,r2
	mov.l	r2,@(4,r4)
	not	r2,r2
	fmov.s	@r3+,fr9
	shll16	r2
	fmul	fr9,fr5
	shll2	r2
	shll2	r2
	mov.l	@(24,r13),r0
	and	r0,r2
	mov	r7,r1
	mov.l	r2,@-r1
	add	#-4,r1
	fcmp/gt	fr7,fr10
	fmov.s	fr6,@-r1
	fmov.s	fr8,@-r1
	fmov.s	fr10,@-r1
	fmov.s	fr5,@-r1
	fmov.s	fr4,@-r1
.endm
! the scan of the vertex in fr10 (Q) / fr2 (Z); stubs: NCFSCANX
.macro NCFSCAN t
	fldi0	fr8
	fcmp/gt	fr8,fr10
	bf	.Lfscan\t
	add	#1,r12
	fcmp/gt	fr8,fr15
	bf	.Lffirst\t
	fcmp/gt	fr10,fr14
	bt	.Lfsetlo\t
	fcmp/gt	fr15,fr10
	bt	.Lfsethi\t
.Lfscan\t:
.endm
! Q not > ZMIN (or NaN), after the entry's stores: rq = 0 if !(Q * Q > 0), else FSRRA(Q * Q) with the sign of Q;
! u v as the loop; z = 0 + ZMIN; the entry's z u v rewritten.  Then the stubs of the scan: the first Q > 0 / a smaller /
! a larger one: the extreme and its Z word FTRC(Z * 16)
.macro NCFSCANX t
.Lfrare\t:
	fmov	fr10,fr6
	fmul	fr6,fr6
	fldi0	fr9
	fcmp/gt	fr9,fr6
	bt	2f
	bra	3f
	fldi0	fr6
2:	fsrra	fr6
	fcmp/gt	fr10,fr9
	bf	3f
	fneg	fr6
3:	fmov	fr11,fr0
	fmul	fr6,fr0
	mov	r4,r3
	add	#48,r3
	fmov.s	@r3+,fr7
	fmov.s	@r3+,fr8
	fmov.s	@r3+,fr9
	fmac	fr0,fr9,fr8
	fmov	fr13,fr9
	fmul	fr6,fr9
	fmov.s	@r3+,fr6
	fmov.s	@r3+,fr0
	fmac	fr0,fr9,fr6
	fldi0	fr9
	fadd	fr7,fr9
	mov	r7,r1
	add	#-8,r1
	fmov.s	fr6,@-r1
	fmov.s	fr8,@-r1
	bra	.Lfback\t
	fmov.s	fr9,@-r1
.Lffirst\t:
	fmov	fr10,fr14
	fmov	fr10,fr15
	fmov	fr2,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	sts	fpul,r1
	mov.l	r1,@(28,r13)
	bra	.Lfscan\t
	mov.l	r1,@(32,r13)
.Lfsetlo\t:
	fmov	fr10,fr14
	fmov	fr2,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	sts	fpul,r1
	bra	.Lfscan\t
	mov.l	r1,@(28,r13)
.Lfsethi\t:
	fmov	fr10,fr15
	fmov	fr2,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	sts	fpul,r1
	bra	.Lfscan\t
	mov.l	r1,@(32,r13)
.endm
! T(k) (FPSCR.SZ = 1); NCFQMAX: |w| < FMIN: Q = +-MAXF
.macro NCFT
	fmov	xd4,dr0
	fmov	xd2,dr2
	fmov	xd12,dr10
	tst	r11,r11
	fmov	xd14,dr12
.endm
.macro NCFQMAX back
	mov.l	@(28,r4),r0
	lds	r0,fpul
	fsts	fpul,fr10
	flds	fr3,fpul
	sts	fpul,r1
	cmp/pz	r1
	bt	\back
	bra	\back
	fneg	fr10
.endm
.macro SD_NCF name, uv16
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
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r9
	mov.l	@(12,r4),r7
	mov.l	@(16,r4),r8
	mov.l	@(20,r4),r14
	mov.l	@(24,r4),r10
	mov	r4,r13
	add	#88,r13
	fldi0	fr14
	fldi0	fr15
	mov	#-1,r0
	extu.b	r0,r0
	mov.l	r0,@(60,r13)
	mov	#0,r12
	add	#-32,r7
	fschg
	NCFX
	NCFT
	bt	.Lb0\@
	NCFQMAX	.Lb0\@
.Lb0\@:
	dt	r8
	bf	.Ltop\@
	bra	.Llast\@
	nop
.Ltop\@:
	NCFX
	NCFF
	bf	.Lfrare_a\name
.Lfback_a\name:
	NCFSCAN	_a\name
	fschg
	NCFT
	bf	.Lq1\@
.Lb1\@:
	dt	r8
	bt	.Llast\@
	bra	.Ltop\@
	nop
.Lq1\@:
	NCFQMAX	.Lb1\@
	NCFSCANX _a\name
.Llast\@:
	add	#32,r7
	NCFF
	bf	.Lfrare_b\name
.Lfback_b\name:
	NCFSCAN	_b\name
	mov	r13,r1
	add	#60,r1
	fmov.s	fr13,@-r1
	fmov.s	fr11,@-r1
	fmov.s	fr2,@-r1
	fmov.s	fr1,@-r1
	fmov.s	fr3,@-r1
	fmov.s	fr10,@-r1
	mov	r13,r1
	add	#64,r1
	mov.l	r12,@r1
	add	#12,r1
	fmov.s	fr15,@-r1
	fmov.s	fr14,@-r1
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
	NCFSCANX _b\name
.endm
	SD_NCF _dc_sd_ncf_PI, 1
! Stream-direct shape P / L matcher (dc_vu1.c sd_try; the C reference sd_match_c: the same checks).
! uint32_t dc_sd_match_p(const uint32_t *p, const uint32_t *e, sd_m_t *m, uint32_t topm): p at the STCYCL 4/4, e the
! packet end (e - p >= 6 words), topm = TOP | (VIF MASK != 0) << 31.  ~0: p[1] not V4-32 n 2 (not P / L).  Codes: V4-32 n 2 -> TOP,
! STCYCL 3/1, V3-32 n -> TOP+2, V4-8 / V3-32 / V3-16 n -> TOP+3, V2-16 / V2-32 n -> TOP+4, NOP*, MSCNT inside [p, e);
! destinations relative (the game's form) or absolute; no masked form under a write mask; the input clear of the cached
! constants.  r0 = words through the MSCNT, 0 = no match; m: b.hdr tag pos col uv n top fmt, nz, pw (b.pc: the caller).
! Branch-free: every check ORs into r8 (bad), the loads past a short packet are redirected to p (and set bad), one branch
! at the end (NOPs before the MSCNT: a loop off that path).  Flycast charges the first 3 memory ops of each block 5 cycles
! (MMU on): the C matcher, a block per check, was 16 ms per frame of self time in DR (b132).
! Registers: r4 p, r5 e, r6 m, r7 cursor q, r8 bad, r9 n, r11 0x3FF, r12 TOP, r13 0x10000000 under a write mask else 0,
!   r14 3n, r1 fmt (from the third UNPACK on).
! PMAT c, k, t: bad |= c's destination != TOP + k: relative (bit 15) address k, absolute (TOP + k) & 0x3FF (t: scratch)
.macro PMAT c, k, t
	mov	\c,r0
	shll16	r0
	shll	r0
	movt	r0
	add	#-1,r0
	and	r12,r0
	mov	\c,\t
	and	r11,\t
	sub	r0,\t
	.if \k
	add	#-\k,\t
	.endif
	and	r11,\t
	or	\t,r8
	mov	\c,r0
	and	r13,r0
	or	r0,r8
.endm
! PCLAMP n: bad |= q + n bytes > e; then q = p if so (a load that stays inside the packet)
.macro PCLAMP n
	mov	r7,r0
	add	#\n,r0
	cmp/hi	r5,r0
	movt	r0
	or	r0,r8
	neg	r0,r0
	mov	r7,r3
	xor	r4,r3
	and	r0,r3
	xor	r3,r7
.endm
	.text
	.align 5
	.global _dc_sd_match_p
_dc_sd_match_p:
	mov.l	@(4,r4),r1
	mov	r1,r0
	shlr16	r0
	extu.b	r0,r3
	shlr8	r0
	and	#0x6F,r0
	cmp/eq	#0x6C,r0
	movt	r2
	mov	r3,r0
	cmp/eq	#2,r0
	movt	r3
	and	r3,r2
	mov	r5,r0
	sub	r4,r0
	mov	#68,r3
	cmp/ge	r3,r0
	movt	r0
	and	r2,r0
	tst	r0,r0
	bf	.Lpm_go
	add	#-1,r2              ! not P / L: ~0; P / L in fewer than 17 words: 0
	rts
	mov	r2,r0
.Lpm_go:	! P / L kind, 17 words at least: p[1] .. p[16] readable
	mov.l	r8,@-r15
	mov.l	r9,@-r15
	mov.l	r10,@-r15
	mov.l	r11,@-r15
	mov.l	r12,@-r15
	mov.l	r13,@-r15
	mov.l	r14,@-r15
	mov.l	@(40,r4),r2
	mov.l	@(44,r4),r3
	mov	#4,r11
	shll8	r11
	add	#-1,r11
	mov	r7,r12
	shll	r12
	subc	r13,r13
	shlr	r12
	mov.l	.Lpm_m28,r0
	and	r0,r13
	mov	#0,r8
	! V4-32 n 2 -> TOP, V3-32 n -> TOP+2, STCYCL 3/1 (without the IRQ bit)
	PMAT	r1, 0, r7
	PMAT	r3, 2, r7
	shll	r2
	mov.l	.Lpm_stc,r0
	xor	r0,r2
	or	r2,r8
	! c2: V3-32 (0x68 without the IRQ and M bits), n = num != 0
	mov	r3,r0
	shlr16	r0
	extu.b	r0,r9
	shlr8	r0
	and	#0x6F,r0
	xor	#0x68,r0
	or	r0,r8
	tst	r9,r9
	movt	r0
	or	r0,r8
	! hi = TOP + 1 + 3n (the last input qword) <= 1023 and clear of the cached constants: not (hi >= 218 and
	! (TOP <= 219 or (TOP <= 731 and hi >= 730) or hi >= 1016))
	mov	r9,r14
	add	r14,r14
	add	r9,r14
	mov	r12,r1
	add	r14,r1
	add	#1,r1
	mov	r1,r0
	shlr8	r0
	shlr2	r0
	or	r0,r8
	mov.w	.Lpm_218,r2
	cmp/hs	r2,r1
	movt	r3
	add	#1,r2
	cmp/hs	r12,r2
	movt	r7
	mov.w	.Lpm_730,r2
	cmp/hs	r2,r1
	movt	r0
	add	#1,r2
	cmp/hs	r12,r2
	movt	r10
	and	r10,r0
	or	r0,r7
	mov.w	.Lpm_1016,r2
	cmp/hs	r2,r1
	movt	r0
	or	r0,r7
	and	r3,r7
	or	r7,r8
	mov.l	r9,@(20,r6)
	mov.l	r12,@(24,r6)
	! the third UNPACK at p + 12 + 3n, 3 words left at least: V4-8 (P) / V3-32 / V3-16 (L) n -> TOP+3
	mov	r14,r7
	add	#12,r7
	shll2	r7
	add	r4,r7
	PCLAMP	12
	mov.l	@r7+,r2
	mov.l	r7,@(12,r6)
	PMAT	r2, 3, r3
	mov	r2,r0
	shlr16	r0
	extu.b	r0,r3
	xor	r9,r3
	or	r3,r8
	mov	r2,r1
	shlr8	r0
	and	#0x6F,r0
	cmp/eq	#0x6E,r0
	movt	r3
	cmp/eq	#0x68,r0
	movt	r10
	cmp/eq	#0x69,r0
	movt	r2
	mov	r3,r0
	or	r10,r0
	or	r2,r0
	xor	#1,r0
	or	r0,r8
	neg	r3,r3
	neg	r10,r10
	neg	r2,r2
	! fmt: V4-8 COL_USN (USN), V3-32 SHAPE_L, V3-16 SHAPE_L | N16 (| N_USN)
	mov	r1,r0
	shlr8	r0
	and	#0x40,r0
	mov	r0,r1
	or	#48,r0
	and	r2,r0
	shlr2	r1
	shlr2	r1
	shlr2	r1
	and	r3,r1
	or	r0,r1
	mov	#16,r0
	and	r10,r0
	or	r0,r1
	! its payload: n, 3n, (3n + 1) / 2 words
	mov	r9,r0
	and	r3,r0
	and	r14,r10
	or	r10,r0
	mov	r14,r3
	add	#1,r3
	shlr	r3
	and	r2,r3
	or	r3,r0
	shll2	r0
	add	r0,r7
	! the fourth, 2 words left at least: V2-16 / V2-32 n -> TOP+4
	PCLAMP	8
	mov.l	@r7+,r2
	mov.l	r7,@(16,r6)
	PMAT	r2, 4, r3
	mov	r2,r0
	shlr16	r0
	extu.b	r0,r3
	xor	r9,r3
	or	r3,r8
	mov	r2,r3
	shlr8	r0
	and	#0x6F,r0
	cmp/eq	#0x65,r0
	movt	r10
	cmp/eq	#0x64,r0
	movt	r2
	mov	r10,r0
	or	r2,r0
	xor	#1,r0
	or	r0,r8
	neg	r10,r10
	neg	r2,r2
	! fmt: V2-16 UV16 (| UV_USN); payload n (V2-16), 2n (V2-32)
	mov	r3,r0
	shlr8	r0
	and	#0x40,r0
	shlr2	r0
	shlr2	r0
	or	#2,r0
	and	r10,r0
	or	r0,r1
	and	r9,r10
	mov	r9,r0
	add	r0,r0
	and	r2,r0
	or	r10,r0
	shll2	r0
	add	r0,r7
	! the next code: the MSCNT (no NOPs; else .Lpm_slow)
	PCLAMP	4
	mov.l	@r7,r2
	mov	r2,r0
	shlr16	r0
	shlr8	r0
	and	#0x7F,r0
	tst	r0,r0
	movt	r10
	cmp/eq	#0x17,r0
	movt	r0
	xor	#1,r0
	or	r8,r0
	tst	r0,r0
	bf	.Lpm_slow
	mov	r7,r10
.Lpm_ok:	! r7 at the MSCNT, r10 the payload end, r1 fmt
	mov.l	r1,@(32,r6)
	mov	r4,r0
	add	#8,r0
	mov.l	r0,@r6
	add	#16,r0
	mov.l	r0,@(4,r6)
	add	#24,r0
	mov.l	r0,@(8,r6)
	mov	r7,r0
	sub	r10,r0
	shlr2	r0
	mov.l	r0,@(44,r6)
	mov	r10,r0
	sub	r4,r0
	shlr2	r0
	add	#-6,r0
	mov.l	r0,@(48,r6)
	mov	r7,r0
	sub	r4,r0
	shlr2	r0
	add	#1,r0
.Lpm_ret:
	mov.l	@r15+,r14
	mov.l	@r15+,r13
	mov.l	@r15+,r12
	mov.l	@r15+,r11
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	rts
	mov.l	@r15+,r8
.Lpm_slow:	! bad, or NOPs (r10 = 1) before the MSCNT, or another code
	tst	r8,r8
	bf	.Lpm_fail
	tst	r10,r10
	bt	.Lpm_fail
	mov	r7,r10
	mov.l	.Lpm_7f,r3
1:	add	#4,r7
	cmp/hs	r5,r7
	bt	.Lpm_fail
	mov.l	@r7,r2
	tst	r3,r2
	bt	1b
	mov	r2,r0
	shlr16	r0
	shlr8	r0
	and	#0x7F,r0
	cmp/eq	#0x17,r0
	bt	.Lpm_ok
.Lpm_fail:
	bra	.Lpm_ret
	mov	#0,r0
	.align 2
.Lpm_m28:	.long	0x10000000
.Lpm_stc:	.long	0x02000206
.Lpm_7f:	.long	0x7F000000
.Lpm_218:	.word	218
.Lpm_730:	.word	730
.Lpm_1016:	.word	1016
