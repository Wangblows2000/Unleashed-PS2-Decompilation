/* ASM FALLBACK: 4 C attempts did not reproduce the original (beqz+nop vs beql delay-slot store) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000F6260(void);
extern "C" void func_000F6280(void);
extern "C" void func_000F62A0(void);
extern "C" void func_0010FB70(void);
extern "C" void func_0010FD90(void);
extern "C" void func_0027CEE0(void);
extern "C" void func_0027CFD0(void);
extern "C" void func_0029DFE0(void);
extern "C" void func_00363890(void);
extern "C" void func_003638D0(void);
extern "C" void func_00399BD0(void);
extern "C" void func_00399CB0(void);
extern "C" void func_005052D0(void);
extern "C" void func_00506EE0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0010EEB0(void) {
    addiu sp, sp, -0x40
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x5208(gp)
    beqz v0, L0010EF5C
    daddu s0, a0, zero
    lw v0, 0x0(v0)
    beql v0, zero, L0010EEDC
    daddu s1, zero, zero
    lw s1, 0x0(v0)
L0010EEDC:
    lui v0, 0x88
    addiu v1, zero, 0x2E
    lw v0, -0x850(v0)
    bnel v0, v1, L0010EEF8
    lw v0, 0x2E8(s0)
    sw zero, 0x2E8(s0)
    lw v0, 0x2E8(s0)
L0010EEF8:
    beql v0, zero, L0010EF54
    daddu a0, s1, zero
    lw a3, 0x2F4(s0)
    daddu a0, s1, zero
    lw a2, 0x2F0(s0)
    lw v1, 0x2EC(s0)
    lbu v0, -0x7520(gp)
    sb v1, 0x3C(sp)
    sb a2, 0x3D(sp)
    sb a3, 0x3E(sp)
    sb v0, 0x3F(sp)
    lwc1 $f12, 0x300(s0)
    lw a2, 0x308(s0)
    lwc1 $f13, 0x304(s0)
    lwc1 $f14, 0x2F8(s0)
    lwc1 $f15, 0x2FC(s0)
    jal func_000F62A0
    addiu a1, sp, 0x3C
    jal func_000F6260
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    b L0010EF5C
    sw v0, -0x51CC(gp)
L0010EF54:
    jal func_000F6280
    nop
L0010EF5C:
    addiu a0, s0, 0x894
    jal func_003638D0
    addiu a1, s0, 0x944
    b L0010EF9C
    daddu s1, zero, zero
L0010EF70:
    beqz s0, L0010EF7C
    daddu a2, s0, zero
    addiu a2, s0, 0x20
L0010EF7C:
    lw v0, 0x364(s0)
    sll v1, s1, 3
    addiu a0, s0, 0x894
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_00363890
    addiu a3, s0, 0x944
    addiu s1, s1, 0x1
L0010EF9C:
    lw v0, 0x36C(s0)
    slt v0, s1, v0
    bnez v0, L0010EF70
    nop
    b L0010EFE0
    daddu s1, zero, zero
L0010EFB4:
    beqz s0, L0010EFC0
    daddu a2, s0, zero
    addiu a2, s0, 0x20
L0010EFC0:
    lw v0, 0x708(s0)
    sll v1, s1, 3
    addiu a0, s0, 0x894
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_00363890
    addiu a3, s0, 0x944
    addiu s1, s1, 0x1
L0010EFE0:
    lw v0, 0x70C(s0)
    slt v0, s1, v0
    bnez v0, L0010EFB4
    nop
    b L0010F024
    daddu s1, zero, zero
L0010EFF8:
    beqz s0, L0010F004
    daddu a2, s0, zero
    addiu a2, s0, 0x20
L0010F004:
    lw v0, 0x6C4(s0)
    sll v1, s1, 3
    addiu a0, s0, 0x894
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_00363890
    addiu a3, s0, 0x944
    addiu s1, s1, 0x1
L0010F024:
    lw v0, 0x6CC(s0)
    slt v0, s1, v0
    bnez v0, L0010EFF8
    nop
    addiu a0, s0, 0x8AC
    jal func_003638D0
    addiu a1, s0, 0x944
    b L0010F07C
    daddu s1, zero, zero
L0010F048:
    beqz s0, L0010F054
    daddu a2, s0, zero
    addiu a2, s0, 0x20
L0010F054:
    sll v1, s1, 2
    lw v0, 0x490(s0)
    addu v1, v1, s1
    addiu a0, s0, 0x8AC
    sll v1, v1, 2
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_00363890
    addiu a3, s0, 0x944
    addiu s1, s1, 0x1
L0010F07C:
    lw v0, 0x48C(s0)
    slt v0, s1, v0
    bnez v0, L0010F048
    nop
    b L0010F0C0
    daddu s1, zero, zero
L0010F094:
    beqz s0, L0010F0A0
    daddu a2, s0, zero
    addiu a2, s0, 0x20
L0010F0A0:
    lw v0, 0x310(s0)
    sll v1, s1, 3
    addiu a0, s0, 0x894
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_00363890
    addiu a3, s0, 0x944
    addiu s1, s1, 0x1
L0010F0C0:
    lw v0, 0x318(s0)
    slt v0, s1, v0
    bnez v0, L0010F094
    nop
    lw a2, 0x32C(s0)
    lw a1, 0x328(s0)
    lw v1, 0x324(s0)
    lbu v0, -0x751C(gp)
    lw a0, -0x52C4(gp)
    sb v1, 0x38(sp)
    sb a1, 0x39(sp)
    sb a2, 0x3A(sp)
    sb v0, 0x3B(sp)
    lw t9, 0x0(a0)
    lw t9, 0x30(t9)
    jalr ra, t9
    nop
    daddu a0, v0, zero
    jal func_0029DFE0
    addiu a1, sp, 0x38
    lwc1 $f0, 0x338(s0)
    swc1 $f0, 0xC4(s0)
    lwc1 $f0, 0x33C(s0)
    swc1 $f0, 0xC8(s0)
    lw v0, 0x340(s0)
    sw v0, 0xCC(s0)
    lw v0, 0x344(s0)
    sw v0, 0xD0(s0)
    lw v0, 0x348(s0)
    sw v0, 0xD4(s0)
    lw v0, 0x34C(s0)
    sw v0, 0xD8(s0)
    lw v0, 0x350(s0)
    sw v0, 0xDC(s0)
    lw v0, 0x354(s0)
    sw v0, 0xE0(s0)
    lw v0, 0x358(s0)
    sw v0, 0xE4(s0)
    lw v0, 0x35C(s0)
    sw v0, 0xE8(s0)
    lw v0, 0x330(s0)
    beql v0, zero, L0010F1FC
    lw v1, 0x58(s0)
    lw a0, 0x58(s0)
    bnel a0, zero, L0010F1EC
    addiu a1, s0, 0x2DC
    lw v0, -0x5298(gp)
    bnel v0, zero, L0010F1D0
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0010F1C0
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, -0x720
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0010F1C0:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0010F1D0:
    jal func_000E5540
    addiu a1, zero, 0xF
    daddu a0, v0, zero
    jal func_0027CFD0
    addiu a1, s0, 0x2DC
    b L0010F214
    sw v0, 0x58(s0)
L0010F1EC:
    jal func_0027CEE0
    daddu a2, zero, zero
    b L0010F218
    lw a0, 0x5C(s0)
L0010F1FC:
    beqz v1, L0010F214
    nop
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x58(s0)
L0010F214:
    lw a0, 0x5C(s0)
L0010F218:
    bnel a0, zero, L0010F248
    addiu a1, s0, 0x2DC
    jal func_000D6BD0
    addiu a0, zero, 0xC
    beql v0, zero, L0010F250
    sw v0, 0x5C(s0)
    daddu a0, v0, zero
    jal func_00399BD0
    addiu a1, s0, 0x2DC
    sw v0, 0x5C(s0)
    b L0010F250
    nop
L0010F248:
    jal func_00399CB0
    nop
L0010F250:
    lw v0, 0x64(s0)
    bnel v0, zero, L0010F27C
    lw v0, 0x60(s0)
    jal func_000D6BD0
    addiu a0, zero, 0x130
    beql v0, zero, L0010F278
    sw v0, 0x64(s0)
    jal func_005052D0
    daddu a0, v0, zero
    sw v0, 0x64(s0)
L0010F278:
    lw v0, 0x60(s0)
L0010F27C:
    bnel v0, zero, L0010F2A4
    daddu a0, s0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x5B0
    beql v0, zero, L0010F2A0
    sw v0, 0x60(s0)
    jal func_00506EE0
    daddu a0, v0, zero
    sw v0, 0x60(s0)
L0010F2A0:
    daddu a0, s0, zero
L0010F2A4:
    jal func_0010FD90
    nop
    jal func_0010FB70
    daddu a0, s0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

