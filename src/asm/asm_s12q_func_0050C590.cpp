/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void func_001ED970(void);
extern "C" void func_0034E2A0(void);
extern "C" void Mainframe_PlayAnimation(void);
extern "C" void KeyNavi_PlayClose(void);
extern "C" void func_003E83D0(void);
extern "C" void func_003E84E0(void);
extern "C" void func_003E85F0(void);
extern "C" void func_004BE910(void);
extern "C" void func_0050F4A0(void);
extern "C" void func_0050F980(void);
extern "C" void func_00513B40(void);
extern "C" void func_005142D0(void);
extern "C" void func_00515410(void);
extern "C" void func_00515440(void);
extern "C" void func_00515470(void);
extern "C" void func_005154D0(void);
extern "C" void func_00515500(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0050C590(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu s0, v0, zero
    jal func_00515410
    daddu a0, s0, zero
    beql v0, zero, L0050C864
    daddu a0, s0, zero
    lw v1, -0x5368(gp)
    bnel v1, zero, L0050C618
    lw v1, -0x5368(gp)
    lb v1, -0x536C(gp)
    bnez v1, L0050C608
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, -0x3F70
    addiu v1, zero, 0x1
    sb v1, -0x536C(gp)
L0050C608:
    lui v1, 0x87
    addiu v1, v1, 0x4500
    sw v1, -0x5368(gp)
    lw v1, -0x5368(gp)
L0050C618:
    lb v1, 0x14(v1)
    beql v1, zero, L0050C834
    daddu a0, s1, zero
    lbu a2, 0x95(s1)
    addiu a1, zero, 0x2
    bnel a2, a1, L0050C66C
    lw a0, 0x98(s1)
    lw v0, 0x98(s1)
    bnel v0, a1, L0050C65C
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    daddu a0, s1, zero
    sb v0, 0x15A(s1)
    jal func_00513B40
    addiu a1, zero, 0x7
    b L0050CA6C
    ld ra, 0x20(sp)
L0050C65C:
    jal func_00513B40
    addiu a1, zero, 0x3
    b L0050CA68
    nop
L0050C66C:
    bnel a0, zero, L0050C730
    addiu v1, zero, 0x1
    addiu v0, a2, -0x9
    sltiu at, v0, 0x2
    beql at, zero, L0050C6B8
    addiu v0, zero, 0x8
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0xD
    addiu a3, zero, 0x1
    daddu a0, s0, zero
    sb a3, 0x159(s1)
    daddu a1, zero, zero
    jal func_004BE910
    addiu a2, zero, 0x14
    jal func_003E85F0
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C6B8:
    bnel a2, v0, L0050C70C
    daddu a0, s1, zero
    lbu v0, 0x15D(s1)
    beql v0, zero, L0050C6E8
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0x16
    jal func_0050F4A0
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C6E8:
    jal func_00513B40
    addiu a1, zero, 0xE
    daddu a0, s1, zero
    jal func_005142D0
    daddu a1, zero, zero
    jal func_003E83D0
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C70C:
    jal func_00513B40
    addiu a1, zero, 0xE
    daddu a0, s1, zero
    jal func_005142D0
    daddu a1, zero, zero
    jal func_003E83D0
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C730:
    bne a0, v1, L0050C7B4
    nop
    addiu v0, zero, 0x3
    beql a2, v0, L0050C760
    daddu a0, s1, zero
    addiu v0, zero, 0x4
    beq a2, v0, L0050C75C
    nop
    addiu v0, zero, 0x8
    bnel a2, v0, L0050C784
    daddu a0, s1, zero
L0050C75C:
    daddu a0, s1, zero
L0050C760:
    jal func_00513B40
    addiu a1, zero, 0xE
    daddu a0, s1, zero
    jal func_005142D0
    daddu a1, zero, zero
    jal func_003E83D0
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C784:
    jal func_00513B40
    addiu a1, zero, 0x18
    jal func_0050F980
    daddu a0, s1, zero
    lui a1, 0x81
    daddu a0, s1, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C7B4:
    bnel a0, a1, L0050C7F0
    addiu v1, zero, 0x3
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0x18
    jal func_0050F980
    daddu a0, s1, zero
    lui a1, 0x81
    daddu a0, s1, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C7F0:
    bne a0, v1, L0050CA68
    nop
    addiu v0, a2, -0x3
    sltiu at, v0, 0x2
    beql at, zero, L0050C814
    daddu a0, s1, zero
    jal func_0034E2A0
    lw a0, -0x4BF0(gp)
    daddu a0, s1, zero
L0050C814:
    jal func_00513B40
    addiu a1, zero, 0x18
    lui a1, 0x81
    daddu a0, s1, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    b L0050CA68
    nop
L0050C834:
    jal func_00513B40
    addiu a1, zero, 0x18
    jal func_0050F980
    daddu a0, s1, zero
    lui a1, 0x81
    daddu a0, s1, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C864:
    jal func_00515440
    nop
    beql v0, zero, L0050C8E0
    daddu a0, s0, zero
    lbu v0, 0x95(s1)
    addiu v0, v0, -0x9
    sltiu at, v0, 0x2
    beql at, zero, L0050C8B0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0xE
    daddu a0, s1, zero
    jal func_005142D0
    daddu a1, zero, zero
    jal func_003E83D0
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C8B0:
    jal func_00513B40
    addiu a1, zero, 0x18
    jal func_0050F980
    daddu a0, s1, zero
    lui a1, 0x81
    daddu a0, s1, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C8E0:
    jal func_00515470
    nop
    beql v0, zero, L0050CA28
    daddu a0, s0, zero
    lw v0, -0x5368(gp)
    bnel v0, zero, L0050C948
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L0050C938
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, -0x3F70
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L0050C938:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L0050C948:
    lb v0, 0x14(v0)
    beql v0, zero, L0050C9F8
    daddu a0, s1, zero
    lw v1, 0x98(s1)
    addiu v0, zero, 0x3
    bnel v1, v0, L0050C998
    addiu v0, zero, 0x2
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0x18
    jal func_0050F980
    daddu a0, s1, zero
    lui a1, 0x81
    daddu a0, s1, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C998:
    bnel v1, v0, L0050C9D4
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0x18
    jal func_0050F980
    daddu a0, s1, zero
    lui a1, 0x81
    daddu a0, s1, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C9D4:
    jal func_00513B40
    addiu a1, zero, 0xE
    daddu a0, s1, zero
    jal func_005142D0
    daddu a1, zero, zero
    jal func_003E84E0
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050C9F8:
    jal func_00513B40
    addiu a1, zero, 0x18
    jal func_0050F980
    daddu a0, s1, zero
    lui a1, 0x81
    daddu a0, s1, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s1, zero
    b L0050CA68
    nop
L0050CA28:
    jal func_005154D0
    nop
    beql v0, zero, L0050CA4C
    daddu a0, s0, zero
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0x1
    b L0050CA68
    nop
L0050CA4C:
    jal func_00515500
    nop
    beqz v0, L0050CA68
    nop
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0x2
L0050CA68:
    ld ra, 0x20(sp)
L0050CA6C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

