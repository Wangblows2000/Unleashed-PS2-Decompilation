/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DD520(void);
extern "C" void func_000DD5C0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_000FD9C0(void);
extern "C" void func_001EE080(void);
extern "C" void func_001EE090(void);
extern "C" void func_001EE170(void);
extern "C" void func_003B74E0(void);
extern "C" void func_0044E3A0(void);
extern "C" void func_0044E4D0(void);
extern "C" void TItemGet_Construct(void);
extern "C" void func_00450540(void);
extern "C" void func_004505F0(void);
extern "C" void func_00450640(void);
extern "C" void func_004506B0(void);
extern "C" void func_00450720(void);
extern "C" void func_00450750(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_0044E850(void) {
    addiu sp, sp, -0x70
    addiu v0, zero, 0x4AC
    sd ra, 0x50(sp)
    addiu a2, zero, 0x1
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lw a0, 0x4(a0)
    lhu v1, 0x134(a0)
    beq v1, v0, L0044ED50
    addiu s2, a0, 0x134
    addiu v0, zero, 0x476
    beql v1, v0, L0044EB9C
    dsll32 v0, a2, 24
    addiu v0, zero, 0x462
    beql v1, v0, L0044EB10
    dsll32 v0, a2, 24
    addiu v0, zero, 0x45C
    beql v1, v0, L0044EA38
    dsll32 v0, a2, 24
    addiu v0, zero, 0x454
    beql v1, v0, L0044E9D0
    dsll32 v0, a2, 24
    addiu v0, zero, 0x44C
    beql v1, v0, L0044E954
    dsll32 v0, a2, 24
    addiu v0, zero, 0x447
    beql v1, v0, L0044E904
    dsll32 v0, a2, 24
    beql v1, zero, L0044E8E0
    addiu a0, a0, 0x124
    b L0044ED68
    sh zero, 0x0(s2)
L0044E8E0:
    jal func_0067ECC8
    daddu a1, zero, zero
    jal func_0044E4D0
    daddu a0, s0, zero
    b L0044E91C
    lw v1, 0x4(s0)
L0044E8F8:
    daddu a2, zero, zero
    sh v0, 0x0(s2)
    dsll32 v0, a2, 24
L0044E904:
    dsra32 v0, v0, 24
    bnez v0, L0044E918
    nop
    b L0044ED6C
    addiu v0, zero, 0x1
L0044E918:
    lw v1, 0x4(s0)
L0044E91C:
    lbu v0, 0x124(v1)
    bnel v0, zero, L0044E8F8
    addiu v0, zero, 0x447
    addiu a0, v1, 0x84
    addiu a1, zero, 0x11
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    b L0044E96C
    lw v0, 0x4(s0)
L0044E948:
    daddu a2, zero, zero
    sh v0, 0x0(s2)
    dsll32 v0, a2, 24
L0044E954:
    dsra32 v0, v0, 24
    bnez v0, L0044E968
    nop
    b L0044ED6C
    addiu v0, zero, 0x1
L0044E968:
    lw v0, 0x4(s0)
L0044E96C:
    jal func_000FD610
    addiu a0, v0, 0x84
    beql v0, zero, L0044E99C
    daddu v0, zero, zero
    lw v0, 0x4(s0)
    jal func_000FD720
    addiu a0, v0, 0x84
    beqz v0, L0044E998
    nop
    b L0044E99C
    daddiu v0, zero, 0x1
L0044E998:
    daddu v0, zero, zero
L0044E99C:
    beql v0, zero, L0044E948
    addiu v0, zero, 0x44C
    lw a0, 0x4(s0)
    addiu a1, zero, 0xF
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    b L0044E9E8
    lw a0, 0x4(s0)
L0044E9C4:
    daddu a2, zero, zero
    sh v0, 0x0(s2)
    dsll32 v0, a2, 24
L0044E9D0:
    dsra32 v0, v0, 24
    bnez v0, L0044E9E4
    nop
    b L0044ED6C
    addiu v0, zero, 0x1
L0044E9E4:
    lw a0, 0x4(s0)
L0044E9E8:
    jal func_000FD610
    nop
    beql v0, zero, L0044EA14
    daddu v0, zero, zero
    jal func_000FD720
    lw a0, 0x4(s0)
    beqz v0, L0044EA10
    nop
    b L0044EA14
    daddiu v0, zero, 0x1
L0044EA10:
    daddu v0, zero, zero
L0044EA14:
    beql v0, zero, L0044E9C4
    addiu v0, zero, 0x454
    jal func_0044E3A0
    daddu a0, s0, zero
    b L0044EA50
    lw a0, -0x5028(gp)
L0044EA2C:
    daddu a2, zero, zero
    sh v0, 0x0(s2)
    dsll32 v0, a2, 24
L0044EA38:
    dsra32 v0, v0, 24
    bnez v0, L0044EA4C
    nop
    b L0044ED6C
    addiu v0, zero, 0x1
L0044EA4C:
    lw a0, -0x5028(gp)
L0044EA50:
    jal func_001EE080
    nop
    daddu s1, v0, zero
    lw v0, 0x4(s0)
    lw s4, 0xB8(v0)
    b L0044EAC8
    daddu s3, zero, zero
L0044EA6C:
    jal func_001EE090
    daddu a1, s3, zero
    lhu v1, 0x0(v0)
    addiu v0, zero, 0xB
    beql v1, v0, L0044EABC
    dsll32 v0, s4, 0
    dsll32 a0, s4, 0
    jal func_000FD610
    dsra32 a0, a0, 0
    beql v0, zero, L0044EAD8
    daddu v0, zero, zero
    dsll32 a0, s4, 0
    jal func_000FD720
    dsra32 a0, a0, 0
    bnez v0, L0044EAB8
    nop
    daddu v0, zero, zero
    b L0044EAD8
    nop
L0044EAB8:
    dsll32 v0, s4, 0
L0044EABC:
    addiu s3, s3, 0x1
    dsra32 v0, v0, 0
    addiu s4, v0, 0x2C
L0044EAC8:
    sltu v0, s3, s1
    bnel v0, zero, L0044EA6C
    lw a0, -0x5028(gp)
    daddiu v0, zero, 0x1
L0044EAD8:
    beql v0, zero, L0044EA2C
    addiu v0, zero, 0x45C
    lw v0, 0x4(s0)
    addiu a1, zero, 0x1E
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0x2C
    b L0044EB28
    lw v0, 0x4(s0)
L0044EB04:
    daddu a2, zero, zero
    sh v0, 0x0(s2)
    dsll32 v0, a2, 24
L0044EB10:
    dsra32 v0, v0, 24
    bnez v0, L0044EB24
    nop
    b L0044ED6C
    addiu v0, zero, 0x1
L0044EB24:
    lw v0, 0x4(s0)
L0044EB28:
    jal func_000FD610
    addiu a0, v0, 0x2C
    beql v0, zero, L0044EB58
    daddu v0, zero, zero
    lw v0, 0x4(s0)
    jal func_000FD720
    addiu a0, v0, 0x2C
    beqz v0, L0044EB54
    nop
    b L0044EB58
    daddiu v0, zero, 0x1
L0044EB54:
    daddu v0, zero, zero
L0044EB58:
    beql v0, zero, L0044EB04
    addiu v0, zero, 0x462
    jal func_000DD5C0
    addiu a0, zero, 0x1E
    lw v0, 0x4(s0)
    addiu a1, zero, 0xB27
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0x58
    b L0044EBB4
    lw v0, 0x4(s0)
L0044EB8C:
    addiu v0, zero, 0x476
L0044EB90:
    daddu a2, zero, zero
    sh v0, 0x0(s2)
    dsll32 v0, a2, 24
L0044EB9C:
    dsra32 v0, v0, 24
    bnez v0, L0044EBB0
    nop
    b L0044ED6C
    addiu v0, zero, 0x1
L0044EBB0:
    lw v0, 0x4(s0)
L0044EBB4:
    jal func_000FD610
    addiu a0, v0, 0x58
    beql v0, zero, L0044EB90
    addiu v0, zero, 0x476
    lw v0, 0x4(s0)
    jal func_000FD720
    addiu a0, v0, 0x58
    beqz v0, L0044EB8C
    nop
    lw v0, 0x4(s0)
    daddu a1, zero, zero
    jal func_000FD9C0
    addiu a0, v0, 0x58
    jal func_000DD520
    daddu a0, v0, zero
    lw v0, 0x4(s0)
    jal func_000FD190
    addiu a0, v0, 0x58
    jal func_000D6BD0
    addiu a0, zero, 0x114
    beqz v0, L0044EC7C
    daddu s1, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L0044EC64
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0044EC54
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x7C20
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0044EC54:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0044EC64:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a0, s1, zero
    jal TItemGet_Construct
    daddu a1, v0, zero
    daddu s1, v0, zero
L0044EC7C:
    lw v0, 0x4(s0)
    sw s1, 0x12C(v0)
    lw v0, 0x4(s0)
    lw a0, 0x12C(v0)
    jal func_00450640
    addiu a1, v0, 0x84
    lw a1, 0x4(s0)
    jal func_004506B0
    lw a0, 0x12C(a1)
    lw v0, 0x4(s0)
    lw a0, 0x12C(v0)
    jal func_00450720
    addiu a1, v0, 0x2C
    jal func_001EE080
    lw a0, -0x5028(gp)
    daddu s4, v0, zero
    lw v0, 0x4(s0)
    lw a0, 0x12C(v0)
    jal func_00450540
    daddu a1, s4, zero
    b L0044ED30
    daddu s3, zero, zero
L0044ECD4:
    jal func_001EE090
    daddu a1, s3, zero
    lw v1, 0x4(s0)
    daddu s1, v0, zero
    lhu a2, 0x0(v0)
    lhu a3, 0x2(v0)
    lw a0, 0x12C(v1)
    jal func_004505F0
    daddu a1, s3, zero
    lhu v1, 0x0(s1)
    addiu v0, zero, 0xB
    beql v1, v0, L0044ED30
    addiu s3, s3, 0x1
    lw v0, 0x4(s0)
    daddu a1, s3, zero
    jal func_003B74E0
    addiu a0, v0, 0xB0
    daddu a2, v0, zero
    lw v0, 0x4(s0)
    lw a0, 0x12C(v0)
    jal func_00450750
    daddu a1, s3, zero
    addiu s3, s3, 0x1
L0044ED30:
    sltu v0, s3, s4
    bnel v0, zero, L0044ECD4
    lw a0, -0x5028(gp)
    jal func_001EE170
    lw a0, -0x5028(gp)
    addiu v0, zero, 0x4AC
L0044ED48:
    daddu a2, zero, zero
    sh v0, 0x0(s2)
L0044ED50:
    dsll32 v0, a2, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L0044ED48
    addiu v0, zero, 0x4AC
    b L0044ED6C
    addiu v0, zero, 0x1
L0044ED68:
    addiu v0, zero, 0x3
L0044ED6C:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

