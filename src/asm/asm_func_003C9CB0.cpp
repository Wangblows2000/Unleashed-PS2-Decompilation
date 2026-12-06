/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_00219E90(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void func_00317400(void);
extern "C" void func_00317410(void);
extern "C" void func_003CA840(void);
extern "C" void func_003CA8A0(void);
extern "C" void func_003CA8D0(void);
extern "C" void func_003CAD30(void);
extern "C" void func_0042D1F0(void);
extern "C" void func_0042D970(void);
#pragma schedule off
extern "C" asm void func_003C9CB0(void) {
    addiu sp, sp, -0x90
    lui a2, 0x7F
    sd ra, 0x60(sp)
    lui a3, 0x7F
    sq s3, 0x50(sp)
    lui v1, 0x76
    sq s2, 0x40(sp)
    daddu s3, a0, zero
    sq s1, 0x30(sp)
    lui v0, 0x76
    sq s0, 0x20(sp)
    addiu a0, sp, 0x88
    swc1 $f26, 0x18(sp)
    addiu a2, a2, 0x29E8
    swc1 $f25, 0x14(sp)
    addiu a3, a3, 0x29F0
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0x1D70(v1)
    lw a1, 0x86C(s3)
    lwc1 $f2, 0x1D74(v0)
    lui v1, 0x76
    swc1 $f0, 0x70(sp)
    lui v0, 0x76
    lwc1 $f1, 0x1D78(v1)
    swc1 $f2, 0x74(sp)
    lwc1 $f0, 0x1D7C(v0)
    swc1 $f1, 0x78(sp)
    jal func_00219E90
    swc1 $f0, 0x7C(sp)
    lw a1, 0x86C(s3)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x80
    addiu a2, a2, 0x29E8
    jal func_00219E90
    addiu a3, a3, 0x29F8
    jal func_00317400
    addiu a0, sp, 0x88
    lwc1 $f1, -0x6204(gp)
    addiu a0, sp, 0x80
    jal func_00317410
    sub.s $f26, $f0, $f1
    lwc1 $f1, -0x6200(gp)
    lui v0, 0x4000
    lwc1 $f20, -0x6204(gp)
    addiu a0, sp, 0x80
    mtc1 v0, $f21
    jal func_00317400
    sub.s $f25, $f0, $f1
    sub.s $f1, $f0, $f26
    lbu v0, -0x61F4(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    beqz v0, L003C9DA8
    madd.s $f24, $f21, $f20
    add.s $f26, $f26, $f24
    neg.s $f24, $f24
L003C9DA8:
    jal func_003CA8D0
    daddu a0, s3, zero
    lwc1 $f20, 0xD3C(s3)
    jal func_003CA840
    daddu a0, s3, zero
    bnel v0, zero, L003C9DCC
    daddu a0, s3, zero
    lwc1 $f20, 0xD38(s3)
    daddu a0, s3, zero
L003C9DCC:
    jal func_003CA8A0
    nop
    beql v0, zero, L003C9E10
    lui v0, 0x4F00
    lbu v0, -0x4A8C(gp)
    beqz v0, L003C9E0C
    nop
    lwc1 $f1, 0xD34(s3)
    lui v0, 0x4040
    mtc1 v0, $f0
    nop
    add.s $f20, $f20, $f1
    c.le.s $f20, $f0
    bc1t L003C9E0C
    nop
    mov.s $f20, $f0
L003C9E0C:
    lui v0, 0x4F00
L003C9E10:
    addiu s1, zero, 0x80
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f20
    bc1t L003C9E38
    addiu s2, zero, -0x1
    cvt.w.s $f0, $f20
    mfc1 a0, $f0
    b L003C9E54
    addiu s0, a0, 0x1
L003C9E38:
    sub.s $f0, $f20, $f0
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
    addiu s0, a0, 0x1
L003C9E54:
    bltzl a0, L003C9E68
    srl v1, a0, 1
    mtc1 a0, $f0
    b L003C9E80
    cvt.s.w $f0, $f0
L003C9E68:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003C9E80:
    jal func_0042D1F0
    sub.s $f23, $f20, $f0
    jal func_0042D970
    daddu a0, v0, zero
    beql v0, zero, L003C9EF0
    lui v0, 0x3F80
    lwc1 $f1, -0x4A88(gp)
    lui v1, 0x4300
    mtc1 v1, $f2
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L003C9ED0
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 s1, $f0
    b L003C9EE8
    addiu v0, zero, -0x100
L003C9ED0:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 s1, $f0
    nop
    or s1, s1, v0
    addiu v0, zero, -0x100
L003C9EE8:
    or s2, s1, v0
    lui v0, 0x3F80
L003C9EF0:
    daddu a2, s1, zero
    mtc1 v0, $f18
    daddu a0, s3, zero
    mtc1 zero, $f16
    addiu a1, s3, 0x1040
    lwc1 $f15, -0x61FC(gp)
    mov.s $f12, $f26
    mov.s $f13, $f25
    mov.s $f14, $f24
    mov.s $f17, $f16
    jal func_003CAD30
    mov.s $f19, $f18
    mul.s $f20, $f24, $f23
    daddu s1, zero, zero
    b L003CA030
    mov.s $f22, $f24
L003C9F30:
    bnel s1, v0, L003C9F40
    sll v0, s1, 2
    mov.s $f22, $f20
    sll v0, s1, 2
L003C9F40:
    addu v0, v0, sp
    lw v0, 0x70(v0)
    bltz v0, L003C9F5C
    lwc1 $f19, -0x61F8(gp)
    mtc1 v0, $f0
    b L003C9F78
    cvt.s.w $f0, $f0
L003C9F5C:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003C9F78:
    addiu v0, zero, 0x2
    beq s1, v0, L003CA000
    mul.s $f17, $f19, $f0
    addiu v0, zero, 0x1
    beql s1, v0, L003C9FD0
    lwc1 $f15, -0x61FC(gp)
    beql s1, zero, L003C9FA0
    lwc1 $f15, -0x61FC(gp)
    b L003CA030
    addiu s1, s1, 0x1
L003C9FA0:
    lui v0, 0x3F80
    mtc1 zero, $f16
    daddu a0, s3, zero
    mtc1 v0, $f18
    addiu a1, s3, 0xD70
    mov.s $f12, $f26
    daddu a2, s2, zero
    mov.s $f13, $f25
    jal func_003CAD30
    mov.s $f14, $f22
    b L003CA02C
    nop
L003C9FD0:
    lui v0, 0x3F80
    mtc1 zero, $f16
    daddu a0, s3, zero
    mtc1 v0, $f18
    addiu a1, s3, 0xDC0
    mov.s $f12, $f26
    daddu a2, s2, zero
    mov.s $f13, $f25
    jal func_003CAD30
    mov.s $f14, $f22
    b L003CA02C
    nop
L003CA000:
    lwc1 $f15, -0x61FC(gp)
    lui v0, 0x3F80
    mtc1 zero, $f16
    daddu a0, s3, zero
    mtc1 v0, $f18
    addiu a1, s3, 0xE10
    mov.s $f12, $f26
    daddu a2, s2, zero
    mov.s $f13, $f25
    jal func_003CAD30
    mov.s $f14, $f22
L003CA02C:
    addiu s1, s1, 0x1
L003CA030:
    sltu v0, s1, s0
    bnel v0, zero, L003C9F30
    addiu v0, s0, -0x1
    lbu v0, -0x4A84(gp)
    beql v0, zero, L003CA068
    daddu a0, s3, zero
    addiu a0, sp, 0x80
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x88
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    b L003CA1E0
    ld ra, 0x60(sp)
L003CA068:
    jal func_003CA8A0
    nop
    beql v0, zero, L003CA1C8
    addiu a0, sp, 0x80
    lw v0, 0x7C(sp)
    bltz v0, L003CA090
    lwc1 $f19, -0x61F8(gp)
    mtc1 v0, $f0
    b L003CA0AC
    cvt.s.w $f0, $f0
L003CA090:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003CA0AC:
    mul.s $f21, $f19, $f0
    lui v0, 0x3F80
    lwc1 $f0, 0xD34(s3)
    mtc1 v0, $f18
    add.s $f20, $f23, $f0
    c.le.s $f20, $f18
    bc1tl L003CA1A0
    mul.s $f14, $f24, $f0
    sub.s $f0, $f18, $f23
    daddu a0, s3, zero
    addiu a1, s3, 0xE60
    addiu a2, zero, 0xFF
    mul.s $f14, $f24, $f0
    add.s $f12, $f26, $f22
    lwc1 $f15, -0x61FC(gp)
    mov.s $f13, $f25
    mtc1 zero, $f16
    jal func_003CAD30
    mov.s $f17, $f21
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f20
    bc1tl L003CA120
    sub.s $f0, $f20, $f0
    cvt.w.s $f0, $f20
    mfc1 a0, $f0
    b L003CA134
    nop
L003CA120:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L003CA134:
    bltzl a0, L003CA148
    srl v1, a0, 1
    mtc1 a0, $f0
    b L003CA160
    cvt.s.w $f0, $f0
L003CA148:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003CA160:
    sub.s $f0, $f20, $f0
    lui v0, 0x3F80
    daddu a0, s3, zero
    addiu a1, s3, 0xEB0
    addiu a2, zero, 0xFF
    mul.s $f14, $f24, $f0
    lwc1 $f15, -0x61FC(gp)
    lwc1 $f19, -0x61F8(gp)
    mov.s $f12, $f26
    mov.s $f13, $f25
    mtc1 v0, $f18
    mtc1 zero, $f16
    jal func_003CAD30
    mov.s $f17, $f21
    b L003CA1C4
    nop
L003CA1A0:
    daddu a0, s3, zero
    addiu a1, s3, 0xE60
    addiu a2, zero, 0xFF
    add.s $f12, $f26, $f22
    lwc1 $f15, -0x61FC(gp)
    mov.s $f13, $f25
    mtc1 zero, $f16
    jal func_003CAD30
    mov.s $f17, $f21
L003CA1C4:
    addiu a0, sp, 0x80
L003CA1C8:
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x88
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x60(sp)
L003CA1E0:
    lwc1 $f26, 0x18(sp)
    lq s3, 0x50(sp)
    lwc1 $f25, 0x14(sp)
    lq s2, 0x40(sp)
    lwc1 $f24, 0x10(sp)
    lq s1, 0x30(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x20(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

