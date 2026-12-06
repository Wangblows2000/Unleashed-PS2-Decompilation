/* ASM FALLBACK: 1 C attempt did not reproduce the original (early-exit block layout and shared_ptr temporaries) */
#include "common.h"
extern "C" void func_00100740(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00192810(void);
extern "C" void func_00193B70(void);
extern "C" void func_00193BA0(void);
extern "C" void func_001F9760(void);
extern "C" void func_002A61B0(void);
extern "C" void func_002DA830(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_00476780(void) {
    addiu sp, sp, -0x120
    addiu v0, zero, 0x3
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lbu v1, 0x56C(a0)
    beq v1, v0, L004767F0
    daddu s0, a1, zero
    lbu v1, 0x568(s1)
    addiu v0, zero, 0xB
    beql v1, v0, L00476BD8
    daddu v0, zero, zero
    xori v0, v1, 0x8
    sltiu v0, v0, 0x1
    bnez v0, L004767D0
    nop
    xori v0, v1, 0x9
    sltiu v0, v0, 0x1
L004767D0:
    bnez v0, L004767F0
    nop
    lwc1 $f1, 0x5F0(s1)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1fl L004767FC
    lw v1, 0x5AC(s1)
L004767F0:
    daddu v0, zero, zero
    b L00476BD8
    nop
L004767FC:
    addiu v0, zero, 0x1
    beql v1, v0, L00476810
    lw a1, -0x5BBC(gp)
    b L00476BD8
    daddu v0, zero, zero
L00476810:
    jal func_00100740
    addiu a0, s0, 0x10
    bnel v0, zero, L00476828
    lw a1, -0x5BB8(gp)
    b L00476BD8
    daddu v0, zero, zero
L00476828:
    jal func_00100740
    addiu a0, s0, 0x10
    bnel v0, zero, L00476854
    lw a1, -0x5BB4(gp)
    lbu v1, 0x56C(s1)
    addiu v0, zero, 0x1
    bne v1, v0, L00476850
    nop
    b L00476BD8
    daddu v0, zero, zero
L00476850:
    lw a1, -0x5BB4(gp)
L00476854:
    jal func_00100740
    addiu a0, s0, 0x10
    bnez v0, L00476878
    nop
    lbu v0, 0x56C(s1)
    bnez v0, L00476878
    nop
    b L00476BD8
    daddu v0, zero, zero
L00476878:
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x2E0
    jal func_001F9760
    sw v0, 0xEC(sp)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xD0
    sw v0, 0xDC(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lbu v1, 0x56C(s1)
    addiu v0, zero, 0x2
    beql v1, v0, L00476A30
    lw s2, -0x4D90(gp)
    addiu v0, zero, 0x1
    beql v1, v0, L00476984
    lw s2, -0x4D94(gp)
    beql v1, zero, L004768D8
    lw s2, -0x4D94(gp)
    b L00476ADC
    addiu a0, sp, 0xF8
L004768D8:
    jal func_00193BA0
    addiu a0, sp, 0xC0
    dsll32 s2, s2, 0
    addiu a0, sp, 0x60
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0x60
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L00476930
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
L00476930:
    addiu a0, sp, 0x60
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x60(sp)
    addiu a1, sp, 0xC0
    lw a0, -0x4DBC(gp)
    jal func_002A61B0
    sq v0, 0xC0(sp)
    sw v0, 0x11C(sp)
    lui a0, 0x41F0
    addiu v0, zero, 0x2
    lui v1, 0x40E0
    sw v0, -0x478C(gp)
    lw a1, 0x5A8(s1)
    addiu v0, zero, 0x1
    sw a0, 0xA0(a1)
    sw a0, 0x9C(a1)
    sw v1, 0xA4(a1)
    b L00476AD8
    sw v0, 0x98(a1)
L00476984:
    jal func_00193BA0
    addiu a0, sp, 0xB0
    dsll32 s2, s2, 0
    addiu a0, sp, 0x50
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0x50
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L004769DC
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
L004769DC:
    addiu a0, sp, 0x50
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x50(sp)
    addiu a1, sp, 0xB0
    lw a0, -0x4DBC(gp)
    jal func_002A61B0
    sq v0, 0xB0(sp)
    sw v0, 0x11C(sp)
    lui a0, 0x41F0
    addiu v0, zero, 0x3
    lui v1, 0x40E0
    sw v0, -0x478C(gp)
    lw a1, 0x5A8(s1)
    addiu v0, zero, 0x1
    sw a0, 0xA0(a1)
    sw a0, 0x9C(a1)
    sw v1, 0xA4(a1)
    b L00476AD8
    sw v0, 0x98(a1)
L00476A30:
    jal func_00193BA0
    addiu a0, sp, 0xA0
    dsll32 s2, s2, 0
    addiu a0, sp, 0x40
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0x40
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L00476A88
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
L00476A88:
    addiu a0, sp, 0x40
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x40(sp)
    addiu a1, sp, 0xA0
    lw a0, -0x4DBC(gp)
    jal func_002A61B0
    sq v0, 0xA0(sp)
    sw v0, 0x11C(sp)
    lui a0, 0x41F0
    addiu v0, zero, 0x2
    lui v1, 0x4120
    sw v0, -0x478C(gp)
    lw a1, 0x5A8(s1)
    addiu v0, zero, 0x1
    sw a0, 0xA0(a1)
    sw a0, 0x9C(a1)
    sw v1, 0xA4(a1)
    sw v0, 0x98(a1)
L00476AD8:
    addiu a0, sp, 0xF8
L00476ADC:
    addiu a1, sp, 0x11C
    addiu a2, sp, 0xE0
    jal func_002DA830
    addiu a3, sp, 0xD0
    lw v1, 0xF8(sp)
    lw v0, 0xFC(sp)
    sw v1, 0xF0(sp)
    beqz v0, L00476B10
    sw v0, 0xF4(sp)
    lw v1, 0xF4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00476B10:
    lw a3, 0x0(s0)
    lui a1, 0x80
    addiu a0, s1, 0x20
    addiu a1, a1, -0x25D0
    addiu a2, zero, 0x7AF
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xF0
    lw s0, 0xF4(sp)
    beql s0, zero, L00476B7C
    lw s0, 0xFC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00476B78
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00476B78
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00476B78:
    lw s0, 0xFC(sp)
L00476B7C:
    beqz s0, L00476BC4
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00476BC4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00476BC4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00476BC4:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
    sw v1, 0xEC(sp)
L00476BD8:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

