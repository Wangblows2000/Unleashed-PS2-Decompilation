/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00109970(void);
extern "C" void func_001099B0(void);
extern "C" void func_001099E0(void);
extern "C" void func_0010BB70(void);
extern "C" void func_0010BD30(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001DA790(void);
extern "C" void func_001F8B90(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_0020F470(void);
extern "C" void func_00211690(void);
extern "C" void func_00211970(void);
extern "C" void func_002119A0(void);
extern "C" void func_00211A00(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_003287D0(void);
extern "C" void func_0034EF60(void);
extern "C" void func_004CE7C0(void);
extern "C" void func_004CE800(void);
extern "C" void func_004D0B40(void);
extern "C" void func_005189C0(void);
#pragma schedule off
extern "C" asm void func_004CFE60(void) {
    addiu sp, sp, -0x1D0
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    addiu a0, sp, 0x110
    swc1 $f20, 0x0(sp)
    lw a1, 0x1A0(s2)
    jal func_004CE7C0
    mov.s $f20, $f12
    addiu a0, sp, 0x1A0
    jal func_0016F6D0
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xC0
    jal func_001F9D00
    sw v0, 0x11C(sp)
    addiu a0, sp, 0x180
    jal func_001F8B90
    addiu a1, s2, 0xC0
    lw v0, 0x260(s2)
    daddu a0, s2, zero
    sw v0, 0x1CC(sp)
    lw s1, 0x218(s2)
    jal func_001099E0
    addiu a1, zero, 0x1
    daddu s0, v0, zero
    daddu a0, s2, zero
    jal func_001099E0
    addiu a1, zero, 0x2
    daddu s3, v0, zero
    addiu a0, sp, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x17C(sp)
    addiu a0, s2, 0x1F0
    jal func_001F92E0
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x100
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, s2, 0x1F0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s3, L004CFFB8
    sw v0, 0x10C(sp)
    jal func_005189C0
    addiu a0, zero, 0x11C7
    lwc1 $f1, 0x234(s2)
    c.lt.s $f1, $f0
    bc1tl L004CFFBC
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xF0
    sw v0, 0xFC(sp)
    addiu a2, s2, 0x230
    lui v0, 0x3F80
    sw zero, 0xF0(sp)
    sw v0, 0xF4(sp)
    jal func_001F8BE0
    sw zero, 0xF8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x160
    jal func_001FA1B0
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x120
    jal func_001DA790
    addiu a2, s2, 0x1F0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
L004CFFB8:
    daddu a0, s1, zero
L004CFFBC:
    jal func_00211690
    addiu a1, sp, 0x180
    daddu a0, s1, zero
    jal func_00212DD0
    addiu a1, sp, 0x190
    daddu a0, s1, zero
    jal func_002119A0
    addiu a1, sp, 0x170
    daddu a0, s1, zero
    jal func_0020F470
    mov.s $f12, $f20
    addiu a0, sp, 0xC0
    jal func_00211970
    daddu a1, s1, zero
    lwc1 $f0, 0xC8(sp)
    addiu a0, sp, 0xB0
    lwc1 $f2, 0xC0(sp)
    daddu a1, s1, zero
    lwc1 $f1, 0xC4(sp)
    swc1 $f0, 0x188(sp)
    lwc1 $f0, 0xCC(sp)
    swc1 $f2, 0x180(sp)
    swc1 $f1, 0x184(sp)
    jal func_00212E20
    swc1 $f0, 0x18C(sp)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x190
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x220
    mov.s $f12, $f20
    sw v0, 0xAC(sp)
    addiu a2, sp, 0x170
    sw v0, 0xBC(sp)
    jal func_00211A00
    addiu a3, zero, 0x1
    lbu v0, 0x220(s2)
    beql v0, zero, L004D032C
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_001099E0
    addiu a1, zero, 0x1
    beql v0, zero, L004D01A4
    lw v1, 0x250(s2)
    lw a0, 0x1A0(s2)
    lui v0, 0x80
    addiu v0, v0, 0x4542
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lh v0, 0x0(v0)
    beqz v0, L004D01A0
    nop
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x1CC
    addiu a2, sp, 0x190
    jal func_003287D0
    addiu a3, sp, 0x170
    lw v1, 0x1C0(sp)
    lw v0, 0x1C4(sp)
    sw v1, 0x1B8(sp)
    beqz v0, L004D00D8
    sw v0, 0x1BC(sp)
    lw v1, 0x1BC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004D00D8:
    jal func_0010BB70
    addiu a0, s2, 0x20
    lui a1, 0x80
    daddu a3, v0, zero
    addiu a0, s2, 0x20
    addiu a1, a1, 0x45B0
    mtc1 zero, $f12
    addiu a2, zero, 0x2D0
    jal func_0010BD30
    addiu t0, sp, 0x1B8
    lw s1, 0x1BC(sp)
    beql s1, zero, L004D0150
    lw s1, 0x1C4(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004D014C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004D014C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004D014C:
    lw s1, 0x1C4(sp)
L004D0150:
    beql s1, zero, L004D03B8
    addiu a0, s2, 0xC0
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004D03B4
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004D03B4
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
    b L004D03B4
    nop
L004D01A0:
    lw v1, 0x250(s2)
L004D01A4:
    addiu v0, zero, 0x1
    bnel v1, v0, L004D02E8
    addiu v0, zero, 0x2
    lui a2, 0x7C
    addiu a0, sp, 0x90
    addiu a1, s2, 0x1F0
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
L004D01D0:
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_001099B0
    daddu a2, zero, zero
    daddu a0, s2, zero
    jal func_001099E0
    addiu a1, zero, 0x4
    bnel v0, zero, L004D0238
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, 0x4
    jal func_001099B0
    addiu a2, zero, 0x1
    daddu a0, s2, zero
    addiu a1, zero, 0x2
    jal func_001099B0
    addiu a2, zero, 0x1
    lw v1, 0x1A0(s2)
    addiu v0, zero, 0x2
    bnel v1, v0, L004D0268
    lw s1, 0x218(s2)
    daddu a0, s2, zero
    jal func_004D0B40
    addiu a1, zero, 0x1
    b L004D0264
    nop
L004D0238:
    jal func_001099E0
    addiu a1, zero, 0x2
    bnez v0, L004D0264
    nop
    daddu a0, s2, zero
    addiu a1, zero, 0x2
    jal func_001099B0
    addiu a2, zero, 0x1
    daddu a0, s2, zero
    jal func_004D0B40
    addiu a1, zero, 0x1
L004D0264:
    lw s1, 0x218(s2)
L004D0268:
    daddu a0, s2, zero
    jal func_00109970
    daddu a1, zero, zero
    beq s1, v0, L004D03B4
    nop
    daddu a0, s2, zero
    jal func_00109970
    daddu a1, zero, zero
    lw t9, 0x0(v0)
    lw a1, 0x214(s2)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s2, zero
    jal func_00109970
    addiu a1, zero, 0x1
    lw t9, 0x0(v0)
    lw a1, 0x214(s2)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s2, zero
    jal func_00109970
    daddu a1, zero, zero
    sw v0, 0x218(s2)
    lw t9, 0x0(v0)
    lw a1, 0x200(s2)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    b L004D03B4
    nop
L004D02E8:
    bne v1, v0, L004D03B4
    nop
    jal func_004CE800
    nop
    mov.s $f12, $f0
    addiu a0, sp, 0x80
    jal func_0016F6D0
    addiu a1, s2, 0x1F0
    addiu a0, sp, 0x70
    addiu a1, s2, 0x1F0
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    b L004D01D0
    sw v0, 0x8C(sp)
L004D032C:
    addiu a1, zero, 0x2
    jal func_001099B0
    daddu a2, zero, zero
    lw s1, 0x218(s2)
    daddu a0, s2, zero
    jal func_00109970
    addiu a1, zero, 0x1
    beq s1, v0, L004D03B4
    nop
    daddu a0, s2, zero
    jal func_00109970
    daddu a1, zero, zero
    lw t9, 0x0(v0)
    lw a1, 0x214(s2)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s2, zero
    jal func_00109970
    addiu a1, zero, 0x1
    lw t9, 0x0(v0)
    lw a1, 0x214(s2)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s2, zero
    jal func_00109970
    addiu a1, zero, 0x1
    sw v0, 0x218(s2)
    lw t9, 0x0(v0)
    lw a1, 0x200(s2)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
L004D03B4:
    addiu a0, s2, 0xC0
L004D03B8:
    jal func_001F9D70
    addiu a1, sp, 0x190
    beqz s0, L004D0400
    nop
    addiu a0, sp, 0x60
    jal func_001F9D00
    addiu a1, s2, 0xC0
    lw a3, 0x1CC(sp)
    lui v0, 0x4000
    daddu a0, s2, zero
    addiu a2, s2, 0x1F0
    mtc1 v0, $f12
    addiu a1, sp, 0x60
    jal func_0034EF60
    addiu t0, zero, -0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x6C(sp)
L004D0400:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x17C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1D0
}
#pragma schedule on

