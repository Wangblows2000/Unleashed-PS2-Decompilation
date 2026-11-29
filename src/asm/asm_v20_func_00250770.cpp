/* ASM FALLBACK: 4 C attempts did not reproduce the original (beqz+nop vs beql store, temp slot order) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000FDA10(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF1E0(void);
extern "C" void func_001EF2A0(void);
extern "C" void func_001F8B90(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA490(void);
extern "C" void func_0024BF30(void);
extern "C" void func_00250570(void);
extern "C" void func_002511F0(void);
extern "C" void func_0025FAD0(void);
extern "C" void func_002600E0(void);
extern "C" void func_002676A0(void);
extern "C" void func_002676B0(void);
extern "C" void func_0031E1D0(void);
extern "C" void func_0038AED0(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_00681890(void);
extern "C" void func_00681AF0(void);
extern "C" void func_00681DD8(void);
#pragma schedule off
extern "C" asm void func_00250770(void) {
    addiu sp, sp, -0x100
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v0, 0x10(a1)
    sltiu at, v0, 0x8
    beqz at, L00250AAC
    daddu s2, a1, zero
    lui v1, 0x7D
    sll v0, v0, 2
    addiu v1, v1, -0x7B10
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lwc1 $f12, 0x14(s2)
    jal func_00250570
    lw a1, 0x18(s2)
    beql v0, zero, L002507EC
    lw a0, 0x18(s2)
    addiu a0, s3, 0xA50
    daddu a2, s3, zero
    jal func_002676B0
    addiu a1, zero, 0x1A
    b L00250AB0
    addiu v0, zero, 0x1
L002507EC:
    jal func_00681AF0
    nop
    addiu s0, v0, -0x3
    daddu s1, zero, zero
    lw v0, 0x4F4(s3)
    b L00250880
    addiu s4, v0, -0x1
L00250808:
    jal func_000FDA10
    addiu a0, s3, 0x4D8
    lw a0, 0x8(v0)
    lw a1, 0x18(s2)
    jal func_00681DD8
    daddu a2, s0, zero
    bnel v0, zero, L00250880
    addiu s1, s1, 0x1
    addiu a0, s3, 0xA50
    addiu a1, zero, 0x1A
    jal func_002676B0
    daddu a2, s3, zero
    daddu a1, s1, zero
    daddu a0, s3, zero
    jal func_0024BF30
    addiu a2, zero, 0x1
    mtc1 zero, $f12
    jal func_0025FAD0
    addiu a0, s3, 0x860
    lwc1 $f20, 0x14(s2)
    addiu a0, s3, 0x860
    jal func_002600E0
    mov.s $f12, $f20
    swc1 $f20, 0x3F4(s3)
    addiu v0, zero, 0x1
    sb v0, 0x389(s3)
    jal func_002511F0
    daddu a0, s3, zero
    b L00250AB0
    addiu v0, zero, 0x1
L00250880:
    slt v0, s1, s4
    bnel v0, zero, L00250808
    addiu a1, s1, 0x1
    b L00250AB0
    addiu v0, zero, 0x1
    sb zero, 0x389(s3)
    mtc1 zero, $f0
    lwc1 $f1, 0x2704(s3)
    c.le.s $f1, $f0
    bc1f L002508B0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002508B0:
    andi v0, v0, 0xFF
    bnel v0, zero, L002508E4
    addiu a0, s3, 0xA50
    addiu a0, s3, 0xA50
    addiu a1, zero, 0x1B
    jal func_002676B0
    daddu a2, s3, zero
    daddu a0, s3, zero
    addiu a1, zero, 0x21
    jal func_0024BF30
    addiu a2, zero, 0x1
    b L00250904
    addiu a0, s3, 0x860
L002508E4:
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s3, zero
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_0024BF30
    addiu a2, zero, 0x1
    addiu a0, s3, 0x860
L00250904:
    mtc1 zero, $f12
    jal func_0025FAD0
    nop
    b L00250AAC
    nop
    lwc1 $f1, 0x14(s2)
    lwc1 $f0, -0x7E14(gp)
    c.le.s $f1, $f0
    bc1tl L00250954
    lw v0, -0x4B74(gp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0xC0
    jal func_001FA490
    addiu a1, v0, 0x40
    lw a0, -0x4B74(gp)
    addiu a1, sp, 0xC0
    jal func_0038AED0
    addiu a2, zero, 0x3
    b L00250964
    addiu a0, sp, 0xA0
L00250954:
    addiu a0, sp, 0xC0
    jal func_001FA490
    addiu a1, v0, 0x150
    addiu a0, sp, 0xA0
L00250964:
    jal func_001F9D00
    addiu a1, sp, 0xC0
    daddu a0, s3, zero
    jal func_001EF1E0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    sw v0, 0xAC(sp)
    sw v0, 0x9C(sp)
    sw zero, 0x90(sp)
    sw zero, 0x94(sp)
    jal func_001F9D70
    sw zero, 0x98(sp)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xC0
    jal func_001F8B90
    sw v0, 0x9C(sp)
    daddu a0, s3, zero
    jal func_001EF2A0
    addiu a1, sp, 0xB0
    lui a2, 0x88
    addiu a0, sp, 0x80
    addiu a1, sp, 0xC0
    jal func_001DA790
    addiu a2, a2, 0xF30
    addiu a0, sp, 0x70
    addiu a1, s3, 0x460
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    lwc1 $f0, 0x468(s3)
    lwc1 $f13, 0x460(s3)
    jal func_0067B4B8
    neg.s $f12, $f0
    lwc1 $f1, -0x7C50(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    addiu v0, v0, 0x4000
    b L00250AAC
    sw v0, 0x3CC(s3)
    addiu a0, s3, 0xA50
    jal func_002676A0
    addiu a1, zero, 0x1
    b L00250AAC
    nop
    addiu v0, zero, 0x1
    b L00250AAC
    sb v0, 0xAA5(s3)
    lw a0, 0x18(s2)
    lui a1, 0x7D
    jal func_00681890
    addiu a1, a1, -0x7B20
    bnel v0, zero, L00250A68
    lw a0, 0x18(s2)
    b L00250A84
    sb zero, 0x3A1(s3)
L00250A68:
    lui a1, 0x7D
    jal func_00681890
    addiu a1, a1, -0x7B18
    bnel v0, zero, L00250A88
    lw v0, 0xF70(s3)
    addiu v0, zero, 0x1
    sb v0, 0x3A1(s3)
L00250A84:
    lw v0, 0xF70(s3)
L00250A88:
    beqz v0, L00250AAC
    nop
    addiu a3, zero, 0x1
    addiu a0, s3, 0xE30
    daddu a1, s3, zero
    daddu a2, zero, zero
    jal func_0031E1D0
    daddu t0, a3, zero
    sw zero, 0x5F8(s3)
L00250AAC:
    addiu v0, zero, 0x1
L00250AB0:
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

