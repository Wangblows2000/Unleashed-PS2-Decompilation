/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00217440(void);
extern "C" void func_00217990(void);
extern "C" void func_00217B10(void);
extern "C" void func_00218A70(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003A6B30(void);
extern "C" void func_003A6B80(void);
extern "C" void func_003DDB30(void);
extern "C" void func_003E43A0(void);
extern "C" void func_003E43E0(void);
extern "C" void func_00420340(void);
extern "C" void func_00420460(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003DDC80(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lbu a1, 0x8D8(a0)
    dsll32 v1, a1, 27
    dsrl32 v1, v1, 31
    beqz v1, L003DDCC4
    daddu s1, a0, zero
    addiu v1, zero, -0x9
    daddiu a0, zero, 0x8
    and v1, a1, v1
    or v1, v1, a0
    b L003DE024
    sb v1, 0x8D8(s1)
L003DDCC4:
    dsll32 v1, a1, 29
    dsrl32 v1, v1, 31
    beql v1, zero, L003DDCEC
    addiu a1, zero, 0x1
    addiu v1, zero, -0x9
    daddiu a0, zero, 0x8
    and v1, a1, v1
    or v1, v1, a0
    b L003DE024
    sb v1, 0x8D8(s1)
L003DDCEC:
    jal func_003DDB30
    nop
    lw s0, 0x918(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, sp, 0xD0
    addiu a1, a1, 0x48F0
    addiu a2, a2, 0x48A0
    jal func_00681230
    addiu a3, s0, 0x1
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217440
    addiu a2, a2, 0x4960
    beql v0, zero, L003DE028
    ld ra, 0x40(sp)
    daddu a0, s1, zero
    jal func_003E43A0
    daddu a1, s0, zero
    jal func_00420340
    daddu s2, v0, zero
    lbu a2, 0x90C(s1)
    andi a3, s2, 0xFF
    daddu a1, v0, zero
    jal func_00420460
    addiu a0, sp, 0x50
    addiu a2, sp, 0x50
    addiu a1, sp, 0xA0
    addiu a0, zero, 0x6
L003DDD64:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003DDD64
    addiu a1, a1, 0x8
    daddu a1, s0, zero
    jal func_003E43E0
    daddu a0, s1, zero
    addiu v1, zero, 0x2
    bnel v0, v1, L003DDE28
    lui a3, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF8
    addiu a1, s1, 0x4FC
    addiu a2, sp, 0xD0
    addiu a3, a3, 0x49C0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217990
    addiu a2, a2, 0x49D0
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217990
    addiu a2, a2, 0x49E0
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217990
    addiu a2, a2, 0x49F0
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217990
    addiu a2, a2, 0x4A00
    b L003DE024
    nop
L003DDE28:
    addiu a0, sp, 0xF0
    addiu a1, s1, 0x4FC
    addiu a2, sp, 0xD0
    addiu a3, a3, 0x4A10
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217B10
    addiu a2, a2, 0x49D0
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217B10
    addiu a2, a2, 0x49E0
    lbu v0, 0xA0(sp)
    andi s0, v0, 0x3
    bnez s0, L003DDED8
    daddiu v1, zero, 0x1
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L003DDEC0
    lwc1 $f1, 0xA4(sp)
    lwc1 $f1, 0xC8(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L003DDED8
    nop
    b L003DDED8
    daddu v1, zero, zero
L003DDEC0:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L003DDED8
    nop
    daddu v1, zero, zero
L003DDED8:
    beql v1, zero, L003DDEFC
    lui a2, 0x7F
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217B10
    addiu a2, a2, 0x4A20
    b L003DDF14
    lui a2, 0x7F
L003DDEFC:
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217990
    addiu a2, a2, 0x4A20
    b L003DE024
    nop
L003DDF14:
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217B10
    addiu a2, a2, 0x49F0
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    jal func_00217B10
    addiu a2, a2, 0x4A00
    addiu v0, zero, 0x4
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    subu a3, v0, s0
    addiu a1, sp, 0xD0
    jal func_00218A70
    addiu a2, a2, 0x49F0
    beql s0, zero, L003DDF7C
    lui a2, 0x7F
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    addiu a2, a2, 0x4A00
    jal func_00218A70
    addiu a3, zero, 0x1
    b L003DDF94
    lbu v0, 0xA0(sp)
L003DDF7C:
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    addiu a2, a2, 0x4A00
    jal func_00218A70
    daddu a3, zero, zero
    lbu v0, 0xA0(sp)
L003DDF94:
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L003DDFD0
    lwc1 $f20, 0xA4(sp)
    lwc1 $f20, 0xC8(sp)
    lhu s2, 0xCC(sp)
    daddu a0, s1, zero
    jal func_003A6B30
    mov.s $f12, $f20
    mov.s $f12, $f20
    daddu s0, v0, zero
    jal func_003A6B80
    daddu a0, s1, zero
    b L003DDFF0
    nop
L003DDFD0:
    lhu s2, 0xB0(sp)
    daddu a0, s1, zero
    jal func_003A6B30
    mov.s $f12, $f20
    mov.s $f12, $f20
    daddu s0, v0, zero
    jal func_003A6B80
    daddu a0, s1, zero
L003DDFF0:
    lui a1, 0x7F
    daddu a2, v0, zero
    daddu a3, s0, zero
    daddu t0, s2, zero
    addiu a0, sp, 0x80
    jal func_00681230
    addiu a1, a1, 0x4A30
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, sp, 0xD0
    addiu a2, a2, 0x4A40
    jal func_00218D20
    addiu a3, sp, 0x80
L003DE024:
    ld ra, 0x40(sp)
L003DE028:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

