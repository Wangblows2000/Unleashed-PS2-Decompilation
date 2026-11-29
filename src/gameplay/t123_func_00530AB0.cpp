/* ASM FALLBACK: non-MW code ($at macro branches); C not attempted */
#include "common.h"
extern "C" void func_0051A4F0(void);
extern "C" void func_0051A7E0(void);
extern "C" void func_0051B010(void);
extern "C" void func_0051C500(void);
extern "C" void func_0051CB80(void);
extern "C" void func_0051CC00(void);
#pragma schedule off
extern "C" asm void func_00530AB0(void) {
    addiu sp, sp, -0x10
    lui v1, 0x180
    sd ra, 0x0(sp)
    lw a3, 0x0(a1)
    lw t0, 0x1C(a1)
    and a3, a3, v1
    bne a3, v1, @L00530BC8
    lw t1, 0x24(a1)
    lw a3, 0x0(a0)
    addiu v1, zero, 0x800
    beql a3, v1, @L00530B1C
    lh a2, 0xA(a1)
    addiu v1, zero, 0x400
    beql a3, v1, @L00530AF4
    lh v1, 0xA(a1)
    b @L00530B6C
    lw a0, 0x4(a1)
@L00530AF4:
    bgtzl v1, @L00530D38
    ld ra, 0x0(sp)
    lw a3, 0x4(a0)
    lui v1, 0xDFFF
    ori v1, v1, 0xFFFF
    lw a0, 0x50(a3)
    addiu a2, a3, 0x58
    and v1, a0, v1
    b @L00530B68
    sw v1, 0x50(a3)
@L00530B1C:
    slti at, a2, 0x2
    beqz at, @L00530D34
    nop
    lw a3, 0x4(a0)
    sll v1, a2, 3
    subu a0, v1, a2
    sll a0, a0, 4
    lui v1, 0xDFFF
    addu a2, a0, a3
    ori v1, v1, 0xFFFF
    lw a0, 0x50(a2)
    and v1, a0, v1
    sw v1, 0x50(a2)
    lh a0, 0xA(a1)
    sll v1, a0, 3
    subu v1, v1, a0
    sll v1, v1, 4
    addu v1, a3, v1
    addiu a2, v1, 0x58
@L00530B68:
    lw a0, 0x4(a1)
@L00530B6C:
    addiu v1, zero, 0x10
    andi a0, a0, 0xE77
    beq a0, v1, @L00530D34
    nop
    addiu v1, zero, 0x1
    beq a0, v1, @L00530D34
    nop
    addiu v1, zero, 0x4
    beql a0, v1, @L00530BB8
    daddu a0, t1, zero
    addiu v1, zero, 0x2
    beql a0, v1, @L00530BA8
    daddu a0, t1, zero
    b @L00530D34
    nop
@L00530BA8:
    jal func_0051CC00
    daddu a1, t0, zero
    b @L00530D34
    nop
@L00530BB8:
    jal func_0051CB80
    daddu a1, t0, zero
    b @L00530D34
    nop
@L00530BC8:
    lw t2, 0x0(a0)
    addiu v1, zero, 0x800
    beql t2, v1, @L00530C30
    lh t2, 0xA(a1)
    addiu v1, zero, 0x400
    beql t2, v1, @L00530BEC
    lh v1, 0xA(a1)
    b @L00530CB4
    lw a0, 0x4(a1)
@L00530BEC:
    bgtz v1, @L00530D34
    nop
    lw t3, 0x4(a0)
    lui v1, 0xDFFF
    lw t2, 0x50(t3)
    ori a0, v1, 0xFFFF
    lui v1, 0x100
    and a0, t2, a0
    beq a3, v1, @L00530C28
    sw a0, 0x50(t3)
    lui v1, 0x80
    beql a3, v1, @L00530CB0
    addiu a2, t3, 0x58
    b @L00530CB0
    nop
@L00530C28:
    b @L00530CB0
    addiu a2, t3, 0x5C
@L00530C30:
    slti at, t2, 0x2
    beqz at, @L00530D34
    nop
    lw v1, 0x4(a0)
    sll a0, t2, 3
    subu t2, a0, t2
    sll t3, t2, 4
    lui a0, 0xDFFF
    addu t4, t3, v1
    ori t2, a0, 0xFFFF
    lw t3, 0x50(t4)
    lui a0, 0x100
    and t2, t3, t2
    beq a3, a0, @L00530C98
    sw t2, 0x50(t4)
    lui a0, 0x80
    beql a3, a0, @L00530C80
    lh a2, 0xA(a1)
    b @L00530CB0
    nop
@L00530C80:
    sll a0, a2, 3
    subu a0, a0, a2
    sll a0, a0, 4
    addu v1, v1, a0
    b @L00530CB0
    addiu a2, v1, 0x58
@L00530C98:
    lh a2, 0xA(a1)
    sll a0, a2, 3
    subu a0, a0, a2
    sll a0, a0, 4
    addu v1, v1, a0
    addiu a2, v1, 0x5C
@L00530CB0:
    lw a0, 0x4(a1)
@L00530CB4:
    addiu v1, zero, 0x20
    andi a0, a0, 0xE77
    beql a0, v1, @L00530D2C
    daddu a0, t1, zero
    addiu v1, zero, 0x10
    beql a0, v1, @L00530D1C
    daddu a0, t1, zero
    addiu v1, zero, 0x4
    beql a0, v1, @L00530D0C
    daddu a0, t1, zero
    addiu v1, zero, 0x2
    beql a0, v1, @L00530CFC
    daddu a0, t1, zero
    addiu v1, zero, 0x1
    beq a0, v1, @L00530D34
    nop
    b @L00530D34
    nop
@L00530CFC:
    jal func_0051A7E0
    daddu a1, t0, zero
    b @L00530D34
    nop
@L00530D0C:
    jal func_0051A4F0
    daddu a1, t0, zero
    b @L00530D34
    nop
@L00530D1C:
    jal func_0051B010
    daddu a1, t0, zero
    b @L00530D34
    nop
@L00530D2C:
    jal func_0051C500
    daddu a1, t0, zero
@L00530D34:
    ld ra, 0x0(sp)
@L00530D38:
    jr ra
    addiu sp, sp, 0x10
}
