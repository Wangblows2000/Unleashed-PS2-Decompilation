/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_001ED790(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00312420(void);
extern "C" void func_0038A810(void);
extern "C" void func_003B4930(void);
extern "C" void func_003B4C50(void);
extern "C" void func_003B4E00(void);
extern "C" void func_00445720(void);
#pragma schedule off
extern "C" asm void func_003B4FE0(void) {
    addiu sp, sp, -0xC0
    daddu a1, zero, zero
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu a0, v0, zero
    beql a0, zero, L003B52C4
    ld ra, 0x30(sp)
    lui v0, 0x85
    sw zero, 0x40(sp)
    addiu v0, v0, 0x6388
    sw v0, 0x4C(sp)
    lw t9, 0x1C(a0)
    lw t9, 0xA8(t9)
    jalr ra, t9
    addiu a1, sp, 0x40
    lw v1, 0x50(s2)
    lw v0, 0x5C(sp)
    lw s1, 0xAF4(v1)
    lbu s0, 0xAE0(v1)
    sw v0, 0xAF4(v1)
    lw v1, 0x58(sp)
    lw v0, 0x50(s2)
    sw v1, 0xAF8(v0)
    lw v1, 0x60(sp)
    lw v0, 0x50(s2)
    sw v1, 0xAFC(v0)
    lwc1 $f0, 0x6C(sp)
    lw v0, 0x50(s2)
    swc1 $f0, 0xB1C(v0)
    lwc1 $f0, 0x70(sp)
    lw v0, 0x50(s2)
    swc1 $f0, 0xB20(v0)
    lbu v1, 0x50(sp)
    lw v0, 0x50(s2)
    jal func_0038A810
    sb v1, 0xAE0(v0)
    bnel v0, zero, L003B50A0
    lbu v0, 0x50(sp)
    lui v1, 0x85
    addiu v1, v1, -0x59D0
    b L003B52C0
    sw v1, 0x4C(sp)
L003B50A0:
    andi v1, s0, 0xFF
    beql v1, v0, L003B50B8
    lw v0, 0x5C(sp)
    jal func_003B4C50
    lw a0, 0x50(s2)
    lw v0, 0x5C(sp)
L003B50B8:
    sltu at, s1, v0
    beql at, zero, L003B5198
    lw a0, 0x50(s2)
    lw s0, 0x50(s2)
    lui a1, 0x7F
    addiu a0, sp, 0xB0
    addiu a1, a1, 0x1110
    lw v1, 0xAF4(s0)
    lw v0, 0xAF8(s0)
    jal func_000DCC90
    subu s1, v1, v0
    addiu v0, s1, 0x30
    addiu a0, sp, 0xB0
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0xB0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B510C
    addiu a3, sp, 0xB1
    lw a3, 0xB8(sp)
L003B510C:
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    addiu a0, sp, 0xA8
    addiu a2, a2, 0x638
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    lw v0, 0xB0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B5150
    addiu a3, sp, 0xB1
    lw a3, 0xB8(sp)
L003B5150:
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    addiu a0, sp, 0xA0
    addiu a2, a2, 0x658
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_00445720
    lw a0, 0x50(s2)
    lw a0, 0x50(s2)
L003B5198:
    jal func_003B4930
    nop
    lw s0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x86C(s0)
    jal func_002173B0
    addiu a1, a1, 0x638
    beql v0, zero, L003B52AC
    lw a0, 0x50(s2)
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x638
    jal func_00217440
    addiu a2, a2, -0x128
    beqz v0, L003B52A8
    nop
    lw v1, 0xAF4(s0)
    lui a1, 0x7F
    lw v0, 0xAF8(s0)
    addiu a0, sp, 0x90
    addiu a1, a1, 0x1110
    jal func_000DCC90
    subu s1, v1, v0
    addiu v0, s1, 0x30
    addiu a0, sp, 0x90
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B5220
    addiu a3, sp, 0x91
    lw a3, 0x98(sp)
L003B5220:
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    addiu a0, sp, 0x88
    addiu a2, a2, 0x638
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B5264
    addiu a3, sp, 0x91
    lw a3, 0x98(sp)
L003B5264:
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    addiu a0, sp, 0x80
    addiu a2, a2, 0x658
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_003B4C50
    daddu a0, s0, zero
L003B52A8:
    lw a0, 0x50(s2)
L003B52AC:
    jal func_003B4E00
    nop
    lui v1, 0x85
    addiu v1, v1, -0x59D0
    sw v1, 0x4C(sp)
L003B52C0:
    ld ra, 0x30(sp)
L003B52C4:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

