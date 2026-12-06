/* ASM FALLBACK: C attempts did not reproduce the original */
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
extern "C" void func_000F6240(void);
extern "C" void func_000F6A30(void);
extern "C" void func_001DA790(void);
extern "C" void func_001F8830(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F97A0(void);
extern "C" void CVector_Construct36(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void func_002CA990(void) {
    addiu sp, sp, -0x160
    lui v1, 0x7C
    sd ra, 0x20(sp)
    lui v0, 0x7C
    sq s1, 0x10(sp)
    addiu a1, sp, 0xB0
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lwc1 $f0, 0x2DC0(v1)
    sw zero, 0xB0(sp)
    lwc1 $f2, 0x2DC4(v0)
    sw zero, 0xB8(sp)
    lui v1, 0x7C
    lwc1 $f1, 0x2DC8(v1)
    lui v0, 0x7C
    swc1 $f0, 0x130(sp)
    lwc1 $f0, 0x2DCC(v0)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    sw v1, 0xBC(sp)
    swc1 $f2, 0x134(sp)
    sw v0, 0xB4(sp)
    swc1 $f1, 0x138(sp)
    swc1 $f0, 0x13C(sp)
    lwc1 $f12, 0x18(s1)
    jal func_001F8B20
    addiu a0, sp, 0xC0
    addiu a0, sp, 0x130
    jal func_001F8830
    addiu a1, sp, 0xC0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw zero, 0x94(sp)
    sw v1, 0xBC(sp)
    addiu a0, sp, 0xA0
    sw v1, 0x9C(sp)
    sw v0, 0x90(sp)
    sw zero, 0x98(sp)
    lwc1 $f12, 0x1C(s1)
    jal func_001F8B20
    addiu a1, sp, 0x90
    addiu a0, sp, 0x130
    jal func_001F8830
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x78
    sw v0, 0x9C(sp)
    jal func_00517E30
    sw v0, 0x4C(sp)
    addiu a0, sp, 0x50
    jal func_001F8A30
    addiu a1, sp, 0x130
    addiu a0, sp, 0x120
    addiu a1, sp, 0x50
    jal func_001DA790
    addiu a2, sp, 0x40
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    lw v1, 0x20(s1)
    lw v1, 0x0(v1)
    beql v1, zero, L002CAAA0
    daddu s0, zero, zero
    lw s0, 0x0(v1)
L002CAAA0:
    bnel s0, zero, L002CAAB8
    lw v0, 0x54(s1)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L002CAC60
    sw v1, 0x12C(sp)
L002CAAB8:
    sw v0, 0x170(s0)
    lwc1 $f12, 0x5C(s1)
    lwc1 $f13, 0x58(s1)
    jal func_000F6240
    daddu a0, s0, zero
    jal func_000E6290
    addiu a0, sp, 0xE0
    jal func_000E6280
    addiu a0, sp, 0xE0
    jal func_000E6270
    addiu a0, sp, 0xE0
    jal CVector_Construct36
    addiu a0, sp, 0xE0
    jal func_000E6260
    addiu a0, sp, 0xE0
    jal func_000E6220
    addiu a0, sp, 0xE0
    jal func_000E61D0
    addiu a0, sp, 0xE0
    jal func_000E6190
    addiu a0, sp, 0xE0
    jal func_000E6150
    addiu a0, sp, 0xE0
    jal func_000E6110
    addiu a0, sp, 0xE0
    jal func_000E6100
    addiu a0, sp, 0xE0
    jal func_000E60E0
    addiu a0, sp, 0xE0
    jal func_000E60D0
    addiu a0, sp, 0xE0
    jal func_000E6090
    addiu a0, sp, 0xE0
    jal func_000E6060
    addiu a0, sp, 0xE0
    jal func_000E6010
    addiu a0, sp, 0xE0
    jal func_000E5FD0
    addiu a0, sp, 0xE0
    jal func_000E5FA0
    addiu a0, sp, 0xE0
    addiu a0, sp, 0x150
    addiu a1, sp, 0x120
    jal func_001F97A0
    sw zero, 0xD4(sp)
    lwc1 $f2, 0x150(sp)
    lui v0, 0x85
    lwc1 $f1, 0x154(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x158(sp)
    addiu a0, sp, 0x140
    swc1 $f2, 0xE0(sp)
    addiu a1, sp, 0x30
    swc1 $f1, 0xE4(sp)
    swc1 $f0, 0xE8(sp)
    lwc1 $f0, 0x60(s1)
    swc1 $f0, 0xEC(sp)
    lwc1 $f0, 0x64(s1)
    swc1 $f0, 0xF0(sp)
    lwc1 $f0, 0x68(s1)
    swc1 $f0, 0xF4(sp)
    sw v0, 0x3C(sp)
    sw zero, 0x30(sp)
    sw zero, 0x34(sp)
    jal func_001F97A0
    sw zero, 0x38(sp)
    lwc1 $f0, 0x140(sp)
    lui v0, 0x85
    lwc1 $f1, 0x144(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x3C(sp)
    mtc1 zero, $f12
    swc1 $f0, 0xF8(sp)
    daddu a0, s0, zero
    lwc1 $f0, 0x148(sp)
    daddu a1, zero, zero
    addiu a2, sp, 0xD0
    daddu a3, zero, zero
    swc1 $f1, 0xFC(sp)
    jal func_000F6A30
    swc1 $f0, 0x100(sp)
    lw a2, 0x340(s0)
    addiu a3, sp, 0xE0
    lw v1, 0xD0(sp)
    addiu a1, zero, 0x8
    sll a0, a2, 2
    addu a0, a0, a2
    sll a0, a0, 4
    addu a0, s0, a0
    sw v1, 0x200(a0)
    addiu v1, a0, 0x200
    addiu a2, v1, 0x10
    lw v1, 0xD4(sp)
    sw v1, 0x204(a0)
L002CAC30:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L002CAC30
    addiu a2, a2, 0x8
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xFC(sp)
    sw v1, 0x12C(sp)
L002CAC60:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

