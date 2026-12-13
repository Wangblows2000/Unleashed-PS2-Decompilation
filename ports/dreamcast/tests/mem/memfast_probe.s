! memfast_probe(fn r4, const uint32_t *in r5, uint32_t *out r6) for tests/mem/memfast_eq.c:
!   in:  [0] dst [1] src or c [2] n [3] FPSCR for the call [4..19] fr0-15 [20..35] xf0-15 (loaded before the call)
!   out: [0] FPSCR after the call [1] return value [2..17] fr0-15 [18..33] xf0-15 (read after the call, FPSCR = 0)
! Shows which path a call took (the SH4ZAM block routines leave data in fr0-fr11; newlib touches no FP register) and
! that the callee kept FPSCR, fr12-15 and the XF bank (XMTRX). The caller's fr12-15 and FPSCR are restored.
    .text
    .align 2
    .globl _memfast_probe
_memfast_probe:
    mov.l   r8, @-r15
    mov.l   r9, @-r15
    mov.l   r10, @-r15
    sts.l   pr, @-r15
    sts.l   fpscr, @-r15
    fmov.s  fr12, @-r15
    fmov.s  fr13, @-r15
    fmov.s  fr14, @-r15
    fmov.s  fr15, @-r15
    mov     r4, r8
    mov     r5, r9
    mov     r6, r10
    mov     #0, r0
    lds     r0, fpscr
    frchg
    mov     r9, r1
    add     #80, r1
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr1
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr3
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr6
    fmov.s  @r1+, fr7
    fmov.s  @r1+, fr8
    fmov.s  @r1+, fr9
    fmov.s  @r1+, fr10
    fmov.s  @r1+, fr11
    fmov.s  @r1+, fr12
    fmov.s  @r1+, fr13
    fmov.s  @r1+, fr14
    fmov.s  @r1+, fr15
    frchg
    mov     r9, r1
    add     #16, r1
    fmov.s  @r1+, fr0
    fmov.s  @r1+, fr1
    fmov.s  @r1+, fr2
    fmov.s  @r1+, fr3
    fmov.s  @r1+, fr4
    fmov.s  @r1+, fr5
    fmov.s  @r1+, fr6
    fmov.s  @r1+, fr7
    fmov.s  @r1+, fr8
    fmov.s  @r1+, fr9
    fmov.s  @r1+, fr10
    fmov.s  @r1+, fr11
    fmov.s  @r1+, fr12
    fmov.s  @r1+, fr13
    fmov.s  @r1+, fr14
    fmov.s  @r1+, fr15
    mov.l   @r9, r4
    mov.l   @(4,r9), r5
    mov.l   @(8,r9), r6
    mov.l   @(12,r9), r0
    lds     r0, fpscr
    jsr     @r8
    nop
    sts     fpscr, r3
    mov     #0, r1
    lds     r1, fpscr
    mov.l   r3, @r10
    mov.l   r0, @(4,r10)
    mov     r10, r1
    add     #72, r1
    fmov.s  fr15, @-r1
    fmov.s  fr14, @-r1
    fmov.s  fr13, @-r1
    fmov.s  fr12, @-r1
    fmov.s  fr11, @-r1
    fmov.s  fr10, @-r1
    fmov.s  fr9, @-r1
    fmov.s  fr8, @-r1
    fmov.s  fr7, @-r1
    fmov.s  fr6, @-r1
    fmov.s  fr5, @-r1
    fmov.s  fr4, @-r1
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    fmov.s  fr0, @-r1
    frchg
    mov     r10, r1
    add     #127, r1
    add     #9, r1
    fmov.s  fr15, @-r1
    fmov.s  fr14, @-r1
    fmov.s  fr13, @-r1
    fmov.s  fr12, @-r1
    fmov.s  fr11, @-r1
    fmov.s  fr10, @-r1
    fmov.s  fr9, @-r1
    fmov.s  fr8, @-r1
    fmov.s  fr7, @-r1
    fmov.s  fr6, @-r1
    fmov.s  fr5, @-r1
    fmov.s  fr4, @-r1
    fmov.s  fr3, @-r1
    fmov.s  fr2, @-r1
    fmov.s  fr1, @-r1
    fmov.s  fr0, @-r1
    frchg
    fmov.s  @r15+, fr15
    fmov.s  @r15+, fr14
    fmov.s  @r15+, fr13
    fmov.s  @r15+, fr12
    lds.l   @r15+, fpscr
    lds.l   @r15+, pr
    mov.l   @r15+, r10
    mov.l   @r15+, r9
    rts
    mov.l   @r15+, r8
