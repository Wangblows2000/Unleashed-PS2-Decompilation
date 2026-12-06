/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000E5FA0(void);
extern "C" void func_000E5FD0(void);
extern "C" void func_000E6010(void);
extern "C" void func_000E6060(void);
extern "C" void func_000E6090(void);
extern "C" void func_000E60D0(void);
extern "C" void func_000E60E0(void);
extern "C" void func_000E6100(void);
extern "C" void func_000E6110(void);
extern "C" void func_000E6150(void);
extern "C" void func_000E6190(void);
extern "C" void func_000E61D0(void);
extern "C" void func_000E6220(void);
extern "C" void func_000E6260(void);
extern "C" void func_000E6270(void);
extern "C" void func_000E6280(void);
extern "C" void func_000E6290(void);
extern "C" void func_000F6A30(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void CVector_Construct36(void);
extern "C" void func_00296C50(void);
extern "C" void func_00296D00(void);
extern "C" void Message_MsgChange3DMode_MakeSharedPtr(void);
extern "C" void Message_MsgChange2DMode_MakeSharedPtr(void);
extern "C" void Message_MsgChangeForwardMode_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_00296DC0(void) {
    addiu sp, sp, -0x120
    addiu v0, zero, 0x1
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    daddu s7, t0, zero
    sq s5, 0x60(sp)
    daddu s6, a3, zero
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f20, 0x0(sp)
    lbu v1, 0x68C(a0)
    bne v1, v0, L00297110
    daddu s0, a2, zero
    lw a2, 0x38(s2)
    jal func_00296D00
    lw a1, 0x34(s2)
    daddu s4, v0, zero
    daddu a0, s2, zero
    daddu a1, s1, zero
    jal func_00296D00
    daddu a2, s0, zero
    beqz s4, L00296F20
    daddu s3, v0, zero
    bnel s3, zero, L00296F24
    addiu v0, zero, 0x1
    jal Message_MsgChange3DMode_MakeSharedPtr
    addiu a0, sp, 0x118
    lw v1, 0x118(sp)
    lw v0, 0x11C(sp)
    sw v1, 0x110(sp)
    beqz v0, L00296E68
    sw v0, 0x114(sp)
    lw v1, 0x114(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00296E68:
    lw v0, 0x20(s2)
    lui a1, 0x7D
    lw a3, 0x24(s2)
    addiu a1, a1, -0x4120
    addiu a2, zero, 0x758
    addiu t0, sp, 0x110
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s5, 0x114(sp)
    beql s5, zero, L00296ED8
    lw s5, 0x11C(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00296ED4
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00296ED4
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00296ED4:
    lw s5, 0x11C(sp)
L00296ED8:
    beqz s5, L00296F20
    nop
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00296F20
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00296F20
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00296F20:
    addiu v0, zero, 0x1
L00296F24:
    beql s4, v0, L0029701C
    addiu v0, zero, 0x2
    bne s3, v0, L00297018
    nop
    jal Message_MsgChange2DMode_MakeSharedPtr
    addiu a0, sp, 0x108
    lw v1, 0x108(sp)
    lw v0, 0x10C(sp)
    sw v1, 0x100(sp)
    beqz v0, L00296F60
    sw v0, 0x104(sp)
    lw v1, 0x104(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00296F60:
    lw v0, 0x20(s2)
    lui a1, 0x7D
    lw a3, 0x24(s2)
    addiu a1, a1, -0x4120
    addiu a2, zero, 0x75D
    addiu t0, sp, 0x100
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s5, 0x104(sp)
    beql s5, zero, L00296FD0
    lw s5, 0x10C(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00296FCC
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00296FCC
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00296FCC:
    lw s5, 0x10C(sp)
L00296FD0:
    beqz s5, L00297018
    nop
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00297018
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00297018
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00297018:
    addiu v0, zero, 0x2
L0029701C:
    beql s4, v0, L00297114
    addiu v0, zero, 0x1
    bne s3, v0, L00297110
    nop
    jal Message_MsgChangeForwardMode_MakeSharedPtr
    addiu a0, sp, 0xF8
    lw v1, 0xF8(sp)
    lw v0, 0xFC(sp)
    sw v1, 0xF0(sp)
    beqz v0, L00297058
    sw v0, 0xF4(sp)
    lw v1, 0xF4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00297058:
    lw v0, 0x20(s2)
    lui a1, 0x7D
    lw a3, 0x24(s2)
    addiu a1, a1, -0x4120
    addiu a2, zero, 0x762
    addiu t0, sp, 0xF0
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s3, 0xF4(sp)
    beql s3, zero, L002970C8
    lw s3, 0xFC(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002970C4
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002970C4
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002970C4:
    lw s3, 0xFC(sp)
L002970C8:
    beqz s3, L00297110
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00297110
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00297110
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00297110:
    addiu v0, zero, 0x1
L00297114:
    sw v0, 0x30(s2)
    sw s1, 0x34(s2)
    sw s0, 0x38(s2)
    sw s6, 0x3C(s2)
    lw a1, 0x34(s2)
    jal func_00296C50
    daddu a0, s2, zero
    daddu s0, v0, zero
    andi v1, s7, 0xFF
    addiu v0, zero, 0x1
    mtc1 zero, $f20
    bnel v1, v0, L00297190
    addiu a0, sp, 0xB0
    sll v0, s0, 1
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, v0, s2
    lw a0, 0x4B8(v0)
    beqz a0, L0029718C
    nop
    lw v1, 0x38(s2)
    bltz v1, L0029718C
    nop
    lw v0, 0x4B4(v0)
    slt at, v1, v0
    beqz at, L0029718C
    nop
    sll v0, v1, 2
    addu v0, a0, v0
    lwc1 $f20, 0x0(v0)
L0029718C:
    addiu a0, sp, 0xB0
L00297190:
    jal func_000E6290
    nop
    jal func_000E6280
    addiu a0, sp, 0xB0
    jal func_000E6270
    addiu a0, sp, 0xB0
    jal CVector_Construct36
    addiu a0, sp, 0xB0
    jal func_000E6260
    addiu a0, sp, 0xB0
    jal func_000E6220
    addiu a0, sp, 0xB0
    jal func_000E61D0
    addiu a0, sp, 0xB0
    jal func_000E6190
    addiu a0, sp, 0xB0
    jal func_000E6150
    addiu a0, sp, 0xB0
    jal func_000E6110
    addiu a0, sp, 0xB0
    jal func_000E6100
    addiu a0, sp, 0xB0
    jal func_000E60E0
    addiu a0, sp, 0xB0
    jal func_000E60D0
    addiu a0, sp, 0xB0
    jal func_000E6090
    addiu a0, sp, 0xB0
    jal func_000E6060
    addiu a0, sp, 0xB0
    jal func_000E6010
    addiu a0, sp, 0xB0
    jal func_000E5FD0
    addiu a0, sp, 0xB0
    jal func_000E5FA0
    addiu a0, sp, 0xB0
    sll v0, s0, 1
    addiu v1, zero, -0x1
    addu v0, v0, s0
    sw v1, 0xA4(sp)
    sll v0, v0, 2
    addu v0, v0, s2
    lw a2, 0x4BC(v0)
    beql a2, zero, L002972B0
    lw v0, 0x3C(s2)
    lw v1, 0x38(s2)
    bltz v1, L002972AC
    nop
    lw v0, 0x4B4(v0)
    slt at, v1, v0
    beqz at, L002972AC
    nop
    sll v0, v1, 2
    addiu a1, sp, 0xB0
    addu v0, v0, v1
    addiu a0, zero, 0x8
    sll v0, v0, 4
    addu v1, a2, v0
    lw v0, 0x0(v1)
    addiu a2, v1, 0x10
    sw v0, 0xA0(sp)
    lw v0, 0x4(v1)
    sw v0, 0xA4(sp)
L0029728C:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L0029728C
    addiu a1, a1, 0x8
L002972AC:
    lw v0, 0x3C(s2)
L002972B0:
    mov.s $f12, $f20
    addiu a2, sp, 0xA0
    sw v0, 0xA0(sp)
    lw a0, 0x20(s2)
    lw a1, 0x34(s2)
    jal func_000F6A30
    daddu a3, zero, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xCC(sp)
    ld ra, 0x90(sp)
    lwc1 $f20, 0x0(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

