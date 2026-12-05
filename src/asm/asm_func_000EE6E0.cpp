/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000E1DB0(void);
extern "C" void func_000E1E00(void);
extern "C" void func_000E4760(void);
extern "C" void func_000E5540(void);
extern "C" void func_000E5920(void);
extern "C" void func_000E5A40(void);
extern "C" void func_000E7480(void);
extern "C" void func_000E7490(void);
extern "C" void func_000E77B0(void);
extern "C" void func_000E7D50(void);
extern "C" void func_000E7F90(void);
extern "C" void func_000E7FB0(void);
extern "C" void func_000E8D80(void);
extern "C" void func_000EBA80(void);
extern "C" void func_000ECB70(void);
extern "C" void func_000EDC30(void);
extern "C" void func_000EEE30(void);
extern "C" void func_000EEE40(void);
extern "C" void func_000EEE60(void);
extern "C" void func_000EFA20(void);
extern "C" void func_000F0200(void);
extern "C" void func_000F0430(void);
extern "C" void func_000F10B0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_000FDA10(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_0010D470(void);
extern "C" void func_00110BF0(void);
extern "C" void func_00110F40(void);
extern "C" void func_001ED970(void);
extern "C" void func_001F0DB0(void);
extern "C" void func_002C5410(void);
extern "C" void func_00324900(void);
extern "C" void func_00364F90(void);
extern "C" void func_00369620(void);
extern "C" void func_00389B60(void);
extern "C" void func_003A06B0(void);
extern "C" void func_003A0720(void);
extern "C" void func_003A73A0(void);
extern "C" void func_003AB900(void);
extern "C" void func_00404150(void);
extern "C" void func_004E4890(void);
#pragma schedule off
extern "C" asm void func_000EE6E0(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a2, 0x24(a0)
    bnez a2, L000EE804
    daddu s0, a0, zero
    jal func_000E5A40
    nop
    daddu a0, v0, zero
    jal func_000E1E00
    daddu a1, zero, zero
    beqz v0, L000EE738
    nop
    jal func_000E5A40
    nop
    daddu a0, v0, zero
    jal func_000E1DB0
    daddu a1, zero, zero
L000EE738:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beqz v0, L000EE754
    nop
    jal func_00324900
    addiu a0, zero, 0x3
L000EE754:
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    beql v0, v1, L000EE788
    daddu a0, s0, zero
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    jal func_003AB900
    daddu a0, v0, zero
    daddu a0, s0, zero
L000EE788:
    jal func_000F0200
    addiu a1, zero, 0x1
    jal func_000E77B0
    nop
    jal func_000EEE60
    daddu a0, v0, zero
    beqz v0, L000EE7B8
    nop
    jal func_00364F90
    nop
    jal func_00369620
    daddu a0, v0, zero
L000EE7B8:
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bne v0, v1, L000EE7EC
    nop
    jal func_000E77B0
    nop
    jal func_000EEE40
    daddu a0, v0, zero
    addiu v1, zero, 0x64
    b L000EEE10
    sw v1, 0x24(s0)
L000EE7EC:
    jal func_004E4890
    nop
    lw v1, 0x24(s0)
    addiu v1, v1, 0x1
    b L000EEE10
    sw v1, 0x24(s0)
L000EE804:
    addiu a1, zero, 0x1
    bnel a2, a1, L000EE9C4
    addiu v1, zero, 0x2
    jal func_000F0430
    nop
    beql v0, zero, L000EEE14
    ld ra, 0x50(sp)
    jal func_000FD720
    addiu a0, s0, 0x150
    beql v0, zero, L000EE83C
    addiu v0, zero, -0x1
    jal func_000FD190
    addiu a0, s0, 0x150
    addiu v0, zero, -0x1
L000EE83C:
    lui a0, 0x88
    addiu a0, a0, -0x850
    jal func_000EBA80
    sw v0, 0x7A4(s0)
    beql v0, zero, L000EE9B4
    sw zero, 0x7A8(s0)
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beqz v0, L000EE87C
    nop
    lui a0, 0x88
    jal func_0010D470
    addiu a0, a0, -0x850
    beqz v0, L000EE9B0
    nop
L000EE87C:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    bnez v0, L000EE9B0
    nop
    b L000EE8C0
    daddu a0, zero, zero
L000EE898:
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, s0, v1
    lw v1, 0x728(v1)
    bgezl v1, L000EE8C0
    addiu a0, a0, 0x1
    b L000EE8CC
    sw a0, 0x7A4(s0)
L000EE8C0:
    slti v1, a0, 0x3
    bnel v1, zero, L000EE898
    sll v1, a0, 1
L000EE8CC:
    lw v1, 0x7A4(s0)
    bgez v1, L000EE9B0
    nop
    addiu s2, zero, 0xFF
    b L000EE97C
    daddu s1, zero, zero
L000EE8E4:
    lui a0, 0x88
    addu v0, v0, s1
    addiu a0, a0, -0x850
    sll v0, v0, 2
    addu v0, v0, s1
    sll v0, v0, 2
    addu v0, s0, v0
    lw s4, 0x728(v0)
    jal func_000E7480
    addiu s3, v0, 0x728
    beql s4, v0, L000EE97C
    addiu s1, s1, 0x1
    lw a0, 0x18(s0)
    jal func_00110F40
    daddu a1, s4, zero
    beql v0, zero, L000EE988
    sw s1, 0x7A4(s0)
    lui a0, 0x88
    jal func_000E7480
    addiu a0, a0, -0x850
    lw a0, 0x0(s3)
    lui v1, 0x4000
    mtc1 v1, $f0
    subu v0, a0, v0
    mtc1 v0, $f1
    nop
    cvt.s.w $f1, $f1
    abs.s $f1, $f1
    c.lt.s $f1, $f0
    bc1tl L000EE968
    slt at, a0, s2
    b L000EE988
    sw s1, 0x7A4(s0)
L000EE968:
    beqz at, L000EE978
    nop
    daddu s2, a0, zero
    sw s1, 0x7A4(s0)
L000EE978:
    addiu s1, s1, 0x1
L000EE97C:
    slti v0, s1, 0x3
    bnel v0, zero, L000EE8E4
    sll v0, s1, 1
L000EE988:
    lw v1, 0x7A4(s0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, s0
    lw a1, 0x728(v0)
    jal func_00110BF0
    lw a0, 0x18(s0)
L000EE9B0:
    sw zero, 0x7A8(s0)
L000EE9B4:
    lw v1, 0x24(s0)
    addiu v1, v1, 0x1
    b L000EEE10
    sw v1, 0x24(s0)
L000EE9C4:
    bnel a2, v1, L000EEA10
    addiu v1, zero, 0x3
    lw v1, 0x7A8(s0)
    addiu v1, v1, 0x1
    sw v1, 0x7A8(s0)
    slti v1, v1, 0xA
    bnez v1, L000EEE10
    nop
    jal func_000F0200
    nop
    lw a1, 0x7A4(s0)
    bltzl a1, L000EEA04
    lw v1, 0x24(s0)
    jal func_000F10B0
    daddu a0, s0, zero
    lw v1, 0x24(s0)
L000EEA04:
    addiu v1, v1, 0x1
    b L000EEE10
    sw v1, 0x24(s0)
L000EEA10:
    bnel a2, v1, L000EEA48
    addiu v1, zero, 0x4
    jal func_000F0430
    nop
    beqz v0, L000EEE10
    nop
    jal func_000EDC30
    nop
    jal func_001F0DB0
    daddu a0, v0, zero
    lw v1, 0x24(s0)
    addiu v1, v1, 0x1
    b L000EEE10
    sw v1, 0x24(s0)
L000EEA48:
    bnel a2, v1, L000EEBE4
    addiu v1, zero, 0x5
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L000EEA6C
    lui a0, 0x88
    b L000EEB30
    addiu s2, zero, 0xB
L000EEA6C:
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L000EEA9C
    addiu s2, zero, -0x1
    lui a0, 0x88
    jal func_0010D470
    addiu a0, a0, -0x850
    bnez v0, L000EEA98
    nop
    b L000EEB30
    addiu s2, zero, 0x7
L000EEA98:
    addiu s2, zero, -0x1
L000EEA9C:
    b L000EEB20
    daddu s1, zero, zero
L000EEAA4:
    jal func_000EBA80
    addiu a0, a0, -0x850
    beql v0, zero, L000EEAE0
    sll v1, s1, 1
    sll v0, s1, 1
    addu v0, v0, s1
    sll v0, v0, 2
    addu v0, v0, s1
    sll v0, v0, 2
    addu v0, s0, v0
    lw v0, 0x728(v0)
    bgezl v0, L000EEB20
    addiu s1, s1, 0x1
    daddu s2, s1, zero
    sll v1, s1, 1
L000EEAE0:
    addiu v0, zero, 0x9
    addu v1, v1, s1
    sll v1, v1, 4
    addu a0, s0, v1
    lw v1, 0x1A8(a0)
    bnel v1, v0, L000EEB04
    addiu a0, a0, 0x17C
    b L000EEB2C
    daddu s2, s1, zero
L000EEB04:
    jal func_000FD720
    nop
    bnez v0, L000EEB1C
    nop
    b L000EEB2C
    daddu s2, s1, zero
L000EEB1C:
    addiu s1, s1, 0x1
L000EEB20:
    slti v0, s1, 0x3
    bnel v0, zero, L000EEAA4
    lui a0, 0x88
L000EEB2C:
    addiu s2, s2, 0x6
L000EEB30:
    lui a0, 0x88
    daddu s1, zero, zero
    jal func_000E7D50
    addiu a0, a0, -0x850
    bnel v0, zero, L000EEB94
    lui a0, 0x88
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x58
    bnel v0, v1, L000EEB6C
    lui a0, 0x88
    lui v0, 0x7A
    b L000EEBC0
    lw a1, 0x731C(v0)
L000EEB6C:
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L000EEB8C
    lui v0, 0x7A
    lui v0, 0x7A
    lw a1, 0x7320(v0)
    b L000EEBC0
    addiu s1, zero, 0x1
L000EEB8C:
    b L000EEBC0
    lw a1, 0x7310(v0)
L000EEB94:
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L000EEBB4
    lui v0, 0x7A
    lui v0, 0x7A
    lw a1, 0x7318(v0)
    b L000EEBC0
    addiu s1, zero, 0x1
L000EEBB4:
    addiu s2, zero, 0xB
    lw a1, 0x7314(v0)
    addiu s1, zero, 0x1
L000EEBC0:
    daddu a2, s2, zero
    daddu a3, s1, zero
    addiu a0, s0, 0x150
    jal func_000FD460
    daddu t0, zero, zero
    lw v1, 0x24(s0)
    addiu v1, v1, 0x1
    b L000EEE10
    sw v1, 0x24(s0)
L000EEBE4:
    bnel a2, v1, L000EED4C
    addiu v1, zero, 0x6
    jal func_000FD610
    addiu a0, s0, 0x150
    beqz v0, L000EEE10
    nop
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    daddu s1, v0, zero
    addiu a0, s0, 0x150
    jal func_000FDA10
    addiu a1, zero, 0x4
    daddu a0, s1, zero
    jal func_003A73A0
    daddu a1, v0, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L000EEC5C
    addiu a0, zero, 0x1
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    jal func_003A06B0
    daddu a0, v0, zero
    b L000EEC68
    nop
L000EEC5C:
    addiu a1, s0, 0x150
    jal func_00389B60
    daddu a2, zero, zero
L000EEC68:
    lui a0, 0x88
    jal func_000E7D50
    addiu a0, a0, -0x850
    bnel v0, zero, L000EECB4
    lui a0, 0x88
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnez v0, L000EECF4
    nop
    jal func_000E5920
    nop
    daddu a0, v0, zero
    jal func_000E5540
    addiu a1, zero, 0x7
    jal func_000E4760
    daddu a0, v0, zero
    b L000EECF4
    nop
L000EECB4:
    jal func_000E7D50
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bne v0, v1, L000EECF4
    nop
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnez v0, L000EECF4
    nop
    jal func_000ECB70
    addiu a0, zero, 0x1
    jal func_000EEE30
    daddu a0, zero, zero
    jal func_00404150
    addiu a0, zero, 0x1
L000EECF4:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L000EED40
    lw v1, 0x24(s0)
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    beqz v0, L000EED3C
    nop
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_002C5410
    addiu a1, zero, 0x1
L000EED3C:
    lw v1, 0x24(s0)
L000EED40:
    addiu v1, v1, 0x1
    b L000EEE10
    sw v1, 0x24(s0)
L000EED4C:
    bnel a2, v1, L000EED94
    slti v1, a2, 0x64
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beqz v0, L000EEE10
    nop
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    jal func_003A0720
    daddu a0, v0, zero
    beqz v0, L000EEE10
    nop
    addiu v1, zero, 0x64
    b L000EEE10
    sw v1, 0x24(s0)
L000EED94:
    bnez v1, L000EEE10
    nop
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    daddu a0, s0, zero
    jal func_000E8D80
    addiu a1, zero, 0xB
    jal func_000EEE30
    addiu a0, zero, 0x1
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L000EEE08
    daddu a0, s0, zero
    jal func_000E77B0
    nop
    jal func_000EEE60
    daddu a0, v0, zero
    bnez v0, L000EEE04
    nop
    lw a0, 0x58(s0)
    addiu v1, zero, 0x3
    beq a0, v1, L000EEE10
    nop
    addiu v1, zero, 0x1
    beq a0, v1, L000EEE10
    nop
L000EEE04:
    daddu a0, s0, zero
L000EEE08:
    jal func_000EFA20
    addiu a1, zero, 0x2
L000EEE10:
    ld ra, 0x50(sp)
L000EEE14:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

