/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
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
extern "C" void func_00170A40(void);
extern "C" void func_001E6A40(void);
extern "C" void func_00266450(void);
extern "C" void func_00266480(void);
extern "C" void func_002664F0(void);
extern "C" void func_00266560(void);
extern "C" void func_002665B0(void);
extern "C" void func_00266610(void);
extern "C" void func_00266620(void);
extern "C" void func_00266640(void);
extern "C" void func_00266650(void);
extern "C" void func_002666B0(void);
extern "C" void func_002666F0(void);
extern "C" void func_00266760(void);
extern "C" void func_002667F0(void);
extern "C" void func_00266860(void);
extern "C" void CVector_Construct29(void);
extern "C" void func_002668F0(void);
extern "C" void func_00266900(void);
extern "C" void func_00266910(void);
extern "C" void CVector_Construct36(void);
extern "C" void func_00298800(void);
#pragma schedule off
extern "C" asm void func_0043F0B0(void) {
    addiu sp, sp, -0x180
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    jal func_00170A40
    sq s0, 0x0(sp)
    lw v1, -0x5288(gp)
    lw s1, 0x6F8(v1)
    beqz s1, L0043F49C
    daddu s2, v0, zero
    jal func_001E6A40
    daddu a0, s2, zero
    daddu s0, v0, zero
    jal func_000E6290
    addiu a0, sp, 0x140
    jal func_000E6280
    addiu a0, sp, 0x140
    jal func_000E6270
    addiu a0, sp, 0x140
    jal CVector_Construct36
    addiu a0, sp, 0x140
    jal func_000E6260
    addiu a0, sp, 0x140
    jal func_000E6220
    addiu a0, sp, 0x140
    jal func_000E61D0
    addiu a0, sp, 0x140
    jal func_000E6190
    addiu a0, sp, 0x140
    jal func_000E6150
    addiu a0, sp, 0x140
    jal func_000E6110
    addiu a0, sp, 0x140
    jal func_000E6100
    addiu a0, sp, 0x140
    jal func_000E60E0
    addiu a0, sp, 0x140
    jal func_000E60D0
    addiu a0, sp, 0x140
    jal func_000E6090
    addiu a0, sp, 0x140
    jal func_000E6060
    addiu a0, sp, 0x140
    jal func_000E6010
    addiu a0, sp, 0x140
    jal func_000E5FD0
    addiu a0, sp, 0x140
    jal func_000E5FA0
    addiu a0, sp, 0x140
    addiu v0, zero, 0xF
    sw zero, 0x130(sp)
    sw v0, 0x134(sp)
    sw zero, 0x140(sp)
    addiu v0, zero, 0x3
    lw v1, 0x0(s0)
    beql v1, v0, L0043F1C4
    addiu v0, zero, 0x2
    addiu v0, zero, 0x1
    beql v1, v0, L0043F1C8
    sw v0, 0x140(sp)
    addiu v0, zero, 0x2
    beql v1, v0, L0043F1C8
    sw zero, 0x140(sp)
    b L0043F1CC
    lw v1, 0x130(sp)
L0043F1C4:
    sw v0, 0x140(sp)
L0043F1C8:
    lw v1, 0x130(sp)
L0043F1CC:
    addiu a0, sp, 0xF0
    lw v0, 0x134(sp)
    addiu a1, sp, 0x140
    sw v1, 0xE0(sp)
    jal func_00266910
    sw v0, 0xE4(sp)
    addiu a0, sp, 0xF0
    jal func_00266900
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_002668F0
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal CVector_Construct29
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266860
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_002667F0
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266760
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_002666F0
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_002666B0
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266650
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266640
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266620
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266610
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_002665B0
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266560
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_002664F0
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266480
    addiu a1, sp, 0x140
    addiu a0, sp, 0xF0
    jal func_00266450
    addiu a1, sp, 0x140
    lwc1 $f12, 0x70(s0)
    daddu a0, s1, zero
    addiu a1, zero, 0xF
    jal func_00298800
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    bnez s3, L0043F408
    sw v0, 0x10C(sp)
    lw v0, 0x190(s4)
    addiu a0, sp, 0xD0
    addiu a1, s4, 0x220
    addiu a2, s4, 0x160
    sw v0, 0x250(s4)
    lwc1 $f0, 0x150(s4)
    swc1 $f0, 0x210(s4)
    lwc1 $f0, 0x154(s4)
    swc1 $f0, 0x214(s4)
    lwc1 $f0, 0x158(s4)
    swc1 $f0, 0x218(s4)
    lwc1 $f0, 0x15C(s4)
    jal func_000DB420
    swc1 $f0, 0x21C(s4)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1A0
    sw v0, 0xDC(sp)
    addiu a2, s4, 0xE0
    lbu v0, 0x170(s4)
    sb v0, 0x230(s4)
    lwc1 $f0, 0x174(s4)
    swc1 $f0, 0x234(s4)
    lwc1 $f0, 0x178(s4)
    swc1 $f0, 0x238(s4)
    lwc1 $f0, 0x17C(s4)
    swc1 $f0, 0x23C(s4)
    lwc1 $f0, 0x180(s4)
    swc1 $f0, 0x240(s4)
    lw v0, 0x184(s4)
    jal func_000DB420
    sw v0, 0x244(s4)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1B0
    sw v0, 0xCC(sp)
    jal func_000DB420
    addiu a2, s4, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1C0
    sw v0, 0xBC(sp)
    jal func_000DB420
    addiu a2, s4, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1D0
    sw v0, 0xAC(sp)
    jal func_000DB420
    addiu a2, s4, 0x110
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1E0
    sw v0, 0x9C(sp)
    jal func_000DB420
    addiu a2, s4, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1F0
    sw v0, 0x8C(sp)
    jal func_000DB420
    addiu a2, s4, 0x130
    lui v1, 0x85
    lui v0, 0x4080
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    lbu v1, 0x140(s4)
    sb v1, 0x200(s4)
    sw v0, 0x260(s4)
    b L0043F410
    sw v0, 0x264(s4)
L0043F408:
    sw zero, 0x260(s4)
    sw zero, 0x264(s4)
L0043F410:
    jal func_001E6A40
    daddu a0, s2, zero
    lw v1, 0x0(v0)
    daddu s0, v0, zero
    addiu a0, sp, 0x60
    addiu a1, s4, 0x160
    addiu a2, s0, 0x50
    sw v1, 0x190(s4)
    lwc1 $f0, 0x40(v0)
    swc1 $f0, 0x150(s4)
    lwc1 $f0, 0x44(v0)
    swc1 $f0, 0x154(s4)
    lwc1 $f0, 0x48(v0)
    swc1 $f0, 0x158(s4)
    lwc1 $f0, 0x4C(v0)
    jal func_000DB420
    swc1 $f0, 0x15C(s4)
    lui a1, 0x85
    addiu v1, zero, 0x1
    addiu a1, a1, -0x5D40
    sw a1, 0x6C(sp)
    lbu a0, 0x60(s0)
    sb a0, 0x170(s4)
    lwc1 $f0, 0x64(s0)
    swc1 $f0, 0x174(s4)
    lwc1 $f0, 0x68(s0)
    swc1 $f0, 0x178(s4)
    lwc1 $f0, 0x6C(s0)
    swc1 $f0, 0x17C(s4)
    lwc1 $f0, 0x70(s0)
    swc1 $f0, 0x180(s4)
    lw a0, 0x74(s0)
    sw a0, 0x184(s4)
    sb v1, 0xC0(s4)
    sw a1, 0x15C(sp)
L0043F49C:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x180
}
#pragma schedule on

