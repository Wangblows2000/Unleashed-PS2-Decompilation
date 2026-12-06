/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000ED300(void);
extern "C" void func_000FEA60(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_00185700(void);
extern "C" void Message_MsgGet2DPath_MakeSharedPtr(void);
extern "C" void func_00193000(void);
extern "C" void func_00194480(void);
extern "C" void func_00194770(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEE70(void);
extern "C" void func_00201C00(void);
extern "C" void func_002021C0(void);
extern "C" void func_00202210(void);
extern "C" void func_00238420(void);
#pragma schedule off
extern "C" asm void func_001850F0(void) {
    addiu sp, sp, -0x140
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a2, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sw zero, 0x0(a1)
    mov.s $f21, $f12
    lw s4, 0x480(a0)
    jal func_001FE690
    addiu a0, sp, 0xE0
    daddu s0, v0, zero
    addiu a0, sp, 0xD0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x15
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu a0, s4, zero
    jal func_00202210
    daddu a1, v0, zero
    lw a0, 0x114(s3)
    addiu a1, sp, 0x130
    addiu a2, sp, 0x12C
    jal func_00167510
    addiu a3, zero, 0x11
    beql v0, zero, L0018518C
    lwc1 $f20, -0x5124(gp)
    jal func_00167660
    lw a0, 0x130(sp)
    lwc1 $f1, 0x12C(sp)
    mul.s $f20, $f1, $f0
L0018518C:
    addiu a0, sp, 0xC0
    jal func_0016DE60
    daddu a1, s3, zero
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xC0
    sw v0, 0xBC(sp)
    neg.s $f0, $f20
    lui v0, 0x3F40
    addiu a2, sp, 0xB0
    mtc1 v0, $f1
    sw zero, 0xB0(sp)
    mul.s $f0, $f1, $f0
    sw zero, 0xB8(sp)
    jal func_000ED300
    swc1 $f0, 0xB4(sp)
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x138
    sw v0, 0xBC(sp)
    addiu a2, sp, 0x134
    jal func_00194770
    sw v0, 0xCC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    neg.s $f0, $f21
    addiu v0, v0, -0x5D40
    swc1 $f0, 0xA4(sp)
    sw v0, 0xAC(sp)
    addiu a1, sp, 0xF0
    addiu a2, sp, 0xA0
    sw zero, 0xA0(sp)
    jal func_000ED300
    sw zero, 0xA8(sp)
    lw a0, 0x480(s3)
    addiu a1, sp, 0x120
    addiu a2, sp, 0xF0
    addiu a3, sp, 0x90
    jal func_002021C0
    addiu t0, zero, 0x1
    lw v0, 0x120(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    beqz v0, L001855E0
    sw v1, 0xAC(sp)
    lw v0, 0x128(sp)
    b L001855D0
    sw v0, 0x13C(sp)
L00185258:
    jal func_00201C00
    lw a0, 0x30(v1)
    daddu s0, v0, zero
    beql s0, zero, L001855C8
    addiu a0, sp, 0x13C
    jal Message_MsgGet2DPath_MakeSharedPtr
    addiu a0, sp, 0x118
    lw v1, 0x118(sp)
    lw v0, 0x11C(sp)
    sw v1, 0x108(sp)
    beqz v0, L00185298
    sw v0, 0x10C(sp)
    lw v1, 0x10C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00185298:
    jal func_0010BB70
    daddu a0, s0, zero
    lw v1, 0xD0(s3)
    lui a1, 0x7B
    addiu a1, a1, 0x1930
    addiu a2, zero, 0x8C9
    daddu a3, v0, zero
    addiu t0, sp, 0x108
    jal InvokeTargetByIdWithFileLine
    addiu a0, v1, 0x20
    lw s5, 0x10C(sp)
    beqz s5, L0018530C
    andi s4, v0, 0xFF
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L0018530C
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L0018530C
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L0018530C:
    beql s4, zero, L0018557C
    lw s0, 0x11C(sp)
    lw v0, 0x118(sp)
    daddu a0, s3, zero
    lw a2, 0x18(v0)
    jal func_00185700
    addiu a1, v0, 0x10
    beqz v0, L00185578
    nop
    addiu a0, sp, 0x80
    jal func_0016DE60
    daddu a1, s3, zero
    lw a0, 0x13C(sp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    lwc1 $f0, 0x84(sp)
    lwc1 $f2, 0x24(a0)
    add.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1t L00185364
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00185364:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00185578
    sw v0, 0x8C(sp)
    addiu a1, a0, 0x20
    jal func_00193000
    addiu a0, sp, 0x110
    lw v1, 0x110(sp)
    lw v0, 0x114(sp)
    sw v1, 0x100(sp)
    beqz v0, L001853A8
    sw v0, 0x104(sp)
    lw v1, 0x104(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001853A8:
    jal func_0010BB70
    daddu a0, s0, zero
    lw v1, 0xD0(s3)
    lui a1, 0x7B
    addiu a1, a1, 0x1930
    addiu a2, zero, 0x8D0
    daddu a3, v0, zero
    addiu t0, sp, 0x100
    jal InvokeTargetByIdWithFileLine
    addiu a0, v1, 0x20
    lw s5, 0x104(sp)
    beqz s5, L0018541C
    andi s4, v0, 0xFF
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L0018541C
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L0018541C
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L0018541C:
    beql s4, zero, L00185530
    lw s0, 0x114(sp)
    lw s4, 0x110(sp)
    jal func_00238420
    lw a0, 0x368(s3)
    lwc1 $f2, 0x24(s4)
    lui v0, 0x42C8
    mtc1 v0, $f1
    nop
    sub.s $f0, $f2, $f0
    abs.s $f0, $f0
    c.lt.s $f0, $f1
    bc1f L0018552C
    nop
    lw v0, 0x110(sp)
    daddu a0, s0, zero
    lwc1 $f0, 0x24(v0)
    jal func_0010BB70
    swc1 $f0, 0x0(s1)
    sw v0, 0x0(s2)
    lw s0, 0x114(sp)
    beql s0, zero, L001854BC
    lw s0, 0x11C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001854B8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001854B8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001854B8:
    lw s0, 0x11C(sp)
L001854BC:
    beql s0, zero, L00185508
    lw a1, 0x124(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00185504
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00185504
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00185504:
    lw a1, 0x124(sp)
L00185508:
    beqz a1, L00185518
    nop
    jal func_00194480
    addiu a0, sp, 0x120
L00185518:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    b L00185604
    sw v1, 0xFC(sp)
L0018552C:
    lw s0, 0x114(sp)
L00185530:
    beqz s0, L00185578
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00185578
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00185578
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00185578:
    lw s0, 0x11C(sp)
L0018557C:
    beqz s0, L001855C4
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001855C4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001855C4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001855C4:
    addiu a0, sp, 0x13C
L001855C8:
    jal func_000FEA60
    nop
L001855D0:
    lw v1, 0x13C(sp)
    addiu v0, sp, 0x124
    bne v1, v0, L00185258
    nop
L001855E0:
    lw a1, 0x124(sp)
    beqz a1, L001855F4
    nop
    jal func_00194480
    addiu a0, sp, 0x120
L001855F4:
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0xFC(sp)
L00185604:
    ld ra, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on

