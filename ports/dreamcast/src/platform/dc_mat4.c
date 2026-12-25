/* Matrix4_Multiply (dst, a, b) = func_005184C0, VU0 macro code (src/gameplay/Matrix4_Multiply_005184C0.cpp), in SH-4
 * assembly: 200-350 products an update (model draw preparation, node transforms, collision volumes).
 * Row j of dst = a's row 0 * b[j].x + row 1 * b[j].y + row 2 * b[j].z + row 3 * b[j].w: every product rounded, then added in that
 * order (no FTRV or FMAC, whose results differ). lqc2 / sqc2: addresses rounded down to 16 bytes. All inputs are read before
 * dst is written: dst may overlap a and b. Returns 0.
 * The original also leaves its inputs, ACC and the result in the VU0 register file (vf1-vf8, vf10-vf13). Only vf10 (row 0 of the
 * result) is kept: no game function reads another of them before it writes it (tools/vu0_live.py: func_005364D0 reads vf10; the
 * Havok solver 0x5AA000-0x5B6000 moves lanes it has not set out of whole registers and uses the lanes it has set).
 * Callers use both names (syms.ld aliases func_005184C0 to it, so both are wrapped); only the first has a size: tools/prof/order_text.py
 * must take the name of the section.
 * FMOV.D moves bits only; FPSCR.SZ is set inside and clear again at return, PR and SZ are 0 on entry (all game code).
 * tests/mem/mat4_eq.c (SH-4) against the C form in tests/asm_c/mat4_ref.c, which th-gamefast (m4) compares with the
 * translated original. */
#include <stdint.h>
extern float dc_vu0_vf[32][4];
uint32_t __wrap_Matrix4_Multiply(uint32_t d, uint32_t a, uint32_t b);
/* dst over b, or over a part of a: the product of copies (the stack is less than 16-byte aligned) */
__attribute__((used, noinline)) uint32_t dc_mat4_near(uint32_t d, uint32_t a, uint32_t b) {
    uint32_t room[36], *const t = (uint32_t *)(((uintptr_t)room + 15) & ~(uintptr_t)15);
    typedef uint32_t __attribute__((may_alias)) w32;
    for (int k = 0; k < 16; k++) { t[k] = ((const w32 *)(uintptr_t)a)[k]; t[16 + k] = ((const w32 *)(uintptr_t)b)[k]; }
    __asm__ __volatile__("" : : "r"(t) : "memory");
    return __wrap_Matrix4_Multiply(d, (uint32_t)(uintptr_t)t, (uint32_t)(uintptr_t)(t + 16));
}
/* M4ROW: two columns of one row. a's two columns: fr0/1, fr2/3, fr4/5, fr6/7. b's row: x y in (x y), z w in fr14/15; (s t) (u v)
 * scratch. The result is left in (x y); the row before's, in (u v), is stored here, three cycles in, when it is ready. (s t) gets
 * the next row's x y, fr14/15 its z w: the next row is M4ROW s t u v x y. SZ is 1: every FMOV moves a pair. 15 cycles. */
__asm__(
"	.macro	M4ROW x y s t u v first second last\n"
"	fmov	dr\\x,dr\\s\n"
"	fmul	fr0,fr\\x\n"
"	fmul	fr1,fr\\s\n"
"	.if	\\first == 0\n"
"	fmov	dr\\u,@r4\n"
"	.endif\n"
"	fmul	fr2,fr\\t\n"
"	.if	\\second\n"
"	fmov	dr\\u,@r7\n"
"	.endif\n"
"	fmul	fr3,fr\\y\n"
"	fmov	dr14,dr\\u\n"
"	fmul	fr4,fr14\n"
"	.if	\\first == 0\n"
"	add	#16,r4\n"
"	.endif\n"
"	fadd	fr\\t,fr\\x\n"
"	fadd	fr\\s,fr\\y\n"
"	.if	\\last == 0\n"
"	fmov	@r6+,dr\\s\n"
"	.endif\n"
"	fmul	fr5,fr\\u\n"
"	fadd	fr14,fr\\x\n"
"	fmul	fr6,fr15\n"
"	fadd	fr\\u,fr\\y\n"
"	fmul	fr7,fr\\v\n"
"	fadd	fr15,fr\\x\n"
"	.if	\\last == 0\n"
"	fmov	@r6+,dr14\n"
"	.endif\n"
"	fadd	fr\\v,fr\\y\n"
"	.endm\n"
"	.section .text.__wrap_Matrix4_Multiply,\"ax\",@progbits\n"
"	.align 5\n"
"	.global ___wrap_Matrix4_Multiply\n"
"	.type ___wrap_Matrix4_Multiply,@function\n"
"	.global ___wrap_func_005184C0\n"
"	.type ___wrap_func_005184C0,@function\n"
"___wrap_Matrix4_Multiply:\n"
"___wrap_func_005184C0:\n"
"	mov	#-16,r3\n"
"	and	r3,r4\n"
"	and	r3,r6\n"
"	mov	r4,r0\n"
"	and	r3,r5\n"
"	sub	r6,r0\n"
"	mov	#126,r1\n"
"	add	#63,r0\n"
"	cmp/hi	r1,r0\n"              /* dst apart from b? */
"	mov	r4,r0\n"
"	bf.s	8f\n"
"	sub	r5,r0\n"
"	tst	r0,r0\n"
"	bt.s	0f\n"                 /* dst = a: a column is read before it is written */
"	add	#63,r0\n"
"	cmp/hi	r1,r0\n"
"	bf	8f\n"
"0:	mov.l	2f,r7\n"
"	fmov	fr12,@-r15\n"
"	mov	#2,r0\n"
"	fmov	fr13,@-r15\n"
"	fmov	fr14,@-r15\n"
"	fmov	fr15,@-r15\n"
"	fschg\n"
"1:	fmov	@r5,dr0\n"
"	add	#16,r5\n"
"	fmov	@r5,dr2\n"
"	add	#16,r5\n"
"	fmov	@r5,dr4\n"
"	add	#16,r5\n"
"	fmov	@r5,dr6\n"
"	add	#-40,r5\n"
"	fmov	@r6+,dr8\n"
"	dt	r0\n"
"	fmov	@r6+,dr14\n"
"	M4ROW 8 9 10 11 12 13 1 0 0\n"
"	M4ROW 10 11 12 13 8 9 0 1 0\n"
"	M4ROW 12 13 8 9 10 11 0 0 0\n"
"	M4ROW 8 9 10 11 12 13 0 0 1\n"
"	add	#-64,r6\n"
"	add	#8,r7\n"
"	fmov	dr8,@r4\n"
"	bf.s	1b\n"
"	add	#-40,r4\n"
"	fschg\n"
"	fmov	@r15+,fr15\n"
"	fmov	@r15+,fr14\n"
"	fmov	@r15+,fr13\n"
"	rts\n"
"	fmov	@r15+,fr12\n"
"8:	mov.l	3f,r1\n"
"	jmp	@r1\n"
"	nop\n"
"	.align 2\n"
"2:	.long	_dc_vu0_vf+160\n"
"3:	.long	_dc_mat4_near\n"
"	.size ___wrap_Matrix4_Multiply,.-___wrap_Matrix4_Multiply\n"
"	.purgem M4ROW\n"
"	.previous\n");
