/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000E1DB0(void);
extern "C" void func_000E1E00(void);
extern "C" void func_000E4760(void);
extern "C" void func_000E5540(void);
extern "C" void func_000E5920(void);
extern "C" void func_000E5A40(void);
extern "C" void func_000E62E0(void);
extern "C" void func_000E7490(void);
extern "C" void func_000E77A0(void);
extern "C" void func_000E77B0(void);
extern "C" void func_000E77C0(void);
extern "C" void func_000E7D50(void);
extern "C" void func_000E8D80(void);
extern "C" void func_000ECBC0(void);
extern "C" void func_000ECC20(void);
extern "C" void func_000ECF40(void);
extern "C" void func_000ECFA0(void);
extern "C" void func_000ED050(void);
extern "C" void func_000EDC30(void);
extern "C" void func_000EDEA0(void);
extern "C" void func_000EF610(void);
extern "C" void func_000EF620(void);
extern "C" void func_000EF630(void);
extern "C" void func_000EF650(void);
extern "C" void func_000EF660(void);
extern "C" void func_000EF670(void);
extern "C" void func_000EF680(void);
extern "C" void func_000EFA20(void);
extern "C" void func_000F01E0(void);
extern "C" void SendMsgResetForRestartStageBeforeSet(void);
extern "C" void SendMsgResetForRestartStage(void);
extern "C" void func_000FD720(void);
extern "C" void func_000FDA10(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D330(void);
extern "C" void func_0010D340(void);
extern "C" void func_0010D470(void);
extern "C" void func_0010D4A0(void);
extern "C" void func_00112110(void);
extern "C" void func_00115900(void);
extern "C" void func_0016C030(void);
extern "C" void func_0016DF60(void);
extern "C" void func_001ECFD0(void);
extern "C" void func_001ED750(void);
extern "C" void func_001ED790(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_001ED970(void);
extern "C" void func_001EEE70(void);
extern "C" void func_001F0DB0(void);
extern "C" void func_001F6F50(void);
extern "C" void func_001F7120(void);
extern "C" void func_001F7740(void);
extern "C" void func_001F7960(void);
extern "C" void func_001F79C0(void);
extern "C" void func_0024FD10(void);
extern "C" void func_00250F30(void);
extern "C" void func_00291170(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_002DB3F0(void);
extern "C" void func_0037B180(void);
extern "C" void func_00389B60(void);
extern "C" void func_003B4630(void);
#pragma schedule off
extern "C" asm void func_000EEE70(void) {
    addiu sp, sp, -0x70
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a2, 0x24(a0)
    bnez a2, L000EEFC8
    daddu s1, a0, zero
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    bnez v0, L000EEED4
    nop
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    bnez v0, L000EEED4
    nop
    jal func_000E77B0
    nop
    jal func_000E77A0
    daddu a0, v0, zero
    lw v1, 0x0(v0)
    addiu v1, v1, -0x1
    sw v1, 0x0(v0)
L000EEED4:
    jal func_000E5A40
    nop
    daddu a0, v0, zero
    jal func_000E1E00
    daddu a1, zero, zero
    beqz v0, L000EEF04
    nop
    jal func_000E5A40
    nop
    daddu a0, v0, zero
    jal func_000E1DB0
    daddu a1, zero, zero
L000EEF04:
    jal func_000E77B0
    nop
    jal func_000EF680
    daddu a0, v0, zero
    bgtzl v0, L000EEF70
    addiu s2, zero, 0x2
    lui a0, 0x88
    addiu s2, zero, 0x3
    addiu a0, a0, -0x850
    jal func_000E7D50
    addiu s0, zero, 0x1
    beqz v0, L000EEF50
    nop
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x58
    bnel v0, v1, L000EEF78
    addiu a0, s1, 0xCC
L000EEF50:
    jal func_000EF670
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x5A
    jal func_002C1FC0
    daddu a2, zero, zero
    b L000EEF74
    nop
L000EEF70:
    daddu s0, zero, zero
L000EEF74:
    addiu a0, s1, 0xCC
L000EEF78:
    jal func_000FDA10
    addiu a1, zero, 0x9
    daddu a1, v0, zero
    daddu a2, s0, zero
    jal func_00389B60
    daddu a0, s2, zero
    addiu v0, zero, -0x1
    jal func_0024FD10
    sw v0, 0x68(s1)
    beql v0, zero, L000EEFC0
    addiu v1, zero, 0x64
    addiu v1, zero, 0x2
    bne s2, v1, L000EEFBC
    nop
    addiu v1, zero, 0x1
    b L000EF5EC
    sw v1, 0x24(s1)
L000EEFBC:
    addiu v1, zero, 0x64
L000EEFC0:
    b L000EF5EC
    sw v1, 0x24(s1)
L000EEFC8:
    addiu a1, zero, 0x1
    bnel a2, a1, L000EF020
    addiu v1, zero, 0x2
    lw v1, 0x68(s1)
    blezl v1, L000EF5F0
    ld ra, 0x30(sp)
    jal func_000EF660
    nop
    jal func_00250F30
    daddu a0, v0, zero
    lw a0, 0x4(s1)
    jal func_000E62E0
    daddu a1, zero, zero
    lw a0, 0x6F8(s1)
    jal func_00291170
    daddu a1, v0, zero
    jal func_002DB3F0
    addiu a0, s1, 0x674
    lw v1, 0x24(s1)
    addiu v1, v1, 0x1
    b L000EF5EC
    sw v1, 0x24(s1)
L000EF020:
    bnel a2, v1, L000EF050
    addiu v1, zero, 0x64
    lw v1, 0x68(s1)
    slti v1, v1, 0x3
    bnez v1, L000EF5EC
    nop
    sw zero, 0x68(s1)
    addiu a1, zero, 0x8
    jal func_000E8D80
    sw zero, 0x44(s1)
    b L000EF5EC
    sb zero, 0x6C(s1)
L000EF050:
    bnel a2, v1, L000EF200
    addiu v1, zero, 0x65
    lw v1, 0x68(s1)
    bltz v1, L000EF5EC
    nop
    daddu s0, zero, zero
    sll v0, s0, 2
L000EF06C:
    addu v0, s1, v0
    lw a0, 0x20C(v0)
    beql a0, zero, L000EF0C8
    addiu s0, s0, 0x1
    jal func_000FD720
    nop
    beqz v0, L000EF0C4
    nop
    jal func_001F7740
    nop
    daddu a0, v0, zero
    jal func_001F7960
    daddu a1, s0, zero
    jal func_001F7120
    daddu a0, v0, zero
    jal func_001F7740
    nop
    daddu a0, v0, zero
    jal func_001F7960
    daddu a1, s0, zero
    jal func_000EF650
    daddu a0, v0, zero
L000EF0C4:
    addiu s0, s0, 0x1
L000EF0C8:
    slti v0, s0, 0x10
    bnel v0, zero, L000EF06C
    sll v0, s0, 2
    daddu s0, zero, zero
L000EF0D8:
    jal func_000E5920
    nop
    lui v1, 0x75
    sll a0, s0, 2
    addiu v1, v1, 0x4680
    addu v1, v1, a0
    lw a1, 0x0(v1)
    jal func_000E5540
    daddu a0, v0, zero
    beql v0, zero, L000EF110
    addiu s0, s0, 0x1
    jal func_000E4760
    daddu a0, v0, zero
    addiu s0, s0, 0x1
L000EF110:
    slti v0, s0, 0x5
    bnez v0, L000EF0D8
    nop
    jal func_000EDC30
    nop
    jal func_001F0DB0
    daddu a0, v0, zero
    lh v0, 0x6E(s1)
    lui a0, 0x88
    addiu a0, a0, -0x850
    addiu v0, v0, 0x1
    sh v0, 0x6E(s1)
    lw v0, 0x24(s1)
    addiu v0, v0, 0x1
    jal func_0010D300
    sw v0, 0x24(s1)
    beqz v0, L000EF5EC
    nop
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000EF1B4
    lui a0, 0x88
    lui a0, 0x88
    jal func_000E77C0
    addiu a0, a0, -0x850
    bnez v0, L000EF5EC
    nop
    jal func_000E77B0
    nop
    jal func_000EF630
    daddu a0, v0, zero
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    jal func_003B4630
    daddu a0, v0, zero
    b L000EF5EC
    nop
L000EF1B4:
    daddu a1, zero, zero
    jal func_0010D4A0
    addiu a0, a0, -0x850
    jal func_000EF620
    daddu a0, s1, zero
    jal func_00115900
    daddu a0, v0, zero
    jal func_000E77B0
    sw zero, -0x5280(gp)
    jal func_000EF630
    daddu a0, v0, zero
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    jal func_003B4630
    daddu a0, v0, zero
    b L000EF5EC
    nop
L000EF200:
    bnel a2, v1, L000EF378
    addiu v1, zero, 0x66
    lw v1, 0x68(s1)
    blez v1, L000EF5EC
    nop
    jal func_000E77B0
    sw zero, 0x6C(sp)
    jal func_001EEE70
    daddu a0, v0, zero
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a0, 0x88
    daddu s0, v0, zero
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L000EF274
    addiu a0, sp, 0x60
    jal func_000E77B0
    nop
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    jal func_001ED750
    daddu a2, a1, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x60
L000EF274:
    jal SendMsgResetForRestartStageBeforeSet
    addiu a1, sp, 0x6C
    addiu a0, sp, 0x58
    jal func_000ED050
    addiu a1, sp, 0x60
    jal func_000E77B0
    nop
    jal func_001ECFD0
    daddu a0, v0, zero
    lui a1, 0x7A
    daddu a0, v0, zero
    addiu a1, a1, 0x72A0
    addiu a2, zero, 0x13BD
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x58
    addiu a0, sp, 0x58
    jal func_000ECFA0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x60
    jal func_000ECF40
    addiu a1, zero, -0x1
    addiu a0, sp, 0x50
    jal SendMsgResetForRestartStage
    addiu a1, sp, 0x6C
    addiu a0, sp, 0x48
    jal func_000ECC20
    addiu a1, sp, 0x50
    jal func_000E77B0
    nop
    jal func_001ECFD0
    daddu a0, v0, zero
    lui a1, 0x7A
    daddu a0, v0, zero
    daddu a3, s0, zero
    addiu a1, a1, 0x72A0
    addiu a2, zero, 0x13C1
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x48
    addiu a0, sp, 0x48
    jal func_000ECFA0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x50
    jal func_000ECBC0
    addiu a1, zero, -0x1
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bnel v0, v1, L000EF34C
    lw a0, 0x4(s1)
    jal func_0037B180
    nop
    lw a0, 0x4(s1)
L000EF34C:
    jal func_000E62E0
    daddu a1, zero, zero
    lw a0, 0x6F8(s1)
    jal func_00291170
    daddu a1, v0, zero
    jal func_002DB3F0
    addiu a0, s1, 0x674
    lw v1, 0x24(s1)
    addiu v1, v1, 0x1
    b L000EF5EC
    sw v1, 0x24(s1)
L000EF378:
    bnel a2, v1, L000EF550
    addiu v1, zero, 0x67
    lw v1, 0x68(s1)
    slti v1, v1, 0x2
    bnez v1, L000EF5EC
    nop
    jal func_001F7740
    nop
    jal func_001F79C0
    daddu a0, v0, zero
    lw v1, 0x54(s1)
    addiu v0, zero, 0x9
    bne v1, v0, L000EF3C0
    nop
    daddu a0, s1, zero
    daddu a1, zero, zero
    jal func_000EDEA0
    sw zero, 0x5C(s1)
L000EF3C0:
    lui a0, 0x88
    jal func_000E7D50
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bnel v0, v1, L000EF450
    daddu s0, zero, zero
    lui a0, 0x88
    jal func_0010D470
    addiu a0, a0, -0x850
    bnez v0, L000EF44C
    nop
    lw s0, -0x5280(gp)
    sll v0, s0, 2
    addu v0, v0, s1
    lw a0, 0x20C(v0)
    beqz a0, L000EF4D4
    nop
    jal func_000FD720
    nop
    beqz v0, L000EF4D4
    nop
    jal func_001F7740
    nop
    daddu a0, v0, zero
    jal func_001F7960
    daddu a1, s0, zero
    daddu a1, s0, zero
    daddu a0, s1, zero
    jal func_000F01E0
    daddu s0, v0, zero
    daddu a0, s0, zero
    jal func_001F6F50
    daddu a1, v0, zero
    b L000EF4D4
    nop
L000EF44C:
    daddu s0, zero, zero
L000EF450:
    sll v0, s0, 2
L000EF454:
    addu v0, s1, v0
    lw a0, 0x20C(v0)
    beqz a0, L000EF4C4
    addiu s2, v0, 0x20C
    jal func_000FD720
    nop
    beql v0, zero, L000EF4C8
    addiu s0, s0, 0x1
    lw v1, 0x0(s2)
    lw v0, -0x5280(gp)
    lw v1, 0x2C(v1)
    bne v1, v0, L000EF494
    nop
    lw v0, 0x54(s1)
    bnez v0, L000EF4C4
    nop
L000EF494:
    jal func_001F7740
    nop
    daddu a0, v0, zero
    jal func_001F7960
    daddu a1, s0, zero
    daddu s2, v0, zero
    daddu a0, s1, zero
    jal func_000F01E0
    daddu a1, s0, zero
    daddu a0, s2, zero
    jal func_001F6F50
    daddu a1, v0, zero
L000EF4C4:
    addiu s0, s0, 0x1
L000EF4C8:
    slti v0, s0, 0x10
    bnel v0, zero, L000EF454
    sll v0, s0, 2
L000EF4D4:
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000EF544
    lw v1, 0x24(s1)
    jal func_000EF610
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x1
    daddu a2, zero, zero
    jal func_00112110
    addiu a3, zero, -0x1
    jal func_000EF610
    nop
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    daddu a2, a1, zero
    jal func_00112110
    addiu a3, zero, -0x1
    jal func_000EF610
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x1
    addiu a2, zero, 0x2
    jal func_00112110
    addiu a3, zero, -0x1
    lw v1, 0x24(s1)
L000EF544:
    addiu v1, v1, 0x1
    b L000EF5EC
    sw v1, 0x24(s1)
L000EF550:
    bnel a2, v1, L000EF5D0
    addiu v1, zero, 0xC8
    lw v1, 0x68(s1)
    slti v1, v1, 0x3
    bnez v1, L000EF5EC
    nop
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L000EF5B8
    sw zero, 0x68(s1)
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    jal func_0016C030
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_0016DF60
    addiu a1, zero, 0x1
    sw zero, 0x68(s1)
L000EF5B8:
    daddu a0, s1, zero
    addiu a1, zero, 0x8
    jal func_000E8D80
    sw zero, 0x44(s1)
    b L000EF5EC
    sb zero, 0x6C(s1)
L000EF5D0:
    bne a2, v1, L000EF5EC
    nop
    jal func_000EFA20
    nop
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0xB
L000EF5EC:
    ld ra, 0x30(sp)
L000EF5F0:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

