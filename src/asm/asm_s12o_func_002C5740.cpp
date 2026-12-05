/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002C6240(void);
extern "C" void func_002C62F0(void);
extern "C" void func_002C6300(void);
extern "C" void func_002C6370(void);
extern "C" void func_002C6400(void);
extern "C" void func_002C6440(void);
extern "C" void func_002C6510(void);
extern "C" void func_002C6520(void);
extern "C" void func_002C68C0(void);
extern "C" void func_002C6940(void);
extern "C" void func_002C6970(void);
extern "C" void func_002C69A0(void);
extern "C" void func_002C69C0(void);
#pragma schedule off
extern "C" asm void func_002C5740(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x34(a0)
    blez v1, L002C5760
    daddu s0, a0, zero
    addiu v1, v1, -0x1
    sw v1, 0x34(s0)
L002C5760:
    lhu a0, 0x8(s0)
    andi v1, a0, 0x10
    beql v1, zero, L002C5878
    andi v1, a0, 0x1
    andi v0, a0, 0x4
    beql v0, zero, L002C57A8
    andi v0, a0, 0x2
    lb v0, 0x6(s0)
    bgez v0, L002C578C
    lh a1, 0x4(s0)
    daddu v0, zero, zero
L002C578C:
    lw a0, 0x0(s0)
    dsll32 a2, v0, 24
    dsra32 a2, a2, 24
    jal func_002C6970
    addiu a3, s0, 0x20
    b L002C5808
    nop
L002C57A8:
    beql v0, zero, L002C57E4
    lb v0, 0x6(s0)
    lb v0, 0x6(s0)
    bgez v0, L002C57C0
    nop
    daddu v0, zero, zero
L002C57C0:
    lw a0, 0x10(s0)
    lwc1 $f12, 0x2C(s0)
    dsll32 a2, v0, 24
    lw a1, 0x14(s0)
    dsra32 a2, a2, 24
    jal func_002C6440
    addiu a3, s0, 0x20
    b L002C5808
    sw v0, 0x0(s0)
L002C57E4:
    bgez v0, L002C57F0
    nop
    daddu v0, zero, zero
L002C57F0:
    lw a0, 0x0(s0)
    dsll32 a3, v0, 24
    lw a1, 0x14(s0)
    lw a2, 0x10(s0)
    jal func_002C6240
    dsra32 a3, a3, 24
L002C5808:
    bltzl v0, L002C5840
    lw a0, 0x0(s0)
    lhu a0, 0x8(s0)
    addiu v1, zero, 0x4
    andi a0, a0, 0xFFEF
    sh a0, 0x8(s0)
    lhu a0, 0x8(s0)
    ori a0, a0, 0x1
    sh a0, 0x8(s0)
    lhu a0, 0x8(s0)
    andi a0, a0, 0xDFFF
    sh a0, 0x8(s0)
    b L002C5BC8
    sw v1, 0x38(s0)
L002C5840:
    jal func_002C62F0
    nop
    sh zero, 0x8(s0)
    sw zero, 0x10(s0)
    sb zero, 0x6(s0)
    sb zero, 0xD(s0)
    sw zero, 0x2C(s0)
    sw zero, 0x1C(s0)
    sw zero, 0x14(s0)
    sw zero, 0x18(s0)
    sb zero, 0xC(s0)
    sw zero, 0x34(s0)
    b L002C5BC8
    sw zero, 0x38(s0)
L002C5878:
    beql v1, zero, L002C5BCC
    ld ra, 0x10(sp)
    andi v0, a0, 0x20
    beql v0, zero, L002C5924
    lh v1, 0xA(s0)
    andi v0, a0, 0x4
    beql v0, zero, L002C58C8
    andi v0, a0, 0x2
    lb v0, 0x6(s0)
    bgez v0, L002C58A8
    nop
    daddu v0, zero, zero
L002C58A8:
    lw a0, 0x0(s0)
    dsll32 a2, v0, 24
    dsra32 a2, a2, 24
    daddu a1, zero, zero
    jal func_002C69A0
    addiu a3, s0, 0x20
    b L002C58EC
    lw a0, 0x0(s0)
L002C58C8:
    beql v0, zero, L002C58E0
    lw a0, 0x0(s0)
    jal func_002C6510
    lw a0, 0x0(s0)
    b L002C58E8
    nop
L002C58E0:
    jal func_002C62F0
    nop
L002C58E8:
    lw a0, 0x0(s0)
L002C58EC:
    jal func_002C62F0
    nop
    sh zero, 0x8(s0)
    sw zero, 0x10(s0)
    sb zero, 0x6(s0)
    sb zero, 0xD(s0)
    sw zero, 0x2C(s0)
    sw zero, 0x1C(s0)
    sw zero, 0x14(s0)
    sw zero, 0x18(s0)
    sb zero, 0xC(s0)
    sw zero, 0x34(s0)
    b L002C5BC8
    sw zero, 0x38(s0)
L002C5924:
    addiu v0, zero, 0x7FFF
    beql v1, v0, L002C5940
    lhu v1, 0x8(s0)
    lh v0, -0x75D0(gp)
    subu v0, v1, v0
    sh v0, 0xA(s0)
    lhu v1, 0x8(s0)
L002C5940:
    andi v0, v1, 0x4
    beql v0, zero, L002C595C
    andi v0, v1, 0x2
    jal func_002C69C0
    lw a0, 0x0(s0)
    b L002C5980
    andi a0, v0, 0xFF
L002C595C:
    beql v0, zero, L002C5974
    lw a0, 0x0(s0)
    jal func_002C6940
    lw a0, 0x0(s0)
    b L002C5980
    andi a0, v0, 0xFF
L002C5974:
    jal func_002C6400
    nop
    andi a0, v0, 0xFF
L002C5980:
    lw v1, 0x38(s0)
    blezl v1, L002C59A4
    lh v1, 0xA(s0)
    addiu v1, v1, -0x1
    bgez v1, L002C599C
    sw v1, 0x38(s0)
    sw zero, 0x38(s0)
L002C599C:
    daddiu a0, zero, 0x1
    lh v1, 0xA(s0)
L002C59A4:
    bgtz v1, L002C59EC
    nop
    lhu a0, 0x8(s0)
    andi v1, a0, 0x10
    beql v1, zero, L002C59D4
    lhu a0, 0x8(s0)
    andi v1, a0, 0xFFEF
    sh v1, 0x8(s0)
    lhu v1, 0x8(s0)
    ori v1, v1, 0x1
    sh v1, 0x8(s0)
    lhu a0, 0x8(s0)
L002C59D4:
    andi v1, a0, 0x1
    beqz v1, L002C5BC8
    nop
    ori v1, a0, 0x20
    b L002C5BC8
    sh v1, 0x8(s0)
L002C59EC:
    bnel a0, zero, L002C5AB4
    lhu a1, 0x8(s0)
    lhu v1, 0x8(s0)
    andi v0, v1, 0x4
    beql v0, zero, L002C5A3C
    andi v0, v1, 0x8
    jal func_002C62F0
    lw a0, 0x0(s0)
    sh zero, 0x8(s0)
    sw zero, 0x10(s0)
    sb zero, 0x6(s0)
    sb zero, 0xD(s0)
    sw zero, 0x2C(s0)
    sw zero, 0x1C(s0)
    sw zero, 0x14(s0)
    sw zero, 0x18(s0)
    sb zero, 0xC(s0)
    sw zero, 0x34(s0)
    b L002C5BC8
    sw zero, 0x38(s0)
L002C5A3C:
    beql v0, zero, L002C5A7C
    lw a0, 0x0(s0)
    jal func_002C62F0
    lw a0, 0x0(s0)
    sh zero, 0x8(s0)
    sw zero, 0x10(s0)
    sb zero, 0x6(s0)
    sb zero, 0xD(s0)
    sw zero, 0x2C(s0)
    sw zero, 0x1C(s0)
    sw zero, 0x14(s0)
    sw zero, 0x18(s0)
    sb zero, 0xC(s0)
    sw zero, 0x34(s0)
    b L002C5BC8
    sw zero, 0x38(s0)
L002C5A7C:
    jal func_002C62F0
    nop
    sh zero, 0x8(s0)
    sw zero, 0x10(s0)
    sb zero, 0x6(s0)
    sb zero, 0xD(s0)
    sw zero, 0x2C(s0)
    sw zero, 0x1C(s0)
    sw zero, 0x14(s0)
    sw zero, 0x18(s0)
    sb zero, 0xC(s0)
    sw zero, 0x34(s0)
    b L002C5BC8
    sw zero, 0x38(s0)
L002C5AB4:
    andi v1, a1, 0x4
    beql v1, zero, L002C5AEC
    andi v1, a1, 0x2
    lb v0, 0x6(s0)
    bgez v0, L002C5AD0
    lh a1, 0x4(s0)
    daddu v0, zero, zero
L002C5AD0:
    lw a0, 0x0(s0)
    dsll32 a2, v0, 24
    dsra32 a2, a2, 24
    jal func_002C69A0
    addiu a3, s0, 0x20
    b L002C5BC8
    nop
L002C5AEC:
    beql v1, zero, L002C5B60
    lw a0, 0x0(s0)
    lb v0, 0x6(s0)
    bgez v0, L002C5B04
    nop
    daddu v0, zero, zero
L002C5B04:
    lw a0, 0x0(s0)
    lwc1 $f12, 0x2C(s0)
    dsll32 a1, v0, 24
    addiu a2, s0, 0x20
    jal func_002C6520
    dsra32 a1, a1, 24
    lhu v1, 0x8(s0)
    andi v1, v1, 0xFDFF
    sh v1, 0x8(s0)
    lhu v1, 0x8(s0)
    andi v1, v1, 0xFEFF
    sh v1, 0x8(s0)
    lhu v1, 0x8(s0)
    andi v1, v1, 0x400
    beqz v1, L002C5BC8
    nop
    lw a1, 0x30(s0)
    jal func_002C68C0
    lw a0, 0x0(s0)
    lhu v1, 0x8(s0)
    andi v1, v1, 0xFBFF
    b L002C5BC8
    sh v1, 0x8(s0)
L002C5B60:
    bltzl a0, L002C5BA4
    lhu v1, 0x8(s0)
    andi v1, a1, 0x100
    beqz v1, L002C5BA0
    nop
    lb v0, 0x6(s0)
    bgez v0, L002C5B84
    nop
    daddu v0, zero, zero
L002C5B84:
    dsll32 a1, v0, 24
    addiu a2, s0, 0x20
    jal func_002C6300
    dsra32 a1, a1, 24
    lhu v1, 0x8(s0)
    andi v1, v1, 0xFEFF
    sh v1, 0x8(s0)
L002C5BA0:
    lhu v1, 0x8(s0)
L002C5BA4:
    andi v1, v1, 0x400
    beqz v1, L002C5BC8
    nop
    lw a1, 0x30(s0)
    jal func_002C6370
    lw a0, 0x0(s0)
    lhu v1, 0x8(s0)
    andi v1, v1, 0xFBFF
    sh v1, 0x8(s0)
L002C5BC8:
    ld ra, 0x10(sp)
L002C5BCC:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

