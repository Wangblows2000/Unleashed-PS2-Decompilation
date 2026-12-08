! VU1 native kernels, pass 2 (dc_vu1_native.c): per vertex clip = MVP * (pos, 1), Q, ST, screen, guard band,
! fog, backface (ADC), XYZF2, prelit colour copy.  Float operations in the VU program's order (RZ set by dc_vu1_run).
! int vu1n_p2_<v>(vu1n_p2_t *a): 0 = batch written, 1 = a vertex is outside the guard band (nothing but the GIF
! area and the skin records written: the caller runs the translated program).  a: K, in, rec, out, n, M, -, -,
! h[8] (a0 a1 a2 b0 b1 b2 cs q).  rec (skinned, 32 B / vertex): A, B bone rows (C), P, N written here (exact variants:
! the skin of each vertex in the XF bank, so a guard-band exit wastes no later vertex) or by the C pass (FTRV variants).
! K (floats): 0 2^-12, 1 MAXF bits, 2-17 MVP lane-major (lane i: M0i M1i M2i M3i), then in order of use:
!   18 FMIN, 19 s25x, 20 s24x, 21 s25y, 22 s24y, 23 s26x, 24 s27x, 25 s26y, 26 s27y, 27 s26w,
!   28 g0, 29 h0, 30 g1, 31 h1, 32 g3, 33 h3, 34 s26z, 35 s27z, 36 s25w, 37 s24w, 38 255, 39 16, 40 FMIN, 41 2^31
! Registers: fr0-3 clip / screen x y z w, fr4-8 temporaries (fr8 = 16.0), fr9 Q, fr11 b1, fr12 b0, fr13 a1, fr14 a0,
!   fr15 cull sign; r5 K, r4 K cursor start, r6 in (48 B / vertex), r7 out (48 B), r8 count, r9 rec (32 B), r10 a2 bits,
!   r11 b2 bits, r12 K cursor, r13 0x8000, r14 0x3F800000.
! ---- skin helpers (XF bank, after frchg): fr0-2 pos xyz, fr3 w, fr4-6 normal, fr7 1 - w, fr8-10 P, fr11-13 N,
! fr14 blended bone element b, fr15 temporary; r1 bone A rows, r2 bone B rows (2-bone).  Operations as skin_c().
.macro SKB s
.if \s == 2
	fmov.s	@r1+,fr14
	fmul	fr7,fr14
	fmov.s	@r2+,fr15
	fmul	fr3,fr15
	fadd	fr15,fr14
.else
	fmov.s	@r1+,fr14
.endif
.endm
.macro SKR0 s, p, n
	SKB	\s
	fmov	fr14,\p
	fmul	fr0,\p
	fmov	fr14,\n
	fmul	fr4,\n
.endm
.macro SKR s, p, n, c, cn
	SKB	\s
	fmov	fr14,fr15
	fmul	\c,fr15
	fadd	fr15,\p
	fmul	\cn,fr14
	fadd	fr14,\n
.endm
.macro SKR3 s, p
	SKB	\s
	fadd	fr14,\p
.endm
.macro SKNEXT s
	add	#4,r1
.if \s == 2
	add	#4,r2
.endif
.endm
.macro VU1N_P2 name, prelit, itof, skin, ftrv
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
.if \ftrv
	mov.l	@(20,r4),r1
	frchg
	fmov.s	@r1+,fr0
	fmov.s	@r1+,fr1
	fmov.s	@r1+,fr2
	fmov.s	@r1+,fr3
	fmov.s	@r1+,fr4
	fmov.s	@r1+,fr5
	fmov.s	@r1+,fr6
	fmov.s	@r1+,fr7
	fmov.s	@r1+,fr8
	fmov.s	@r1+,fr9
	fmov.s	@r1+,fr10
	fmov.s	@r1+,fr11
	fmov.s	@r1+,fr12
	fmov.s	@r1+,fr13
	fmov.s	@r1+,fr14
	fmov.s	@r1+,fr15
	frchg
.endif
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
	fldi1	fr7
	flds	fr7,fpul
	sts	fpul,r14
	mov	r5,r4
.if \ftrv
	add	#72,r4
.else
	add	#8,r4
.endif
.Lloop\@:
	mov	r4,r12
.if \skin && (\ftrv == 0)
	! ---- skin (XF bank): rec P = M * (pos, 1), N = M3x3 * n
	mov.l	@r9,r1
  .if \skin == 2
	mov.l	@(4,r9),r2
  .endif
	mov	r6,r3
	frchg
	fmov.s	@r3+,fr0
	fmov.s	@r3+,fr1
	fmov.s	@r3+,fr2
  .if \skin == 2
	fmov.s	@r3+,fr3
	fldi1	fr7
	fsub	fr3,fr7
  .else
	add	#4,r3
  .endif
	fmov.s	@r3+,fr4
	fmov.s	@r3+,fr5
	fmov.s	@r3,fr6
	SKR0	\skin, fr8, fr11
	SKR0	\skin, fr9, fr12
	SKR0	\skin, fr10, fr13
	SKNEXT	\skin
	SKR	\skin, fr8, fr11, fr1, fr5
	SKR	\skin, fr9, fr12, fr1, fr5
	SKR	\skin, fr10, fr13, fr1, fr5
	SKNEXT	\skin
	SKR	\skin, fr8, fr11, fr2, fr6
	SKR	\skin, fr9, fr12, fr2, fr6
	SKR	\skin, fr10, fr13, fr2, fr6
	SKNEXT	\skin
	SKR3	\skin, fr8
	SKR3	\skin, fr9
	SKR3	\skin, fr10
	mov	r9,r3
	add	#32,r3
	fmov.s	fr13,@-r3
	fmov.s	fr12,@-r3
	fmov.s	fr11,@-r3
	fmov.s	fr10,@-r3
	fmov.s	fr9,@-r3
	fmov.s	fr8,@-r3
	frchg
.endif
	! ---- clip = MVP * (pos, 1)
.if \ftrv
  .if \skin
	mov	r9,r1
	add	#8,r1
	fmov.s	@r1+,fr0
	fmov.s	@r1+,fr1
	fmov.s	@r1,fr2
  .else
	mov	r6,r1
	fmov.s	@r1+,fr0
	fmov.s	@r1+,fr1
	fmov.s	@r1,fr2
  .endif
	fldi1	fr3
	ftrv	xmtrx,fv0
.else
  .if \skin
	mov	r9,r1
	add	#8,r1
	fmov.s	@r1+,fr4
	fmov.s	@r1+,fr5
	fmov.s	@r1,fr6
  .else
	mov	r6,r1
	fmov.s	@r1+,fr4
	fmov.s	@r1+,fr5
	fmov.s	@r1,fr6
  .endif
  .irp c, fr0, fr1, fr2, fr3
	fmov.s	@r12+,\c
	fmul	fr4,\c
	fmov.s	@r12+,fr7
	fmul	fr5,fr7
	fadd	fr7,\c
	fmov.s	@r12+,fr7
	fmul	fr6,fr7
	fadd	fr7,\c
	fmov.s	@r12+,fr7
	fadd	fr7,\c
  .endr
.endif
	! ---- Q = 1 / clip.w (VU DIV: |w| < FMIN -> +-MAXF)
	fmov	fr3,fr8
	fabs	fr8
	fmov.s	@r12+,fr9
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
	! ---- ST = (uv * VF25 + VF24) * Q, Q, uv.w
	mov	r6,r1
	add	#32,r1
	fmov.s	@r1+,fr4
	fmov.s	@r1,fr5
.if \skin == 2
	mov	r14,r2
.else
	mov.l	@(44,r6),r2
.endif
.if \itof
	flds	fr4,fpul
	float	fpul,fr4
	flds	fr5,fpul
	float	fpul,fr5
	fmov.s	@r5,fr7
	fmul	fr7,fr4
	fmul	fr7,fr5
.endif
	fmov.s	@r12+,fr7
	fmul	fr7,fr4
	fmov.s	@r12+,fr7
	fadd	fr7,fr4
	fmul	fr9,fr4
	fmov.s	@r12+,fr7
	fmul	fr7,fr5
	fmov.s	@r12+,fr7
	fadd	fr7,fr5
	fmul	fr9,fr5
	mov	r7,r1
	add	#12,r1
	fmov.s	fr9,@-r1
	fmov.s	fr5,@-r1
	fmov.s	fr4,@-r1
	mov.l	r2,@(12,r7)
.if \prelit
	mov.l	@(16,r6),r0
	mov.l	@(20,r6),r1
	mov.l	@(24,r6),r2
	mov.l	@(28,r6),r3
	mov.l	r0,@(16,r7)
	mov.l	r1,@(20,r7)
	mov.l	r2,@(24,r7)
	mov.l	r3,@(28,r7)
.endif
	! ---- screen x y w, guard band VF16 < s < VF17 on x y w
	fmov.s	@r12+,fr7
	fmul	fr7,fr0
	fmul	fr9,fr0
	fmov.s	@r12+,fr7
	fadd	fr7,fr0
	fmov.s	@r12+,fr7
	fmul	fr7,fr1
	fmul	fr9,fr1
	fmov.s	@r12+,fr7
	fadd	fr7,fr1
	fmov.s	@r12+,fr7
	fmul	fr7,fr3
	fmov.s	@r12+,fr7
	fcmp/gt	fr7,fr0
	bf	1f
	fmov.s	@r12+,fr7
	fcmp/gt	fr0,fr7
	bf	1f
	fmov.s	@r12+,fr7
	fcmp/gt	fr7,fr1
	bf	1f
	fmov.s	@r12+,fr7
	fcmp/gt	fr1,fr7
	bf	1f
	fmov.s	@r12+,fr7
	fcmp/gt	fr7,fr3
	bf	1f
	fmov.s	@r12+,fr7
	fcmp/gt	fr3,fr7
	bt	2f
1:	bra	.Lfail\@
	nop
2:
	! ---- screen z, fog = clamp(VF24.w + VF25.w * Q, 0, 255)
	fmov.s	@r12+,fr7
	fmul	fr7,fr2
	fmul	fr9,fr2
	fmov.s	@r12+,fr7
	fadd	fr7,fr2
	fmov.s	@r12+,fr4
	fmul	fr9,fr4
	fmov.s	@r12+,fr7
	fadd	fr7,fr4
	fldi0	fr7
	fcmp/gt	fr7,fr4
	bt	3f
	fmov	fr7,fr4
3:	fmov.s	@r12+,fr7
	fcmp/gt	fr4,fr7
	bt	4f
	fmov	fr7,fr4
4:	fmov.s	@r12+,fr8
	fmul	fr8,fr4
	ftrc	fr4,fpul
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
	! ---- XYZF2: FTOI4 x y (inside the guard band: no saturation), z (saturating), fog | ADC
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
	fmov.s	@r12+,fr5
	fcmp/gt	fr4,fr5
	bt	6f
	mov	#-1,r0
	bra	8f
	shlr	r0
6:	fneg	fr5
	fcmp/gt	fr5,fr4
	bt	7f
	mov	#1,r0
	bra	8f
	rotr	r0
7:	ftrc	fr4,fpul
	sts	fpul,r0
8:	mov.l	r0,@(40,r7)
	mov.l	r3,@(44,r7)
	! ---- cull history: b = a, a = (x, y, z)
	fmov	fr14,fr12
	fmov	fr13,fr11
	fmov	fr0,fr14
	fmov	fr1,fr13
	mov	r10,r11
	flds	fr2,fpul
	sts	fpul,r10
	add	#48,r6
	add	#48,r7
.if \skin
	add	#32,r9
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
	mov	#0,r0
.Lret\@:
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
.Lfail\@:
	bra	.Lret\@
	mov	#1,r0
.endm
	VU1N_P2 _vu1n_p2_P,  1, 0, 0, 0
	VU1N_P2 _vu1n_p2_PI, 1, 1, 0, 0
	VU1N_P2 _vu1n_p2_L,  0, 0, 0, 0
	VU1N_P2 _vu1n_p2_LI, 0, 1, 0, 0
	VU1N_P2 _vu1n_p2_S2, 0, 0, 2, 0
	VU1N_P2 _vu1n_p2_S1, 0, 0, 1, 0
	VU1N_P2 _vu1n_p2f_P,  1, 0, 0, 1
	VU1N_P2 _vu1n_p2f_PI, 1, 1, 0, 1
	VU1N_P2 _vu1n_p2f_L,  0, 0, 0, 1
	VU1N_P2 _vu1n_p2f_LI, 0, 1, 0, 1
	VU1N_P2 _vu1n_p2f_S2, 0, 0, 2, 1
	VU1N_P2 _vu1n_p2f_S1, 0, 0, 1, 1
! ---- pass 3 (lit programs): colour = clamp(C * max(L * (n, 1), 0)), RGBAQ = FTOI0.
! int vu1n_p3_<v>(vu1n_p3_t *a): a = { K3, normals (in + 16, 48 B / vertex; skinned: rec N, 32 B, unnormalised:
! normalised here as the program's skin pass), out (RGBAQ of vertex 0, 48 B / vertex), n, a3 }.
! K3: 0 2^-12, 1 cap rgb (VF18.y), 2 cap a (VF18.z), 3 FMIN, 4 MAXF, 5-20 L lane-major, 21-36 C lane-major.
! fr0-3 l, fr4-6 n, fr7-8 temporaries, fr9 0, fr10 cap rgb, fr11 cap a; r1 K cursor, r2 count, r5 K3, r6 n, r7 out.
! k3 variants (kc_build's kc.k3: L lane 3 = (+-0, +-0, +-0, 1), C lane 3 = (+-0, +-0, +-0, normal or 0), C3 rgb normal
! or 0; every lit batch of the game): l3 = 1 for any finite n, so C3 * l3 = C3 and the alpha lane is the constant a3
! (its FTOI0, r4): l lane 3, four multiplies and the alpha lane are not computed; the same values as the general variant.
.macro VU1N_P3 name, itofn, skin, k3
	.text
	.align 5
	.global \name
\name:
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r7
	mov.l	@(12,r4),r2
.if \k3
	mov.l	@(16,r4),r4
.endif
	mov	r5,r1
	add	#4,r1
	fmov.s	@r1+,fr10
	fmov.s	@r1,fr11
	fldi0	fr9
.Lloop\@:
	mov	r5,r1
	add	#20,r1
.if \skin
	mov	r6,r3
	fmov.s	@r3+,fr4
	fmov.s	@r3+,fr5
	fmov.s	@r3,fr6
	add	#32,r6
	! n = N * rcp(sqrt(|(N0 N0 + N1 N1) + N2 N2|)), rcp(s < FMIN) = +MAXF
	fmov	fr4,fr0
	fmul	fr4,fr0
	fmov	fr5,fr7
	fmul	fr5,fr7
	fadd	fr7,fr0
	fmov	fr6,fr7
	fmul	fr6,fr7
	fadd	fr7,fr0
	fabs	fr0
	fsqrt	fr0
	mov	#12,r0
	fmov.s	@(r0,r5),fr7
	fcmp/gt	fr0,fr7
	bf	4f
	mov	#16,r0
	bra	5f
	fmov.s	@(r0,r5),fr1
4:	fldi1	fr1
	fdiv	fr0,fr1
5:	fmul	fr1,fr4
	fmul	fr1,fr5
	fmul	fr1,fr6
.else
	mov	r6,r3
	fmov.s	@r3+,fr4
	fmov.s	@r3+,fr5
	fmov.s	@r3,fr6
	add	#48,r6
.endif
.if \itofn
	fmov.s	@r5,fr7
	flds	fr4,fpul
	float	fpul,fr4
	fmul	fr7,fr4
	flds	fr5,fpul
	float	fpul,fr5
	fmul	fr7,fr5
	flds	fr6,fpul
	float	fpul,fr6
	fmul	fr7,fr6
.endif
  .if \k3
  .irp c, fr0, fr1, fr2
	fmov.s	@r1+,\c
	fmul	fr4,\c
	fmov.s	@r1+,fr7
	fmul	fr5,fr7
	fadd	fr7,\c
	fmov.s	@r1+,fr7
	fmul	fr6,fr7
	fadd	fr7,\c
	fmov.s	@r1+,fr7
	fadd	fr7,\c
	fcmp/gt	fr9,\c
	bt	1f
	fmov	fr9,\c
1:
  .endr
	add	#16,r1
  .irp j, 0, 4, 8
	fmov.s	@r1+,fr7
	fmul	fr0,fr7
	fmov.s	@r1+,fr8
	fmul	fr1,fr8
	fadd	fr8,fr7
	fmov.s	@r1+,fr8
	fmul	fr2,fr8
	fadd	fr8,fr7
	fmov.s	@r1+,fr8
	fadd	fr8,fr7
	fcmp/gt	fr7,fr10
	bt	2f
	fmov	fr10,fr7
2:	fcmp/gt	fr9,fr7
	bt	3f
	fmov	fr9,fr7
3:	ftrc	fr7,fpul
	sts	fpul,r0
	mov.l	r0,@(\j,r7)
  .endr
	mov.l	r4,@(12,r7)
  .else
  .irp c, fr0, fr1, fr2, fr3
	fmov.s	@r1+,\c
	fmul	fr4,\c
	fmov.s	@r1+,fr7
	fmul	fr5,fr7
	fadd	fr7,\c
	fmov.s	@r1+,fr7
	fmul	fr6,fr7
	fadd	fr7,\c
	fmov.s	@r1+,fr7
	fadd	fr7,\c
	fcmp/gt	fr9,\c
	bt	1f
	fmov	fr9,\c
1:
  .endr
  .irp j, 0, 4, 8, 12
	fmov.s	@r1+,fr7
	fmul	fr0,fr7
	fmov.s	@r1+,fr8
	fmul	fr1,fr8
	fadd	fr8,fr7
	fmov.s	@r1+,fr8
	fmul	fr2,fr8
	fadd	fr8,fr7
	fmov.s	@r1+,fr8
	fmul	fr3,fr8
	fadd	fr8,fr7
    .if \j == 12
	fcmp/gt	fr7,fr11
	bt	2f
	fmov	fr11,fr7
    .else
	fcmp/gt	fr7,fr10
	bt	2f
	fmov	fr10,fr7
    .endif
2:	fcmp/gt	fr9,fr7
	bt	3f
	fmov	fr9,fr7
3:	ftrc	fr7,fpul
	sts	fpul,r0
	mov.l	r0,@(\j,r7)
  .endr
  .endif
	add	#48,r7
	dt	r2
	bt	.Ldone\@
	bra	.Lloop\@
	nop
.Ldone\@:
	rts
	mov	#0,r0
.endm
	VU1N_P3 _vu1n_p3_L,  0, 0, 0
	VU1N_P3 _vu1n_p3_LI, 1, 0, 0
	VU1N_P3 _vu1n_p3_S,  0, 1, 0
	VU1N_P3 _vu1n_p3k_L,  0, 0, 1
	VU1N_P3 _vu1n_p3k_LI, 1, 0, 1
	VU1N_P3 _vu1n_p3k_S,  0, 1, 1
! ---- pass 4 (direct TA path, dc_vu1_ta.h): GIF packet vertices -> TA vertex entries, in the caller's FPSCR.
! uint32_t vu1n_ta_<m>(dc_vu1_ta_t *k, const uint32_t *w, uint32_t i, uint32_t n): w = words of vertex i (>= 2); runs
! the strip rules from vertex i while the pool chunk has room for 3 entries; returns the first vertex not done (n when
! all were); k->d / k->last updated.  m = s (modes 1/2: STQ) or z (mode 0: constant u v, depth from Z).
! Entry conversion: subroutine .Lconv (r1 = vertex words -> entry at r8, r10 = it, r8 += 32).
! k offsets: 0 d, 4 dend, 8 kx ky ofx ofy ua ub va vb (s) / 40 fu0 fv0 zsub zmul zadd (z), 60 fogmask, 64 rgbor,
!   68 alut, 72 c8, 104 last.
! Registers: r5 w, r6 i, r7 n, r8 d, r9 dend - 96, r10 last, r11 c8, r12 alut, r13 rgbor, r14 fogmask; fr8 kx, fr9 ky,
!   fr10 ofx, fr11 ofy, fr7 ZMIN; s: fr12 ua, fr13 ub, fr14 va, fr15 vb (fr0-fr6 temporaries); z: fr12 fu0, fr13 fv0,
!   fr14 zsub, fr15 zmul, fr6 zadd.  Strip state = code position (.Lopen: vertex i - 1 >= 2 drawn, .Lclosed).
.macro TA_COL o
	! col = alut[A] << 24 | rgbor | c8[R] << 16 | c8[G] << 8 | c8[B]  (RGBAQ at r1 + o); oargb into r3
	mov.l	@(\o,r1),r0
	extu.b	r0,r0
	mov.b	@(r0,r11),r2
	mov.l	@(\o+4,r1),r0
	extu.b	r2,r2
	shll16	r2
	extu.b	r0,r0
	mov.b	@(r0,r11),r3
	mov.l	@(\o+8,r1),r0
	extu.b	r3,r3
	shll8	r3
	or	r3,r2
	extu.b	r0,r0
	mov.b	@(r0,r11),r3
	mov.l	@(\o+12,r1),r0
	extu.b	r3,r3
	or	r3,r2
	extu.b	r0,r0
	mov.b	@(r0,r12),r3
	shll16	r3
	shll8	r3
	or	r3,r2
	or	r13,r2
	! oargb = ((255 - ((F >> 4) & 255)) << 24) & fogmask
	mov.l	@(\o+28,r1),r3
	shlr2	r3
	shlr2	r3
	not	r3,r3
	shll16	r3
	shll8	r3
	and	r14,r3
.endm
.macro VU1N_TA name, stq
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
	sts.l	pr,@-r15
	mov.l	@r4,r8
	mov.l	@(4,r4),r9
	add	#-96,r9
	mov	r4,r1
	add	#8,r1
	fmov.s	@r1+,fr8
	fmov.s	@r1+,fr9
	fmov.s	@r1+,fr10
	fmov.s	@r1+,fr11
.if \stq
	fmov.s	@r1+,fr12
	fmov.s	@r1+,fr13
	fmov.s	@r1+,fr14
	fmov.s	@r1+,fr15
.else
	add	#16,r1
	fmov.s	@r1+,fr12
	fmov.s	@r1+,fr13
	fmov.s	@r1+,fr14
	fmov.s	@r1+,fr15
	fmov.s	@r1+,fr6
.endif
	mov.l	@(60,r4),r14
	mov	#64,r0
	mov.l	@(r0,r4),r13
	mov	#68,r0
	mov.l	@(r0,r4),r12
	mov	#72,r0
	mov.l	@(r0,r4),r11
	mov	#104,r0
	mov.l	@(r0,r4),r10
	mova	.Lzmin\@,r0
	fmov.s	@r0,fr7
	! state: open (vertex i - 1 >= 2 drawn) or closed
	mov	#3,r0
	cmp/hs	r0,r6
	bf	.Lclosed\@
	mov	r5,r1
	add	#-4,r1
	mov.l	@r1,r0
	shll16	r0
	cmp/pz	r0
	bf	.Lclosed\@
.Lopen\@:		! previous vertex drawn: a drawn vertex appends, an ADC ends the strip
	cmp/hs	r7,r6
	bt	.Ldone\@
	cmp/hi	r9,r8
	bt	.Ldone\@
	mov.l	@(44,r5),r0
	shll16	r0
	cmp/pz	r0
	bf	.Lend\@
	bsr	.Lconv\@
	mov	r5,r1
	add	#1,r6
	bra	.Lopen\@
	add	#48,r5
.Lend\@:
	mov.l	.Leol\@,r0
	mov.l	r0,@r10
	add	#1,r6
	add	#48,r5
.Lclosed\@:		! previous vertex not drawn: a drawn vertex starts a strip (i - 2, i - 1, i)
	cmp/hs	r7,r6
	bt	.Ldone\@
	cmp/hi	r9,r8
	bt	.Ldone\@
	mov.l	@(44,r5),r0
	shll16	r0
	cmp/pz	r0
	bt	.Lstart\@
	add	#1,r6
	bra	.Lclosed\@
	add	#48,r5
.Lstart\@:
	mov	r5,r1
	bsr	.Lconv\@
	add	#-96,r1
	mov	r5,r1
	bsr	.Lconv\@
	add	#-48,r1
	bsr	.Lconv\@
	mov	r5,r1
	add	#1,r6
	bra	.Lopen\@
	add	#48,r5
.Ldone\@:
	mov.l	r8,@r4
	mov	#104,r0
	mov.l	r10,@(r0,r4)
	mov	r6,r0
	lds.l	@r15+,pr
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
	! ---- one entry: r1 = vertex words (ST S T Q -, RGBAQ, XYZF2 X Y Z F) -> @r8; clobbers r0-r3, fr0-fr5, fpul
	.align 2
.Lconv\@:
	mov.l	@(32,r1),r0
	extu.w	r0,r0
	lds	r0,fpul
	mov.l	@(36,r1),r0
	float	fpul,fr1
	extu.w	r0,r0
	lds	r0,fpul
	fsub	fr10,fr1
	float	fpul,fr2
	fmul	fr8,fr1
	fsub	fr11,fr2
	fmul	fr9,fr2
.if \stq
	! rq = recip_q(Q): FSRRA(Q * Q) with the sign of Q, 0 if !(Q * Q > 0); u = fmac(S * rq, ua, ub), v likewise;
	! z = Q > ZMIN ? Q : ZMIN
	fmov.s	@r1+,fr5
	fmov.s	@r1+,fr6
	fmov.s	@r1+,fr3
	fmov	fr3,fr4
	fmul	fr4,fr4
	fldi0	fr0
	fcmp/gt	fr0,fr4
	bt	1f
	bra	2f
	fmov	fr0,fr4
1:	fsrra	fr4
	fcmp/gt	fr3,fr0
	bf	2f
	fneg	fr4
2:	fmov	fr5,fr0
	fmul	fr4,fr0
	fmov	fr13,fr5
	fmac	fr0,fr12,fr5
	fmov	fr6,fr0
	fmul	fr4,fr0
	fmov	fr15,fr6
	fmac	fr0,fr14,fr6
	fcmp/gt	fr7,fr3
	bt	3f
	fmov	fr7,fr3
3:	TA_COL	4
	mov.l	.Lvtx\@,r0
	movca.l	r0,@r8
	mov.l	r2,@(24,r8)
	mov.l	r3,@(28,r8)
	mov	r8,r0
	add	#24,r0
	fmov.s	fr6,@-r0
	fmov.s	fr5,@-r0
.else
	! z = fmac(zf - zsub, zmul, zadd) (ZMIN if !(z > ZMIN)), zf = (float)((((Z word) >> 4) & 0xFFFFFF) >> 1) * 2
	mov.l	@(40,r1),r0
	shll2	r0
	shll2	r0
	shlr8	r0
	shlr	r0
	lds	r0,fpul
	float	fpul,fr0
	fadd	fr0,fr0
	fsub	fr14,fr0
	fmov	fr6,fr3
	fmac	fr0,fr15,fr3
	fcmp/gt	fr7,fr3
	bt	3f
	fmov	fr7,fr3
3:	TA_COL	16
	mov.l	.Lvtx\@,r0
	movca.l	r0,@r8
	mov.l	r2,@(24,r8)
	mov.l	r3,@(28,r8)
	mov	r8,r0
	add	#24,r0
	fmov.s	fr13,@-r0
	fmov.s	fr12,@-r0
.endif
	fmov.s	fr3,@-r0
	fmov.s	fr2,@-r0
	fmov.s	fr1,@-r0
	mov	r8,r10
	rts
	add	#32,r8
	.align 2
.Lvtx\@:	.long	0xE0000000
.Leol\@:	.long	0xF0000000
.Lzmin\@:	.long	0x322BCC77
.endm
	VU1N_TA _vu1n_ta_s, 1
	VU1N_TA _vu1n_ta_z, 0
