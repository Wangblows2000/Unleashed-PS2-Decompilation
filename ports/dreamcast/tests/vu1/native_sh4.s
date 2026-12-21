! VU1 native kernels, pass 2 (dc_vu1_native.c): per vertex clip = MVP * (pos, 1), Q, ST, screen, guard band,
! fog, backface (ADC), XYZF2, prelit colour copy.  Float operations in the VU program's order (RZ set by dc_vu1_run).
! int vu1n_p2_<v>(vu1n_p2_t *a): 0 = batch written, 1 = a vertex has w outside the guard band (nothing but the GIF
! area and the skin records written: the caller runs the translated program); vu1n_p2_S2 / S1: 0x4000 = a bone's rows
! wrap VU memory (P2SLA).  a: K, in, rec, out, n, M, pad[0] (S2 / S1: VU memory - 48), -, h[8] (a0 a1 a2 b0 b1 b2
! cs q).  rec (skinned, 32 B / vertex, 8-byte aligned): A, B bone rows (C; S2 / S1: rec 0 only, P2SLA the others), N, P; N written here (exact variants:
! the skin of each vertex in the XF bank, so a guard-band exit wastes no later vertex) or by the C pass (FTRV variants).
! K (floats, 8-byte aligned; pairs at even indices are read as FMOV.D pairs, FPSCR.SZ = 1 around them, FR2n = the
!   lower address): 0 2^-12, 1 MAXF bits, 2 FMIN (Q), 3 -, 4-19 MVP in lane pairs (x y, then z w; per pair M0 M0' M1
!   M1' M2 M2' M3 M3'), then in order of use: 20 s25x, 21 s24x, 22 s25y, 23 s24y, 24 s26x, 25 s27x, 26 s26y, 27 s27y,
!   28 s26w, 29 g0, 30 h0, 31 g1, 32 h1, 33 g3, 34 h3, 35 s26z, 36 s27z, 37 s25w, 38 s24w, 39 255, 40 16, 41 FMIN,
!   42 2^31
! Registers: fr0-3 clip / screen x y z w, fr4-8 temporaries (fr8 = 16.0), fr9 Q, fr11 b1, fr12 b0, fr13 a1, fr14 a0,
!   fr15 cull sign; r5 K, r4 K cursor start, r6 in (48 B / vertex), r7 out (48 B), r8 count, r9 rec (32 B), r10 a2 bits,
!   r11 b2 bits, r12 K cursor, r13 0x8000, r14 0x3F800000.
! ---- skin helpers (XF bank, after frchg, FPSCR.SZ = 1: FMOV.D pairs, no register moves but pair moves):
! fr0 1 2 3 pos x y z w, fr4 5 6 normal x y z, fr7 1 - w (2-bone); r1 bone A rows, r2 bone B rows (2-bone).  Per
! row (16 B of each bone) two pair loads: elements 0 1 (one blended pair, copied for the normal) and 2 (+ the unused
! w); the last use of a position / normal component takes element 2's product in place, so P2 / N2 stay in fr0 / fr4
! and the other pair of each row's loads is free again.  P0 P1 in dr8, N0 N1 in dr10, P2 fr0, N2 fr4; temporaries
! dr12 dr14.  Operations as skin_c(): b = A * (1 - w) + B * w, P = ((b0 x + b1 y) + b2 z) + b3, N likewise.
! SKP: blend lane a0 (and a1) of the pair loaded at r1 (into da) with the one at r2 (into db); 1-bone: A only.
.macro SKP s, da, a0, a1, db, b0, b1, two
	fmov	@r1+,\da
.if \s == 2
	fmov	@r2+,\db
	fmul	fr7,\a0
	fmul	fr3,\b0
	fadd	\b0,\a0
  .if \two
	fmul	fr7,\a1
	fmul	fr3,\b1
	fadd	\b1,\a1
  .endif
.endif
.endm
! SKROW: row 1 / 2 with position component c and normal component cn (both dead after it)
.macro SKROW s, c, cn
	SKP	\s, dr12, fr12, fr13, dr14, fr14, fr15, 1
	fmov	dr12,dr14
	fmul	\c,fr12
	fmul	\c,fr13
	fmul	\cn,fr14
	fmul	\cn,fr15
	fadd	fr12,fr8
	fadd	fr13,fr9
	fadd	fr14,fr10
	fadd	fr15,fr11
	SKP	\s, dr12, fr12, fr13, dr14, fr14, fr15, 0
	fmul	fr12,\c
	fmul	fr12,\cn
	fadd	\c,fr0
	fadd	\cn,fr4
.endm
! ---- library-mode helper (lib 1): GBF one guard-band lane into r3 (the sign flags of VF16 - s and s - VF17, both
! set = inside: the sign bits ANDed, as pass2_c's vsgn).  FTOI: FTRC saturates as the VU and dc_vu1_rt.h vu_ftoi
! (>= 2^31 -> 0x7FFFFFFF, <= -2^31 and NaN -> 0x80000000; flycast too, scratchpad probe 2026-12-13): no clamp code
.macro GBF s, acc
	fmov.s	@r12+,fr4
	fsub	\s,fr4
	fmov	\s,fr6
	fmov.s	@r12+,fr5
	fsub	fr5,fr6
	flds	fr4,fpul
	sts	fpul,r1
	flds	fr6,fpul
	sts	fpul,r2
	and	r2,r1
	shll	r1
.if \acc
	rotcl	r3
.else
	movt	r3
.endif
.endm
! lib 1 (vu1n_p2l_*, unskinned): pass2_c lib 1, the library path's pass 2: every vertex, the guard-band flag sum
! returned (low 16 bits are the program's VI6), x / y FTOI4 saturating, the clip array (clip * VF26: x y z w) at
! a->pad[0] (16 B / vertex).  r4 flag sum, r14 clip array cursor.
.macro VU1N_P2 name, prelit, itof, skin, ftrv, lib=0, iv=0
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
.if \lib
	mov.l	@(24,r4),r14
.endif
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
.if \lib
	mov	#0,r4
.else
  .if \iv
	mov	#-1,r14
	extu.b	r14,r14
	shll2	r14
	shll2	r14
  .else
	fldi1	fr7
	flds	fr7,fpul
	sts	fpul,r14
  .endif
	mov	r5,r4
  .if \ftrv
	add	#80,r4
  .else
	add	#16,r4
  .endif
.endif
.Lloop\@:
.if \lib
	mov	r5,r12
	add	#16,r12
.else
	mov	r4,r12
.endif
.if \skin && (\ftrv == 0)
	! ---- skin (XF bank, SZ = 1 from here to the end of the clip transform): N (Nx Ny, Nz) to the record (rec + 8;
	! rec + 20 gets a dead lane), P straight into the FR bank's fr4-6 (pair moves): no record round trip for P
	mov.l	@r9,r1
  .if \skin == 2
	mov.l	@(4,r9),r2
  .endif
	mov	r6,r3
	frchg
	fschg
	fmov	@r3+,dr0
	fmov	@r3+,dr2
	fmov	@r3+,dr4
	fmov	@r3,dr6
  .if \skin == 2
	fldi1	fr7
	fsub	fr3,fr7
  .endif
	SKP	\skin, dr8, fr8, fr9, dr10, fr10, fr11, 1
	fmov	dr8,dr10
	fmul	fr0,fr8
	fmul	fr0,fr9
	fmul	fr4,fr10
	fmul	fr4,fr11
	SKP	\skin, dr12, fr12, fr13, dr14, fr14, fr15, 0
	fmul	fr12,fr0
	fmul	fr12,fr4
	SKROW	\skin, fr1, fr5
	SKROW	\skin, fr2, fr6
	SKP	\skin, dr12, fr12, fr13, dr14, fr14, fr15, 1
	fadd	fr12,fr8
	fadd	fr13,fr9
	SKP	\skin, dr12, fr12, fr13, dr14, fr14, fr15, 0
	fadd	fr12,fr0
	mov	r9,r3
	add	#16,r3
	fmov	dr4,@r3
	fmov	dr10,@-r3
	fmov	dr8,xd4
	fmov	dr0,xd6
	frchg
.endif
	! ---- clip = MVP * (pos, 1)
.if \ftrv
  .if \skin
	mov	r9,r1
	add	#20,r1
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
  .if \skin == 0
	mov	r6,r1
	fmov.s	@r1+,fr4
	fmov.s	@r1+,fr5
	fmov.s	@r1,fr6
  .endif
	! lanes in pairs (x y into DR0, z w into DR2; DR8 the next coefficient pair), per lane the same operations
	! in the same order as one lane at a time: c = M0 * x, c += M1 * y, c += M2 * z, c += M3 (skinned: SZ = 1 and
	! fr4-6 = P already, from the skin)
  .if \skin == 0
	fschg
  .endif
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
.endif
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
	! ---- ST = (uv * VF25 + VF24) * Q, Q, uv.w
	! SCHED-BEGIN
	mov	r6,r1
	add	#32,r1
	fmov.s	@r1+,fr4
	fmov.s	@r1,fr5
.if \iv == 0
  .if \skin == 2
	mov	r14,r2
  .else
	mov.l	@(44,r6),r2
  .endif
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
.if \iv
	! ---- record (iv): T Q S at +0 +4 +8; prelit: C = the colour words' low bytes R | G << 8 | B << 16 | A << 24 at +24
	mov	r7,r1
	add	#12,r1
	fmov.s	fr4,@-r1
	fmov.s	fr9,@-r1
	fmov.s	fr5,@-r1
  .if \prelit
	mov.l	@(16,r6),r0
	mov.l	@(20,r6),r1
	mov.l	@(24,r6),r2
	mov.l	@(28,r6),r3
	extu.b	r0,r0
	extu.b	r1,r1
	shll8	r1
	or	r1,r0
	extu.b	r2,r2
	shll16	r2
	or	r2,r0
	shll16	r3
	shll8	r3
	or	r3,r0
	mov.l	r0,@(24,r7)
  .endif
.else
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
.endif
	! SCHED-END
.if \lib
	! ---- clip array (clip * VF26: x y z w), screen x y w, guard-band flags (x 0x80, y 0x40, w 0x10) summed in r4
	fmov.s	@r12+,fr7
	fmul	fr7,fr0
	fmov.s	fr0,@r14
	fmul	fr9,fr0
	fmov.s	@r12+,fr7
	fadd	fr7,fr0
	fmov.s	@r12+,fr7
	fmul	fr7,fr1
	mov	#4,r0
	fmov.s	fr1,@(r0,r14)
	fmul	fr9,fr1
	fmov.s	@r12+,fr7
	fadd	fr7,fr1
	fmov.s	@r12+,fr7
	fmul	fr7,fr3
	mov	#12,r0
	fmov.s	fr3,@(r0,r14)
	GBF	fr0, 0
	GBF	fr1, 1
	shll	r3
	GBF	fr3, 1
	! SCHED-BEGIN
	shll2	r3
	shll2	r3
	add	r3,r4
	! ---- screen z, fog = clamp(VF24.w + VF25.w * Q, 0, 255)
	fmov.s	@r12+,fr7
	fmul	fr7,fr2
	mov	#8,r0
	fmov.s	fr2,@(r0,r14)
	fmul	fr9,fr2
	fmov.s	@r12+,fr7
	fadd	fr7,fr2
	fmov.s	@r12+,fr4
	fmul	fr9,fr4
	fmov.s	@r12+,fr7
	fadd	fr7,fr4
	fldi0	fr7
	fcmp/gt	fr7,fr4
	! SCHED-END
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
.else
	! SCHED-BEGIN
	! ---- screen x y w, guard band VF16.w < w < VF17.w (x / y beyond the guard band: batch(), the TA clips them);
	! screen z, fog = VF24.w + VF25.w * Q: the constants as FMOV.D pairs into DR6 (DR4 for the last), the operations
	! as one constant at a time (FPSCR.SZ = 1 throughout).  No branch from here to the record's F word (flycast: one
	! block, so only its first 3 memory ops pay the block-start cost): the guard band as a flag in r2 (1 = inside),
	! tested at the vertex's end (the exit writes nothing the caller keeps); the fog clamp and ADC as integer masks.
	fschg
	fmov	@r12+,dr6
	fmul	fr6,fr0
	fmul	fr9,fr0
	fadd	fr7,fr0
	fmov	@r12+,dr6
	fmul	fr6,fr1
	fmul	fr9,fr1
	fadd	fr7,fr1
	fmov	@r12+,dr6
	fmul	fr6,fr3
	add	#8,r12
	fmov	@r12+,dr6
	fcmp/gt	fr7,fr3
	movt	r2
	fmov	@r12+,dr6
	fcmp/gt	fr3,fr6
	movt	r0
	and	r0,r2
	fmul	fr7,fr2
	fmul	fr9,fr2
	fmov	@r12+,dr6
	fadd	fr6,fr2
	fmul	fr9,fr7
	fmov	@r12+,dr4
	fadd	fr4,fr7
	fschg
	! ---- fog: FTRC(fog * 16) clamped to [0, 4080] (r14) = FTRC(clamp(fog, 0, 255) * 16): x 16 is exact, FTRC
	! saturates (NaN -> 0x80000000 -> 0, as the float clamp's NaN -> 0)
	fmov.s	@r12+,fr8
	fmul	fr8,fr7
	ftrc	fr7,fpul
	sts	fpul,r3
	cmp/pz	r3
	movt	r0
	neg	r0,r0
	and	r0,r3
	cmp/gt	r14,r3
	movt	r0
	neg	r0,r0
	mov	r14,r1
	and	r0,r1
	not	r0,r0
	and	r0,r3
	or	r1,r3
	! SCHED-END
.endif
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
.if \lib
	bt	5f
	or	r13,r3
5:
.else
	movt	r0
	add	#-1,r0
	and	r13,r0
	or	r0,r3
.endif
	! SCHED-BEGIN
.if \lib
	! ---- XYZF2: FTOI4 x y z (FTRC: saturating), fog | ADC (K's 2^31 at r12 is no longer read)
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
.else
	! ---- XYZF2: FTOI4 x y z (FTRC: saturating, as the program's FTOI4; x y may be beyond the guard band), fog | ADC
	! (iv: the record's X Y Z F at +16 +20 +12 +28)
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
	add	#48,r6
.if \iv
	add	#32,r7
.else
	add	#48,r7
.endif
.if \skin
	add	#32,r9
.endif
	! SCHED-END
.if \lib
	add	#16,r14
.else
	tst	r2,r2
	bt	.Lfail\@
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
.if \lib
	mov	r4,r0
.else
	mov	#0,r0
.endif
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
	VU1N_P2 _vu1n_p2_P,  1, 0, 0, 0, 0, 1
	VU1N_P2 _vu1n_p2_PI, 1, 1, 0, 0, 0, 1
	VU1N_P2 _vu1n_p2_L,  0, 0, 0, 0, 0, 1
	VU1N_P2 _vu1n_p2_LI, 0, 1, 0, 0, 0, 1
	VU1N_P2 _vu1n_p2l_P,  1, 0, 0, 0, 1
	VU1N_P2 _vu1n_p2l_PI, 1, 1, 0, 0, 1
	VU1N_P2 _vu1n_p2l_L,  0, 0, 0, 0, 1
	VU1N_P2 _vu1n_p2l_LI, 0, 1, 0, 0, 1
	VU1N_P2 _vu1n_p2f_P,  1, 0, 0, 1, 0, 1
	VU1N_P2 _vu1n_p2f_PI, 1, 1, 0, 1, 0, 1
	VU1N_P2 _vu1n_p2f_L,  0, 0, 0, 1, 0, 1
	VU1N_P2 _vu1n_p2f_LI, 0, 1, 0, 1, 0, 1
	VU1N_P2 _vu1n_p2f_S2, 0, 0, 2, 1, 0, 1
	VU1N_P2 _vu1n_p2f_S1, 0, 0, 1, 1, 0, 1
! ---- Skinned pass 2, software-pipelined (vu1n_p2_S2 / vu1n_p2_S1; VU1N_P2's operations per value, in its order,
! with its operands: the records, h[] and the return value are equal).  Per iteration, in one flycast block:
!   X(k)   (XF bank): skin of vertex k, N to its record, clip = MVP * (P, 1) and FDIV, all in the XF bank;
!   F(k-1) (FR bank): vertex k - 1 from its clip / Q (ST, screen, guard band, fog, FTOI4, backface, the record);
!   T(k):  clip and Q of vertex k into the FR bank (pair moves), the guard |w| < FMIN (it replaces Q, so the
!          division is unconditional: FPSCR enables are 0, nothing reads the flags).
! So FDIV's latency is covered by F(k-1), a vertex has one block with memory operations, and FPSCR.SZ stays 1 for
! the whole loop (every FMOV a pair: uv, the constants, the record as T Q / S Z / X Y pairs; single moves through
! FPUL).  A guard-band exit is taken after X(k) of the next vertex: one more N record than VU1N_P2 (the caller's
! library path rebuilds every record).  Q of h[] is read back from the last record.
! Registers: XF bank as the skin helpers above, then P = fr8 fr9 fr0, clip x y dr4, z w dr2, Q fr13.  FR bank: fr0-3
!   clip / screen, fr4 fr5 uv then S and the Z word, the X Y words, backface terms; dr6 the constant pair; fr8 T,
!   fr9 Q (then backface terms); fr10 cull sign, fr11 fog, dr12 b0 b1, dr14 a0 a1.  r5 K, r6 in (vertex k), r7 out
!   (vertex k - 1 after X(k)), r8 count, r9 rec, r10 a2 bits, r11 b2 bits, r12 K cursor, r13 0x8000, r14 4080.
! P2SROW: row 1 / 2 with position component c and normal component cn; elements 0 1 of the row are in dr12 (dr14:
! bone B) at entry, the next row's at exit (each load beside the last operations of the values it replaces).
.macro P2SROW s, c, cn
.if \s == 2
	fmul	fr7,fr12
	fmul	fr3,fr14
	fmul	fr7,fr13
	fmul	fr3,fr15
	fadd	fr14,fr12
	fadd	fr15,fr13
.endif
	fmov	dr12,dr14
	fmul	\c,fr12
	fmul	\c,fr13
	fmul	\cn,fr14
	fmul	\cn,fr15
	fadd	fr12,fr8
	fadd	fr13,fr9
	fmov	@r1+,dr12
	fadd	fr14,fr10
	fadd	fr15,fr11
.if \s == 2
	fmov	@r2+,dr14
	fmul	fr7,fr12
	fmul	fr3,fr14
	fadd	fr14,fr12
.endif
	fmul	fr12,\c
	fmul	fr12,\cn
	fmov	@r1+,dr12
	fadd	\c,fr0
.if \s == 2
	fmov	@r2+,dr14
.endif
	fadd	\cn,fr4
.endm
! P2SLA (in X(k), r9 = rec k + 1): the bone rows of vertex k + 1 (of k again when k is the last: r8 = 1) to its record,
! as dc_vu1_native.c bk_bones: row = (u + 384) & 0x3FF, row pointer = VU memory + 16 row; 2-bone: B from uv.z, A from
! uv.w; 1-bone: A = B from pos.w.  r4 |= 16 row + 48: bit 14 set by a row > 1020 (its 4 rows wrap VU memory: 0x4000
! returned, the caller declines the batch).  r1-r3 scratch; stack @(4, 8, 12 r15): VU memory - 48, 0x3FF, 384.  The
! caller supplies vertex 0's rows (rec 0) and VU memory - 48 in a->pad[0]; rec has room for n + 1 records.
.macro P2SLA s
	mov	r8,r3
	add	#-1,r3
	tst	r3,r3
	movt	r3
	add	#-1,r3
	mov	#48,r1
	and	r1,r3
	add	r6,r3
.if \s == 2
	mov.l	@(40,r3),r1
	mov.l	@(44,r3),r2
	mov.l	@(12,r15),r3
	add	r3,r1
	add	r3,r2
	mov.l	@(8,r15),r3
	and	r3,r1
	and	r3,r2
	shll2	r1
	shll2	r2
	shll2	r1
	shll2	r2
	add	#48,r1
	add	#48,r2
	or	r1,r4
	or	r2,r4
	mov.l	@(4,r15),r3
	add	r3,r1
	add	r3,r2
	mov.l	r2,@r9
	mov.l	r1,@(4,r9)
.else
	mov.l	@(12,r3),r1
	mov.l	@(12,r15),r3
	add	r3,r1
	mov.l	@(8,r15),r3
	and	r3,r1
	shll2	r1
	shll2	r1
	add	#48,r1
	or	r1,r4
	mov.l	@(4,r15),r3
	add	r3,r1
	mov.l	r1,@r9
	mov.l	r1,@(4,r9)
.endif
.endm
! X(k): FR bank at entry and exit; r6, r7, r9 advance
.macro P2SX s
	frchg
	mov.l	@r9,r1
	add	#48,r6
.if \s == 2
	mov.l	@(4,r9),r2
.endif
	mov	r6,r3
	fmov	@r3+,dr0
	mov	r5,r12
	fmov	@r3+,dr2
	add	#16,r12
	fmov	@r3+,dr4
	add	#32,r7
	fmov	@r3,dr6
	fmov	@r1+,dr8
.if \s == 2
	fldi1	fr7
	fsub	fr3,fr7
	fmov	@r2+,dr10
	fmul	fr7,fr8
	fmul	fr3,fr10
	fmul	fr7,fr9
	fmul	fr3,fr11
	fadd	fr10,fr8
	fadd	fr11,fr9
.endif
	fmov	dr8,dr10
	fmul	fr0,fr8
	fmov	@r1+,dr12
	fmul	fr0,fr9
.if \s == 2
	fmov	@r2+,dr14
.endif
	fmul	fr4,fr10
	fmul	fr4,fr11
.if \s == 2
	fmul	fr7,fr12
	fmul	fr3,fr14
	fadd	fr14,fr12
.endif
	fmul	fr12,fr0
	fmul	fr12,fr4
	fmov	@r1+,dr12
.if \s == 2
	fmov	@r2+,dr14
.endif
	P2SROW	\s, fr1, fr5
	P2SROW	\s, fr2, fr6
	! row 3 (dr12 / dr14 loaded); N (Nx Ny, Nz) to the record; the first MVP pairs
.if \s == 2
	fmul	fr7,fr12
	mov	r9,r3
	fmul	fr3,fr14
	add	#16,r3
	fmul	fr7,fr13
	fmov	dr4,@r3
	fmul	fr3,fr15
	fmov	dr10,@-r3
	fadd	fr14,fr12
	fmov	@r12+,dr4
	fadd	fr15,fr13
	add	#32,r9
	fadd	fr12,fr8
	fmov	@r2+,dr14
	fadd	fr13,fr9
	fmov	@r1+,dr12
	fmul	fr7,fr12
	fmul	fr3,fr14
	fadd	fr14,fr12
	fadd	fr12,fr0
.else
	mov	r9,r3
	fadd	fr12,fr8
	add	#16,r3
	fadd	fr13,fr9
	fmov	@r1+,dr12
	fmov	dr4,@r3
	add	#32,r9
	fmov	dr10,@-r3
	fadd	fr12,fr0
	fmov	@r12+,dr4
.endif
	P2SLA	\s
	! clip = MVP * (P, 1): P = fr8 fr9 fr0; x y into dr4, z w into dr2; lanes as VU1N_P2's, interleaved
	fmov	@r12+,dr6
	fmul	fr8,fr4
	fmul	fr8,fr5
	fmov	@r12+,dr10
	fmul	fr9,fr6
	fmov	@r12+,dr12
	fmul	fr9,fr7
	fmov	@r12+,dr2
	fmul	fr0,fr10
	fmov	@r12+,dr14
	fmul	fr0,fr11
	fadd	fr6,fr4
	fadd	fr7,fr5
	fmov	@r12+,dr6
	fmul	fr8,fr2
	fmul	fr8,fr3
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
! F: the vertex whose clip / Q are in fr0-3 / fr9, its input at r6 + uvo - 32, its record at r7; r12 = K + 80.
! xfer 1: with T (clip and Q of the vertex X left in the XF bank, T = |w| < FMIN at the end) beside the backface.
! Fog word clamped to [0, 4080] in integers (r1 the mask); single moves through FPUL (FPSCR.SZ = 1).
.macro P2SF uvo, xfer
	mov	#\uvo,r0
	fmov	@(r0,r6),dr4
	mov	r10,r11
	fmov	@r12+,dr6
	! ---- ST = (uv * VF25 + VF24) * Q; screen x y; T beside Q, the record's T Q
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
	fadd	fr7,fr1
	fmov	@r12+,dr6
	! ---- guard band VF16.w < w < VF17.w (r2: 1 = inside); screen z; fog = VF24.w + VF25.w * Q (fr11)
	fmul	fr6,fr3
	add	#8,r12
	fmov	@r12+,dr6
	fcmp/gt	fr7,fr3
	movt	r2
	fmov	@r12+,dr6
	fcmp/gt	fr3,fr6
	movt	r0
	fmul	fr7,fr2
	and	r0,r2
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
! T: clip and Q of the vertex X left in the XF bank; T = |w| < FMIN (P2SRARE: Q = +-MAXF)
.macro P2ST
	fmov	xd4,dr0
	fmov	xd2,dr2
	mov	#8,r0
	fmov	xd12,dr8
	fmov	@(r0,r5),dr6
	fmov	dr2,dr4
	fabs	fr5
	fcmp/gt	fr5,fr6
.endm
.macro P2SRARE back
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
.macro VU1N_P2S name, skin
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
	mov	#96,r0
	shll2	r0
	mov.l	r0,@-r15
	mov	#4,r0
	shll8	r0
	add	#-1,r0
	mov.l	r0,@-r15
	mov.l	@(24,r4),r0
	mov.l	r0,@-r15
	mov.l	r4,@-r15
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r9
	mov.l	@(12,r4),r7
	mov.l	@(16,r4),r8
	add	#32,r4
	fmov.s	@r4+,fr14
	fmov.s	@r4+,fr15
	mov.l	@r4+,r10
	fmov.s	@r4+,fr12
	fmov.s	@r4+,fr13
	mov.l	@r4+,r11
	fmov.s	@r4+,fr10
	mov	#0,r4
	mov	#-128,r13
	shll8	r13
	extu.w	r13,r13
	mov	#-1,r14
	extu.b	r14,r14
	shll2	r14
	shll2	r14
	add	#-48,r6
	add	#-64,r7
	fschg
	! SCHED-BEGIN
	P2SX	\skin
	P2ST
	! SCHED-END
	bf	.Lb0\@
	P2SRARE	.Lb0\@
.Lb0\@:
	dt	r8
	bf	.Ltop\@
	bra	.Llast\@
	nop
.Ltop\@:
	! SCHED-BEGIN
	P2SX	\skin
	P2SF	-16, 1
	! SCHED-END
	bt	.Lr1\@
.Lb1\@:
	tst	r2,r2
	bt	.Lfail\@
	dt	r8
	bt	.Llast\@
	bra	.Ltop\@
	nop
.Lfail\@:
	fschg
	bra	.Lret\@
	mov	#1,r0
.Lr1\@:
	P2SRARE	.Lb1\@
.Llast\@:
	mov	r5,r12
	add	#80,r12
	add	#32,r7
	P2SF	32, 0
	tst	r2,r2
	bt	.Lfail\@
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
	mov	#64,r0
	shll8	r0
	and	r4,r0
.Lret\@:
	add	#16,r15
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
	VU1N_P2S _vu1n_p2_S2, 2
	VU1N_P2S _vu1n_p2_S1, 1
! ---- pass 3 (lit programs): colour = clamp(C * max(L * (n, 1), 0)), RGBAQ = FTOI0.
! int vu1n_p3_<v>(vu1n_p3_t *a): a = { K3, normals (in + 16, 48 B / vertex; skinned: rec N, 32 B, unnormalised:
! normalised here as the program's skin pass), out (RGBAQ of vertex 0, 48 B / vertex), n, a3 }.
! K3: 0 2^-12, 1 cap rgb (VF18.y), 2 cap a (VF18.z), 3 FMIN, 4 MAXF, 5 -, 6-21 L, 22-37 C (8-byte aligned; per matrix
! lanes 0 1 interleaved per coefficient (L0.0 L0.1 L1.0 L1.1 ...), then lane 2's four, then lane 3's: FMOV.D pairs).
! fr0-3 l, fr4-6 n, fr7-8 temporaries, fr9 0, fr10 cap rgb, fr11 cap a, fr12-15 pair temporaries (saved); r1 K
! cursor, r2 count, r5 K3, r6 n, r7 out.
! k3 variants (kc_build's kc.k3: L lane 3 = (+-0, +-0, +-0, 1), C lane 3 = (+-0, +-0, +-0, normal or 0), C3 rgb normal
! or 0; every lit batch of the game): l3 = 1 for any finite n, so C3 * l3 = C3 and the alpha lane is the constant a3
! (its FTOI0, r4): l lane 3, four multiplies and the alpha lane are not computed; the same values as the general variant.
.macro P3LC c
	fcmp/gt	fr9,\c
	bt	1f
	fmov	fr9,\c
1:
.endm
.macro P3CC r, cap, off
	fcmp/gt	\r,\cap
	bt	2f
	fmov	\cap,\r
2:	fcmp/gt	fr9,\r
	bt	3f
	fmov	fr9,\r
3:	ftrc	\r,fpul
	sts	fpul,r0
	mov.l	r0,@(\off,r7)
.endm
.macro P3CV r, cap, sh
	! iv: clamp and FTRC as P3CC, the low byte into r3 at bit sh (sh 0 starts r3)
	fcmp/gt	\r,\cap
	bt	2f
	fmov	\cap,\r
2:	fcmp/gt	fr9,\r
	bt	3f
	fmov	fr9,\r
3:	ftrc	\r,fpul
	sts	fpul,r0
.if \sh == 0
	extu.b	r0,r3
.elseif \sh == 24
	shll16	r0
	shll8	r0
	or	r0,r3
.else
	extu.b	r0,r0
	shll\sh	r0
	or	r0,r3
.endif
.endm
.macro VU1N_P3G name, itofn, skin, k3, iv=0
	.text
	.align 5
	.global \name
\name:
	fmov.s	fr12,@-r15
	fmov.s	fr13,@-r15
	fmov.s	fr14,@-r15
	fmov.s	fr15,@-r15
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r7
	mov.l	@(12,r4),r2
.if \k3
	mov.l	@(16,r4),r4
  .if \iv
	extu.b	r4,r4
	shll16	r4
	shll8	r4
  .endif
.endif
	mov	r5,r1
	add	#4,r1
	fmov.s	@r1+,fr10
	fmov.s	@r1,fr11
	fldi0	fr9
.Lloop\@:
	mov	r5,r1
	add	#24,r1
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
  ! L lanes 0 and 1 as FMOV.D pairs (coefficient k of both lanes), lane 2 (then 3) as two pairs (coefficients 0 1,
  ! 2 3); FPSCR.SZ = 1 for the sums (only fmul / fadd / pair loads), the clamps after it.  Per lane the same operations
  ! in the same order as one lane at a time: l = L0 * n0, l += L1 * n1, l += L2 * n2, l += L3; c likewise over l.
  .if \k3
	fschg
	fmov	@r1+,dr0
	fmul	fr4,fr0
	fmul	fr4,fr1
	fmov	@r1+,dr12
	fmul	fr5,fr12
	fmul	fr5,fr13
	fadd	fr12,fr0
	fadd	fr13,fr1
	fmov	@r1+,dr12
	fmul	fr6,fr12
	fmul	fr6,fr13
	fadd	fr12,fr0
	fadd	fr13,fr1
	fmov	@r1+,dr12
	fadd	fr12,fr0
	fadd	fr13,fr1
	fmov	@r1+,dr2
	fmul	fr4,fr2
	fmul	fr5,fr3
	fadd	fr3,fr2
	fmov	@r1+,dr12
	fmul	fr6,fr12
	fadd	fr12,fr2
	fadd	fr13,fr2
	fschg
	P3LC	fr0
	P3LC	fr1
	P3LC	fr2
	add	#16,r1
	fschg
	fmov	@r1+,dr12
	fmul	fr0,fr12
	fmul	fr0,fr13
	fmov	@r1+,dr14
	fmul	fr1,fr14
	fmul	fr1,fr15
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	@r1+,dr14
	fmul	fr2,fr14
	fmul	fr2,fr15
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	@r1+,dr14
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	@r1+,dr6
	fmul	fr0,fr6
	fmul	fr1,fr7
	fadd	fr7,fr6
	fmov	@r1+,dr14
	fmul	fr2,fr14
	fadd	fr14,fr6
	fadd	fr15,fr6
	fschg
    .if \iv
	P3CV	fr12, fr10, 0
	P3CV	fr13, fr10, 8
	P3CV	fr6, fr10, 16
	or	r4,r3
	mov.l	r3,@r7
    .else
	P3CC	fr12, fr10, 0
	P3CC	fr13, fr10, 4
	P3CC	fr6, fr10, 8
	mov.l	r4,@(12,r7)
    .endif
  .else
	fschg
	fmov	@r1+,dr0
	fmul	fr4,fr0
	fmul	fr4,fr1
	fmov	@r1+,dr12
	fmul	fr5,fr12
	fmul	fr5,fr13
	fadd	fr12,fr0
	fadd	fr13,fr1
	fmov	@r1+,dr12
	fmul	fr6,fr12
	fmul	fr6,fr13
	fadd	fr12,fr0
	fadd	fr13,fr1
	fmov	@r1+,dr12
	fadd	fr12,fr0
	fadd	fr13,fr1
	fmov	@r1+,dr2
	fmul	fr4,fr2
	fmul	fr5,fr3
	fadd	fr3,fr2
	fmov	@r1+,dr12
	fmul	fr6,fr12
	fadd	fr12,fr2
	fadd	fr13,fr2
	fmov	@r1+,dr12
	fmul	fr4,fr12
	fmul	fr5,fr13
	fadd	fr13,fr12
	fmov	@r1+,dr14
	fmul	fr6,fr14
	fadd	fr14,fr12
	fadd	fr15,fr12
	fschg
	fmov	fr12,fr3
	P3LC	fr0
	P3LC	fr1
	P3LC	fr2
	P3LC	fr3
	fschg
	fmov	@r1+,dr12
	fmul	fr0,fr12
	fmul	fr0,fr13
	fmov	@r1+,dr14
	fmul	fr1,fr14
	fmul	fr1,fr15
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	@r1+,dr14
	fmul	fr2,fr14
	fmul	fr2,fr15
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	@r1+,dr14
	fmul	fr3,fr14
	fmul	fr3,fr15
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	@r1+,dr6
	fmul	fr0,fr6
	fmul	fr1,fr7
	fadd	fr7,fr6
	fmov	@r1+,dr14
	fmul	fr2,fr14
	fadd	fr14,fr6
	fmul	fr3,fr15
	fadd	fr15,fr6
	fmov	@r1+,dr4
	fmul	fr0,fr4
	fmul	fr1,fr5
	fadd	fr5,fr4
	fmov	@r1+,dr14
	fmul	fr2,fr14
	fadd	fr14,fr4
	fmul	fr3,fr15
	fadd	fr15,fr4
	fschg
    .if \iv
	P3CV	fr12, fr10, 0
	P3CV	fr13, fr10, 8
	P3CV	fr6, fr10, 16
	P3CV	fr4, fr11, 24
	mov.l	r3,@r7
    .else
	P3CC	fr12, fr10, 0
	P3CC	fr13, fr10, 4
	P3CC	fr6, fr10, 8
	P3CC	fr4, fr11, 12
    .endif
  .endif
.if \iv
	add	#32,r7
.else
	add	#48,r7
.endif
	dt	r2
	bt	.Ldone\@
	bra	.Lloop\@
	nop
.Ldone\@:
	fmov.s	@r15+,fr15
	fmov.s	@r15+,fr14
	fmov.s	@r15+,fr13
	fmov.s	@r15+,fr12
	rts
	mov	#0,r0
.endm
.macro VU1N_P3K name, itofn, skin, iv
	! k3 (flycast blocks: every branch ends one, and a block's first 3 memory ops cost 5 cycles): the constants
	! outside the per-vertex loads: C (6 pairs) and L lane 2 (2 pairs) in the XF bank (pair moves), L3 lanes 0 / 1 in
	! fr8 / fr11; the loop head (n, L0-L2 pairs) is the only block with memory ops besides the store (iv: the previous
	! vertex's C word, stored there: r0 = 0 the first time (a dead store to vertex 0's C), then 32).  r5 = K3 + 24 in
	! the loop.  Same operations, same order.  XF: scratch in batch_k (pass 2's skin uses it too).
	.text
	.align 5
	.global \name
\name:
	fmov.s	fr12,@-r15
	fmov.s	fr13,@-r15
	fmov.s	fr14,@-r15
	fmov.s	fr15,@-r15
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r7
	mov.l	@(12,r4),r2
	mov.l	@(16,r4),r4
.if \iv
	extu.b	r4,r4
	shll16	r4
	shll8	r4
.endif
	mov	r5,r1
	add	#4,r1
	fmov.s	@r1,fr10
	mov	#48,r0
	fmov.s	@(r0,r5),fr8
	mov	#52,r0
	fmov.s	@(r0,r5),fr11
	fldi0	fr9
	mov	r5,r1
	add	#56,r1
	fschg
	fmov	@r1+,xd12
	fmov	@r1+,xd14
	add	#16,r1
	fmov	@r1+,xd0
	fmov	@r1+,xd2
	fmov	@r1+,xd4
	fmov	@r1+,xd6
	fmov	@r1+,xd8
	fmov	@r1+,xd10
	fschg
	add	#24,r5
.if \iv
	mov	#0,r0
.endif
.Lloop\@:
	fmov.s	@r6+,fr4
	fmov.s	@r6+,fr5
	fmov.s	@r6,fr6
.if \iv
	mov.l	r3,@r7
	add	r0,r7
.endif
.if \skin
	add	#24,r6
.else
	add	#40,r6
.endif
	mov	r5,r1
	fschg
	fmov	@r1+,dr12
	fmov	@r1+,dr14
	fmov	@r1,dr2
	fschg
.if \skin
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
	mov	#-12,r0
	fmov.s	@(r0,r5),fr7
	fcmp/gt	fr0,fr7
	bf	4f
	mov	#-8,r0
	bra	5f
	fmov.s	@(r0,r5),fr1
4:	fldi1	fr1
	fdiv	fr0,fr1
5:	fmul	fr1,fr4
	fmul	fr1,fr5
	fmul	fr1,fr6
.endif
.if \itofn
	mov	#-24,r0
	fmov.s	@(r0,r5),fr7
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
	! l lanes 0 1: L0 (dr12) n0, L1 (dr14) n1, L2 (dr2) n2, L3 (fr8 fr11); lane 2: (xd12) n0 n1, (xd14) n2, + c3
	fschg
	fmov	dr12,dr0
	fmul	fr4,fr0
	fmul	fr4,fr1
	fmul	fr5,fr14
	fmul	fr5,fr15
	fadd	fr14,fr0
	fadd	fr15,fr1
	fmul	fr6,fr2
	fmul	fr6,fr3
	fadd	fr2,fr0
	fadd	fr3,fr1
	fadd	fr8,fr0
	fadd	fr11,fr1
	fmov	xd12,dr2
	fmul	fr4,fr2
	fmul	fr5,fr3
	fadd	fr3,fr2
	fmov	xd14,dr12
	fmul	fr6,fr12
	fadd	fr12,fr2
	fadd	fr13,fr2
	fschg
	P3LC	fr0
	P3LC	fr1
	P3LC	fr2
	fschg
	fmov	xd0,dr12
	fmul	fr0,fr12
	fmul	fr0,fr13
	fmov	xd2,dr14
	fmul	fr1,fr14
	fmul	fr1,fr15
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	xd4,dr14
	fmul	fr2,fr14
	fmul	fr2,fr15
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	xd6,dr14
	fadd	fr14,fr12
	fadd	fr15,fr13
	fmov	xd8,dr6
	fmul	fr0,fr6
	fmul	fr1,fr7
	fadd	fr7,fr6
	fmov	xd10,dr14
	fmul	fr2,fr14
	fadd	fr14,fr6
	fadd	fr15,fr6
	fschg
.if \iv
	P3CV	fr12, fr10, 0
	P3CV	fr13, fr10, 8
	P3CV	fr6, fr10, 16
	or	r4,r3
	mov	#32,r0
.else
	P3CC	fr12, fr10, 0
	P3CC	fr13, fr10, 4
	P3CC	fr6, fr10, 8
	mov.l	r4,@(12,r7)
	add	#48,r7
.endif
	dt	r2
	bf	.Lloop\@
.if \iv
	mov.l	r3,@r7
.endif
	fmov.s	@r15+,fr15
	fmov.s	@r15+,fr14
	fmov.s	@r15+,fr13
	fmov.s	@r15+,fr12
	rts
	mov	#0,r0
.endm
.macro VU1N_P3 name, itofn, skin, k3, iv=0
.if \k3
	VU1N_P3K \name, \itofn, \skin, \iv
.else
	VU1N_P3G \name, \itofn, \skin, 0, \iv
.endif
.endm
! ---- Pass 3, k3, skinned, records form (vu1n_p3kv_S), software-pipelined as VU1N_P2S: VU1N_P3K's operations per
! value with its operands (the C words are equal).  One bank, FPSCR.SZ = 1 in the whole loop (no register move but
! pair moves; single moves through FPUL, zero by FLDI0).  Per iteration one flycast block with every memory
! operation, then the branches (their blocks have none):
!   X(k):   N of vertex k (two pairs: N0 N1, N2 + the record's P0, not used), s = sqrt(|N . N|), 1 / s (unconditional:
!           FPSCR enables are 0), n = N / s, l = L * (n, 1) (lanes 0 1 as pairs, lane 2), T = FMIN > s;
!   F(k-1): c = C * (l, 1) of vertex k - 1, under X(k)'s FSQRT / FDIV; lag: the C word of vertex k - 2 packed and stored;
!   tail:   T -> P3SRARE (n = N * MAXF and l again, out of line); c(k-1): min cap, max 0, FTRC into r0 r2 r3;
!           l(k): max 0.
! Alignment contract: K3 and the skin records 8-byte aligned (FMOV pairs at K3 + 0, 8, 16, 24 .. 64, 88 .. 128 and at
!   rec N (+ 8 in the record) and N + 8); out (the records' C words) is written with MOV.L only.
! Registers: dr0 l0 l1, fr2 l2 (dr2: the FMIN pair, lane temporaries), dr4 squares, s, 1 / s, then lane temporaries,
!   dr6 c0 c1, fr10 c2 (dr10 temporaries), dr8 n0 n1, fr12 n2, dr14 0.0, cap rgb; r0 r2 r3 the colour integers of
!   vertex k - 1 (free between the lag store and the tail), r1 count, r4 a3 << 24, r5 K3 cursor (K3 + 88 at the top
!   and at the tail), r6 rec N of vertex k + 1, r7 the C word of vertex k - 2.
! P3SL c: l = L * (n, 1) from n in fr8 fr9 fr12, the cursor \c at K3 + 24 (left at K3 + 72); T kept
.macro P3SL c
	fmov	@\c+,dr0
	fmul	fr8,fr0
	fmul	fr8,fr1
	fmov	@\c+,dr4
	fmul	fr9,fr4
	fmov	@\c+,dr2
	fmul	fr9,fr5
	fmul	fr12,fr2
	fmul	fr12,fr3
	fadd	fr4,fr0
	fadd	fr5,fr1
	fmov	@\c+,dr4
	fadd	fr2,fr0
	fadd	fr3,fr1
	fmov	@\c+,dr2
	fmul	fr8,fr2
	fmul	fr9,fr3
	fadd	fr4,fr0
	fadd	fr5,fr1
	fmov	@\c+,dr4
	fmul	fr12,fr4
	fadd	fr3,fr2
	fadd	fr4,fr2
	fadd	fr5,fr2
.endm
! P3SPK: the C word of the integers r0 r2 r3 into r0
.macro P3SPK
	extu.b	r0,r0
	extu.b	r2,r2
	shll8	r2
	or	r2,r0
	extu.b	r3,r3
	shll16	r3
	or	r3,r0
	or	r4,r0
.endm
! P3SB lag: X(k) and F(k-1) merged, each FE instruction beside an LS / EX one where there is one; ends with T = FMIN > s
.macro P3SB lag
	fmov	@r5+,dr6
	fmul	fr0,fr6
	fmov	@r6+,dr8
	fmul	fr0,fr7
	fmov	dr8,dr4
	fmul	fr8,fr4
	fmov	@r6+,dr12
	fmul	fr9,fr5
	fmov	dr12,dr10
	fmul	fr12,fr10
	fadd	fr5,fr4
.if \lag
	extu.b	r0,r0
.endif
	fadd	fr10,fr4
	fmov	@r5+,dr10
	fmul	fr1,fr10
	fabs	fr4
	fsqrt	fr4
.if \lag
	extu.b	r2,r2
.endif
	fmul	fr1,fr11
.if \lag
	shll8	r2
.endif
	fadd	fr10,fr6
.if \lag
	or	r2,r0
.endif
	fadd	fr11,fr7
	fmov	@r5+,dr10
	fmul	fr2,fr10
.if \lag
	extu.b	r3,r3
.endif
	fmul	fr2,fr11
.if \lag
	shll16	r3
.endif
	fadd	fr10,fr6
.if \lag
	or	r3,r0
.endif
	fadd	fr11,fr7
	fmov	@r5+,dr10
	fadd	fr10,fr6
	fldi1	fr5
	fdiv	fr4,fr5
.if \lag
	or	r4,r0
.endif
	fadd	fr11,fr7
	fmov	@r5+,dr10
	fmul	fr0,fr10
.if \lag
	mov.l	r0,@r7
.endif
	fmul	fr1,fr11
	fmov	@r5+,dr0
	fmul	fr2,fr0
	add	#-128,r5
	fadd	fr11,fr10
	fmov	@r5+,dr2
	fadd	fr0,fr10
	add	#8,r5
	fadd	fr1,fr10
.if \lag
	add	#32,r7
.endif
	fcmp/gt	fr4,fr3
	add	#16,r6
	fmul	fr5,fr8
	fmov	@r5+,dr0
	fmul	fr5,fr9
	fmul	fr5,fr12
	fmov	@r5+,dr4
	fmul	fr8,fr0
	fmov	@r5+,dr2
	fmul	fr8,fr1
	fmul	fr9,fr4
	fmul	fr12,fr2
	fmul	fr9,fr5
	fmul	fr12,fr3
	fadd	fr4,fr0
	fadd	fr5,fr1
	fmov	@r5+,dr4
	fadd	fr2,fr0
	fadd	fr3,fr1
	fmov	@r5+,dr2
	fmul	fr8,fr2
	fmul	fr9,fr3
	fadd	fr4,fr0
	fadd	fr5,fr1
	fmov	@r5+,dr4
	fmul	fr12,fr4
	add	#16,r5
	fadd	fr3,fr2
	fadd	fr4,fr2
	fadd	fr5,fr2
.endm
! P3SF: F(n-1) alone (r5 at K3 + 88)
.macro P3SF
	fmov	@r5+,dr6
	fmul	fr0,fr6
	fmul	fr0,fr7
	fmov	@r5+,dr10
	fmul	fr1,fr10
	fmul	fr1,fr11
	fadd	fr10,fr6
	fadd	fr11,fr7
	fmov	@r5+,dr10
	fmul	fr2,fr10
	fmul	fr2,fr11
	fadd	fr10,fr6
	fadd	fr11,fr7
	fmov	@r5+,dr10
	fadd	fr10,fr6
	fadd	fr11,fr7
	fmov	@r5+,dr10
	fmul	fr0,fr10
	fmul	fr1,fr11
	fadd	fr11,fr10
	fmov	@r5+,dr0
	fmul	fr2,fr0
	fadd	fr0,fr10
	fadd	fr1,fr10
.endm
! P3SC r, d: min cap, max 0, FTRC of the colour lane \r into \d (P3CV's compares; cap through FPUL: SZ = 1)
.macro P3SC r, d
	fcmp/gt	\r,fr15
	bt	1f
	flds	fr15,fpul
	fsts	fpul,\r
1:	fcmp/gt	fr14,\r
	bt	2f
	fldi0	\r
2:	ftrc	\r,fpul
	sts	fpul,\d
.endm
! P3SM: l = max(l, 0) (P3LC)
.macro P3SM
	fcmp/gt	fr14,fr0
	bt	1f
	fldi0	fr0
1:	fcmp/gt	fr14,fr1
	bt	2f
	fldi0	fr1
2:	fcmp/gt	fr14,fr2
	bt	3f
	fldi0	fr2
3:
.endm
! P3SRARE: FMIN > s: n = N * MAXF, l again (r5 at K3 + 88, r6 at the next vertex; r0 r2 free)
.macro P3SRARE
	mov	r5,r0
	add	#-72,r0
	fmov	@r0+,dr4
	mov	r6,r2
	add	#-32,r2
	fmov	@r2+,dr8
	fmov	@r2,dr12
	fmul	fr4,fr8
	fmul	fr4,fr9
	fmul	fr4,fr12
	P3SL	r0
.endm
.macro VU1N_P3KS name
	.text
	.align 5
	.global \name
\name:
	fmov.s	fr12,@-r15
	fmov.s	fr13,@-r15
	fmov.s	fr14,@-r15
	fmov.s	fr15,@-r15
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r7
	mov.l	@(12,r4),r1
	mov.l	@(16,r4),r4
	fschg
	fmov	@r5+,dr14
	extu.b	r4,r4
	fmov	@r6+,dr8
	shll16	r4
	fmov	@r6+,dr12
	shll8	r4
	fmov	dr8,dr4
	fmul	fr8,fr4
	fldi0	fr14
	fmul	fr9,fr5
	fmov	dr12,dr10
	fmul	fr12,fr10
	add	#16,r6
	fadd	fr5,fr4
	fmov	@r5+,dr2
	fadd	fr10,fr4
	fabs	fr4
	fsqrt	fr4
	fldi1	fr5
	fdiv	fr4,fr5
	add	#8,r5
	fcmp/gt	fr4,fr3
	fmul	fr5,fr8
	fmul	fr5,fr9
	fmul	fr5,fr12
	P3SL	r5
	add	#16,r5
	bf	.Lb0\@
	P3SRARE
.Lb0\@:
	P3SM
	dt	r1
	bf	.Li1\@
	bra	.Lfin0\@
	nop
.Li1\@:
	P3SB	0
	bf	.Lb1\@
	P3SRARE
.Lb1\@:
	P3SC	fr6, r0
	P3SC	fr7, r2
	P3SC	fr10, r3
	P3SM
	dt	r1
	bf	.Ltop\@
.Lfin\@:
	P3SPK
	mov.l	r0,@r7
	add	#32,r7
.Lfin0\@:
	P3SF
	P3SC	fr6, r0
	P3SC	fr7, r2
	P3SC	fr10, r3
	P3SPK
	fschg
	mov.l	r0,@r7
	fmov.s	@r15+,fr15
	fmov.s	@r15+,fr14
	fmov.s	@r15+,fr13
	fmov.s	@r15+,fr12
	rts
	mov	#0,r0
	.align 5
.Ltop\@:
	P3SB	1
	bt	.Lr2\@
.Lb2\@:
	P3SC	fr6, r0
	P3SC	fr7, r2
	P3SC	fr10, r3
	P3SM
	dt	r1
	bf	.Ltop\@
	bra	.Lfin\@
	nop
.Lr2\@:
	P3SRARE
	bra	.Lb2\@
	nop
.endm
	VU1N_P3 _vu1n_p3_L,  0, 0, 0
	VU1N_P3 _vu1n_p3_LI, 1, 0, 0
	VU1N_P3 _vu1n_p3_S,  0, 1, 0
	VU1N_P3 _vu1n_p3k_L,  0, 0, 1
	VU1N_P3 _vu1n_p3k_LI, 1, 0, 1
	VU1N_P3 _vu1n_p3k_S,  0, 1, 1
	VU1N_P3 _vu1n_p3v_L,  0, 0, 0, 1
	VU1N_P3 _vu1n_p3v_LI, 1, 0, 0, 1
	VU1N_P3 _vu1n_p3v_S,  0, 1, 0, 1
	VU1N_P3 _vu1n_p3kv_L,  0, 0, 1, 1
	VU1N_P3 _vu1n_p3kv_LI, 1, 0, 1, 1
	VU1N_P3KS _vu1n_p3kv_S
! ---- Environment-mapped lit batch, k3 (dc_vu1_native2.c em_batch's vertex loop: dc_em_k3_I for 61ab6261, ITOF12
! normals; dc_em_k3_F for 7b747471, float normals; the
! same float operations with the same operands per value, the branch-free clamp forms of that file bit for bit:
! rcpb, vmax0b, ftoi0c, ftoi4f, fge).  Per vertex: c = MVP * (pos, 1), q, screen, the w / x y guard-band flags,
! n = ITOF12, STQ = E * (n, 1) * q, RGBA = FTOI0(clamp(C * max(L * (n, 1), 0))), backface (ADC), XYZF2.
! uint32_t dc_em_k3_<I F>(dc_em_t *a): bit 0 = a w outside (g3, h3), bit 1 = an x / y outside.  a (words; filled by the
!   caller but 36-56): 0 cs (in / out), 4 in (pos qword of vertex 0, 48 B / vertex: pos, normal, -), 8 out (ST qword of
!   vertex 0, 48 B / vertex), 12 n, 16 VF1 (VF1-12 = MVP, L, C: 48 floats), 20 E (mem[1008]: 16 floats), 24 hist,
!   28 FTRC(cap rgb), 32 a3, 36-52 scratch (sign bit, MAXF, 4080, 0x8000, 2 FMIN's bits), 56 q of the last vertex
!   (out), 60 -, 64 the constants in the order of their pair loads: s26 x y z w, g3, h3, s27 x y z, g0, h0, g1, h1,
!   2^-12, FMIN, 16.0, fb, fa, cap rgb, -.
!   hist: the screens downwards, 16 B each (x y z and a word not used): vertex i at hist - 16 (i + 1); the caller
!   puts a at hist, b at hist + 16 and reads the last three back (a, b and the b before: d / e / tz of the last
!   vertex).
! Alignment contract: FPSCR.SZ = 1 in the loop, every FP access an FMOV pair: a, in, out (VU memory), VF1, E and hist
!   8-byte aligned.  E and VF are read per vertex: the caller keeps the packet clear of mem[1008-1011].
! One flycast block per vertex (no branch; every memory operation after the third is free), constants loaded where
! they are used through three cursors (VF, E, the constant stream).  The loop body below is in its logical order;
! gen_native_sh4.py reorders it for dual issue (tests/vu1/pairsched.py: FE beside LS / EX / MT).
! Registers: r4 a, r5 VF cursor, r6 E cursor, r7 constant cursor, r8 in, r9 out (vertex), r10 ST store cursor,
!   r11 hist, r12 count, r13 / r14 w / x y inside so far, r0-r3 scratch (r3 ADC from the backface test to the F word);
!   dr0 fr2 pos, then n, then RGB; fr3 q (until RGB's pair load); dr4 dr6 c, then screen x y, z (fr7 c.w); dr12 dr14
!   STQ, then backface terms / FMIN, 16.0, then l; dr8 dr10 temporaries (fr11 2^-12 from the x y test to n).
.macro DC_EM name, itof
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
	mov.l	@(4,r4),r8
	mov.l	@(8,r4),r9
	mov.l	@(12,r4),r12
	mov.l	@(16,r4),r5
	mov.l	@(20,r4),r6
	mov.l	@(24,r4),r11
	mov.l	.Lem_sgn\@,r0
	mov.l	r0,@(36,r4)
	mov.l	.Lem_maxf\@,r0
	mov.l	r0,@(40,r4)
	mov.l	.Lem_4080\@,r0
	mov.l	r0,@(44,r4)
	mov.l	.Lem_8000\@,r0
	mov.l	r0,@(48,r4)
	mov.l	.Lem_2fmin\@,r0
	mov.l	r0,@(52,r4)
	mov	r4,r7
	add	#64,r7
	fschg
	mov	r9,r10
	add	#16,r10
	mov	#1,r13
	mov	#1,r14
.Lem_top\@:
	! SCHED-BEGIN
	! pos; c = MVP * (pos, 1) (VF1-4 in memory order: per coefficient the lane pairs 0 1 / 2 3)
	fmov	@r8+,dr0
	fmov	@r8+,dr2
	fmov	@r5+,dr4
	fmul	fr0,fr4
	fmul	fr0,fr5
	fmov	@r5+,dr6
	fmul	fr0,fr6
	fmul	fr0,fr7
	fmov	@r5+,dr8
	fmul	fr1,fr8
	fadd	fr8,fr4
	fmul	fr1,fr9
	fadd	fr9,fr5
	fmov	@r5+,dr10
	fmul	fr1,fr10
	fadd	fr10,fr6
	fmul	fr1,fr11
	fadd	fr11,fr7
	fmov	@r5+,dr8
	fmul	fr2,fr8
	fadd	fr8,fr4
	fmul	fr2,fr9
	fadd	fr9,fr5
	fmov	@r5+,dr10
	fmul	fr2,fr10
	fadd	fr10,fr6
	fmul	fr2,fr11
	fadd	fr11,fr7
	fmov	@r5+,dr8
	fadd	fr8,fr4
	fadd	fr9,fr5
	fmov	@r5+,dr10
	fadd	fr10,fr6
	fadd	fr11,fr7
	! q = rcpb(c.w): 1 / w, or +-MAXF when FMIN > |w| (the compare on the bits: 2 |w| < 2 FMIN unsigned; select on the bits)
	fldi1	fr3
	fdiv	fr7,fr3
	flds	fr7,fpul
	sts	fpul,r2
	mov	r2,r0
	add	r0,r0
	mov.l	@(52,r4),r1
	cmp/hi	r0,r1
	subc	r0,r0
	flds	fr3,fpul
	sts	fpul,r1
	mov.l	@(36,r4),r3
	and	r3,r2
	mov.l	@(40,r4),r3
	or	r3,r2
	xor	r1,r2
	and	r0,r2
	xor	r2,r1
	mov.l	r1,@(56,r4)
	lds	r1,fpul
	fsts	fpul,fr3
	! cq = c * VF26; w inside (g3 < cq.w < h3) into r13; screen = cq.xyz * q + VF27; x y inside into r14
	fmov	@r7+,dr8
	fmul	fr8,fr4
	fmul	fr9,fr5
	fmov	@r7+,dr10
	fmul	fr10,fr6
	fmul	fr11,fr7
	fmov	@r7+,dr8
	fcmp/gt	fr8,fr7
	movt	r0
	fcmp/gt	fr7,fr9
	movt	r1
	and	r1,r0
	and	r0,r13
	fmul	fr3,fr4
	fmul	fr3,fr5
	fmul	fr3,fr6
	fmov	@r7+,dr8
	fadd	fr8,fr4
	fadd	fr9,fr5
	fmov	@r7+,dr10
	fadd	fr10,fr6
	fcmp/gt	fr11,fr4
	movt	r0
	fmov	@r7+,dr8
	fcmp/gt	fr4,fr8
	movt	r1
	and	r1,r0
	fcmp/gt	fr9,fr5
	movt	r1
	and	r1,r0
	fmov	@r7+,dr10
	fcmp/gt	fr5,fr10
	movt	r1
	and	r1,r0
	and	r0,r14
	! n = the normal (itof: ITOF12, 2^-12 in fr11)
.if \itof
	mov.l	@r8,r0
	lds	r0,fpul
	float	fpul,fr0
	mov.l	@(4,r8),r0
	lds	r0,fpul
	float	fpul,fr1
	mov.l	@(8,r8),r0
	lds	r0,fpul
	float	fpul,fr2
	fmul	fr11,fr0
	fmul	fr11,fr1
	fmul	fr11,fr2
	add	#32,r8
.else
	fmov	@r8+,dr0
	fmov	@r8+,dr8
	flds	fr8,fpul
	fsts	fpul,fr2
	add	#16,r8
.endif
	! STQ = (E * (n, 1)).xyz * q, .w (mem[1008-1011] in memory order)
	fmov	@r6+,dr12
	fmul	fr0,fr12
	fmul	fr0,fr13
	fmov	@r6+,dr14
	fmul	fr0,fr14
	fmul	fr0,fr15
	fmov	@r6+,dr8
	fmul	fr1,fr8
	fadd	fr8,fr12
	fmul	fr1,fr9
	fadd	fr9,fr13
	fmov	@r6+,dr10
	fmul	fr1,fr10
	fadd	fr10,fr14
	fmul	fr1,fr11
	fadd	fr11,fr15
	fmov	@r6+,dr8
	fmul	fr2,fr8
	fadd	fr8,fr12
	fmul	fr2,fr9
	fadd	fr9,fr13
	fmov	@r6+,dr10
	fmul	fr2,fr10
	fadd	fr10,fr14
	fmul	fr2,fr11
	fadd	fr11,fr15
	fmov	@r6+,dr8
	fadd	fr8,fr12
	fadd	fr9,fr13
	fmov	@r6+,dr10
	fadd	fr10,fr14
	fadd	fr11,fr15
	fmul	fr3,fr12
	fmul	fr3,fr13
	fmul	fr3,fr14
	fmov	dr14,@-r10
	fmov	dr12,@-r10
	add	#64,r10
	add	#-64,r6
	! backface: d = a - b, e = s - b (a, b: the two screens before, from the history), tz = d0 e1 - e0 d1, cs = -cs,
	! ADC (r3) when tz * cs >= FMIN; this screen into the history (x y, z + a word not used)
	mov	r11,r1
	fmov	@r1+,dr12
	add	#8,r1
	fmov	@r1,dr14
	fmov	dr4,dr8
	fsub	fr14,fr8
	fsub	fr15,fr9
	fsub	fr14,fr12
	fsub	fr15,fr13
	fmul	fr9,fr12
	fmul	fr13,fr8
	fsub	fr8,fr12
	fmov	@r4,dr10
	fneg	fr10
	fmov	dr10,@r4
	fmul	fr10,fr12
	fmov	@r7+,dr14
	fcmp/gt	fr14,fr12
	movt	r0
	fcmp/eq	fr14,fr12
	movt	r3
	or	r0,r3
	neg	r3,r3
	mov.l	@(48,r4),r0
	and	r0,r3
	fmov	dr6,@-r11
	fmov	dr4,@-r11
	! XYZ = FTOI4(screen) (16.0 in fr15); F = FTRC((fa + fb q) * 16) clamped to 0 .. 4080, | ADC
	fmul	fr15,fr4
	ftrc	fr4,fpul
	sts	fpul,r1
	mov.l	r1,@(32,r9)
	fmul	fr15,fr5
	ftrc	fr5,fpul
	sts	fpul,r1
	mov.l	r1,@(36,r9)
	fmul	fr15,fr6
	ftrc	fr6,fpul
	sts	fpul,r1
	mov.l	r1,@(40,r9)
	fmov	@r7+,dr8
	fmul	fr3,fr8
	fadd	fr8,fr9
	fmul	fr15,fr9
	ftrc	fr9,fpul
	sts	fpul,r1
	cmp/pz	r1
	subc	r0,r0
	and	r0,r1
	mov	r1,r2
	mov.l	@(44,r4),r0
	sub	r0,r2
	cmp/pz	r2
	subc	r0,r0
	and	r0,r2
	sub	r2,r1
	or	r3,r1
	mov.l	r1,@(44,r9)
	! l = max(L * (n, 1), 0), lanes 0-2 (VF5-8; vmax0b: the bits & (l > 0))
	fmov	@r5+,dr12
	fmul	fr0,fr12
	fmul	fr0,fr13
	fmov	@r5+,dr14
	fmul	fr0,fr14
	fmov	@r5+,dr8
	fmul	fr1,fr8
	fadd	fr8,fr12
	fmul	fr1,fr9
	fadd	fr9,fr13
	fmov	@r5+,dr10
	fmul	fr1,fr10
	fadd	fr10,fr14
	fmov	@r5+,dr8
	fmul	fr2,fr8
	fadd	fr8,fr12
	fmul	fr2,fr9
	fadd	fr9,fr13
	fmov	@r5+,dr10
	fmul	fr2,fr10
	fadd	fr10,fr14
	fmov	@r5+,dr8
	fadd	fr8,fr12
	fadd	fr9,fr13
	fmov	@r5+,dr10
	fadd	fr10,fr14
	fldi0	fr8
	fcmp/gt	fr8,fr12
	subc	r0,r0
	flds	fr12,fpul
	sts	fpul,r1
	and	r0,r1
	lds	r1,fpul
	fsts	fpul,fr12
	fldi0	fr8
	fcmp/gt	fr8,fr13
	subc	r0,r0
	flds	fr13,fpul
	sts	fpul,r1
	and	r0,r1
	lds	r1,fpul
	fsts	fpul,fr13
	fldi0	fr8
	fcmp/gt	fr8,fr14
	subc	r0,r0
	flds	fr14,fpul
	sts	fpul,r1
	and	r0,r1
	lds	r1,fpul
	fsts	fpul,fr14
	! RGB = ftoi0c(C * (l, 1)) (VF9-12, lanes 0-2): FTRC, the cap word unless r < cap, max 0; A = a3
	fmov	@r5+,dr0
	fmul	fr12,fr0
	fmul	fr12,fr1
	fmov	@r5+,dr2
	fmul	fr12,fr2
	fmov	@r5+,dr8
	fmul	fr13,fr8
	fadd	fr8,fr0
	fmul	fr13,fr9
	fadd	fr9,fr1
	fmov	@r5+,dr10
	fmul	fr13,fr10
	fadd	fr10,fr2
	fmov	@r5+,dr8
	fmul	fr14,fr8
	fadd	fr8,fr0
	fmul	fr14,fr9
	fadd	fr9,fr1
	fmov	@r5+,dr10
	fmul	fr14,fr10
	fadd	fr10,fr2
	fmov	@r5+,dr8
	fadd	fr8,fr0
	fadd	fr9,fr1
	fmov	@r5+,dr10
	fadd	fr10,fr2
	mov.l	@(16,r4),r5
	fmov	@r7+,dr8
	mov.l	@(28,r4),r2
	ftrc	fr0,fpul
	sts	fpul,r1
	fcmp/gt	fr0,fr8
	subc	r0,r0
	xor	r2,r1
	and	r0,r1
	xor	r2,r1
	cmp/pz	r1
	subc	r0,r0
	and	r0,r1
	mov.l	r1,@(16,r9)
	ftrc	fr1,fpul
	sts	fpul,r1
	fcmp/gt	fr1,fr8
	subc	r0,r0
	xor	r2,r1
	and	r0,r1
	xor	r2,r1
	cmp/pz	r1
	subc	r0,r0
	and	r0,r1
	mov.l	r1,@(20,r9)
	ftrc	fr2,fpul
	sts	fpul,r1
	fcmp/gt	fr2,fr8
	subc	r0,r0
	xor	r2,r1
	and	r0,r1
	xor	r2,r1
	cmp/pz	r1
	subc	r0,r0
	and	r0,r1
	mov.l	r1,@(24,r9)
	mov.l	@(32,r4),r1
	mov.l	r1,@(28,r9)
	add	#-80,r7
	add	#48,r9
	dt	r12
	! SCHED-END
	bt	.Lem_out\@
	bra	.Lem_top\@
	nop
.Lem_out\@:
	fschg
	mov	#1,r0
	xor	r0,r13
	xor	r0,r14
	add	r14,r14
	mov	r13,r0
	or	r14,r0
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
	.align 2
.Lem_sgn\@:	.long	0x80000000
.Lem_maxf\@:	.long	0x7F7FFFFF
.Lem_4080\@:	.long	4080
.Lem_8000\@:	.long	0x8000
.Lem_2fmin\@:	.long	0x01000000
.endm
	DC_EM _dc_em_k3_I, 1
	DC_EM _dc_em_k3_F, 0
! ---- pass 4 (direct TA path, dc_vu1_ta.h): compact vertex records -> TA vertex entries, in the caller's FPSCR.
! void vu1n_ta_iv_<m>(const dc_vu1_ta_t *k, const uint32_t *v, uint32_t m, uint32_t *d): m >= 1 records (T Q S Z X Y C F,
! 8-byte aligned) -> m entries at d (32-byte aligned, room for m), one entry per record, no strip logic (dc_vu1n_ta_conv
! runs the strip rules and the pool chunks).  uint32_t vu1n_ta_ivf_s(k, v, n, d) (STQ, alut == c8 only): the same loop with
! the packet scan folded in, stopping at the first ADC vertex i >= 2.  Returns p = n, or (i + 1) | 0x80000000: records
! 0 .. p - 1 scanned, entries 0 .. n - 1 (or 0 .. i - 1; entry i is scratch) written.  Scan results in k: npos (96; of
! the scanned records), amin (120), qlo / qhi (80 / 88) and, in zlo / zhi (84 / 92), the raw Z WORDS of those vertices
! (the caller converts them); qlo .. zhi are meaningless with npos 0.  Q > ZMIN: positive, compared as integers (same
! order); else (out of line) Q > 0 by FCMP as the C scan.  r9 qlo, r13 qhi, r11 min C word (A in the top byte), r3 F;
! [sp + 16] vertices with Q not > 0, [sp + 20] n.  The -7 / 20 shifts are fixed shift sequences (SHLR clears the loop's
! early ZMIN test from T: it is made again before the branch).  s = modes 1/2 (STQ: z = Q, u v from S T Q), z = mode 0 (u v = fu0 fv0,
! z from the Z word).  FPSCR.SZ = 1 in the loop (64-bit FMOV pairs, FR2n = the lower address); the XF bank is untouched.
! Words as ta_ivert (dc_vu1_native.c):
!   x / y: ((float)(int32)X - ofx) * kx (FLOAT from FPUL: LDS.L @+);
!   s: Q > ZMIN in the loop: z = Q, rq = FSRRA(Q * Q), u = FMAC(S * rq, ua, ub), v = FMAC(va, T * rq, vb); otherwise
!      (out of line) rq = recip_q(Q) (0 if !(Q * Q > 0), sign of Q), z = ZMIN;
!   z: zf = (float)(Z & 0x0FFFFFE0) / 16 (= (float)((((Z >> 4) & 0xFFFFFF) >> 1) * 2, exact), z = FMAC(zmul, zf - zsub,
!      zadd), ZMIN if !(z > ZMIN) (out of line);
!   colour: c8 = min(2 x, 255) on the 4 bytes at once (SWAR: h = C & 0x80808080, (C ^ h) * 2 | (2 h - (h >> 7))), bytes
!      0 / 2 swapped (R G B A -> B G R A), then & cm | co (alut == c8: cm ~0, co rgbor; else cm 0xFFFFFF,
!      co alut[0] << 24 | rgbor: dc_vu1_native.c ta_iv_fn checks c8 and alut first);
!   fog: (~F << 20) & fogmask (= ((255 - ((F >> 4) & 255)) << 24) & fogmask).
! Entry stores: MOVCA.L PVR_CMD_VERTEX (no line fetch), then F, C, (u v), (y z), (cmd x) pre-decrement.  The ZMIN test
! branches after them (flycast: one block per entry, so 3 block-start memory ops, not 5); the rare path rewrites the
! entry's (y z) / (u v) pairs (z = ZMIN: 0 + ZMIN, exact).
! Registers: r0 PVR_CMD_VERTEX, r1-r3 temporaries, r4 k + 32 (s: va vb pair) / 0x0FFFFFE0 (z), r5 v, r6 m, r7 d,
!   r8 0x80808080, r9 -7, r10 0x00FF00FF, r11 cm, r12 co, r13 20, r14 fogmask; stack (8-byte aligned): [sp] ub vb (s) /
!   - zadd (z), [sp + 8] caller sp, ZMIN.  FP: fr2 PVR_CMD_VERTEX bits, fr3 x, fr8 y, fr9 z, fr6 fr7 u v, fr10 ZMIN,
!   fr12-fr15 ofx kx ofy ky; s: fr11 ua, fr0 fr1 fr4 fr5 temporaries; z: fr0 zmul, fr1 temporary, fr4 1/16, fr5 zsub,
!   fr6 fr7 fu0 fv0 (constant).
.macro VU1N_TAIV name, stq, fold=0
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
	mov	r15,r3
.if \fold
	add	#-24,r15
.else
	add	#-16,r15
.endif
	mov	#-8,r1
	and	r1,r15
	mov.l	r3,@(8,r15)
.if \fold
	mov.l	r6,@(20,r15)
	mov	#0,r1
	mov.l	r1,@(16,r15)
.endif
	mova	.Lzmin\@,r0
	mov.l	@r0,r1
	fmov.s	@r0,fr10
	mov.l	r1,@(12,r15)
	mova	.Lvtx\@,r0
	fmov.s	@r0,fr2
	mov	r4,r1
	add	#8,r1
	fmov.s	@r1+,fr13
	fmov.s	@r1+,fr15
	fmov.s	@r1+,fr12
	fmov.s	@r1+,fr14
.if \stq
	fmov.s	@r1+,fr11
	mov.l	@(28,r4),r1
	mov.l	r1,@r15
	mov.l	@(36,r4),r1
	mov.l	r1,@(4,r15)
.else
	mov.l	@(56,r4),r1
	mov.l	r1,@(4,r15)
	mov	r4,r1
	add	#48,r1
	fmov.s	@r1+,fr5
	fmov.s	@r1,fr0
	mova	.Lc16\@,r0
	fmov.s	@r0,fr4
.endif
	mov	r4,r3
	add	#64,r3
	mov.l	@r3+,r12
	mov.l	@r3+,r1
	mov.l	@r3,r2
	cmp/eq	r1,r2
	bt/s	1f
	mov	#-1,r11
	mov.b	@r1,r3
	shlr8	r11
	shll16	r3
	shll8	r3
	or	r3,r12
1:	mov.l	@(60,r4),r14
	mov.l	.Lm80\@,r8
	mov.l	.Lmff\@,r10
.if \fold
	mov	#-1,r11
	mov	#-1,r9
	mov	#0,r13
.else
	mov	#-7,r9
	mov	#20,r13
.endif
	mov.l	.Lvtx\@,r0
.if \stq
	add	#32,r4
	fschg
	.align 2
.Lloop\@:
	! SCHED-BEGIN
	fmov	@r5,dr8
	fmov	@r5+,dr4
	fmul	fr5,fr5
	fcmp/gt	fr10,fr9
	fsrra	fr5
	mov.l	@(16,r5),r1
	fmul	fr5,fr4
	fmov	@r5+,dr0
	mov	r1,r2
	fmul	fr5,fr0
	and	r8,r2
	fmov	@r15,dr6
	xor	r2,r1
	fmac	fr0,fr11,fr6
	add	r1,r1
	fmov	@r4,dr0
	mov	r2,r3
	fmac	fr0,fr4,fr7
.if \fold
	shlr2	r3
	shlr2	r3
	shlr2	r3
	shlr	r3
.else
	shld	r9,r3
.endif
	lds.l	@r5+,fpul
	add	r2,r2
	float	fpul,fr3
	sub	r3,r2
	fsub	fr12,fr3
	or	r2,r1
	fmul	fr13,fr3
	swap.w	r1,r2
	lds.l	@r5+,fpul
	xor	r1,r2
	float	fpul,fr8
	and	r10,r2
	fsub	fr14,fr8
	xor	r2,r1
	fmul	fr15,fr8
.if \fold == 0
	and	r11,r1
.endif
	mov.l	@(4,r5),r2
	or	r12,r1
.if \fold
	mov	r2,r3
	not	r2,r2
	shll16	r2
	shll2	r2
	shll2	r2
.else
	not	r2,r2
	shld	r13,r2
.endif
	and	r14,r2
	movca.l	r0,@r7
	add	#32,r7
	mov.l	r2,@-r7
	mov.l	r1,@-r7
	fmov	dr6,@-r7
	fmov	dr8,@-r7
	fmov	dr2,@-r7
.if \fold
	mov.l	@r5,r2			! the C word for .Lscc (here: not a block's first memory operation there)
	fcmp/gt	fr10,fr9
.endif
	! SCHED-END
.else
	add	#40,r4
	fschg
	fmov	@r4,dr6
	mov.l	.Lzm\@,r4
	.align 2
.Lloop\@:
	! SCHED-BEGIN
	mov.l	@(12,r5),r2
	and	r4,r2
	lds	r2,fpul
	float	fpul,fr1
	fmul	fr4,fr1
	fsub	fr5,fr1
	fmov	@r15,dr8
	fmac	fr0,fr1,fr9
	fcmp/gt	fr10,fr9
	mov.l	@(24,r5),r1
	add	#16,r5
	lds.l	@r5+,fpul
	mov	r1,r2
	float	fpul,fr3
	and	r8,r2
	fsub	fr12,fr3
	xor	r2,r1
	fmul	fr13,fr3
	add	r1,r1
	lds.l	@r5+,fpul
	mov	r2,r3
	float	fpul,fr8
	shld	r9,r3
	fsub	fr14,fr8
	add	r2,r2
	fmul	fr15,fr8
	sub	r3,r2
	or	r2,r1
	swap.w	r1,r2
	xor	r1,r2
	and	r10,r2
	xor	r2,r1
	and	r11,r1
	mov.l	@(4,r5),r2
	or	r12,r1
.if \fold
	mov	r2,r3
	not	r2,r2
	shll16	r2
	shll2	r2
	shll2	r2
.else
	not	r2,r2
	shld	r13,r2
.endif
	and	r14,r2
	movca.l	r0,@r7
	add	#32,r7
	mov.l	r2,@-r7
	mov.l	r1,@-r7
	fmov	dr6,@-r7
	fmov	dr8,@-r7
	fmov	dr2,@-r7
.if \fold
	mov.l	@r5,r2			! the C word for .Lscc (here: not a block's first memory operation there)
	fcmp/gt	fr10,fr9
.endif
	! SCHED-END
.endif
	bf	.Lrare\@
.Lback\@:
.if \fold
	flds	fr9,fpul
	sts	fpul,r1
.Lscq\@:
	cmp/hi	r1,r9
	bt	.Lupd\@
	cmp/hi	r13,r1
	bt	.Lupd\@
.Lscc\@:
	cmp/hi	r2,r11			! r2: the C word (every way in loads it)
	bf	5f
	mov	r2,r11
5:	shll16	r3
	cmp/pz	r3
	bf	.Ladc\@
.Ltail\@:
.endif
	add	#8,r5
	dt	r6
	bf/s	.Lloop\@
	add	#32,r7
.if \fold
	mov.l	@(20,r15),r1
	mov	#0,r2
.Lout\@:
	mov.l	@(16,r15),r3
	mov	r1,r0
	sub	r3,r1
	or	r2,r0
	mov	r4,r2
	add	#64,r2
	mov.l	r1,@r2
	shlr16	r11
	shlr8	r11
	mov.l	r11,@(24,r2)
	mov.l	r9,@(48,r4)
	mov.l	r13,@(56,r4)
.endif
	fschg
	mov.l	@(8,r15),r15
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
.if \stq
	! Q not > ZMIN (or NaN), after the entry was stored with the loop's values (r7 = the entry, r5 = the record + 24,
	! fr9 = Q, fr8 = y): rq = 0 if !(Q * Q > 0), else FSRRA(Q * Q) with the sign of Q; u v as the loop computes them;
	! z = ZMIN; the entry's (y z) and (u v) pairs rewritten
.Lrare\@:
	mov	r5,r3
	add	#-24,r3
	fmov	@r3+,dr4
	fmul	fr5,fr5
	fldi0	fr1
	fcmp/gt	fr1,fr5
	bt	2f
	bra	3f
	fldi0	fr5
2:	fsrra	fr5
	fcmp/gt	fr9,fr1
	bf	3f
	fneg	fr5
3:	fmul	fr5,fr4
	fmov	@r3,dr0
	fmul	fr5,fr0
	fmov	@r15,dr6
	fmac	fr0,fr11,fr6
	fmov	@r4,dr0
	fmac	fr0,fr4,fr7
	fldi0	fr9
	fadd	fr10,fr9
	mov	r7,r3
	add	#8,r3
	fmov	dr8,@r3
	add	#8,r3
.if \fold
	fmov	dr6,@r3
	mov.l	@(4,r5),r3
	mov	r5,r2
	add	#-24,r2
	fmov	@r2,dr4
	mov.l	@r5,r2
	fldi0	fr1
	fcmp/gt	fr1,fr5
	bf	.Lnp\@
	flds	fr5,fpul
	bra	.Lscq\@
	sts	fpul,r1
.Lnp\@:
	mov.l	@(16,r15),r1
	add	#1,r1
	bra	.Lscc\@
	mov.l	r1,@(16,r15)
	! a new Q extreme (r1 = Q bits, positive: integer order = float order): the first sets both
.Lupd\@:
	mov	r5,r2
	add	#-12,r2
	mov.l	@r2,r2
	tst	r13,r13
	bf	.Lnf\@
	mov	r1,r9
	mov	r1,r13
	mov.l	r2,@(52,r4)
	mov.l	r2,@(60,r4)
	bra	.Lscc\@
	mov.l	@r5,r2
.Lnf\@:
	cmp/hi	r1,r9
	bf	.Lhi\@
	mov	r1,r9
	mov.l	r2,@(52,r4)
	bra	.Lscc\@
	mov.l	@r5,r2
.Lhi\@:
	mov	r1,r13
	mov.l	r2,@(60,r4)
	bra	.Lscc\@
	mov.l	@r5,r2
	! an ADC vertex i = n - r6: the first two do not count; else out with i + 1 | 0x80000000
.Ladc\@:
	mov.l	@(20,r15),r1
	sub	r6,r1
	mov	#2,r2
	cmp/hs	r2,r1
	bf	.Ltail\@
	add	#1,r1
	mov	#1,r2
	bra	.Lout\@
	rotr	r2
.else
	bra	.Lback\@
	fmov	dr6,@r3
.endif
.else
	! !(z > ZMIN), after the entry was stored (r7 = the entry, fr8 = y): z = ZMIN, the entry's (y z) pair rewritten
.Lrare\@:
	fldi0	fr9
	fadd	fr10,fr9
	mov	r7,r3
	add	#8,r3
	bra	.Lback\@
	fmov	dr8,@r3
.endif
	.align 2
.Lvtx\@:	.long	0xE0000000
.Lzmin\@:	.long	0x322BCC77
.Lm80\@:	.long	0x80808080
.Lmff\@:	.long	0x00FF00FF
.Lc16\@:	.long	0x3D800000
.Lzm\@:	.long	0x0FFFFFE0
.endm
	VU1N_TAIV _vu1n_ta_iv_s, 1
	VU1N_TAIV _vu1n_ta_iv_z, 0
	VU1N_TAIV _vu1n_ta_ivf_s, 1, 1
! ---- library path, clipper x / y plane (dc_vu1_native.c lib_clip, micro 1710 / 1759: c_xy_edge + c_xy_isect over the
! polygon's k edges for one plane).  int vu1n_xyplane(vu1n_xyp_t *a): 0 = done, 1 = not taken (|w| zero or denormal:
! the C loop runs).  a: 0 cur (the edge's next vertex in the input buffer, 4 qwords / vertex; the previous one is 64 B
! before), 4 out, 8 k, 12 ax * 4, 16 pbit, 20 w (VF18.w), 24 clip (in / out), 28 q (out: the last DIV), 32 nout (out),
! 36 &mem[TOP+111].y, 40 link.  The previous vertex is read back from the input buffer (never written here: the output
! is the other polygon buffer) and gets the program's ADD vf0.x (+ 0) before every use; jp = the previous edge's jc
! (CLIPw of x + 0 equals CLIPw of x when |w| is normal: only -0 and denormals change, both inside +-|w|).
! r4 a, r5 cur, r6 out, r7 k, r8 pbit, r9 cbit, r10 clip, r11 jp, r12 nout, r13 ax * 4, r14 scratch; fr9 q, fr10 FMIN,
! fr11 -1.0, fr12 w, fr13 |w|, fr14 -|w|, fr15 +0.0.
	.text
	.align 5
	.global _vu1n_xyplane
_vu1n_xyplane:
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
	mov.l	@(20,r4),r0
	mov	r0,r1
	shll	r1
	shlr16	r1
	shlr8	r1
	tst	r1,r1
	bf	1f
	bra	.Lxy_ret
	mov	#1,r0
1:	lds	r0,fpul
	fsts	fpul,fr12
	fmov	fr12,fr13
	fabs	fr13
	fmov	fr13,fr14
	fneg	fr14
	fldi0	fr15
	fldi1	fr11
	fneg	fr11
	mova	.Lxy_fmin,r0
	fmov.s	@r0,fr10
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r7
	mov.l	@(12,r4),r13
	mov.l	@(16,r4),r8
	mov	r8,r9
	shll2	r9
	shll2	r9
	shll2	r9
	mov.l	@(24,r4),r10
	mov.l	@(28,r4),r0
	lds	r0,fpul
	fsts	fpul,fr9
	mov	#0,r12
	! jp: CLIPw of the first vertex's XYZF (64 B before cur, + 32)
	mov	r5,r1
	add	#-32,r1
	fmov.s	@r1+,fr0
	fmov.s	@r1+,fr1
	fmov.s	@r1,fr2
	mov	#0,r11
	fcmp/gt	fr2,fr14
	rotcl	r11
	fcmp/gt	fr13,fr2
	rotcl	r11
	fcmp/gt	fr1,fr14
	rotcl	r11
	fcmp/gt	fr13,fr1
	rotcl	r11
	fcmp/gt	fr0,fr14
	rotcl	r11
	fcmp/gt	fr13,fr0
	rotcl	r11
.Lxy_edge:
	! jc: CLIPw of cur's XYZF
	mov	r5,r1
	add	#32,r1
	fmov.s	@r1+,fr0
	fmov.s	@r1+,fr1
	fmov.s	@r1,fr2
	mov	#0,r1
	fcmp/gt	fr2,fr14
	rotcl	r1
	fcmp/gt	fr13,fr2
	rotcl	r1
	fcmp/gt	fr1,fr14
	rotcl	r1
	fcmp/gt	fr13,fr1
	rotcl	r1
	fcmp/gt	fr0,fr14
	rotcl	r1
	fcmp/gt	fr13,fr0
	rotcl	r1
	! f = jc << 6 | jp; clip = ((clip << 12) | f) & 0xFFFFFF
	mov	r1,r2
	shll2	r2
	shll2	r2
	shll2	r2
	or	r11,r2
	mov	r1,r11
	shll8	r10
	shll2	r10
	shll2	r10
	or	r2,r10
	shll8	r10
	shlr8	r10
	tst	r8,r2
	bt	2f
	tst	r9,r2
	bt	.Lxy_isect
	bra	.Lxy_next
	nop
2:	! the previous vertex is inside: ST, RGBA, XYZF + 0 out
	mov	r5,r3
	add	#-64,r3
	mov	r6,r14
	add	#24,r14
	fmov.s	@r3+,fr0
	fmov.s	@r3+,fr1
	fmov.s	@r3+,fr2
	fmov.s	@r3+,fr3
	fmov.s	@r3+,fr4
	fmov.s	@r3+,fr5
	fadd	fr15,fr0
	fadd	fr15,fr1
	fadd	fr15,fr2
	fadd	fr15,fr3
	fadd	fr15,fr4
	fadd	fr15,fr5
	fmov.s	fr5,@-r14
	fmov.s	fr4,@-r14
	fmov.s	fr3,@-r14
	fmov.s	fr2,@-r14
	fmov.s	fr1,@-r14
	fmov.s	fr0,@-r14
	add	#48,r14
	fmov.s	@r3+,fr0
	fmov.s	@r3+,fr1
	fmov.s	@r3+,fr2
	fmov.s	@r3+,fr3
	fmov.s	@r3+,fr4
	fmov.s	@r3+,fr5
	fadd	fr15,fr0
	fadd	fr15,fr1
	fadd	fr15,fr2
	fadd	fr15,fr3
	fadd	fr15,fr4
	fadd	fr15,fr5
	fmov.s	fr5,@-r14
	fmov.s	fr4,@-r14
	fmov.s	fr3,@-r14
	fmov.s	fr2,@-r14
	fmov.s	fr1,@-r14
	fmov.s	fr0,@-r14
	add	#64,r6
	add	#1,r12
	tst	r9,r2
	bt	.Lxy_next
.Lxy_isect:
	! mem[TOP+111].y = link
	mov.l	@(40,r4),r0
	mov.l	@(36,r4),r3
	mov.l	r0,@r3
	! a = ((prev[ax] + 0) - w) * -1, b = cur[ax] - (prev[ax] + 0), q = DIV a / b
	mov	r5,r3
	add	#-32,r3
	add	r13,r3
	fmov.s	@r3,fr0
	fadd	fr15,fr0
	mov	r5,r3
	add	#32,r3
	add	r13,r3
	fmov.s	@r3,fr1
	fmov	fr0,fr2
	fsub	fr12,fr2
	fsub	fr0,fr1
	fmul	fr11,fr2
	fmov	fr1,fr3
	fabs	fr3
	fcmp/gt	fr3,fr10
	bf	3f
	flds	fr2,fpul
	sts	fpul,r0
	flds	fr1,fpul
	sts	fpul,r3
	xor	r3,r0
	shll	r0
	mov.l	.Lxy_maxf2,r0
	rotcr	r0
	lds	r0,fpul
	bra	4f
	fsts	fpul,fr9
3:	fmov	fr2,fr9
	fdiv	fr1,fr9
4:	! out = (cur - p) * q + p, p = prev + 0, for ST, RGBA, XYZF
	mov	r5,r3
	add	#-64,r3
	mov	r5,r1
	mov	r6,r14
	add	#16,r14
  .irp j, 0, 1, 2
	fmov.s	@r3+,fr0
	fmov.s	@r3+,fr1
	fmov.s	@r3+,fr2
	fmov.s	@r3+,fr3
	fmov.s	@r1+,fr4
	fmov.s	@r1+,fr5
	fmov.s	@r1+,fr6
	fmov.s	@r1+,fr7
	fadd	fr15,fr0
	fadd	fr15,fr1
	fadd	fr15,fr2
	fadd	fr15,fr3
	fsub	fr0,fr4
	fsub	fr1,fr5
	fsub	fr2,fr6
	fsub	fr3,fr7
	fmul	fr9,fr4
	fmul	fr9,fr5
	fmul	fr9,fr6
	fmul	fr9,fr7
	fadd	fr0,fr4
	fadd	fr1,fr5
	fadd	fr2,fr6
	fadd	fr3,fr7
	fmov.s	fr7,@-r14
	fmov.s	fr6,@-r14
	fmov.s	fr5,@-r14
	fmov.s	fr4,@-r14
	add	#32,r14
  .endr
	add	#64,r6
	add	#1,r12
.Lxy_next:
	dt	r7
	bt	5f
	bra	.Lxy_edge
	add	#64,r5
5:	mov.l	r10,@(24,r4)
	flds	fr9,fpul
	sts	fpul,r0
	mov.l	r0,@(28,r4)
	mov.l	r12,@(32,r4)
	mov	#0,r0
.Lxy_ret:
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
	.align 2
.Lxy_fmin:	.long	0x00800000
.Lxy_maxf2:	.long	0xFEFFFFFE
! ---- library path, clipper near plane (dc_vu1_native.c lib_clip, micro 1633 / 1682: c_near_edge + c_near_isect over
! the polygon's k edges).  int vu1n_nearplane(vu1n_nrp_t *a): 0.  a: 0 cur (the edge's next vertex in the input buffer,
! 4 qwords / vertex; the previous one 64 B before), 4 out, 8 k, 12 f19z (VF19.z), 16 f19w (VF19.w), 20 &mem[220],
! 24 &mem[731], 28 q (in / out: the last DIV), 32 nout (out), 36 &mem[TOP+111].y, 40 link, 44 VF28.w bits (the ST w
! lane of a near point: VF28's, stale; in only).  As vu1n_xyplane: the previous vertex is read back from the input
! buffer with the program's ADD vf0.x (+ 0) before every use; mem[220] / mem[731] are read where the program reads
! them (after the point's ST / RGBA stores: the output buffer may cover 731).  le0 (MAC S | Z) of d: the bits of d
! as a signed word <= 0x007FFFFF.
! r4 a, r5 cur, r6 out, r7 k, r8 nout, r9 VF28.w bits, r10 0x007FFFFF; fr10 q, fr11 FMIN, fr12 2048.0, fr13 f19z,
! fr14 f19w, fr15 +0.0.
	.text
	.align 5
	.global _vu1n_nearplane
_vu1n_nearplane:
	mov.l	r8,@-r15
	mov.l	r9,@-r15
	mov.l	r10,@-r15
	fmov.s	fr12,@-r15
	fmov.s	fr13,@-r15
	fmov.s	fr14,@-r15
	fmov.s	fr15,@-r15
	mov.l	@r4,r5
	mov.l	@(4,r4),r6
	mov.l	@(8,r4),r7
	mov.l	@(12,r4),r0
	lds	r0,fpul
	fsts	fpul,fr13
	mov.l	@(16,r4),r0
	lds	r0,fpul
	fsts	fpul,fr14
	mov.l	@(28,r4),r0
	lds	r0,fpul
	fsts	fpul,fr10
	mov.l	@(44,r4),r9
	mova	.Lnr_fmin,r0
	fmov.s	@r0+,fr11
	fmov.s	@r0,fr12
	mov.l	.Lnr_le0,r10
	fldi0	fr15
	mov	#0,r8
.Lnr_edge:
	! pb = le0((prev.w + 0) - VF19.w), cb = le0(cur.w - VF19.w)
	mov	r5,r1
	add	#-4,r1
	fmov.s	@r1,fr0
	fadd	fr15,fr0
	fsub	fr14,fr0
	flds	fr0,fpul
	sts	fpul,r2
	mov	#60,r0
	fmov.s	@(r0,r5),fr1
	fsub	fr14,fr1
	flds	fr1,fpul
	sts	fpul,r3
	cmp/gt	r10,r2
	bt	.Lnr_front
	cmp/gt	r10,r3
	bt	.Lnr_isect
	bra	.Lnr_next
	nop
.Lnr_front:
	! the previous vertex is in front: ST, RGBA, XYZF (x, y - 2048), clip, each + 0, out
	mov	r5,r1
	add	#-64,r1
	mov	r6,r2
	add	#16,r2
  .irp j, 0, 1
	fmov.s	@r1+,fr0
	fmov.s	@r1+,fr1
	fmov.s	@r1+,fr2
	fmov.s	@r1+,fr3
	fadd	fr15,fr0
	fadd	fr15,fr1
	fadd	fr15,fr2
	fadd	fr15,fr3
	fmov.s	fr3,@-r2
	fmov.s	fr2,@-r2
	fmov.s	fr1,@-r2
	fmov.s	fr0,@-r2
	add	#32,r2
  .endr
	add	#16,r2
	fmov.s	@r1+,fr0
	fmov.s	@r1+,fr1
	fmov.s	@r1+,fr2
	fmov.s	@r1+,fr3
	fmov.s	@r1+,fr4
	fmov.s	@r1+,fr5
	fmov.s	@r1+,fr6
	fmov.s	@r1+,fr7
	fadd	fr15,fr0
	fadd	fr15,fr1
	fadd	fr15,fr2
	fadd	fr15,fr3
	fadd	fr15,fr4
	fadd	fr15,fr5
	fadd	fr15,fr6
	fadd	fr15,fr7
	fsub	fr12,fr0
	fsub	fr12,fr1
	fmov.s	fr7,@-r2
	fmov.s	fr6,@-r2
	fmov.s	fr5,@-r2
	fmov.s	fr4,@-r2
	fmov.s	fr3,@-r2
	fmov.s	fr2,@-r2
	fmov.s	fr1,@-r2
	fmov.s	fr0,@-r2
	add	#64,r6
	add	#1,r8
	cmp/gt	r10,r3
	bf	.Lnr_isect
	bra	.Lnr_next
	nop
.Lnr_isect:
	! mem[TOP+111].y = link
	mov.l	@(40,r4),r0
	mov.l	@(36,r4),r1
	mov.l	r0,@r1
	! f13w = prev.w + 0, f17w = cur.w; q = DIV (VF19.w - f13w) / (f17w - f13w)
	mov	r5,r1
	add	#-4,r1
	fmov.s	@r1,fr0
	fadd	fr15,fr0
	mov	#60,r0
	fmov.s	@(r0,r5),fr2
	fmov	fr14,fr4
	fsub	fr0,fr4
	fmov	fr2,fr5
	fsub	fr0,fr5
	fmov	fr5,fr3
	fabs	fr3
	fcmp/gt	fr3,fr11
	bf	3f
	flds	fr4,fpul
	sts	fpul,r0
	flds	fr5,fpul
	sts	fpul,r1
	xor	r1,r0
	shll	r0
	mov.l	.Lnr_maxf2,r0
	rotcr	r0
	lds	r0,fpul
	bra	4f
	fsts	fpul,fr10
3:	fmov	fr4,fr10
	fdiv	fr5,fr10
4:	! ST: (((cur.st * f17w) - p) * q + p) * VF19.z, p = (prev.st + 0) * f13w; z = 1.0 * VF19.z; w = VF28.w
	mov	r5,r1
	add	#-64,r1
	fmov.s	@r1+,fr4
	fmov.s	@r1,fr5
	fadd	fr15,fr4
	fadd	fr15,fr5
	fmul	fr0,fr4
	fmul	fr0,fr5
	mov	r5,r1
	fmov.s	@r1+,fr6
	fmov.s	@r1,fr7
	fmul	fr2,fr6
	fmul	fr2,fr7
	fsub	fr4,fr6
	fsub	fr5,fr7
	fmul	fr10,fr6
	fmul	fr10,fr7
	fadd	fr4,fr6
	fadd	fr5,fr7
	fmul	fr13,fr6
	fmul	fr13,fr7
	mov	r6,r1
	add	#16,r1
	mov.l	r9,@-r1
	fmov.s	fr13,@-r1
	fmov.s	fr7,@-r1
	fmov.s	fr6,@-r1
	! RGBA: (cur - p) * q + p, p = prev + 0; its w lane is VF28.w from here
	mov	r5,r1
	add	#-48,r1
	mov	r5,r2
	add	#16,r2
	fmov.s	@r1+,fr4
	fmov.s	@r1+,fr5
	fmov.s	@r1+,fr6
	fmov.s	@r1,fr7
	fmov.s	@r2+,fr0
	fmov.s	@r2+,fr1
	fmov.s	@r2+,fr2
	fmov.s	@r2,fr3
	fadd	fr15,fr4
	fadd	fr15,fr5
	fadd	fr15,fr6
	fadd	fr15,fr7
	fsub	fr4,fr0
	fsub	fr5,fr1
	fsub	fr6,fr2
	fsub	fr7,fr3
	fmul	fr10,fr0
	fmul	fr10,fr1
	fmul	fr10,fr2
	fmul	fr10,fr3
	fadd	fr4,fr0
	fadd	fr5,fr1
	fadd	fr6,fr2
	fadd	fr7,fr3
	mov	r6,r1
	add	#32,r1
	fmov.s	fr3,@-r1
	fmov.s	fr2,@-r1
	fmov.s	fr1,@-r1
	fmov.s	fr0,@-r1
	flds	fr3,fpul
	sts	fpul,r9
	! XYZF: x y = (((cur.xy - p) * q + p) * VF19.z + mem[731].xy) - 2048, p = prev clip.xy + 0; z w = mem[220].zw
	mov	r5,r1
	add	#-16,r1
	fmov.s	@r1+,fr4
	fmov.s	@r1,fr5
	fadd	fr15,fr4
	fadd	fr15,fr5
	mov	#48,r0
	fmov.s	@(r0,r5),fr0
	mov	#52,r0
	fmov.s	@(r0,r5),fr1
	fsub	fr4,fr0
	fsub	fr5,fr1
	fmul	fr10,fr0
	fmul	fr10,fr1
	fadd	fr4,fr0
	fadd	fr5,fr1
	fmul	fr13,fr0
	fmul	fr13,fr1
	mov.l	@(20,r4),r1
	mov.l	@(8,r1),r2
	mov.l	@(12,r1),r3
	mov.l	@(24,r4),r1
	fmov.s	@r1+,fr4
	fmov.s	@r1,fr5
	fadd	fr4,fr0
	fadd	fr5,fr1
	fsub	fr12,fr0
	fsub	fr12,fr1
	mov	r6,r1
	add	#48,r1
	mov.l	r3,@-r1
	mov.l	r2,@-r1
	fmov.s	fr1,@-r1
	fmov.s	fr0,@-r1
	add	#64,r6
	add	#1,r8
.Lnr_next:
	dt	r7
	bt	5f
	bra	.Lnr_edge
	add	#64,r5
5:	flds	fr10,fpul
	sts	fpul,r0
	mov.l	r0,@(28,r4)
	mov.l	r8,@(32,r4)
	mov	#0,r0
	fmov.s	@r15+,fr15
	fmov.s	@r15+,fr14
	fmov.s	@r15+,fr13
	fmov.s	@r15+,fr12
	mov.l	@r15+,r10
	mov.l	@r15+,r9
	rts
	mov.l	@r15+,r8
	.align 2
.Lnr_fmin:	.long	0x00800000
.Lnr_2048:	.long	0x45000000
.Lnr_le0:	.long	0x007FFFFF
.Lnr_maxf2:	.long	0xFEFFFFFE
! ---- library path, clip setup (lib_clip, micro 1208-1340 after the register save): VF19.w = mem[506].w, Q = DIV
! 1 / VF19.w, VF19.z = 0 + Q, the near-plane Z mem[220].z = mem[730].z * VF19.z + mem[731].z, mem[TOP+111].x = 0 /
! .w = vi13, polygon buffer A (TOP+384: count 3; per vertex ST, RGBA ITOF0, XYZF ITOF4 (w lane & 0x3FFF; x, y - 2048
! unless vi13 has the near bit 16), clip; vertex 0 again).  The caller runs the C setup when the triangle's 9 packet
! qwords cover mem[220] (the program reads them before and after its write).
! void vu1n_clipsetup(vu1n_cs_t *a): 0 g (&packet vertex t), 4 cq (&clip array t), 8 m, 12 &mem[TOP+384],
! 16 &mem[TOP+111], 20 vi13; out: 24 Q, 28 VF19.z, 32 VF19.w.
! r2 vi13, r3 clip array, r4 0x3FFF, r5 packet, r6 buffer qword end; fr12 0.0625, fr13 2048.0; qword copies through
! fr4-7 (FMOV.S moves bits unchanged).
.macro CSV
	fmov.s	@r5+,fr4
	fmov.s	@r5+,fr5
	fmov.s	@r5+,fr6
	fmov.s	@r5+,fr7
	fmov.s	fr7,@-r6
	fmov.s	fr6,@-r6
	fmov.s	fr5,@-r6
	fmov.s	fr4,@-r6
	add	#32,r6
	fmov.s	@r5+,fr0
	flds	fr0,fpul
	float	fpul,fr0
	fmov.s	@r5+,fr1
	flds	fr1,fpul
	float	fpul,fr1
	fmov.s	@r5+,fr2
	flds	fr2,fpul
	float	fpul,fr2
	fmov.s	@r5+,fr3
	flds	fr3,fpul
	float	fpul,fr3
	fmov.s	fr3,@-r6
	fmov.s	fr2,@-r6
	fmov.s	fr1,@-r6
	fmov.s	fr0,@-r6
	add	#32,r6
	fmov.s	@r5+,fr0
	flds	fr0,fpul
	float	fpul,fr0
	fmul	fr12,fr0
	fmov.s	@r5+,fr1
	flds	fr1,fpul
	float	fpul,fr1
	fmul	fr12,fr1
	fmov.s	@r5+,fr2
	flds	fr2,fpul
	float	fpul,fr2
	fmul	fr12,fr2
	mov.l	@r5+,r0
	and	r4,r0
	lds	r0,fpul
	float	fpul,fr3
	fmul	fr12,fr3
	mov	r2,r0
	tst	#16,r0
	bf	1f
	fsub	fr13,fr0
	fsub	fr13,fr1
1:	fmov.s	fr3,@-r6
	fmov.s	fr2,@-r6
	fmov.s	fr1,@-r6
	fmov.s	fr0,@-r6
	add	#32,r6
	fmov.s	@r3+,fr4
	fmov.s	@r3+,fr3
	fmov.s	@r3+,fr6
	fmov.s	@r3+,fr7
	fmov.s	fr7,@-r6
	fmov.s	fr6,@-r6
	fmov.s	fr3,@-r6
	fmov.s	fr4,@-r6
	add	#32,r6
.endm
	.text
	.align 5
	.global _vu1n_clipsetup
_vu1n_clipsetup:
	fmov.s	fr12,@-r15
	fmov.s	fr13,@-r15
	mov.l	@(8,r4),r7
	mov.l	.Lcs_o506,r0
	fmov.s	@(r0,r7),fr8
	! Q = DIV 1 / VF19.w (|VF19.w| < FMIN: MAXF with its sign)
	fmov	fr8,fr3
	fabs	fr3
	mova	.Lcs_fmin,r0
	fmov.s	@r0+,fr2
	fmov.s	@r0+,fr12
	fmov.s	@r0,fr13
	fcmp/gt	fr3,fr2
	bf	1f
	flds	fr8,fpul
	sts	fpul,r0
	shll	r0
	mov.l	.Lcs_maxf2,r0
	rotcr	r0
	lds	r0,fpul
	bra	2f
	fsts	fpul,fr9
1:	fldi1	fr9
	fdiv	fr8,fr9
2:	fldi0	fr10
	fadd	fr9,fr10
	mov	r4,r1
	add	#36,r1
	fmov.s	fr8,@-r1
	fmov.s	fr10,@-r1
	fmov.s	fr9,@-r1
	! mem[220].z = mem[730].z * VF19.z + mem[731].z
	mov.l	.Lcs_o730z,r0
	fmov.s	@(r0,r7),fr0
	fmul	fr10,fr0
	add	#16,r0
	fmov.s	@(r0,r7),fr1
	fadd	fr1,fr0
	mov.l	.Lcs_o220z,r0
	fmov.s	fr0,@(r0,r7)
	! mem[TOP+111].x = 0, .w = vi13, mem[TOP+384].x = 3
	mov.l	@(16,r4),r1
	mov	#0,r0
	mov.l	r0,@r1
	mov.l	@(20,r4),r2
	mov.l	r2,@(12,r1)
	mov.l	@(12,r4),r6
	mov	#3,r0
	mov.l	r0,@r6
	mov.l	@r4,r5
	mov.l	@(4,r4),r3
	mov.l	.Lcs_3fff,r4
	add	#32,r6
	CSV
	CSV
	CSV
	! vertex 0 again: buffer qwords 1-4 to 13-16
	mov	r6,r1
	add	#-112,r1
	add	#-96,r1
  .irp j, 0, 1, 2, 3
	fmov.s	@r1+,fr4
	fmov.s	@r1+,fr5
	fmov.s	@r1+,fr6
	fmov.s	@r1+,fr7
	fmov.s	fr7,@-r6
	fmov.s	fr6,@-r6
	fmov.s	fr5,@-r6
	fmov.s	fr4,@-r6
	add	#32,r6
  .endr
	fmov.s	@r15+,fr13
	rts
	fmov.s	@r15+,fr12
	.align 2
.Lcs_o506:	.long	8108
.Lcs_o730z:	.long	11688
.Lcs_o220z:	.long	3528
.Lcs_3fff:	.long	0x3FFF
.Lcs_fmin:	.long	0x00800000
.Lcs_0625:	.long	0x3D800000
.Lcs_2048:	.long	0x45000000
.Lcs_maxf2:	.long	0xFEFFFFFE
! ---- library path, polygon out (lib_clip, micro 1590): per vertex of the clipped polygon ST as is, RGBA FTOI0,
! XYZF (x, y + 2048) FTOI4, both saturating as vu_ftoi (FTOI0 of x: x itself; x * 1.0 differs only for a denormal,
! whose FTOI is 0 either way).  void vu1n_polyout(const float *src, uint32_t *dst, uint32_t k): src the polygon buffer's
! first vertex (4 qwords / vertex), dst the piece buffer (3 qwords / vertex), k >= 1 vertices.
! fr8 2^31, fr9 -2^31, fr10 16.0, fr11 2048.0; r7 store cursor.
.macro POFT f, d
	fcmp/gt	\f,fr8
	bf	1f
	fcmp/gt	fr9,\f
	bf	2f
	ftrc	\f,fpul
	bra	3f
	sts	fpul,\d
1:	mov	#-1,\d
	bra	3f
	shlr	\d
2:	mov	#1,\d
	rotr	\d
3:
.endm
	.text
	.align 5
	.global _vu1n_polyout
_vu1n_polyout:
	mova	.Lpo_c,r0
	fmov.s	@r0+,fr8
	fmov.s	@r0+,fr9
	fmov.s	@r0+,fr10
	fmov.s	@r0,fr11
.Lpo_v:
	fmov.s	@r4+,fr0
	fmov.s	@r4+,fr1
	fmov.s	@r4+,fr2
	fmov.s	@r4+,fr3
	mov	r5,r7
	add	#16,r7
	fmov.s	fr3,@-r7
	fmov.s	fr2,@-r7
	fmov.s	fr1,@-r7
	fmov.s	fr0,@-r7
	fmov.s	@r4+,fr0
	fmov.s	@r4+,fr1
	fmov.s	@r4+,fr2
	fmov.s	@r4+,fr3
	POFT	fr0, r0
	POFT	fr1, r1
	POFT	fr2, r2
	POFT	fr3, r3
	add	#32,r7
	mov.l	r3,@-r7
	mov.l	r2,@-r7
	mov.l	r1,@-r7
	mov.l	r0,@-r7
	fmov.s	@r4+,fr0
	fmov.s	@r4+,fr1
	fmov.s	@r4+,fr2
	fmov.s	@r4+,fr3
	fadd	fr11,fr0
	fadd	fr11,fr1
	fmul	fr10,fr0
	fmul	fr10,fr1
	fmul	fr10,fr2
	fmul	fr10,fr3
	POFT	fr0, r0
	POFT	fr1, r1
	POFT	fr2, r2
	POFT	fr3, r3
	add	#32,r7
	mov.l	r3,@-r7
	mov.l	r2,@-r7
	mov.l	r1,@-r7
	mov.l	r0,@-r7
	add	#16,r4
	dt	r6
	bt	9f
	bra	.Lpo_v
	add	#48,r5
9:	rts
	nop
	.align 2
.Lpo_c:	.long	0x4F000000, 0xCF000000, 0x41800000, 0x45000000
