/* ASM FALLBACK: C attempts did not reproduce the original (unfolded constant bool argument and frame size) */
#include "common.h"
extern "C" void func_002863D0(void);
extern "C" void func_002864C0(void);
extern "C" void func_002865A0(void);
extern "C" void func_0028D560(void);
extern "C" void func_0028D5D0(void);
extern "C" void func_0028D670(void);
extern "C" void func_0028D690(void);
extern "C" void func_0028DB90(void);
extern "C" void func_0028DD60(void);
extern "C" void func_0028DEF0(void);
extern "C" void func_0028EBD0(void);
extern "C" void func_0028F160(void);
extern "C" void func_0028F170(void);
extern "C" void func_0028F690(void);
extern "C" void func_0028F6B0(void);
extern "C" void func_0028F6D0(void);
extern "C" void func_0028F730(void);
extern "C" void func_0028F7B0(void);
#pragma schedule off
extern "C" asm void func_00280F70(void) {
    addiu sp, sp, -0x70
    lui v0, 0xFFF8
    sd ra, 0x30(sp)
    ori v0, v0, 0x7FFF
    sq s2, 0x20(sp)
    addiu a1, sp, 0x68
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw s0, 0xC(a0)
    lw v1, 0x7C(s0)
    addiu a0, sp, 0x6C
    and v0, v1, v0
    jal func_0028F690
    sw v0, 0x7C(s0)
    addiu a0, sp, 0x64
    jal func_0028F6B0
    addiu a1, sp, 0x60
    addiu a0, sp, 0x5C
    jal func_0028F6D0
    addiu a1, sp, 0x58
    lw v1, 0x8C(s0)
    bnel v1, zero, L0028105C
    lwc1 $f1, 0x0(v1)
    daddu v0, zero, zero
    lui a1, 0x7D
    addiu a0, zero, 0x30
    andi s2, v0, 0xFF
    addiu a1, a1, -0x4D30
    jal func_0028DEF0
    addiu a2, zero, 0xF0
    daddu a1, v0, zero
    jal func_002865A0
    addiu a0, s1, 0x18
    lw a0, 0x1C(s1)
    beql a0, zero, L00281014
    addiu a0, s1, 0x18
    dsll32 a1, s2, 24
    jal func_002863D0
    dsra32 a1, a1, 24
    addiu a0, s1, 0x18
L00281014:
    jal func_002864C0
    nop
    daddu a0, v0, zero
    jal func_0028F160
    addiu a1, zero, 0x2
    jal func_0028EBD0
    daddu a0, s0, zero
    jal func_0028F170
    nop
    lui a1, 0x7D
    addiu a0, zero, 0x18
    addiu a1, a1, -0x4D30
    jal func_0028DEF0
    addiu a2, zero, 0xF7
    sw v0, 0x8C(s0)
    addiu v1, zero, 0x1
    b L002810FC
    sw v1, 0x13C(s0)
L0028105C:
    lwc1 $f0, 0x6C(sp)
    c.eq.s $f1, $f0
    bc1fl L002810D4
    lw a2, 0x7C(s0)
    lwc1 $f1, 0x4(v1)
    lwc1 $f0, 0x68(sp)
    c.eq.s $f1, $f0
    bc1f L002810D0
    nop
    lwc1 $f1, 0x8(v1)
    lwc1 $f0, 0x64(sp)
    c.eq.s $f1, $f0
    bc1f L002810D0
    nop
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x60(sp)
    c.eq.s $f1, $f0
    bc1f L002810D0
    nop
    lwc1 $f1, 0x10(v1)
    lwc1 $f0, 0x5C(sp)
    c.eq.s $f1, $f0
    bc1f L002810D0
    nop
    lwc1 $f1, 0x14(v1)
    lwc1 $f0, 0x58(sp)
    c.eq.s $f1, $f0
    bc1tl L00281100
    lw a0, 0x7C(s0)
L002810D0:
    lw a2, 0x7C(s0)
L002810D4:
    lui v1, 0xFFF7
    ori a1, v1, 0xFFFF
    addiu a0, zero, -0x3
    addiu v1, zero, -0x5
    and a1, a2, a1
    and a0, a1, a0
    sw a1, 0x7C(s0)
    and v1, a0, v1
    sw a0, 0x7C(s0)
    sw v1, 0x7C(s0)
L002810FC:
    lw a0, 0x7C(s0)
L00281100:
    lui v1, 0x8
    and v1, a0, v1
    bnel v1, zero, L0028127C
    ld ra, 0x30(sp)
    andi v1, a0, 0x1
    bnel v1, zero, L00281148
    lw v1, 0x7C(s0)
    lw a0, 0x28(s0)
    lui v1, 0x2
    sw a0, 0x20(s0)
    lw a0, 0x7C(s0)
    ori a0, a0, 0x1
    or v1, a0, v1
    sw a0, 0x7C(s0)
    sw v1, 0x7C(s0)
    ori v1, v1, 0x8000
    sw v1, 0x7C(s0)
    lw v1, 0x7C(s0)
L00281148:
    andi v1, v1, 0x80
    bnel v1, zero, L00281180
    lw a0, 0x7C(s0)
    lw a0, 0x44(s0)
    lui v1, 0x4
    sw a0, 0x24(s0)
    lw a0, 0x7C(s0)
    ori a0, a0, 0x80
    or v1, a0, v1
    sw a0, 0x7C(s0)
    sw v1, 0x7C(s0)
    ori v1, v1, 0x8000
    sw v1, 0x7C(s0)
    lw a0, 0x7C(s0)
L00281180:
    addiu v1, zero, 0x3E
    andi a0, a0, 0x3E
    beql a0, v1, L00281224
    lw a0, 0x7C(s0)
    jal func_0028D560
    daddu a0, s0, zero
    lwc1 $f0, 0x2C(s0)
    addiu a0, sp, 0x54
    addiu a1, sp, 0x50
    swc1 $f0, 0x54(sp)
    lwc1 $f0, 0x30(s0)
    jal func_0028F730
    swc1 $f0, 0x50(sp)
    jal func_0028F7B0
    nop
    lwc1 $f2, 0x14(s1)
    lwc1 $f1, 0x50(sp)
    lwc1 $f12, 0x54(sp)
    div.s $f0, $f0, $f2
    nop
    mul.s $f13, $f1, $f0
    jal func_0028D690
    swc1 $f13, 0x50(sp)
    jal func_0028D670
    nop
    jal func_0028DB90
    lwc1 $f12, 0x34(s0)
    lwc1 $f13, 0x3C(s0)
    jal func_0028DD60
    lwc1 $f12, 0x38(s0)
    jal func_0028D5D0
    nop
    lw a0, 0x7C(s0)
    lui v1, 0x1
    ori a0, a0, 0x3E
    or v1, a0, v1
    sw a0, 0x7C(s0)
    sw v1, 0x7C(s0)
    ori v1, v1, 0x8000
    sw v1, 0x7C(s0)
    lw a0, 0x7C(s0)
L00281224:
    lui v1, 0x8
    or v1, a0, v1
    sw v1, 0x7C(s0)
    lwc1 $f0, 0x6C(sp)
    lw v1, 0x8C(s0)
    swc1 $f0, 0x0(v1)
    lwc1 $f0, 0x68(sp)
    lw v1, 0x8C(s0)
    swc1 $f0, 0x4(v1)
    lwc1 $f0, 0x64(sp)
    lw v1, 0x8C(s0)
    swc1 $f0, 0x8(v1)
    lwc1 $f0, 0x60(sp)
    lw v1, 0x8C(s0)
    swc1 $f0, 0xC(v1)
    lwc1 $f0, 0x5C(sp)
    lw v1, 0x8C(s0)
    swc1 $f0, 0x10(v1)
    lw v1, 0x8C(s0)
    lwc1 $f0, 0x58(sp)
    swc1 $f0, 0x14(v1)
    ld ra, 0x30(sp)
L0028127C:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

