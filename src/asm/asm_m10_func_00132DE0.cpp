/* ASM FALLBACK: C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_0011A890(void);
extern "C" void func_00124910(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00124980(void);
extern "C" void func_00124AC0(void);
extern "C" void func_00124B60(void);
extern "C" void func_00125290(void);
extern "C" void func_00125370(void);
extern "C" void func_00126480(void);
extern "C" void func_00126490(void);
extern "C" void func_001264B0(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_001269F0(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00128410(void);
extern "C" void func_0012CA00(void);
extern "C" void func_0012D7A0(void);
extern "C" void func_00131CD0(void);
extern "C" void func_001342C0(void);
extern "C" void func_00134340(void);
extern "C" void func_00134480(void);
extern "C" void func_001349A0(void);
extern "C" void func_00134F00(void);
extern "C" void func_00135320(void);
extern "C" void func_00136A20(void);
extern "C" void func_00136AA0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_00137740(void);
extern "C" void func_001377A0(void);
extern "C" void func_00138220(void);
extern "C" void func_001386C0(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_00132DE0(void) {
    addiu sp, sp, -0x150
    addiu v0, zero, 0x28
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x0(a0)
    beq a1, v0, L00133604
    daddu s0, a0, zero
    addiu v0, zero, 0x106
    beq a1, v0, L001335F4
    nop
    addiu v0, zero, 0x107
    beq a1, v0, L001335E4
    nop
    addiu v0, zero, 0x12F
    beql a1, v0, L001335D4
    daddu a0, s0, zero
    addiu v0, zero, 0x130
    beq a1, v0, L001335D0
    nop
    addiu v0, zero, 0x11C
    beql a1, v0, L001335C0
    addiu a1, zero, 0x36
    addiu v0, zero, 0x12A
    beql a1, v0, L001335AC
    addiu a1, zero, 0x32
    addiu v0, zero, 0x11F
    beql a1, v0, L00133598
    addiu a1, zero, 0x37
    addiu v0, zero, 0x7E
    beql a1, v0, L00133584
    addiu a1, zero, 0x2F
    addiu v0, zero, 0x21
    beql a1, v0, L00133570
    addiu a1, zero, 0x2E
    addiu v0, zero, 0x2D
    beql a1, v0, L0013355C
    daddu a1, v0, zero
    addiu v0, zero, 0x133
    beq a1, v0, L00133540
    nop
    addiu v0, zero, 0x11D
    beq a1, v0, L00133530
    nop
    addiu v0, zero, 0x7B
    beql a1, v0, L001334EC
    lw a0, 0x4(s0)
    addiu v0, zero, 0x5B
    beql a1, v0, L00133410
    lw a0, 0x4(s0)
    addiu v0, zero, 0x13C
    beql a1, v0, L001333D0
    lw a0, 0x4(s0)
    addiu v0, zero, 0x13B
    beq a1, v0, L001333CC
    nop
    addiu v0, zero, 0x105
    beql a1, v0, L00133398
    lw a0, 0x4(s0)
    addiu v0, zero, 0x104
    beql a1, v0, L00133308
    lw s1, 0x2C(s0)
    addiu v0, zero, 0x116
    beql a1, v0, L001332D0
    lw a0, 0x4(s0)
    addiu v0, zero, 0x12B
    beql a1, v0, L00133288
    lw a0, 0x4(s0)
    addiu v0, zero, 0x131
    beq a1, v0, L0013324C
    nop
    addiu v0, zero, 0x12E
    beql a1, v0, L0013306C
    addiu a0, s0, 0x64
    addiu v0, zero, 0x136
    beq a1, v0, L00133068
    nop
    addiu v0, zero, 0x102
    beq a1, v0, L00133068
    nop
    addiu v0, zero, 0x13A
    beq a1, v0, L00132FF4
    nop
    addiu v0, zero, 0x139
    beq a1, v0, L00132FBC
    nop
    addiu v0, zero, 0x103
    beql a1, v0, L00132F5C
    lw a0, 0x4(s0)
    b L0013362C
    nop
    lw a0, 0x4(s0)
L00132F5C:
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s1, v0, zero
    jal func_00126480
    addiu a0, s0, 0x44
    lw a1, 0x4(s0)
    addiu a3, v0, -0x1
    lw a2, 0x28(s0)
    jal func_001386C0
    addiu a0, sp, 0xE8
    lw a0, 0x4(s0)
    jal func_00136AA0
    addiu a1, sp, 0xE8
    lw a0, 0x4(s0)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00126AE0
    daddu a0, s0, zero
    b L0013363C
    addiu s2, zero, -0x1
L00132FBC:
    jal func_00126AE0
    nop
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu a1, zero, 0x1C
    daddu a2, v0, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00133638
    nop
L00132FF4:
    jal func_00126AE0
    nop
    addiu a0, sp, 0xE0
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x5B
    addiu a0, sp, 0xD8
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu a0, sp, 0xD0
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x5D
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a3, s1, zero
    addiu a1, zero, 0x1D
    daddu a2, v0, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00133638
    nop
L00133068:
    addiu a0, s0, 0x64
L0013306C:
    jal func_00126490
    nop
    sb zero, 0x2(v0)
    lw v1, 0x0(s0)
    addiu v0, zero, 0x136
    beql v1, v0, L00133100
    lw a1, 0x4(s0)
    addiu v0, zero, 0x12E
    beql v1, v0, L001330D4
    lw a1, 0x4(s0)
    addiu v0, zero, 0x102
    beql v1, v0, L001330AC
    lw a1, 0x4(s0)
    b L00133124
    daddu a0, s0, zero
    lw a1, 0x4(s0)
L001330AC:
    addiu a0, sp, 0xC8
    lw a2, 0x28(s0)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xF0
    jal func_0012D7A0
    addiu a1, sp, 0xC8
    b L00133120
    nop
    lw a1, 0x4(s0)
L001330D4:
    lui a2, 0x7B
    addiu a0, sp, 0xC0
    addiu a2, a2, -0x49F8
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xF0
    jal func_0012D7A0
    addiu a1, sp, 0xC0
    b L00133120
    nop
    lw a1, 0x4(s0)
L00133100:
    lui a2, 0x7B
    addiu a0, sp, 0xB8
    addiu a2, a2, -0x4A08
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xF0
    jal func_0012D7A0
    addiu a1, sp, 0xB8
L00133120:
    daddu a0, s0, zero
L00133124:
    jal func_00126AE0
    nop
    lw a0, 0x4(s0)
    jal func_00137740
    addiu a1, sp, 0xF0
    addiu v1, zero, -0x1
    bne v0, v1, L00133224
    daddu s1, v0, zero
    lw a0, 0x4(s0)
    jal func_001377A0
    addiu a1, sp, 0xF0
    addiu a1, zero, -0x1
    beq v0, a1, L001331AC
    daddu s2, v0, zero
    jal func_00136F20
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00126490
    addiu a0, s0, 0x64
    sw s1, 0x4(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    lw a2, 0x4(v0)
    daddu a3, s2, zero
    lw a0, 0x4(s0)
    addiu a1, zero, 0x1B
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, s0, 0x64
    jal func_00126490
    addiu s1, zero, 0x1
    b L0013323C
    sb s1, 0x2(v0)
L001331AC:
    lw a0, 0x4(s0)
    jal func_00136F20
    daddu a1, zero, zero
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136AA0
    addiu a1, sp, 0xF0
    lw a0, 0x4(s0)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_001269F0
    daddu a0, s0, zero
    beql v0, zero, L00133214
    addiu a0, s0, 0x64
    daddu a0, s0, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
    addiu a0, s0, 0x64
L00133214:
    jal func_00126490
    addiu s1, zero, -0x2
    b L0013323C
    sw s1, 0x4(v0)
L00133224:
    lw a0, 0x4(s0)
    jal func_00136F20
    daddu a1, s1, zero
    jal func_00126490
    addiu a0, s0, 0x64
    sw s1, 0x4(v0)
L0013323C:
    jal func_00126490
    addiu a0, s0, 0x64
    b L0013363C
    lw s2, 0x4(v0)
L0013324C:
    jal func_00126AE0
    nop
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu a1, zero, 0x21
    daddu a2, v0, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00133638
    nop
    lw a0, 0x4(s0)
L00133288:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x15
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, s0, 0x64
    jal func_00126490
    addiu s1, zero, -0x2
    sw s1, 0x4(v0)
    addiu v1, zero, 0x2E
    sw v1, 0x0(s0)
    b L0013363C
    addiu s2, zero, -0x1
    lw a0, 0x4(s0)
L001332D0:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x14
    addiu a3, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00126AE0
    daddu a0, s0, zero
    b L00133638
    nop
    lw s1, 0x2C(s0)
L00133308:
    lui v0, 0x8000
    and v0, s1, v0
    bnel v0, zero, L0013334C
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00133384
    daddu a0, s0, zero
    lw a0, 0x4(s0)
L0013334C:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a1, s1, zero
    jal func_00136A20
    daddu s1, v0, zero
    lw a0, 0x4(s0)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s0, zero
L00133384:
    jal func_00126AE0
    nop
    b L00133638
    nop
    lw a0, 0x4(s0)
L00133398:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    lw a3, 0x30(s0)
    addiu a1, zero, 0x3
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00126AE0
    daddu a0, s0, zero
    b L00133638
    nop
L001333CC:
    lw a0, 0x4(s0)
L001333D0:
    xori v0, a1, 0x13B
    sltiu s1, v0, 0x1
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x16
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00126AE0
    daddu a0, s0, zero
    b L00133638
    nop
    lw a0, 0x4(s0)
L00133410:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x1F
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    daddu s2, v0, zero
    daddu a0, s0, zero
    jal func_00126AE0
    daddu s1, zero, zero
    b L001334B8
    lw v1, 0x0(s0)
    addiu a0, sp, 0xB0
L00133458:
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    lw v1, 0x0(s0)
    addiu v0, zero, 0x2C
    bnel v1, v0, L00133480
    lw a0, 0x4(s0)
    jal func_00126AE0
    daddu a0, s0, zero
    lw a0, 0x4(s0)
L00133480:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    jal func_00137030
    daddu s3, v0, zero
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s3, zero
    addiu a1, zero, 0x20
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu s1, s1, 0x1
    lw v1, 0x0(s0)
L001334B8:
    addiu v0, zero, 0x5D
    bnel v1, v0, L00133458
    addiu a0, sp, 0xB0
    lw a0, 0x4(s0)
    daddu a1, s2, zero
    daddu a3, s1, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00126AE0
    daddu a0, s0, zero
    b L00133638
    nop
    lw a0, 0x4(s0)
L001334EC:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x1E
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00126AE0
    daddu a0, s0, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x2C
    jal func_00131CD0
    addiu a2, zero, 0x7D
    b L00133638
    nop
L00133530:
    jal func_00135320
    nop
    b L00133638
    nop
L00133540:
    jal func_00126AE0
    nop
    jal func_0012CA00
    daddu a0, s0, zero
    b L00133638
    nop
    daddu a1, v0, zero
L0013355C:
    jal func_00134F00
    nop
    b L00133638
    nop
    addiu a1, zero, 0x2E
L00133570:
    jal func_00134F00
    nop
    b L00133638
    nop
    addiu a1, zero, 0x2F
L00133584:
    jal func_00134F00
    nop
    b L00133638
    nop
    addiu a1, zero, 0x37
L00133598:
    jal func_00134F00
    nop
    b L00133638
    nop
    addiu a1, zero, 0x32
L001335AC:
    jal func_00134F00
    nop
    b L00133638
    nop
    addiu a1, zero, 0x36
L001335C0:
    jal func_00134F00
    nop
    b L00133638
    nop
L001335D0:
    daddu a0, s0, zero
L001335D4:
    jal func_001349A0
    nop
    b L00133638
    nop
L001335E4:
    jal func_00134480
    nop
    b L00133638
    nop
L001335F4:
    jal func_00134340
    nop
    b L00133638
    nop
L00133604:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s0, zero
    addiu a0, sp, 0xA8
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x29
    b L00133638
    nop
L0013362C:
    lui a1, 0x7B
    jal func_00126960
    addiu a1, a1, -0x4A20
L00133638:
    addiu s2, zero, -0x1
L0013363C:
    lw s1, 0x0(s0)
L00133640:
    addiu v1, zero, 0x28
    beql s1, v1, L001340A8
    lw v1, 0x68(s0)
    addiu v1, zero, 0x12F
    beql s1, v1, L00133F74
    lw a1, 0x68(s0)
    addiu v1, zero, 0x130
    beq s1, v1, L00133F70
    nop
    addiu v1, zero, 0x5B
    beql s1, v1, L00133A20
    lw v1, 0x18(s0)
    addiu v1, zero, 0x2E
    beql s1, v1, L00133688
    addiu a0, s0, 0x10
    b L00134298
    ld ra, 0x50(sp)
    addiu a0, s0, 0x10
L00133688:
    jal func_0013C050
    addiu s2, zero, -0x1
    addiu v1, zero, 0x131
    bne v0, v1, L001337E4
    sw v0, 0x0(s0)
    jal func_0013C050
    addiu a0, s0, 0x10
    addiu v1, zero, 0x13F
    beq v0, v1, L00133724
    sw v0, 0x0(s0)
    addiu v1, zero, 0x13E
    beql v0, v1, L00133784
    daddu v0, zero, zero
    addiu v1, zero, 0x13D
    beq v0, v1, L00133724
    nop
    addiu v1, zero, 0x122
    beq v0, v1, L00133724
    nop
    addiu v1, zero, 0x121
    beq v0, v1, L00133724
    nop
    addiu v1, zero, 0x130
    beq v0, v1, L00133724
    nop
    addiu v1, zero, 0x12F
    beq v0, v1, L00133724
    nop
    addiu v1, zero, 0x119
    beq v0, v1, L00133724
    nop
    addiu v1, zero, 0x28
    beq v0, v1, L00133724
    nop
    addiu v1, zero, 0x3D
    beq v0, v1, L00133724
    nop
    b L00133734
    lw a0, 0x68(s0)
L00133724:
    daddu v0, zero, zero
    b L00133784
    nop
    lw a0, 0x68(s0)
L00133734:
    lw v1, 0x64(s0)
    sll a0, a0, 3
    addu v1, v1, a0
    lbu v1, -0x8(v1)
    sltu a0, zero, v1
    xori v1, a0, 0x1
    bnez v1, L00133780
    daddiu a1, zero, 0x1
    beqz a0, L00133774
    nop
    xori v1, v0, 0x2E
    sltiu a0, v1, 0x1
    bnez a0, L00133774
    nop
    xori v0, v0, 0x5B
    sltiu a0, v0, 0x1
L00133774:
    bnel a0, zero, L00133784
    andi v0, a1, 0xFF
    daddu a1, zero, zero
L00133780:
    andi v0, a1, 0xFF
L00133784:
    bnel v0, zero, L001337A0
    lw a0, 0x4(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4A40
    lw a0, 0x4(s0)
L001337A0:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x21
    addiu a1, sp, 0x138
    sb v1, 0x13C(sp)
    sb v0, 0x13D(sp)
    sw s1, 0x138(sp)
    sb zero, 0x13E(sp)
    jal func_00138220
    sb zero, 0x13F(sp)
    b L001339F0
    lw a0, 0x68(s0)
L001337E4:
    addiu v1, zero, 0x102
    beql v0, v1, L0013382C
    addiu a0, sp, 0xA0
    addiu v1, zero, 0x136
    beq v0, v1, L00133828
    nop
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L00133828:
    addiu a0, sp, 0xA0
L0013382C:
    jal func_00118E10
    nop
    lw a1, 0x4(s0)
    addiu a0, sp, 0x98
    lw a2, 0x28(s0)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xA0
    jal func_0011A890
    addiu a1, sp, 0x98
    jal func_00126AE0
    daddu a0, s0, zero
    lw v1, 0xA0(sp)
    addiu a0, sp, 0xA0
    lw v0, 0xA4(sp)
    addiu a1, zero, -0x1
    sw v1, 0x148(sp)
    jal func_001162C0
    sw v0, 0x14C(sp)
    lw a0, 0x4(s0)
    jal func_00136AA0
    addiu a1, sp, 0x148
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1
    addiu a1, sp, 0x130
    sb v1, 0x134(sp)
    sb v0, 0x135(sp)
    sw s1, 0x130(sp)
    sb zero, 0x136(sp)
    jal func_00138220
    sb zero, 0x137(sp)
    lw a1, 0x0(s0)
    addiu v1, zero, 0x13F
    beql a1, v1, L0013399C
    daddu v1, zero, zero
    addiu v1, zero, 0x13E
    beq a1, v1, L0013393C
    nop
    addiu v1, zero, 0x13D
    beq a1, v1, L0013393C
    nop
    addiu v1, zero, 0x122
    beq a1, v1, L0013393C
    nop
    addiu v1, zero, 0x121
    beq a1, v1, L0013393C
    nop
    addiu v1, zero, 0x130
    beq a1, v1, L0013393C
    nop
    addiu v1, zero, 0x12F
    beq a1, v1, L0013393C
    nop
    addiu v1, zero, 0x119
    beq a1, v1, L0013393C
    nop
    addiu v1, zero, 0x28
    beq a1, v1, L0013393C
    nop
    addiu v1, zero, 0x3D
    beq a1, v1, L0013393C
    nop
    b L0013394C
    lw a0, 0x68(s0)
L0013393C:
    daddu v1, zero, zero
    b L0013399C
    nop
    lw a0, 0x68(s0)
L0013394C:
    lw v1, 0x64(s0)
    sll a0, a0, 3
    addu v1, v1, a0
    lbu v1, -0x8(v1)
    sltu a0, zero, v1
    xori v1, a0, 0x1
    bnez v1, L00133998
    daddiu a2, zero, 0x1
    beqz a0, L0013398C
    nop
    xori v1, a1, 0x2E
    sltiu a0, v1, 0x1
    bnez a0, L0013398C
    nop
    xori v1, a1, 0x5B
    sltiu a0, v1, 0x1
L0013398C:
    bnel a0, zero, L0013399C
    andi v1, a2, 0xFF
    daddu a2, zero, zero
L00133998:
    andi v1, a2, 0xFF
L0013399C:
    beqz v1, L001339EC
    nop
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s3, v0, zero
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0xE
    addiu a1, sp, 0x108
    sb v1, 0x10C(sp)
    sb v0, 0x10D(sp)
    sw s1, 0x108(sp)
    sb s3, 0x10E(sp)
    jal func_00138220
    sb zero, 0x10F(sp)
L001339EC:
    lw a0, 0x68(s0)
L001339F0:
    addiu a1, zero, -0x2
    lw v1, 0x64(s0)
    sll a0, a0, 3
    addu v1, v1, a0
    sw a1, -0x4(v1)
    lw a0, 0x68(s0)
    lw v1, 0x64(s0)
    sll a0, a0, 3
    addu v1, v1, a0
    b L0013363C
    sb zero, -0x6(v1)
    lw v1, 0x18(s0)
L00133A20:
    addiu v0, zero, 0xA
    bnel v1, v0, L00133A40
    addiu a0, s0, 0x10
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4A90
    addiu a0, s0, 0x10
L00133A40:
    jal func_0013C050
    nop
    sw v0, 0x0(s0)
    jal func_00125290
    daddu a0, s0, zero
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x0(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x1(v0)
    jal func_00124B60
    daddu a0, s0, zero
    lw s3, 0x0(s0)
    addiu v0, zero, 0x3F
    beql s3, v0, L00133C78
    daddu a0, s0, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L00133AE4
    addiu a0, s0, 0x64
    addiu v0, zero, 0x13E
    beq s3, v0, L00133AE0
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L00133AE0
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L00133AE0
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L00133AE0
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00133AE0
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L00133AE0
    nop
    b L00133DC4
    addiu a0, sp, 0x140
L00133AE0:
    addiu a0, s0, 0x64
L00133AE4:
    jal func_00126490
    nop
    lw s2, 0x4(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    lbu s1, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s2, v0, L00133B1C
    daddu a0, s0, zero
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s0, zero
L00133B1C:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x90
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L00133C58
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s3, v0, L00133C54
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L00133C54
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L00133C54
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L00133C54
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L00133BE0
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00133B90
    nop
    b L00133DC0
    nop
L00133B90:
    beql s1, zero, L00133BAC
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L00133BAC:
    bne s2, v0, L00133BC8
    nop
    daddu a0, s0, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L00133DC0
    nop
L00133BC8:
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L00133DC0
    nop
L00133BE0:
    beql s1, zero, L00133BFC
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L00133BFC:
    bnel s2, v0, L00133C1C
    lw a0, 0x4(s0)
    daddu a0, s0, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L00133DC0
    nop
    lw a0, 0x4(s0)
L00133C1C:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    jal func_00137030
    daddu s1, v0, zero
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00133DC0
    nop
L00133C54:
    addiu v0, zero, -0x2
L00133C58:
    daddu a1, s3, zero
    xor v0, s2, v0
    daddu a0, s0, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L00133DC0
    nop
    daddu a0, s0, zero
L00133C78:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s4, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s3, v0, zero
    addiu a0, sp, 0x88
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s0)
    beql s3, v0, L00133D00
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s3, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L00133D00:
    jal func_00124970
    nop
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x80
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s0)
    daddu s2, v0, zero
    addiu a0, sp, 0x78
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s0)
    beql s3, v0, L00133D84
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L00133D84:
    jal func_00124970
    nop
    lw a0, 0x4(s0)
    subu a3, v0, s2
    daddu a1, s2, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s0)
    subu v0, s1, s4
    daddu a1, s4, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s0)
L00133DC0:
    addiu a0, sp, 0x140
L00133DC4:
    jal func_00124910
    daddu a1, s0, zero
    lw v0, 0x0(s0)
    addiu a2, zero, 0x5D
    beql v0, a2, L00133DF0
    addiu a0, sp, 0x70
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x70
L00133DF0:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0x70
    jal func_001162C0
    addiu a1, zero, -0x1
    lw a1, 0x0(s0)
    addiu v1, zero, 0x13F
    beq a1, v1, L00133E90
    addiu s2, zero, -0x1
    addiu v1, zero, 0x13E
    beql a1, v1, L00133EF0
    daddu v1, zero, zero
    addiu v1, zero, 0x13D
    beq a1, v1, L00133E90
    nop
    addiu v1, zero, 0x122
    beq a1, v1, L00133E90
    nop
    addiu v1, zero, 0x121
    beq a1, v1, L00133E90
    nop
    addiu v1, zero, 0x130
    beq a1, v1, L00133E90
    nop
    addiu v1, zero, 0x12F
    beq a1, v1, L00133E90
    nop
    addiu v1, zero, 0x119
    beq a1, v1, L00133E90
    nop
    addiu v1, zero, 0x28
    beq a1, v1, L00133E90
    nop
    addiu v1, zero, 0x3D
    beq a1, v1, L00133E90
    nop
    b L00133EA0
    lw a0, 0x68(s0)
L00133E90:
    daddu v1, zero, zero
    b L00133EF0
    nop
    lw a0, 0x68(s0)
L00133EA0:
    lw v1, 0x64(s0)
    sll a0, a0, 3
    addu v1, v1, a0
    lbu v1, -0x8(v1)
    sltu a0, zero, v1
    xori v1, a0, 0x1
    bnez v1, L00133EEC
    daddiu a2, zero, 0x1
    beqz a0, L00133EE0
    nop
    xori v1, a1, 0x2E
    sltiu a0, v1, 0x1
    bnez a0, L00133EE0
    nop
    xori v1, a1, 0x5B
    sltiu a0, v1, 0x1
L00133EE0:
    bnel a0, zero, L00133EF0
    andi v1, a2, 0xFF
    daddu a2, zero, zero
L00133EEC:
    andi v1, a2, 0xFF
L00133EF0:
    beql v1, zero, L00133F44
    lw a0, 0x68(s0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s3, v0, zero
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0xE
    addiu a1, sp, 0x100
    sb v1, 0x104(sp)
    sb v0, 0x105(sp)
    sw s1, 0x100(sp)
    sb s3, 0x106(sp)
    jal func_00138220
    sb zero, 0x107(sp)
    lw a0, 0x68(s0)
L00133F44:
    addiu a1, zero, -0x2
    lw v1, 0x64(s0)
    sll a0, a0, 3
    addu v1, v1, a0
    sw a1, -0x4(v1)
    lw a0, 0x68(s0)
    lw v1, 0x64(s0)
    sll a0, a0, 3
    addu v1, v1, a0
    b L0013363C
    sb zero, -0x6(v1)
L00133F70:
    lw a1, 0x68(s0)
L00133F74:
    addiu v1, zero, -0x1
    lw a0, 0x64(s0)
    addiu a1, a1, -0x1
    sll a1, a1, 3
    addu a0, a0, a1
    lw a0, 0x4(a0)
    beq a0, v1, L00134294
    nop
    lw v1, 0x18(s0)
    xori v1, v1, 0xA
    sltiu v1, v1, 0x1
    bnez v1, L00133FB0
    nop
    xor v1, s1, zero
    sltiu v1, v1, 0x1
L00133FB0:
    bnez v1, L00133FC0
    nop
    xori v1, s1, 0x7D
    sltiu v1, v1, 0x1
L00133FC0:
    bnez v1, L00133FD0
    nop
    xori v1, s1, 0x3B
    sltiu v1, v1, 0x1
L00133FD0:
    bnez v1, L00134294
    nop
    jal func_0013C050
    addiu a0, s0, 0x10
    bgez s2, L0013404C
    sw v0, 0x0(s0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s3, v0, zero
    lw a0, 0x4(s0)
    daddu s2, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu a1, zero, 0x26
    addiu v1, zero, 0x130
    sb a1, 0xFC(sp)
    sb v0, 0xFD(sp)
    sw s2, 0xF8(sp)
    bne s1, v1, L00134034
    sb s3, 0xFE(sp)
    b L00134038
    addiu v0, zero, -0x1
L00134034:
    addiu v0, zero, 0x1
L00134038:
    sb v0, 0xFF(sp)
    jal func_00138220
    addiu a1, sp, 0xF8
    b L0013409C
    nop
L0013404C:
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s2, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu a1, zero, 0x27
    addiu v1, zero, 0x130
    sb a1, 0x12C(sp)
    sb v0, 0x12D(sp)
    sw s2, 0x128(sp)
    bne s1, v1, L0013408C
    sb zero, 0x12E(sp)
    b L00134090
    addiu v0, zero, -0x1
L0013408C:
    addiu v0, zero, 0x1
L00134090:
    sb v0, 0x12F(sp)
    jal func_00138220
    addiu a1, sp, 0x128
L0013409C:
    b L00134294
    nop
    lw v1, 0x68(s0)
L001340A8:
    addiu a1, zero, -0x1
    lw v0, 0x64(s0)
    sll v1, v1, 3
    addu v0, v0, v1
    lw v0, -0x4(v0)
    beql v0, a1, L00134168
    lw a0, 0x4(s0)
    bgezl s2, L00134130
    lw a0, 0x4(s0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s4, v0, zero
    lw a0, 0x4(s0)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x7
    addiu a1, sp, 0x120
    sb v1, 0x124(sp)
    sb v0, 0x127(sp)
    sb s1, 0x125(sp)
    sw s4, 0x120(sp)
    jal func_00138220
    sb s3, 0x126(sp)
    b L00134198
    lw v1, 0x68(s0)
    lw a0, 0x4(s0)
L00134130:
    jal func_00136F20
    nop
    lw a0, 0x4(s0)
    addiu v1, zero, 0xA
    addiu a1, sp, 0x118
    sb v1, 0x11C(sp)
    sb v0, 0x11D(sp)
    sw zero, 0x118(sp)
    sb zero, 0x11E(sp)
    jal func_00138220
    sb zero, 0x11F(sp)
    b L00134194
    nop
    lw a0, 0x4(s0)
L00134168:
    jal func_00136F20
    nop
    lw a0, 0x4(s0)
    addiu v1, zero, 0xA
    addiu a1, sp, 0x110
    sb v1, 0x114(sp)
    sb v0, 0x115(sp)
    sw zero, 0x110(sp)
    sb zero, 0x116(sp)
    jal func_00138220
    sb zero, 0x117(sp)
L00134194:
    lw v1, 0x68(s0)
L00134198:
    addiu a1, zero, -0x1
    lw v0, 0x64(s0)
    addiu a0, s0, 0x10
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_0013C050
    sw a1, -0x4(v0)
    sw v0, 0x0(s0)
    b L00134210
    addiu s1, zero, 0x1
    addiu a0, sp, 0x68
L001341C4:
    daddu a1, s0, zero
    jal func_00125370
    addiu a2, zero, 0x1
    jal func_001342C0
    daddu a0, s0, zero
    lw v1, 0x0(s0)
    addiu v0, zero, 0x2C
    bne v1, v0, L00134210
    addiu s1, s1, 0x1
    jal func_00126AE0
    daddu a0, s0, zero
    lw v1, 0x0(s0)
    addiu v0, zero, 0x29
    bnel v1, v0, L00134214
    lw v1, 0x0(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x49F0
L00134210:
    lw v1, 0x0(s0)
L00134214:
    addiu v0, zero, 0x29
    bnel v1, v0, L001341C4
    addiu a0, sp, 0x68
    jal func_00126AE0
    daddu a0, s0, zero
    b L0013423C
    daddu s3, zero, zero
L00134230:
    jal func_00137050
    lw a0, 0x4(s0)
    addiu s3, s3, 0x1
L0013423C:
    addiu v0, s1, -0x1
    slt v0, s3, v0
    bnez v0, L00134230
    nop
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s4, v0, zero
    lw a0, 0x4(s0)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a3, s3, zero
    daddu t0, s4, zero
    daddu t1, s1, zero
    addiu a1, zero, 0x6
    jal func_00126930
    daddu a2, v0, zero
    b L00133640
    lw s1, 0x0(s0)
L00134294:
    ld ra, 0x50(sp)
L00134298:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

