/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void func_00118E10(void);
extern "C" void func_00139080(void);
extern "C" void func_001390A0(void);
extern "C" void SQFunctionProto_Construct(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0014BD40(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void func_001387D0(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s0, 0x58(a0)
    lw fp, 0x70(a0)
    lw s3, 0x64(a0)
    lw s2, 0x4C(a0)
    lw s1, 0x40(a0)
    addu t0, fp, s0
    sll a3, t0, 2
    lw s7, 0xA0(a0)
    lw s6, 0x98(a0)
    addu a3, a3, t0
    addiu v0, s3, -0x1
    sll a3, a3, 2
    sll a2, v0, 3
    sll a1, s2, 3
    sll a0, s6, 3
    sll v1, s1, 3
    addu a0, a3, a0
    sll v0, s7, 3
    addiu a0, a0, 0x60
    addu a0, a0, a2
    addu a0, a0, a1
    addu v1, a0, v1
    jal func_0013EAD0
    addu a0, v1, v0
    daddu s4, v0, zero
    addiu a0, zero, 0x60
    jal func_0010B540
    daddu a1, s4, zero
    beql v0, zero, L00138884
    sll v0, s3, 3
    jal SQFunctionProto_Construct
    daddu a0, v0, zero
    sll v0, s3, 3
L00138884:
    sw s3, 0x54(s4)
    addu v0, s4, v0
    sll t0, s6, 3
    addiu v0, v0, 0x58
    sll a2, s2, 3
    sw v0, 0x38(s4)
    sll a1, s1, 3
    sw s6, 0x34(s4)
    sll v0, s0, 2
    lw a3, 0x38(s4)
    addu v0, v0, s0
    sll a0, v0, 2
    sll v1, s7, 3
    daddu s3, zero, zero
    addu v0, a3, t0
    sw v0, 0x40(s4)
    sw s2, 0x3C(s4)
    lw v0, 0x40(s4)
    addu v0, v0, a2
    sw v0, 0x48(s4)
    sw s1, 0x44(s4)
    lw v0, 0x48(s4)
    addu v0, v0, a1
    sw v0, 0x50(s4)
    sw s0, 0x4C(s4)
    lw v0, 0x50(s4)
    addu v0, v0, a0
    sw v0, 0x30(s4)
    sw s7, 0x2C(s4)
    lw v0, 0x30(s4)
    addu v0, v0, v1
    sw v0, 0x28(s4)
    b L00138930
    sw fp, 0x24(s4)
L0013890C:
    sll v1, s3, 3
    addiu a0, zero, 0x8
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00138930
    addiu s3, s3, 0x1
    jal func_00118E10
    daddu a0, v0, zero
    addiu s3, s3, 0x1
L00138930:
    lw v0, 0x34(s4)
    slt v0, s3, v0
    bnel v0, zero, L0013890C
    lw v0, 0x38(s4)
    b L0013896C
    daddu s0, zero, zero
L00138948:
    sll v1, s0, 3
    addiu a0, zero, 0x8
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L0013896C
    addiu s0, s0, 0x1
    jal func_00118E10
    daddu a0, v0, zero
    addiu s0, s0, 0x1
L0013896C:
    lw v0, 0x3C(s4)
    slt v0, s0, v0
    bnel v0, zero, L00138948
    lw v0, 0x40(s4)
    b L001389A8
    daddu s0, zero, zero
L00138984:
    sll v1, s0, 3
    addiu a0, zero, 0x8
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001389A8
    addiu s0, s0, 0x1
    jal func_00118E10
    daddu a0, v0, zero
    addiu s0, s0, 0x1
L001389A8:
    lw v0, 0x44(s4)
    slt v0, s0, v0
    bnel v0, zero, L00138984
    lw v0, 0x48(s4)
    b L001389EC
    daddu s0, zero, zero
L001389C0:
    lw v0, 0x50(s4)
    addu v1, v1, s0
    addiu a0, zero, 0x14
    sll v1, v1, 2
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001389EC
    addiu s0, s0, 0x1
    jal func_001390A0
    daddu a0, v0, zero
    addiu s0, s0, 0x1
L001389EC:
    lw v0, 0x4C(s4)
    slt v0, s0, v0
    bnel v0, zero, L001389C0
    sll v1, s0, 2
    b L00138A30
    daddu s0, zero, zero
L00138A04:
    lw v0, 0x28(s4)
    addu v1, v1, s0
    addiu a0, zero, 0x14
    sll v1, v1, 2
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00138A30
    addiu s0, s0, 0x1
    jal func_00139080
    daddu a0, v0, zero
    addiu s0, s0, 0x1
L00138A30:
    lw v0, 0x24(s4)
    slt v0, s0, v0
    bnel v0, zero, L00138A04
    sll v1, s0, 2
    lui v0, 0x100
    sw zero, 0xBC(sp)
    ori v1, v0, 0x1
    sw zero, 0xB4(sp)
    sw v1, 0xB8(sp)
    lui v0, 0x800
    sw v1, 0xB0(sp)
    sw v1, 0xA8(sp)
    sw zero, 0xAC(sp)
    lw v1, 0x1C(s5)
    sw v1, 0x1C(s4)
    lwc1 $f1, 0x10(s4)
    lw a0, 0xC(s4)
    lwc1 $f0, 0x94(s5)
    swc1 $f1, 0xDC(sp)
    swc1 $f0, 0x10(s4)
    lw v1, 0x90(s5)
    and v0, v1, v0
    beqz v0, L00138AA0
    sw v1, 0xC(s4)
    lw v1, 0x10(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00138AA0:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00138AD8
    lbu v1, 0x21(s5)
    lw a0, 0xDC(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00138AD4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138AD4:
    lbu v1, 0x21(s5)
L00138AD8:
    lui v0, 0x800
    sb v1, 0x20(s4)
    lwc1 $f1, 0x18(s4)
    lw a0, 0x14(s4)
    lwc1 $f0, 0x8C(s5)
    swc1 $f1, 0xD8(sp)
    swc1 $f0, 0x18(s4)
    lw v1, 0x88(s5)
    and v0, v1, v0
    beqz v0, L00138B14
    sw v1, 0x14(s4)
    lw v1, 0x18(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00138B14:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00138C18
    lw a0, 0x7C(s5)
    lw a0, 0xD8(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00138C14
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00138C14
    nop
L00138B50:
    lwc1 $f0, 0xB4(sp)
    lw v1, 0x38(s4)
    lui v0, 0x800
    sll a0, a0, 3
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, 0xB0(sp)
    swc1 $f1, 0xD4(sp)
    and v0, v1, v0
    beqz v0, L00138B94
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00138B94:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00138BCC
    lw v1, 0xB8(sp)
    lw a0, 0xD4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00138BC8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138BC8:
    lw v1, 0xB8(sp)
L00138BCC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00138C08
    lui v0, 0x500
    lw v1, 0xBC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00138C04
    sw v0, 0x4(v1)
    lw a0, 0xBC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138C04:
    lui v0, 0x500
L00138C08:
    sw s0, 0xBC(sp)
    ori v0, v0, 0x2
    sw v0, 0xB8(sp)
L00138C14:
    lw a0, 0x7C(s5)
L00138C18:
    daddu a1, zero, zero
    addiu a2, sp, 0xB8
    addiu a3, sp, 0xB0
    jal func_0014BD40
    addiu t0, sp, 0xA8
    daddu s0, v0, zero
    addiu v0, zero, -0x1
    bnel s0, v0, L00138B50
    lw a0, 0xAC(sp)
    b L00138CC4
    daddu s0, zero, zero
L00138C44:
    sll a1, s0, 3
    lw v1, 0x48(s4)
    lui v0, 0x800
    addu a2, a0, a1
    addu a1, v1, a1
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    lwc1 $f0, 0x4(a2)
    swc1 $f1, 0xD0(sp)
    swc1 $f0, 0x4(a1)
    lw v1, 0x0(a2)
    and v0, v1, v0
    beqz v0, L00138C8C
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00138C8C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00138CC4
    addiu s0, s0, 0x1
    lw a0, 0xD0(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00138CC0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138CC0:
    addiu s0, s0, 0x1
L00138CC4:
    lw v0, 0x40(s5)
    sltu v0, s0, v0
    bnel v0, zero, L00138C44
    lw a0, 0x3C(s5)
    b L00138D5C
    daddu s0, zero, zero
L00138CDC:
    sll a1, s0, 3
    lw v1, 0x40(s4)
    lui v0, 0x800
    addu a2, a0, a1
    addu a1, v1, a1
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    lwc1 $f0, 0x4(a2)
    swc1 $f1, 0xCC(sp)
    swc1 $f0, 0x4(a1)
    lw v1, 0x0(a2)
    and v0, v1, v0
    beqz v0, L00138D24
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00138D24:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00138D5C
    addiu s0, s0, 0x1
    lw a0, 0xCC(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00138D58
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138D58:
    addiu s0, s0, 0x1
L00138D5C:
    lw v0, 0x4C(s5)
    sltu v0, s0, v0
    bnel v0, zero, L00138CDC
    lw a0, 0x48(s5)
    b L00138E70
    daddu s2, zero, zero
L00138D74:
    lw a0, 0x54(s5)
    addu v0, v0, s2
    lw v1, 0x50(s4)
    sll a1, v0, 2
    addu s1, a0, a1
    lui v0, 0x800
    addu s0, v1, a1
    lw v1, 0x0(s1)
    sw v1, 0x0(s0)
    lwc1 $f1, 0x8(s0)
    lw a0, 0x4(s0)
    lwc1 $f0, 0x8(s1)
    swc1 $f1, 0xC8(sp)
    swc1 $f0, 0x8(s0)
    lw v1, 0x4(s1)
    and v0, v1, v0
    beqz v0, L00138DCC
    sw v1, 0x4(s0)
    lw v1, 0x8(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00138DCC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00138E04
    lwc1 $f1, 0x10(s0)
    lw a0, 0xC8(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00138E00
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138E00:
    lwc1 $f1, 0x10(s0)
L00138E04:
    lw a0, 0xC(s0)
    lwc1 $f0, 0x10(s1)
    lui v0, 0x800
    swc1 $f1, 0xC4(sp)
    swc1 $f0, 0x10(s0)
    lw v1, 0xC(s1)
    and v0, v1, v0
    beqz v0, L00138E38
    sw v1, 0xC(s0)
    lw v1, 0x10(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00138E38:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00138E70
    addiu s2, s2, 0x1
    lw a0, 0xC4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00138E6C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138E6C:
    addiu s2, s2, 0x1
L00138E70:
    lw v0, 0x58(s5)
    sltu v0, s2, v0
    bnel v0, zero, L00138D74
    sll v0, s2, 2
    b L00138F28
    daddu s2, zero, zero
L00138E88:
    lw a0, 0x6C(s5)
    addu v0, v0, s2
    lw v1, 0x28(s4)
    sll a1, v0, 2
    addu s1, a0, a1
    lui v0, 0x800
    addu s0, v1, a1
    lwc1 $f1, 0x4(s0)
    lw a0, 0x0(s0)
    lwc1 $f0, 0x4(s1)
    swc1 $f1, 0xC0(sp)
    swc1 $f0, 0x4(s0)
    lw v1, 0x0(s1)
    and v0, v1, v0
    beqz v0, L00138ED8
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00138ED8:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00138F10
    lw v0, 0x8(s1)
    lw a0, 0xC0(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00138F0C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138F0C:
    lw v0, 0x8(s1)
L00138F10:
    addiu s2, s2, 0x1
    sw v0, 0x8(s0)
    lw v0, 0xC(s1)
    sw v0, 0xC(s0)
    lw v0, 0x10(s1)
    sw v0, 0x10(s0)
L00138F28:
    lw v0, 0x70(s5)
    sltu v0, s2, v0
    bnel v0, zero, L00138E88
    sll v0, s2, 2
    b L00138F64
    daddu a2, zero, zero
L00138F40:
    sll a1, a2, 3
    lw v0, 0x30(s4)
    addiu a2, a2, 0x1
    addu a0, v1, a1
    addu v1, v0, a1
    lw v0, 0x0(a0)
    sw v0, 0x0(v1)
    lw v0, 0x4(a0)
    sw v0, 0x4(v1)
L00138F64:
    lw v0, 0xA0(s5)
    sltu v0, a2, v0
    bnel v0, zero, L00138F40
    lw v1, 0x9C(s5)
    lw v0, 0x64(s5)
    addiu a0, s4, 0x58
    lw a1, 0x60(s5)
    jal func_0067EB10
    sll a2, v0, 3
    lbu v1, 0x20(s5)
    lui v0, 0x800
    sb v1, 0x21(s4)
    lw v1, 0xA8(sp)
    and v0, v1, v0
    beql v0, zero, L00138FD0
    lw v1, 0xB0(sp)
    lw v1, 0xAC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00138FCC
    sw v0, 0x4(v1)
    lw a0, 0xAC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00138FCC:
    lw v1, 0xB0(sp)
L00138FD0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013900C
    lw v1, 0xB8(sp)
    lw v1, 0xB4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00139008
    sw v0, 0x4(v1)
    lw a0, 0xB4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00139008:
    lw v1, 0xB8(sp)
L0013900C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00139048
    daddu v0, s4, zero
    lw v1, 0xBC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00139044
    sw v0, 0x4(v1)
    lw a0, 0xBC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00139044:
    daddu v0, s4, zero
L00139048:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

