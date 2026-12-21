! Stream-direct prelit pass (src/platform/dc_sd.c, docs/VU1.md "Stream-direct batches"): dc_vu1_native.c's pass 2
! (native_sh4.s VU1N_P2, prelit, direct) reading the batch's three VIF streams in place: per vertex clip = MVP *
! (pos, 1), Q, ST, screen, fog, backface (ADC), XYZF2, the RGBA bytes zero-extended (V4-8 USN).  The same float
! operations in the same order (RZ set by the caller), so the packet equals the C pass (sdcmp / the SH-4 asm-vs-C
! check) and the kernel's.  iv 0: no guard-band test, the caller checked every w first.  iv 1: the w test of
! sd_prelit's w pass is part of the pass (below).
! void dc_sd_p2_<v>(dc_sd_p2_t *a): a = { 0 K, 4 pos (V3-32, 12 B / vertex), 8 uv (PI: V2-16 signed, 4 B, ITOF12;
!   P: V2-32, 8 B), 12 out (GIF vertex 0, 48 B / vertex), 16 n, 20 col (V4-8, 4 B), 24 -, 28 -, 32 h[8] (a0 a1 a2 b0
!   b1 b2 cs q, in and out) }; K: dc_vu1_native.c's K2 layout (native_sh4.s header), 8-byte aligned.
! iv 1 (uint32_t dc_sd_p2_<v>v): out is the compact packet (dc_vu1.h "Compact packet": 32 B / vertex T Q S Z X Y
!   RGBA F, the colour word as read: V4-8 USN).  Returns 1 when every vertex has K[33] < w and w < K[34] with
!   w = clip.w * K[28] (sd_prelit's w pass: the same product of the same clip.w, the same two compares), else 0; h[]
!   is then not to be used.  Vertex 0 outside: returns before anything is stored (out and h[] untouched); a later
!   vertex outside: the whole pass runs (out is scratch for the caller).  The flag is ANDed per vertex in X(k) without
!   a branch (r11; b2's bits go through a stack slot instead).
! ---- Prelit pass, software-pipelined (SD_P2V: dc_sd_p2_PIv / Pv, iv 1; dc_sd_p2_PI / P, iv 0; the operations per
! value with their operands as the unpipelined pass they replace, the packet and h[] equal), as native_sh4.s VU1N_P2S.
! Per iteration, one flycast block:
!   X(k)   (XF bank): pos of vertex k (through FPUL: the stream is 4-byte aligned), clip = MVP * (pos, 1), FDIV;
!          lag 1: the colour of vertex k - 1 into its record (out, after the add): iv 1 the word, iv 0 the four bytes
!          zero-extended (RGBAQ) and the ST quad's lane 3 (0), beside the transform's FE instructions;
!   F(k-1) (FR bank): vertex k - 1 from its clip / Q: ST, screen, fog, FTOI4, backface (FPSCR.SZ = 1 in the whole
!          loop); iv 1: the record as T Q / S Z / X Y pairs; iv 0 (48 B GIF vertex): S T and X Y as pairs, Q, Z and
!          F | ADC through integer registers; fog word clamped to [0, 4080] in integers (= the float clamp to
!          [0, 255] before FTOI4: x 16 is exact, FTRC saturates, NaN -> 0 both ways);
!   T(k):  clip and Q of vertex k into the FR bank, then the guard |w| < FMIN (it replaces Q: the division is
!          unconditional, FPSCR enables are 0).
! Alignment contract: K and out 8-byte aligned (FMOV pairs: K + 0, 8, 16 .. 168; iv 1 out + 0, 8, 16 of each 32 B
!   record; iv 0 out + 0 and 32 of each 48 B vertex: VU memory, 16-byte aligned); pos / uv / col 4-byte aligned
!   (MOV.L / MOV.W only).
! Registers: XF bank: pos fr8 fr9 fr0, clip x y dr4, z w dr2, Q fr13.  FR bank: fr0-3 clip / screen, dr4 uv then S T
!   (iv 1: S and the Z word), the X Y words, backface terms; dr6 the constant pair; fr8 T (iv 1), fr9 Q (then backface
!   terms); fr10 cull sign, fr11 fog, dr12 b0 b1, dr14 a0 a1.  r1 mask, r2 scratch, r3 fog word, r4 col, r5 K, r6 pos,
!   r7 out (vertex k - 1 after X(k)), r8 count, r9 uv, r10 a2 bits, r11 b2 bits, r12 K cursor, r13 0x8000, r14 4080.
.macro SDPX uv16, lag, iv
	frchg
	fschg				! the 3 position words as single moves (SZ = 0 between the FSCHGs; the stream is 4-byte
	fmov.s	@r6+,fr8		! aligned): no integer register or FPUL on the way, the bits as LDS / FSTS moved them
	fmov.s	@r6+,fr9
	fmov.s	@r6+,fr0
	fschg
.if \iv
	add	#32,r7
.else
	add	#48,r7
.endif
	mov	r5,r12
	add	#16,r12
	fmov	@r12+,dr4
	fmul	fr8,fr4
	fmul	fr8,fr5
	fmov	@r12+,dr6
	fmul	fr9,fr6
	fmul	fr9,fr7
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
.if \lag * \iv
	mov.l	r0,@(24,r7)
.endif
.if \lag * (1 - \iv)
	! GIF layout: the colour bytes zero-extended (RGBAQ) and the ST quad's lane 3 (0) of vertex k - 1
	extu.b	r0,r2
	fadd	fr10,fr4
	mov.l	r2,@(16,r7)
	fadd	fr11,fr5
	fmov	@r12+,dr10
	fmul	fr9,fr14
	shlr8	r0
	fmul	fr9,fr15
	extu.b	r0,r2
	fadd	fr12,fr4
	mov.l	r2,@(20,r7)
	fadd	fr13,fr5
	fldi1	fr13
	fmul	fr0,fr6
	shlr8	r0
	fmul	fr0,fr7
	extu.b	r0,r2
	fadd	fr14,fr2
	mov.l	r2,@(24,r7)
	fadd	fr15,fr3
	shlr8	r0
	fadd	fr6,fr2
	mov.l	r0,@(28,r7)
	fadd	fr7,fr3
	mov	#0,r2
	fadd	fr10,fr2
	mov.l	r2,@(12,r7)
	fadd	fr11,fr3
.else
	fadd	fr10,fr4
	fadd	fr11,fr5
	fmov	@r12+,dr10
	fmul	fr9,fr14
.if \iv
	mov	#48,r0
.endif
	fmul	fr9,fr15
.if \iv
	fmov	@(r0,r12),dr8		! fr9 = K[33] (r12 = K + 80)
.endif
	fadd	fr12,fr4
.if \iv
	mov	#32,r0
.endif
	fadd	fr13,fr5
	fldi1	fr13
	fmul	fr0,fr6
	fmul	fr0,fr7
.if \iv
	fmov	@(r0,r12),dr0		! fr0 = K[28]
.endif
	fadd	fr14,fr2
.if \iv
	mov	#56,r0
.endif
	fadd	fr15,fr3
.if \iv
	fmov	@(r0,r12),dr14		! fr14 = K[34]
.endif
	fadd	fr6,fr2
	fadd	fr7,fr3
	fadd	fr10,fr2
	fadd	fr11,fr3
.endif
	fdiv	fr3,fr13
.if \iv
	! r11 &= (K[33] < w) & (w < K[34]), w = clip.w * K[28]
	fmul	fr3,fr0
	fcmp/gt	fr9,fr0
	movt	r0
	fcmp/gt	fr0,fr14
	and	r0,r11
	movt	r0
	and	r0,r11
.endif
	frchg
.endm
.macro SDPF uv16, xfer, iv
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
.if \iv
	mov.l	r10,@(4,r15)
.else
	mov	r10,r11
.endif
	fmul	fr6,fr5
.else
	mov.l	@r9+,r0
	mov.l	@r9+,r2
	lds	r0,fpul
	fsts	fpul,fr4
	lds	r2,fpul
	fsts	fpul,fr5
.if 1 - \iv
	mov	r10,r11
.endif
.endif
	fmov	@r12+,dr6
	fmul	fr6,fr4
.if \iv * (1 - \uv16)
	mov.l	r10,@(4,r15)
.endif
	fadd	fr7,fr4
	fmov	@r12+,dr6
	fmul	fr6,fr5
	fneg	fr10
	fadd	fr7,fr5
	fmov	@r12+,dr6
	fmul	fr9,fr4
	fmul	fr9,fr5
	fmul	fr6,fr0
.if \iv
	flds	fr5,fpul
	fmul	fr9,fr0
	fsts	fpul,fr8
.else
	fmov	dr4,@r7
	fmul	fr9,fr0
	flds	fr9,fpul
.endif
	fadd	fr7,fr0
	fmov	@r12+,dr6
	fmul	fr6,fr1
.if \iv
	fmov	dr8,@r7
.else
	sts	fpul,r0
.endif
	fmul	fr9,fr1
	add	#24,r12
	fadd	fr7,fr1
	! ---- screen z; fog = K38 + K37 * Q (fr11)
	fmov	@r12+,dr6
	fmul	fr7,fr2
.if 1 - \iv
	mov.l	r0,@(8,r7)
.endif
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
.if \iv
	mov	#8,r0
.else
	mov	#32,r0
.endif
	fsts	fpul,fr5
	fmul	fr6,fr5
	sts	fpul,r10
	ftrc	fr11,fpul
	sts	fpul,r3
	ftrc	fr5,fpul
.if \iv
	fsts	fpul,fr5
	cmp/pz	r3
	fmov	dr4,@(r0,r7)
.else
	sts	fpul,r2
	cmp/pz	r3
	mov.l	r2,@(40,r7)
.endif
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
.if \iv
	mov	#16,r0
.endif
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
.if \iv
	mov.l	r3,@(28,r7)
.else
	mov.l	r3,@(44,r7)
.endif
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
.macro SD_P2V name, uv16, iv=1
	.text
	.align 5
	.global \name
\name:
	! (the saves, the frame's loads and the setup: one region, the ALU setup paired with the memory operations)
	! SCHED-BEGIN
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
.if \iv
	add	#-4,r15			! b2's bits (SDPF)
.endif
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
.if \iv
	add	#-64,r7
.else
	add	#-96,r7
.endif
	! SCHED-END
	fschg
	! SCHED-BEGIN
.if \iv
	mov	#1,r11
.endif
	SDPX	\uv16, 0, \iv
	SDPT
	! SCHED-END
.if \iv
	movt	r0
	cmp/hi	r0,r11			! w inside and not |w| < FMIN
	bt	.Lb0\@
	tst	r11,r11
	bf	.Lr0\@
	bra	.Lret\@		! vertex 0 outside: nothing stored yet
	fschg
.Lr0\@:
.else
	bf	.Lb0\@
.endif
	SDPRARE	.Lb0\@
.Lb0\@:
	dt	r8
	bf	.Ltop\@
	bra	.Llast\@
	nop
.Ltop\@:
	! SCHED-BEGIN
	SDPX	\uv16, 1, \iv
	SDPF	\uv16, 1, \iv
	! SCHED-END
	bt	.Lr1\@
.Lb1\@:
	dt	r8
	bt	.Llast\@
	bra	.Ltop\@
	nop
.Lr1\@:
	SDPRARE	.Lb1\@
.Llast\@:
	! SCHED-BEGIN
	mov	r5,r12
	add	#80,r12
.if \iv
	add	#32,r7
	mov.l	@r4+,r0
	mov.l	r0,@(24,r7)
.else
	add	#48,r7
	mov.l	@r4+,r0
	extu.b	r0,r2
	mov.l	r2,@(16,r7)
	shlr8	r0
	extu.b	r0,r2
	mov.l	r2,@(20,r7)
	shlr8	r0
	extu.b	r0,r2
	mov.l	r2,@(24,r7)
	shlr8	r0
	mov.l	r0,@(28,r7)
	mov	#0,r2
	mov.l	r2,@(12,r7)
.endif
	SDPF	\uv16, 0, \iv
	! SCHED-END
	fschg
.if \iv
	mov.l	@(4,r7),r0
.else
	mov.l	@(8,r7),r0
.endif
	mov.l	@r15,r1
	add	#64,r1
	mov.l	r0,@-r1
	fmov.s	fr10,@-r1
.if \iv
	mov.l	@(4,r15),r0
	mov.l	r0,@-r1
.else
	mov.l	r11,@-r1
.endif
	fmov.s	fr13,@-r1
	fmov.s	fr12,@-r1
	mov.l	r10,@-r1
	fmov.s	fr15,@-r1
	fmov.s	fr14,@-r1
.if \iv
.Lret\@:
	mov	r11,r0
	add	#8,r15
.else
	add	#4,r15
.endif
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
	SD_P2V _dc_sd_p2_PI, 1, 0
	SD_P2V _dc_sd_p2_P, 0, 0
! ---- Fused compact prelit pass (dc_sd.c sd_fast, docs/VU1.md "The fused prelit pass"): the compact records and the
! TA entries of the same packet in one call.  uint32_t dc_sd_pf_<v>(dc_sd_p2_t *a), a as dc_sd_p2_<v>v's with pad[0]
! = kc and pad[1] = d: kc a copy of the open batch's dc_vu1_ta_t words 0 .. 31 (32-byte aligned; the conversion
! constants read, the scan words qlo zlo qhi zhi npos amin written as vu1n_ta_ivf_s writes them into k), d the TA
! entries (32-byte aligned, room for n).  Returns 0 when dc_sd_p2_<v>v does (a vertex's w outside: nothing else to
! be used); else n when no vertex i >= 2 is ADC: the records and h[] as dc_sd_p2_<v>v's, entries 0 .. n - 1 and kc's
! scan words as vu1n_ta_ivf_s(kc, out, n, d) leaves them; else a value with bit 31 set (records and h[] as above,
! entries and scan words not to be used).  Now: those two calls (the reference kdiff_pf.c checks against).
.macro SD_PF name, p2
	.text
	.align 5
	.global \name
\name:
	sts.l	pr,@-r15
	mov.l	.Lp2\@,r0
	jsr	@r0
	mov.l	r4,@-r15
	tst	r0,r0
	bt/s	1f
	mov.l	@r15,r4
	mov.l	@(16,r4),r6
	mov.l	@(12,r4),r5
	mov.l	@(28,r4),r7
	mov.l	.Livf\@,r0
	jsr	@r0
	mov.l	@(24,r4),r4
1:	add	#4,r15
	lds.l	@r15+,pr
	rts
	nop
	.align 2
.Lp2\@:	.long	\p2
.Livf\@:	.long	_vu1n_ta_ivf_s
.endm
	SD_PF _dc_sd_pf_PIv, _dc_sd_p2_PIv
	SD_PF _dc_sd_pf_Pv, _dc_sd_p2_Pv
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
! dc_sd_ncf_PI0: for fogmask 0 (the entries' fog word is 0 whatever F is): no F word per vertex but the last (its
! entry's fog word (~F << 20) & fogmask = 0 as well).
! void dc_sd_ncf_<v>(dc_sd_ncf_t *a), a (dc_vu1_native2.c; 8-byte aligned, as KP and in: FMOV pairs) =
!   0 KP, 4 pos (out: the last F word), 8 uv, 12 d (TA entries, 32-byte aligned), 16 n,
!   20 col, 24 in, 28 MAXF, 32 2^-12, 36 FMIN, 40 fa, 44 fb, 48 ZMIN, 52 ub, 56 ua, 60 vb, 64 va, 68 ofx, 72 kx, 76 ofy,
!   80 ky, 84 16.0, 88 4080, 92 PVR_CMD_VERTEX, 96 0x80808080, 100 0x00FF00FF, 104 cm, 108 co, 112 fogmask,
!   116 zlo word, 120 zhi word, 124 Q X Y Z S T of the last vertex (out), 148 amin, 152 -, 156 -, 160 -,
!   164 g (the last vertex's three GIF qwords, out: NCFEND), 168 w27, 172 k (dc_vu1_ta_t: npos amin qlo zlo qhi zhi
!   out), 176 the four words written instead of k's extremes when npos = 0.  a + 4: the last F word (out, PI0 too);
!   a + 8 not written.
! Software-pipelined as native_sh4.s VU1N_P2S (every float operation and its operands per value as before; the
! entries, the input, the scan and the outputs are equal).  Per iteration, one flycast block up to the ZMIN branch:
!   X(k)   (XF bank, FPSCR.SZ = 1): pos / uv / colour of vertex k into the input (pos as single FMOV.S between two
!          FSCHGs: the streams are 4-byte aligned), its entry's command word (MOVCA.L: the line's first touch) and colour word,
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
	! SCHED-BEGIN
	! the 3 position words as single moves (FPSCR.SZ = 0 between the FSCHGs): loaded, and their copy into the input
	! stored down from in + 12; FMOV.S moves the bits as the integer path did (6 LS operations fewer)
	fschg
	fmov.s	@r6+,fr8
	add	#32,r7
	fmov.s	@r6+,fr9
	mov	r10,r1
	fmov.s	@r6+,fr0
	add	#12,r1
	fmov.s	fr0,@-r1
	fmov.s	fr9,@-r1
	fmov.s	fr8,@-r1
	fschg
	fmov	@r5+,dr4
	fmul	fr8,fr4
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
	cmp/hi	r0,r3
	subc	r2,r2
	sub	r3,r0
	and	r2,r0
	add	r0,r3
	mov.l	r3,@(60,r13)
	mov.l	@(8,r13),r2
	and	r1,r2
	fmul	fr0,fr6
	xor	r2,r1
	fmul	fr0,fr7
	add	r1,r1
	mov	r2,r3
	fadd	fr14,fr2
	mov	#-7,r0
	fadd	fr15,fr3
	shld	r0,r3
	fadd	fr6,fr2
	fadd	fr7,fr3
	add	r2,r2
	fadd	fr10,fr2
	sub	r3,r2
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
	fmov	dr2,dr0			! fr1 = w (a pair move: SZ = 1; XF fr0 / fr1 are free here, FPUL is not read after)
	fmov	@(r0,r4),dr6
	add	#-64,r5
	fabs	fr1
	add	#48,r10
	fcmp/gt	fr1,fr7
	lds	r3,fpul
	float	fpul,fr13
	lds	r11,fpul
	float	fpul,fr15
	movt	r11
	fmul	fr6,fr13
	fmul	fr6,fr15
	! SCHED-END
	frchg
.endm
.macro NCFF fog, fw=0
	fschg
	! SCHED-BEGIN
	mov	#84,r0
	fmov.s	@(r0,r4),fr12
	mov	r4,r3
	fmul	fr10,fr11
	add	#40,r3
	fmul	fr10,fr13
	! the F word (a + 4) and the entry's fog word; fog 0 (fogmask 0: the word is 0): neither, the caller has the last F
.if \fog
	fmov.s	@r3+,fr8
	fmov.s	@r3+,fr9
	fmul	fr10,fr9
	fadd	fr8,fr9
	fmul	fr12,fr9
	ftrc	fr9,fpul
	sts	fpul,r2
	cmp/pz	r2
	subc	r1,r1
	and	r1,r2
	mov.l	@r13,r1
	cmp/gt	r1,r2
	subc	r0,r0
	xor	r2,r1
	and	r0,r1
	xor	r1,r2
.if \fw
	mov.l	r2,@(4,r4)
.endif
	not	r2,r2
	mov	#20,r0
	shld	r0,r2
	mov.l	@(24,r13),r0
	and	r0,r2
.else
	add	#8,r3
	mov	#0,r2
.endif
	fmul	fr10,fr0
	fmul	fr10,fr1
	fmul	fr10,fr2
.if \fw
	fmov	fr0,fr3			! (the last vertex's X and Y kept for .Llast; fr0 a temporary after the copy)
.endif
	fmul	fr12,fr0
	ftrc	fr0,fpul
	float	fpul,fr4
.if \fw
	fmov	fr1,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
.else
	fmul	fr12,fr1		! (in the loop fr1 and fr3 are dead here: the rare / scan stubs use fr2, NCFT loads them)
	ftrc	fr1,fpul
.endif
	float	fpul,fr5
	fmov.s	@r3+,fr7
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
	fmov.s	@r3+,fr0
	fmac	fr0,fr9,fr6
	fmov.s	@r3+,fr9
	fsub	fr9,fr4
	fmov.s	@r3+,fr9
	fmul	fr9,fr4
	fmov.s	@r3+,fr9
	fsub	fr9,fr5
	fmov.s	@r3+,fr9
	fmul	fr9,fr5
	mov	r7,r1
	mov.l	r2,@-r1
	add	#-4,r1
	fcmp/gt	fr7,fr10
	fmov.s	fr6,@-r1
	fmov.s	fr8,@-r1
	fmov.s	fr10,@-r1
	fmov.s	fr5,@-r1
	fmov.s	fr4,@-r1
	! SCHED-END
.endm
! the scan of the vertex in fr10 (Q) / fr2 (Z); stubs: NCFSCANX.  Entered with Q > 0 (the loop: Q > ZMIN; the rare
! path tests it and comes in at .Lfcnt): counted, then a branch per compare for a new extreme: qlo > Q, Q > qhi (the
! first: qhi = 0 < Q); .Lfupd sorts it as before (first / smaller / larger).  (Two branches: no memory operation in
! either flycast block, 3 cycles against 5 for MOVT / OR / TST and one.)
.macro NCFSCAN t
.Lfcnt\t:
	add	#1,r12
	fcmp/gt	fr10,fr14
	bt	.Lfupd\t
	fcmp/gt	fr15,fr10
	bt	.Lfupd\t
.Lfscan\t:
.endm
! Q not > ZMIN (or NaN), after the entry's stores: rq = 0 if !(Q * Q > 0), else FSRRA(Q * Q) with the sign of Q;
! u v as the loop; z = 0 + ZMIN; the entry's z u v rewritten; then the scan's Q > 0 test (.Lfcnt: counted and scanned).
! Then the stubs of the scan (.Lfupd): the first Q > 0 / a smaller / a larger one: the extreme and its Z word
! FTRC(Z * 16)
.macro NCFSCANX t
	NCFRARE	\t
	NCFUPD	\t
.endm
.macro NCFRARE t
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
	fmov.s	fr9,@-r1
	fldi0	fr8
	fcmp/gt	fr8,fr10
	bt	.Lfcnt\t
	bra	.Lfscan\t
	nop
.endm
.macro NCFUPD t
.Lfupd\t:
	fldi0	fr8
	fcmp/gt	fr8,fr15
	bf	.Lffirst\t
	fcmp/gt	fr10,fr14
	bf	.Lfsethi\t
	fmov	fr10,fr14
	fmov	fr2,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	sts	fpul,r1
	bra	.Lfscan\t
	mov.l	r1,@(28,r13)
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
.Lfsethi\t:
	fmov	fr10,fr15
	fmov	fr2,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	sts	fpul,r1
	bra	.Lfscan\t
	mov.l	r1,@(32,r13)
.endm
! the batch's outputs for the caller (FPSCR.SZ = 0, the FR bank; r13 = a + 88, r10 = the input past the last vertex,
! fr12 = 16): the last vertex's GIF words at g (a + 164): S T Q w27 (a + 168) | its colour qword copied from the
! input (the four bytes) | FTOI4 of X Y Z, the F word (a + 4); then k (a + 172): npos (96), amin (120) and the
! extremes qlo zlo qhi zhi (80; the Z words as gs_pvr's: ((w >> 4) & 0xFFFFFF) >> 1, times 2) -- to a + 176's
! words instead when npos = 0 (k's kept).  r0-r3 r5 r6 r8 fr8: free.
.macro NCFEND
	! SCHED-BEGIN
	mov	r13,r8
	add	#76,r8
	mov.l	@r8,r5
	mov.l	@(4,r8),r0
	mov	r5,r1
	add	#12,r1
	mov.l	r0,@r1
	fmov.s	fr10,@-r1
	fmov.s	fr13,@-r1
	fmov.s	fr11,@-r1
	mov	r10,r2
	add	#-32,r2
	mov.l	@r2+,r0
	mov.l	r0,@(16,r5)
	mov.l	@r2+,r0
	mov.l	r0,@(20,r5)
	mov.l	@r2+,r0
	mov.l	r0,@(24,r5)
	mov.l	@r2,r0
	mov.l	r0,@(28,r5)
	fmov	fr3,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	sts	fpul,r0
	mov.l	r0,@(32,r5)
	fmov	fr1,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	sts	fpul,r0
	mov.l	r0,@(36,r5)
	fmov	fr2,fr8
	fmul	fr12,fr8
	ftrc	fr8,fpul
	sts	fpul,r0
	mov.l	r0,@(40,r5)
	mov.l	@(4,r4),r0
	mov.l	r0,@(44,r5)
	mov.l	@(8,r8),r6
	mov.l	@(60,r13),r1
	mov	#120,r0
	mov.l	r1,@(r0,r6)
	mov	#96,r0
	mov.l	r12,@(r0,r6)
	mov.l	@(12,r8),r3
	add	#80,r6
	tst	r12,r12
	movt	r0
	add	#-1,r0
	xor	r3,r6
	and	r0,r6
	xor	r3,r6
	add	#16,r6
	mov.l	@(32,r13),r0
	shll2	r0
	shll2	r0
	shlr8	r0
	shlr	r0
	lds	r0,fpul
	float	fpul,fr8
	fadd	fr8,fr8
	fmov.s	fr8,@-r6
	fmov.s	fr15,@-r6
	mov.l	@(28,r13),r0
	shll2	r0
	shll2	r0
	shlr8	r0
	shlr	r0
	lds	r0,fpul
	float	fpul,fr8
	fadd	fr8,fr8
	fmov.s	fr8,@-r6
	fmov.s	fr14,@-r6
	! SCHED-END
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
.macro SD_NCF name, uv16, fog=1
	.text
	.align 5
	.global \name
\name:
	! (the saves, the frame's loads and the setup: one region, the ALU setup paired with the memory operations)
	! SCHED-BEGIN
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
	! SCHED-END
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
	NCFF	\fog
	bf	.Lfrare_a\name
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
	NCFRARE	_b\name
.Llast\@:
	add	#32,r7
	NCFF	1, 1
	bf	.Lfrare_b\name
	NCFSCAN	_b\name
	mov	r13,r1
	add	#60,r1
	fmov.s	fr13,@-r1
	fmov.s	fr11,@-r1
	fmov.s	fr2,@-r1
	fmov.s	fr1,@-r1
	fmov.s	fr3,@-r1
	fmov.s	fr10,@-r1
	NCFEND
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
	NCFUPD	_b\name
.endm
	SD_NCF _dc_sd_ncf_PI, 1
	SD_NCF _dc_sd_ncf_PI0, 1, 0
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
