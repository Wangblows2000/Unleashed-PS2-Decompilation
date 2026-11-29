/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F8130(void);
extern "C" void func_001F8160(void);
extern "C" void func_00299DD0(void);
extern "C" void func_002C1350(void);
extern "C" void func_002C1560(void);
extern "C" void func_002C2510(void);
extern "C" void func_002DB3C0(void);
extern "C" void func_00403A50(void);
extern "C" void func_00404190(void);
extern "C" void func_00404250(void);
extern "C" void func_004058B0(void);
extern "C" void func_00405960(void);
extern "C" void func_004059C0(void);
extern "C" void func_00405AE0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00403AE0(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lw v1, 0x88(a0)
    bnez v1, L00404118
    mov.s $f20, $f12
    lw a0, 0x98(s1)
    addiu v1, zero, 0x3
    bne a0, v1, L00403C3C
    nop
    lw v1, 0x8C(s1)
    bnel v1, zero, L00403BA0
    addiu s0, zero, 0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00403B90
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00403B80
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x1FC0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00403B80:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L00403B90:
    jal func_002C1560
    lw a0, 0x8(v0)
    b L00403C30
    lw v1, 0x98(s1)
L00403BA0:
    bne v1, s0, L00403C2C
    nop
    lw v1, 0x90(s1)
    addiu v0, zero, -0x1
    bne v1, v0, L00403BC0
    nop
    b L00403BC8
    daddu s0, zero, zero
L00403BC0:
    bnel v1, s0, L00403BC8
    daddu s0, zero, zero
L00403BC8:
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00403C20
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00403C10
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x1FC0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00403C10:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L00403C20:
    lw a0, 0x8(v0)
    jal func_002C1350
    daddu a1, s0, zero
L00403C2C:
    lw v1, 0x98(s1)
L00403C30:
    addiu v1, v1, -0x1
    b L00403C54
    sw v1, 0x98(s1)
L00403C3C:
    blezl a0, L00403C58
    lw v1, 0x78(s1)
    addiu v1, a0, -0x1
    bnez v1, L00403C54
    sw v1, 0x98(s1)
    sw zero, 0x94(s1)
L00403C54:
    lw v1, 0x78(s1)
L00403C58:
    beql v1, zero, L0040411C
    ld ra, 0x90(sp)
    lw a0, 0x74(s1)
    bnez a0, L00403D5C
    nop
    lw v1, 0x68(s1)
    blez v1, L00404118
    nop
    lw s2, 0x70(s1)
    b L00403D44
    daddu s0, zero, zero
L00403C84:
    jal func_00404190
    daddu a0, s1, zero
    beql v0, zero, L00403D40
    addiu s0, s0, 0x1
    lw v1, 0x6C(s1)
    sll a0, s0, 2
    addu v1, v1, a0
    lw v1, 0x0(v1)
    blez v1, L00403D3C
    nop
    sw s2, 0x74(s1)
    lw v0, 0x24(s2)
    lwc1 $f0, 0xC8(v0)
    swc1 $f0, 0x7C(s1)
    lw v0, 0x74(s1)
    lw a0, 0x24(v0)
    jal func_004058B0
    daddu a1, zero, zero
    beql v0, zero, L00403D10
    sw zero, 0x74(s1)
    lw v0, 0x74(s1)
    daddu a2, zero, zero
    lw v0, 0x24(v0)
    lwc1 $f0, 0xC8(v0)
    swc1 $f0, 0x80(s1)
L00403CE8:
    lw v1, 0x74(s1)
    sll a1, a2, 2
    addiu a2, a2, 0x1
    slti v0, a2, 0x4
    lw a0, 0x24(v1)
    addu a0, a0, a1
    addu v1, v1, a1
    lw a0, 0xCC(a0)
    bnez v0, L00403CE8
    sw a0, 0x14(v1)
L00403D10:
    lw v0, 0x74(s1)
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    sw zero, 0x0(v0)
    lw v0, 0x74(s1)
    lw v0, 0x24(v0)
    lw a3, 0xDC(v0)
    jal func_00403A50
    addiu a2, zero, 0x2
    b L00404118
    nop
L00403D3C:
    addiu s0, s0, 0x1
L00403D40:
    addiu s2, s2, 0x28
L00403D44:
    lw v1, 0x5C(s1)
    slt v1, s0, v1
    bnel v1, zero, L00403C84
    lw a1, 0x24(s2)
    b L00404118
    nop
L00403D5C:
    jal func_00405AE0
    nop
    daddu s2, v0, zero
    bnel s2, zero, L00403D78
    lw v1, 0x4(s2)
    b L00404118
    sw zero, 0x74(s1)
L00403D78:
    sltiu at, v1, 0xB
    beqz at, L00403EC8
    daddu s0, zero, zero
    lui a0, 0x7F
    sll v1, v1, 2
    addiu a0, a0, 0x6690
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    lw a1, 0x8(s2)
    lw v1, 0x74(s1)
    lw a0, 0xC(s2)
    sll a1, a1, 2
    addu v1, a1, v1
    lw a1, 0x4(v1)
    lw v1, 0x14(v1)
    addu a0, a1, a0
    slt at, v1, a0
    bnez at, L00403EC8
    nop
    b L00403EC8
    addiu s0, zero, 0x1
    b L00403EC8
    addiu s0, zero, 0x1
    lw v0, 0x10(s2)
    lw v1, 0x74(s1)
    sll v0, v0, 2
    addu v0, v0, v1
    lw a1, 0x4(v0)
    jal func_004059C0
    addiu a0, s2, 0x8
    beqz v0, L00403EC8
    nop
    b L00403EC8
    addiu s0, zero, 0x1
    lui v1, 0x4270
    mtc1 v1, $f0
    nop
    div.s $f0, $f20, $f0
    lwc1 $f1, 0x84(s1)
    add.s $f1, $f1, $f0
    swc1 $f1, 0x84(s1)
    lwc1 $f0, 0x8(s2)
    c.lt.s $f1, $f0
    bc1t L00403EC8
    nop
    sw zero, 0x84(s1)
    b L00403EC8
    addiu s0, zero, 0x1
    lw v0, 0xC(s2)
    bnel v0, zero, L00403E68
    lw a0, 0x8(s2)
    jal func_001F8160
    lw a0, 0x8(s2)
    addiu v1, zero, 0x1
    bne v0, v1, L00403EC8
    nop
    b L00403EC8
    daddu s0, v1, zero
L00403E68:
    jal func_001F8160
    nop
    bnez v0, L00403EC8
    nop
    b L00403EC8
    addiu s0, zero, 0x1
    lw a0, -0x4CD8(gp)
    beqz a0, L00403EC8
    nop
    lw v0, 0xC(s2)
    bnel v0, zero, L00403EB4
    lw a1, 0x8(s2)
    jal func_002DB3C0
    lw a1, 0x8(s2)
    addiu v1, zero, 0x1
    bne v0, v1, L00403EC8
    nop
    b L00403EC8
    daddu s0, v1, zero
L00403EB4:
    jal func_002DB3C0
    nop
    bnez v0, L00403EC8
    nop
    addiu s0, zero, 0x1
L00403EC8:
    beql s0, zero, L004040C8
    lw v0, 0x74(s1)
    lwc1 $f1, 0x80(s1)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00403F08
    lw a0, 0x4(s2)
    lui v1, 0x4270
    mtc1 v1, $f0
    nop
    div.s $f0, $f20, $f0
    nop
    sub.s $f0, $f1, $f0
    b L00404118
    swc1 $f0, 0x80(s1)
L00403F08:
    addiu v1, zero, 0xA
    beq a0, v1, L0040403C
    addiu s0, zero, 0x1
    addiu v1, zero, 0x9
    beql a0, v1, L00404024
    lw a3, 0x8(s2)
    addiu v1, zero, 0x6
    beql a0, v1, L0040400C
    lw v1, 0x8(s2)
    addiu v1, zero, 0x5
    beq a0, v1, L00404054
    nop
    addiu v1, zero, 0x3
    beql a0, v1, L00403FFC
    lw a0, 0x8(s2)
    addiu v1, zero, 0x2
    beql a0, v1, L00403FEC
    lw a0, 0x8(s2)
    beql a0, s0, L00403F60
    lw v1, 0x8(s2)
    b L00404054
    nop
L00403F60:
    addiu s5, s2, 0x10
    lw s4, 0x64(s1)
    daddu s3, zero, zero
    daddu s6, zero, zero
    b L00403FC4
    sll s7, v1, 2
L00403F78:
    lw v1, 0x0(s4)
    bnel a0, v1, L00403FC0
    addiu s6, s6, 0x1
    jal func_00405960
    daddu a0, s4, zero
    beql v0, zero, L00403FAC
    lw v1, 0xC(s2)
    lw v1, 0x74(s1)
    addu a0, s7, v1
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
    lw v1, 0xC(s2)
L00403FAC:
    addiu s3, s3, 0x1
    slt at, s3, v1
    beqz at, L00403FD4
    addiu s5, s5, 0x4
    addiu s6, s6, 0x1
L00403FC0:
    addiu s4, s4, 0x8
L00403FC4:
    lw v1, 0x68(s1)
    slt v1, s6, v1
    bnel v1, zero, L00403F78
    lw a0, 0x0(s5)
L00403FD4:
    lw v1, 0xC(s2)
    slt at, s3, v1
    beqz at, L00404054
    nop
    b L00404054
    daddu s0, zero, zero
L00403FEC:
    jal func_001F8130
    daddu a1, s0, zero
    b L00404054
    nop
L00403FFC:
    jal func_001F8130
    daddu a1, zero, zero
    b L00404054
    nop
L0040400C:
    lw a0, 0x74(s1)
    lw a1, 0xC(s2)
    sll v1, v1, 2
    addu v1, v1, a0
    b L00404054
    sw a1, 0x14(v1)
L00404024:
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_00403A50
    addiu a2, zero, 0x2
    b L00404054
    nop
L0040403C:
    lw v1, -0x5288(gp)
    lwc1 $f12, 0xC(s2)
    lw v0, 0x8(s2)
    lw a0, 0x6F8(v1)
    jal func_00299DD0
    sltu a1, zero, v0
L00404054:
    beqz s0, L00404118
    nop
    lw v1, 0x74(s1)
    lw v0, 0x0(v1)
    addiu v0, v0, 0x1
    sw v0, 0x0(v1)
    jal func_00405AE0
    lw a0, 0x74(s1)
    beql v0, zero, L00404088
    lw v1, 0x74(s1)
    lwc1 $f0, 0x0(v0)
    b L00404118
    swc1 $f0, 0x80(s1)
L00404088:
    daddu a0, s1, zero
    lw v0, 0x6C(s1)
    daddu a1, zero, zero
    daddu a2, zero, zero
    addiu a3, zero, -0x1
    lw v1, 0x24(v1)
    lw v1, 0x0(v1)
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    addiu v0, v0, -0x1
    sw v0, 0x0(v1)
    jal func_00403A50
    sw zero, 0x74(s1)
    b L00404118
    nop
L004040C8:
    lw a1, 0x24(v0)
    jal func_00404250
    daddu a0, s1, zero
    beqz v0, L00404118
    nop
    lw v1, 0x74(s1)
    daddu a0, s1, zero
    lw v0, 0x6C(s1)
    daddu a1, zero, zero
    daddu a2, zero, zero
    addiu a3, zero, -0x1
    lw v1, 0x24(v1)
    lw v1, 0x0(v1)
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    addiu v0, v0, -0x1
    sw v0, 0x0(v1)
    jal func_00403A50
    sw zero, 0x74(s1)
L00404118:
    ld ra, 0x90(sp)
L0040411C:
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
    addiu sp, sp, 0xA0
}
#pragma schedule on

