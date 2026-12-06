/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000E9D30(void);
extern "C" void func_00162200(void);
extern "C" void CStateMachineBase_CStateBase_Construct(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_00170A40(void);
extern "C" void func_00184230(void);
extern "C" void func_001856D0(void);
#pragma schedule off
extern "C" asm void func_00173C80(void) {
    addiu sp, sp, -0x110
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00170A40
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    jal func_00184230
    daddu a0, s0, zero
    lwc1 $f1, -0x746C(gp)
    c.lt.s $f0, $f1
    bc1tl L00173EAC
    addiu a0, zero, 0x60
    jal func_000D6BD0
    addiu a0, zero, 0x5C
    beqz v0, L00173CEC
    daddu s3, v0, zero
    jal CStateMachineBase_CStateBase_Construct
    daddu a0, s3, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x4490
    addiu v0, v0, -0x4530
    sw v1, 0x0(s3)
    sw v0, 0x0(s3)
L00173CEC:
    addiu a0, zero, 0x20
    sw s3, 0x78(sp)
    addiu s2, sp, 0x78
    jal func_000D6BD0
    sw zero, 0x7C(sp)
    beql v0, zero, L00173D34
    sw v0, 0x7C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x44B0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s3, 0x18(v0)
    sw v0, 0x7C(sp)
L00173D34:
    bnel v0, zero, L00173D7C
    addiu a0, s2, 0x4
    beqz s3, L00173D58
    nop
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00173D58:
    lui v0, 0x85
    addiu a0, sp, 0x84
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x84(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x84(sp)
    addiu a0, s2, 0x4
L00173D7C:
    daddu a1, s3, zero
    jal func_000E9D30
    daddu a2, s3, zero
    lw v1, 0x78(sp)
    lw v0, 0x7C(sp)
    sw v1, 0x70(sp)
    beqz v0, L00173DAC
    sw v0, 0x74(sp)
    lw v1, 0x74(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00173DAC:
    addiu a1, s1, 0x5C
    addiu a0, sp, 0x68
    mtc1 zero, $f12
    jal func_00162200
    addiu a2, sp, 0x70
    lw s1, 0x6C(sp)
    beql s1, zero, L00173E10
    lw s1, 0x74(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00173E0C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00173E0C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00173E0C:
    lw s1, 0x74(sp)
L00173E10:
    beql s1, zero, L00173E5C
    lw s1, 0x7C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00173E58
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00173E58
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00173E58:
    lw s1, 0x7C(sp)
L00173E5C:
    beql s1, zero, L00174098
    daddu a0, s0, zero
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00174094
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00174094
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
    b L00174094
    nop
L00173EAC:
    jal func_000D6BD0
    nop
    beqz v0, L00173EDC
    daddu s3, v0, zero
    jal CStateMachineBase_CStateBase_Construct
    daddu a0, s3, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x4490
    addiu v0, v0, -0x4500
    sw v1, 0x0(s3)
    sw v0, 0x0(s3)
L00173EDC:
    addiu a0, zero, 0x20
    sw s3, 0x60(sp)
    addiu s2, sp, 0x60
    jal func_000D6BD0
    sw zero, 0x64(sp)
    beql v0, zero, L00173F24
    sw v0, 0x64(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x44D0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s3, 0x18(v0)
    sw v0, 0x64(sp)
L00173F24:
    bnel v0, zero, L00173F6C
    addiu a0, s2, 0x4
    beqz s3, L00173F48
    nop
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00173F48:
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x80(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x80(sp)
    addiu a0, s2, 0x4
L00173F6C:
    daddu a1, s3, zero
    jal func_000E9D30
    daddu a2, s3, zero
    lw v1, 0x60(sp)
    lw v0, 0x64(sp)
    sw v1, 0x58(sp)
    beqz v0, L00173F9C
    sw v0, 0x5C(sp)
    lw v1, 0x5C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00173F9C:
    addiu a1, s1, 0x5C
    addiu a0, sp, 0x50
    mtc1 zero, $f12
    jal func_00162200
    addiu a2, sp, 0x58
    lw s1, 0x54(sp)
    beql s1, zero, L00174000
    lw s1, 0x5C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00173FFC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00173FFC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00173FFC:
    lw s1, 0x5C(sp)
L00174000:
    beql s1, zero, L0017404C
    lw s1, 0x64(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00174048
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00174048
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00174048:
    lw s1, 0x64(sp)
L0017404C:
    beqz s1, L00174094
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00174094
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00174094
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00174094:
    daddu a0, s0, zero
L00174098:
    jal func_001856D0
    addiu a1, zero, 0x5
    lw s0, 0x4AC(s0)
    addiu a1, sp, 0x10C
    addiu a2, sp, 0x108
    addiu a3, zero, 0x80
    jal func_00167510
    daddu a0, s0, zero
    beql v0, zero, L001740D0
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0x10C(sp)
    lwc1 $f1, 0x108(sp)
    mul.s $f0, $f1, $f0
L001740D0:
    swc1 $f0, -0x746C(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x104
    addiu a2, sp, 0x100
    jal func_00167510
    addiu a3, zero, 0x81
    beql v0, zero, L00174100
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0x104(sp)
    lwc1 $f1, 0x100(sp)
    mul.s $f0, $f1, $f0
L00174100:
    swc1 $f0, -0x7468(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xFC
    addiu a2, sp, 0xF8
    jal func_00167510
    addiu a3, zero, 0x82
    beql v0, zero, L00174130
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xFC(sp)
    lwc1 $f1, 0xF8(sp)
    mul.s $f0, $f1, $f0
L00174130:
    swc1 $f0, -0x7464(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xF4
    addiu a2, sp, 0xF0
    jal func_00167510
    addiu a3, zero, 0x83
    beql v0, zero, L00174160
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xF4(sp)
    lwc1 $f1, 0xF0(sp)
    mul.s $f0, $f1, $f0
L00174160:
    swc1 $f0, -0x7460(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xEC
    addiu a2, sp, 0xE8
    jal func_00167510
    addiu a3, zero, 0x84
    beql v0, zero, L00174190
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xEC(sp)
    lwc1 $f1, 0xE8(sp)
    mul.s $f0, $f1, $f0
L00174190:
    swc1 $f0, -0x745C(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xE4
    addiu a2, sp, 0xE0
    jal func_00167510
    addiu a3, zero, 0x85
    beql v0, zero, L001741C0
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xE4(sp)
    lwc1 $f1, 0xE0(sp)
    mul.s $f0, $f1, $f0
L001741C0:
    swc1 $f0, -0x7458(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xDC
    addiu a2, sp, 0xD8
    jal func_00167510
    addiu a3, zero, 0x86
    beql v0, zero, L001741F0
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xDC(sp)
    lwc1 $f1, 0xD8(sp)
    mul.s $f0, $f1, $f0
L001741F0:
    swc1 $f0, -0x7454(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xD4
    addiu a2, sp, 0xD0
    jal func_00167510
    addiu a3, zero, 0x87
    beql v0, zero, L00174220
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xD4(sp)
    lwc1 $f1, 0xD0(sp)
    mul.s $f0, $f1, $f0
L00174220:
    swc1 $f0, -0x7450(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xCC
    addiu a2, sp, 0xC8
    jal func_00167510
    addiu a3, zero, 0x88
    beql v0, zero, L00174250
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xCC(sp)
    lwc1 $f1, 0xC8(sp)
    mul.s $f0, $f1, $f0
L00174250:
    swc1 $f0, -0x744C(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xC4
    addiu a2, sp, 0xC0
    jal func_00167510
    addiu a3, zero, 0x89
    beql v0, zero, L00174280
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xC4(sp)
    lwc1 $f1, 0xC0(sp)
    mul.s $f0, $f1, $f0
L00174280:
    swc1 $f0, -0x7448(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xBC
    addiu a2, sp, 0xB8
    jal func_00167510
    addiu a3, zero, 0x8A
    beql v0, zero, L001742B0
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xBC(sp)
    lwc1 $f1, 0xB8(sp)
    mul.s $f0, $f1, $f0
L001742B0:
    swc1 $f0, -0x7444(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xB4
    addiu a2, sp, 0xB0
    jal func_00167510
    addiu a3, zero, 0x8B
    beql v0, zero, L001742E0
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xB4(sp)
    lwc1 $f1, 0xB0(sp)
    mul.s $f0, $f1, $f0
L001742E0:
    swc1 $f0, -0x7440(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xAC
    addiu a2, sp, 0xA8
    jal func_00167510
    addiu a3, zero, 0x8C
    beql v0, zero, L00174310
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xAC(sp)
    lwc1 $f1, 0xA8(sp)
    mul.s $f0, $f1, $f0
L00174310:
    swc1 $f0, -0x743C(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xA4
    addiu a2, sp, 0xA0
    jal func_00167510
    addiu a3, zero, 0x8D
    beql v0, zero, L00174340
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0xA4(sp)
    lwc1 $f1, 0xA0(sp)
    mul.s $f0, $f1, $f0
L00174340:
    swc1 $f0, -0x7438(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x9C
    addiu a2, sp, 0x98
    jal func_00167510
    addiu a3, zero, 0x8E
    beql v0, zero, L00174370
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0x9C(sp)
    lwc1 $f1, 0x98(sp)
    mul.s $f0, $f1, $f0
L00174370:
    swc1 $f0, -0x7430(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x94
    addiu a2, sp, 0x90
    jal func_00167510
    addiu a3, zero, 0x8F
    beql v0, zero, L001743A0
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0x94(sp)
    lwc1 $f1, 0x90(sp)
    mul.s $f0, $f1, $f0
L001743A0:
    swc1 $f0, -0x7434(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x8C
    addiu a2, sp, 0x88
    jal func_00167510
    addiu a3, zero, 0x90
    beql v0, zero, L001743D0
    lwc1 $f0, -0x514C(gp)
    jal func_00167660
    lw a0, 0x8C(sp)
    lwc1 $f1, 0x88(sp)
    mul.s $f0, $f1, $f0
L001743D0:
    swc1 $f0, -0x742C(gp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

