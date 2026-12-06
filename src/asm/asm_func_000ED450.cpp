/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000E19A0(void);
extern "C" void func_000E1B50(void);
extern "C" void func_000E1C60(void);
extern "C" void func_000E1DB0(void);
extern "C" void func_000E1E00(void);
extern "C" void func_000E5A40(void);
extern "C" void func_000E7490(void);
extern "C" void func_000E77B0(void);
extern "C" void func_000E77C0(void);
extern "C" void func_000E7D50(void);
extern "C" void func_000E8D80(void);
extern "C" void func_000EA5E0(void);
extern "C" void func_000EB880(void);
extern "C" void func_000EBA80(void);
extern "C" void func_000EDC30(void);
extern "C" void func_000EDD20(void);
extern "C" void func_000EDD30(void);
extern "C" void Message_MsgIsDead_Destruct(void);
extern "C" void func_000EDE10(void);
extern "C" void Message_MsgIsDead_Construct(void);
extern "C" void func_000EDE90(void);
extern "C" void func_000EDEA0(void);
extern "C" void func_000EDEB0(void);
extern "C" void func_000EDEC0(void);
extern "C" void func_000EDED0(void);
extern "C" void func_000EE170(void);
extern "C" void func_000EE330(void);
extern "C" void func_000EE4A0(void);
extern "C" void func_000F01F0(void);
extern "C" void func_000F0200(void);
extern "C" void func_000F0430(void);
extern "C" void func_000F04A0(void);
extern "C" void func_000F0550(void);
extern "C" void func_000F0610(void);
extern "C" void func_000F0690(void);
extern "C" void func_000F08D0(void);
extern "C" void func_000F08E0(void);
extern "C" void func_000F11C0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD720(void);
extern "C" void func_0010D330(void);
extern "C" void func_0010D340(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F0DB0(void);
extern "C" void func_002DADB0(void);
extern "C" void func_00324900(void);
extern "C" void func_003249B0(void);
extern "C" void func_00324B20(void);
extern "C" void func_00324B50(void);
extern "C" void func_0037B9E0(void);
extern "C" void func_0038A810(void);
extern "C" void func_0042D1F0(void);
extern "C" void func_0042D360(void);
#pragma schedule off
extern "C" asm void func_000ED450(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal func_000E5A40
    daddu s0, zero, zero
    jal func_000E19A0
    daddu a0, v0, zero
    lw v0, 0x8(v0)
    andi v0, v0, 0x4
    bnez v0, L000ED4A8
    nop
    jal func_000E5A40
    nop
    daddu a0, v0, zero
    jal func_000E1C60
    daddu a1, zero, zero
    andi v0, v0, 0xFF
    bnez v0, L000ED544
    nop
L000ED4A8:
    jal func_000E5A40
    nop
    daddu a0, v0, zero
    jal func_000E1C60
    daddu a1, zero, zero
    andi v0, v0, 0xFF
    bnel v0, zero, L000ED4DC
    addiu a0, zero, 0x2
    jal func_000E5A40
    nop
    jal func_000E1B50
    daddu a0, v0, zero
    addiu a0, zero, 0x2
L000ED4DC:
    jal func_00324B20
    nop
    bnez v0, L000ED544
    nop
    jal func_0038A810
    nop
    beqz v0, L000ED544
    nop
    lbu v0, 0x6C(s1)
    bnez v0, L000ED544
    nop
    jal func_00324900
    addiu a0, zero, 0x2
    jal func_000E5A40
    nop
    daddu a0, v0, zero
    jal func_000E1E00
    daddu a1, zero, zero
    beql v0, zero, L000ED544
    addiu s0, zero, 0x1
    jal func_000E5A40
    nop
    daddu a0, v0, zero
    jal func_000E1DB0
    daddu a1, zero, zero
    addiu s0, zero, 0x1
L000ED544:
    jal func_000EDEC0
    nop
    andi v0, v0, 0xFF
    bnez v0, L000ED570
    nop
    jal func_0042D1F0
    nop
    jal func_0042D360
    daddu a0, v0, zero
    jal func_002DADB0
    addiu a0, s1, 0x674
L000ED570:
    jal func_000EDEC0
    nop
    andi v0, v0, 0xFF
    beqz v0, L000ED594
    nop
    lw v1, 0x798(s1)
    addiu v0, zero, 0x6
    bne v1, v0, L000ED5B0
    nop
L000ED594:
    lui a0, 0x88
    jal func_000EBA80
    addiu a0, a0, -0x850
    beqz v0, L000ED5B0
    nop
    jal func_000EDED0
    daddu a0, s1, zero
L000ED5B0:
    jal func_000EDEC0
    nop
    andi v0, v0, 0xFF
    beql v0, zero, L000ED5D8
    lw v0, 0x54(s1)
    lw v1, 0x54(s1)
    addiu v0, zero, 0x5
    bne v1, v0, L000ED9D0
    nop
    lw v0, 0x54(s1)
L000ED5D8:
    sltiu at, v0, 0xA
    beqz at, L000ED9D0
    nop
    lui v1, 0x7A
    sll v0, v0, 2
    addiu v1, v1, 0x72C0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lbu v1, 0x6D(s1)
    addiu v0, zero, 0x1
    beq v1, v0, L000ED9D0
    nop
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beqz v0, L000ED63C
    nop
    jal func_000FD720
    addiu a0, s1, 0x150
    beqz v0, L000ED63C
    nop
    jal func_000FD190
    addiu a0, s1, 0x150
L000ED63C:
    lui a0, 0x88
    jal func_000EBA80
    addiu a0, a0, -0x850
    beql v0, zero, L000ED71C
    daddu a0, s1, zero
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000ED6A4
    lui a0, 0x88
    jal func_000EE330
    daddu a0, s1, zero
    bnez v0, L000ED758
    nop
    jal func_000E77B0
    nop
    jal func_000EDEB0
    daddu a0, v0, zero
    beqz v0, L000ED9D0
    nop
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0x9
    b L000ED9D0
    nop
L000ED6A4:
    jal func_000E7D50
    addiu a0, a0, -0x850
    bnez v0, L000ED6F0
    nop
    jal func_000EE170
    daddu a0, s1, zero
    bnez v0, L000ED758
    nop
    jal func_000E77B0
    nop
    jal func_000EDEB0
    daddu a0, v0, zero
    beqz v0, L000ED9D0
    nop
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0x9
    b L000ED9D0
    nop
L000ED6F0:
    jal func_000E77B0
    nop
    jal func_000EDEB0
    daddu a0, v0, zero
    beqz v0, L000ED9D0
    nop
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0x9
    b L000ED9D0
    nop
L000ED71C:
    jal func_000EE4A0
    nop
    bnez v0, L000ED758
    nop
    jal func_000E77B0
    nop
    jal func_000EDEB0
    daddu a0, v0, zero
    beqz v0, L000ED9D0
    nop
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0x9
    b L000ED9D0
    nop
L000ED758:
    lui a0, 0x88
    jal func_000EB880
    addiu a0, a0, -0x850
    bnez v0, L000ED9D0
    nop
    daddu a0, s1, zero
    jal func_000EDEA0
    addiu a1, zero, 0x1
    lui a0, 0x88
    jal func_000EBA80
    addiu a0, a0, -0x850
    beql v0, zero, L000ED7A0
    lui a0, 0x88
    lw a1, -0x5280(gp)
    jal func_000F01F0
    daddu a0, s1, zero
    b L000ED7B8
    daddu a0, s1, zero
L000ED7A0:
    jal func_000E77C0
    addiu a0, a0, -0x850
    daddu a1, v0, zero
    jal func_000F01F0
    daddu a0, s1, zero
    daddu a0, s1, zero
L000ED7B8:
    jal func_000EDEA0
    addiu a1, zero, 0x2
    daddu a0, s1, zero
    jal func_000F0200
    daddu a1, zero, zero
    daddu a0, s1, zero
    jal func_000EDEA0
    addiu a1, zero, 0x3
    b L000ED9D0
    nop
    jal func_000F0430
    daddu a0, s1, zero
    beqz v0, L000ED9D0
    nop
    daddu a0, s1, zero
    jal func_000EDEA0
    addiu a1, zero, 0x4
    lui a0, 0x88
    jal func_000EBA80
    addiu a0, a0, -0x850
    beql v0, zero, L000ED830
    lui a0, 0x88
    lw a1, -0x5280(gp)
    jal func_000F08D0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_000EDEA0
    addiu a1, zero, 0x5
    b L000ED9D0
    nop
L000ED830:
    jal func_000E77C0
    addiu a0, a0, -0x850
    addiu s2, v0, 0x1
    slti at, s2, 0x2
    beql at, zero, L000ED85C
    addiu a0, s1, 0x5B0
    daddu a0, s1, zero
    jal func_000EDEA0
    daddu a1, zero, zero
    b L000ED9D0
    nop
L000ED85C:
    jal func_000EDE90
    nop
    slt at, s2, v0
    beql at, zero, L000ED890
    daddu a0, s1, zero
    daddu a1, s2, zero
    jal func_000F08D0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_000EDEA0
    addiu a1, zero, 0x5
    b L000ED9D0
    nop
L000ED890:
    jal func_000EDEA0
    daddu a1, zero, zero
    b L000ED9D0
    nop
    jal func_000F08E0
    daddu a0, s1, zero
    beqz v0, L000ED9D0
    nop
    lui a0, 0x88
    sw zero, 0x5C(s1)
    jal func_000EBA80
    addiu a0, a0, -0x850
    bnel v0, zero, L000ED8E0
    daddu a0, s1, zero
    lui a0, 0x88
    jal func_000E77C0
    addiu a0, a0, -0x850
    addiu v0, v0, 0x1
    sw v0, -0x5280(gp)
    daddu a0, s1, zero
L000ED8E0:
    jal func_000EDEA0
    addiu a1, zero, 0x6
    b L000ED9D0
    nop
    lw a1, -0x5280(gp)
    jal func_000F04A0
    daddu a0, s1, zero
    beqz v0, L000ED9D0
    nop
    daddu a0, s1, zero
    addiu a1, zero, 0x7
    jal func_000EDEA0
    sw zero, 0x5C(s1)
    b L000ED9D0
    nop
    lw a1, -0x5280(gp)
    jal func_000F0550
    daddu a0, s1, zero
    beqz v0, L000ED9D0
    nop
    lui a0, 0x88
    sw zero, 0x5C(s1)
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000ED960
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_000EDEA0
    addiu a1, zero, 0x8
    b L000ED9D0
    nop
L000ED960:
    jal func_000EDEA0
    addiu a1, zero, 0x9
    b L000ED9D0
    nop
    lw v0, 0x7F0(s1)
    beqz v0, L000ED9D0
    nop
    lw a1, -0x5280(gp)
    jal func_000F0690
    daddu a0, s1, zero
    beqz v0, L000ED9D0
    nop
    sw zero, 0x5C(s1)
    daddu a0, s1, zero
    addiu a1, zero, 0x9
    jal func_000EDEA0
    sw zero, 0x7F0(s1)
    b L000ED9D0
    nop
    lw a1, -0x5280(gp)
    jal func_000F0610
    daddu a0, s1, zero
    beqz v0, L000ED9D0
    nop
    daddu a0, s1, zero
    daddu a1, zero, zero
    jal func_000EDEA0
    sw zero, 0x5C(s1)
L000ED9D0:
    jal func_000EDEC0
    nop
    andi v0, v0, 0xFF
    beql v0, zero, L000EDA00
    lwc1 $f1, 0x44(s1)
    jal func_00324B20
    addiu a0, zero, 0x6
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    bnel v1, v0, L000EDB64
    lw v1, 0x54(s1)
    lwc1 $f1, 0x44(s1)
L000EDA00:
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1f L000EDAB0
    nop
    jal Message_MsgIsDead_Construct
    addiu a0, sp, 0x40
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    lw t9, 0x1C(v0)
    daddu a0, v0, zero
    lw t9, 0xFC(t9)
    jalr ra, t9
    addiu a1, sp, 0x40
    jal func_0037B9E0
    andi s2, v0, 0xFF
    bnez s2, L000EDA68
    nop
    bnez v0, L000EDA68
    nop
    beql s0, zero, L000EDAA0
    addiu a0, sp, 0x40
L000EDA68:
    jal func_000EDE10
    nop
    swc1 $f0, 0x44(s1)
    jal func_00324B20
    addiu a0, zero, 0x6
    beqz v0, L000EDA8C
    nop
    jal func_003249B0
    addiu a0, zero, 0x6
L000EDA8C:
    jal func_00324B50
    nop
    addiu v0, zero, 0x1
    sb v0, 0x6C(s1)
    addiu a0, sp, 0x40
L000EDAA0:
    jal Message_MsgIsDead_Destruct
    addiu a1, zero, -0x1
    b L000EDB60
    nop
L000EDAB0:
    jal func_000EDE10
    nop
    lwc1 $f2, 0x44(s1)
    lui v0, 0x42B4
    mtc1 v0, $f1
    nop
    add.s $f0, $f2, $f0
    c.le.s $f0, $f1
    bc1t L000EDB60
    swc1 $f0, 0x44(s1)
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L000EDB48
    daddu a0, s1, zero
    lui a0, 0x88
    jal func_000EA5E0
    addiu a0, a0, -0x850
    lw v1, 0x8(v0)
    addiu v0, zero, 0x1
    beq v1, v0, L000EDB44
    nop
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    jal func_000EDD30
    addiu a1, zero, 0x2
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    jal func_000EDD20
    addiu a1, zero, 0x1
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0x9
    b L000EDB60
    nop
L000EDB44:
    daddu a0, s1, zero
L000EDB48:
    jal func_000E8D80
    addiu a1, zero, 0xA
    jal func_00324B50
    nop
    addiu v0, zero, 0x1
    sb v0, 0x6C(s1)
L000EDB60:
    lw v1, 0x54(s1)
L000EDB64:
    addiu v0, zero, 0x5
    beq v1, v0, L000EDC04
    nop
    lw v1, 0x798(s1)
    addiu v0, zero, 0x6
    beq v1, v0, L000EDC04
    nop
    lw v1, 0x58(s1)
    addiu v0, zero, 0x1
    bnel v1, v0, L000EDBB0
    addiu v0, zero, 0x3
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0xB
    jal func_00324B50
    nop
    addiu v0, zero, 0x1
    b L000EDC04
    sb v0, 0x6C(s1)
L000EDBB0:
    bnel v1, v0, L000EDBE0
    addiu v0, zero, 0x4
    jal func_000F11C0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0xB
    jal func_00324B50
    nop
    addiu v0, zero, 0x1
    b L000EDC04
    sb v0, 0x6C(s1)
L000EDBE0:
    bne v1, v0, L000EDC04
    nop
    daddu a0, s1, zero
    jal func_000E8D80
    addiu a1, zero, 0xB
    jal func_00324B50
    nop
    addiu v0, zero, 0x1
    sb v0, 0x6C(s1)
L000EDC04:
    jal func_000EDC30
    nop
    jal func_001F0DB0
    daddu a0, v0, zero
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

