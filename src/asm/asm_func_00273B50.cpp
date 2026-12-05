/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001EF220(void);
extern "C" void func_001EF2D0(void);
extern "C" void func_001F8840(void);
extern "C" void func_001F8AC0(void);
extern "C" void func_001F9760(void);
extern "C" void func_0024F310(void);
extern "C" void func_002676B0(void);
extern "C" void func_00274450(void);
extern "C" void func_003EB6D0(void);
#pragma schedule off
extern "C" asm void func_00273B50(void) {
    addiu sp, sp, -0xF0
    addiu v0, zero, 0x1
    sd ra, 0x40(sp)
    mtc1 zero, $f0
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lwc1 $f1, 0x64(a0)
    c.le.s $f1, $f0
    bc1f L00273B88
    daddu s0, a1, zero
    daddu v0, zero, zero
L00273B88:
    bnel v0, zero, L00273BA0
    andi v0, v0, 0xFF
    lbu v0, 0x47(s1)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    andi v0, v0, 0xFF
L00273BA0:
    beql v0, zero, L00273BB0
    lw v1, 0x4(s1)
    b L00273EF4
    daddu v0, zero, zero
L00273BB0:
    addiu v0, zero, 0x14
    beql v1, v0, L00273CBC
    lbu v0, 0x3D(s1)
    beqz s0, L00273BC8
    daddu s3, s0, zero
    addiu s3, s0, 0x20
L00273BC8:
    jal func_001EF220
    daddu a0, s0, zero
    daddu s2, v0, zero
    jal func_001EF2D0
    daddu a0, s0, zero
    lw t9, 0x6B8(s1)
    daddu a1, s2, zero
    daddu a2, v0, zero
    daddu a3, s3, zero
    addiu a0, s1, 0x590
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu t0, zero, zero
    mtc1 zero, $f1
    nop
    c.eq.s $f0, $f1
    bc1tl L00273EF4
    daddu v0, zero, zero
    jal func_001EF220
    daddu a0, s0, zero
    lw t9, 0x6B8(s1)
    addiu a0, s1, 0x590
    daddu a1, v0, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a2, s1, 0x6F0
    bnel v0, zero, L00273C40
    addiu a0, s0, 0x2820
    b L00273EF4
    daddu v0, zero, zero
L00273C40:
    jal func_003EB6D0
    addiu a1, zero, 0x1
    lw s2, 0x6A8(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xE0
    addiu a1, s1, 0x6F0
    jal func_001F9760
    sw v0, 0xEC(sp)
    daddu a1, s2, zero
    daddu a0, s0, zero
    jal func_0024F310
    addiu a2, sp, 0xE0
    daddu a0, s1, zero
    jal func_00274450
    addiu a1, zero, 0x1
    beql v0, zero, L00273CB0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu a1, zero, 0x11
    jal func_002676B0
    daddu a2, s0, zero
    addiu v0, zero, 0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sb v0, 0x37F(s0)
    b L00273EF4
    sw v1, 0xEC(sp)
L00273CB0:
    addiu v0, v0, -0x5D40
    b L00273EF0
    sw v0, 0xEC(sp)
L00273CBC:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L00273D28
    lbu v0, 0x3E(s1)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    sw v0, 0x9C(sp)
    addiu a2, zero, -0x4000
    lui v0, 0x3F80
    sw zero, 0x90(sp)
    sw v0, 0x94(sp)
    jal func_001F8AC0
    sw zero, 0x98(sp)
    lwc1 $f1, 0xA0(sp)
    lui v0, 0x85
    lwc1 $f0, 0xA4(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    swc1 $f1, 0xD0(sp)
    swc1 $f0, 0xD4(sp)
    lwc1 $f1, 0xA8(sp)
    lwc1 $f0, 0xAC(sp)
    swc1 $f1, 0xD8(sp)
    b L00273DE8
    swc1 $f0, 0xDC(sp)
L00273D28:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L00273D94
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x70
    sw v0, 0x7C(sp)
    addiu a2, zero, 0x4000
    lui v0, 0x3F80
    sw zero, 0x70(sp)
    sw v0, 0x74(sp)
    jal func_001F8AC0
    sw zero, 0x78(sp)
    lwc1 $f1, 0x80(sp)
    lui v0, 0x85
    lwc1 $f0, 0x84(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    swc1 $f1, 0xD0(sp)
    swc1 $f0, 0xD4(sp)
    lwc1 $f1, 0x88(sp)
    lwc1 $f0, 0x8C(sp)
    swc1 $f1, 0xD8(sp)
    b L00273DE8
    swc1 $f0, 0xDC(sp)
L00273D94:
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x50
    sw v0, 0x5C(sp)
    addiu a2, zero, -0x2AAA
    lui v0, 0x3F80
    sw zero, 0x54(sp)
    sw v0, 0x50(sp)
    jal func_001F8AC0
    sw zero, 0x58(sp)
    lwc1 $f1, 0x60(sp)
    lui v0, 0x85
    lwc1 $f0, 0x64(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    swc1 $f1, 0xD0(sp)
    swc1 $f0, 0xD4(sp)
    lwc1 $f1, 0x68(sp)
    lwc1 $f0, 0x6C(sp)
    swc1 $f1, 0xD8(sp)
    swc1 $f0, 0xDC(sp)
L00273DE8:
    jal func_001EF2D0
    daddu a0, s0, zero
    daddu a1, v0, zero
    addiu a0, sp, 0xC0
    jal func_001F8840
    addiu a2, sp, 0xD0
    beqz s0, L00273E0C
    daddu s2, s0, zero
    addiu s2, s0, 0x20
L00273E0C:
    jal func_001EF220
    daddu a0, s0, zero
    lw t9, 0x6B8(s1)
    daddu a1, v0, zero
    daddu a3, s2, zero
    addiu a0, s1, 0x590
    addiu a2, sp, 0xC0
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu t0, zero, zero
    mtc1 zero, $f1
    nop
    c.eq.s $f0, $f1
    bc1t L00273EF0
    nop
    jal func_001EF220
    daddu a0, s0, zero
    lw t9, 0x6B8(s1)
    addiu a0, s1, 0x590
    daddu a1, v0, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a2, s1, 0x6F0
    bnel v0, zero, L00273E78
    addiu a0, s0, 0x2820
    b L00273EF4
    daddu v0, zero, zero
L00273E78:
    jal func_003EB6D0
    addiu a1, zero, 0x1
    lw s2, 0x6A8(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xB0
    addiu a1, s1, 0x6F0
    jal func_001F9760
    sw v0, 0xBC(sp)
    daddu a1, s2, zero
    daddu a0, s0, zero
    jal func_0024F310
    addiu a2, sp, 0xB0
    daddu a0, s1, zero
    jal func_00274450
    addiu a1, zero, 0x1
    beql v0, zero, L00273EE8
    lui v0, 0x85
    daddu a0, s1, zero
    addiu a1, zero, 0x11
    jal func_002676B0
    daddu a2, s0, zero
    addiu v0, zero, 0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sb v0, 0x37F(s0)
    b L00273EF4
    sw v1, 0xBC(sp)
L00273EE8:
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
L00273EF0:
    daddu v0, zero, zero
L00273EF4:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

