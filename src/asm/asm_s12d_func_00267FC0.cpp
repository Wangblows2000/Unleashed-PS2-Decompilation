/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E18A0(void);
extern "C" void func_000E1950(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002676B0(void);
extern "C" void func_00272930(void);
extern "C" void func_00272B20(void);
extern "C" void func_00272F40(void);
extern "C" void func_00273030(void);
extern "C" void func_00273170(void);
extern "C" void func_00273300(void);
extern "C" void func_002733A0(void);
extern "C" void func_00273470(void);
extern "C" void func_002735A0(void);
extern "C" void func_00273880(void);
extern "C" void func_00273890(void);
extern "C" void func_00273B50(void);
extern "C" void func_00273F10(void);
extern "C" void func_00274AF0(void);
extern "C" void func_00274B00(void);
extern "C" void func_00274CE0(void);
extern "C" void func_003EBC20(void);
extern "C" void func_00516E00(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00267FC0(void) {
    addiu sp, sp, -0xA0
    lui v0, 0x3F80
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    mtc1 v0, $f21
    lw v0, -0x52B0(gp)
    bnez v0, L00268038
    daddu s0, a1, zero
    lb v0, -0x533C(gp)
    bnez v0, L0026802C
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x1210
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0026802C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L00268038:
    lw a0, -0x52B0(gp)
    jal func_000E1950
    daddu a1, zero, zero
    addiu v1, zero, 0x2
    bnel v0, v1, L00268108
    lbu v0, 0x37C(s0)
    lw v0, -0x52B0(gp)
    bnel v0, zero, L002680A8
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L00268098
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x1210
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00268098:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L002680A8:
    daddu a1, zero, zero
    jal func_000E18A0
    addiu a2, zero, 0x3
    lwc1 $f1, 0x9C(v0)
    lwc1 $f0, 0xA0(v0)
    swc1 $f1, 0x98(sp)
    swc1 $f0, 0x9C(sp)
    mula.s $f0, $f0
    lwc1 $f0, 0x98(sp)
    jal func_00516E00
    madd.s $f12, $f0, $f0
    lwc1 $f1, -0x7EC0(gp)
    c.lt.s $f0, $f1
    bc1fl L002680EC
    lwc1 $f1, -0x7D00(gp)
    b L00268100
    mov.s $f0, $f1
L002680EC:
    c.le.s $f0, $f1
    bc1tl L00268104
    mov.s $f21, $f0
    lui v0, 0x3F80
    mtc1 v0, $f0
L00268100:
    mov.s $f21, $f0
L00268104:
    lbu v0, 0x37C(s0)
L00268108:
    bnel v0, zero, L0026811C
    lwc1 $f0, 0x12AC(s0)
    lwc1 $f0, -0x7EFC(gp)
    mul.s $f21, $f21, $f0
    lwc1 $f0, 0x12AC(s0)
L0026811C:
    lw a1, 0x8C(s1)
    addiu a0, sp, 0x50
    jal func_001FA2C0
    mul.s $f20, $f21, $f0
    lui a2, 0x88
    addiu a0, sp, 0x40
    addiu a1, sp, 0x50
    jal func_001DA790
    addiu a2, a2, 0xF30
    lwc1 $f0, 0x40(sp)
    addiu a0, s0, 0x860
    mov.s $f12, $f21
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x140(s1)
    lwc1 $f0, 0x48(sp)
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x148(s1)
    jal func_0025FE00
    sb zero, 0x37E(s0)
    lw v0, 0xC(s1)
    bnel v0, zero, L00268190
    addiu a0, s0, 0x450
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0024BF30
    addiu a2, zero, 0x1
    sb zero, 0x4C(s1)
    b L002681C8
    sb zero, 0x54(s1)
L00268190:
    jal func_001F93B0
    nop
    lui v0, 0x4080
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L002681BC
    daddu a0, s0, zero
    jal func_003EBC20
    addiu a0, s0, 0x2EC0
    daddu a0, s0, zero
L002681BC:
    addiu a1, zero, 0x2
    jal func_0024BF30
    daddu a2, zero, zero
L002681C8:
    mov.s $f12, $f21
    jal func_0025FE00
    addiu a0, s0, 0x860
    lw v0, 0x2C(s1)
    bnel v0, zero, L002681EC
    sw zero, 0x8(s1)
    lw v0, 0x8(s1)
    addiu v0, v0, 0x1
    sw v0, 0x8(s1)
L002681EC:
    lw v0, 0x8(s1)
    slti v0, v0, 0x3
    bnel v0, zero, L00268228
    daddu a0, s0, zero
    daddu a0, s1, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s0, zero
    daddu a0, s0, zero
    daddu a1, zero, zero
    jal func_0024BF30
    daddu a2, zero, zero
    sw zero, 0x140(s1)
    sw zero, 0x148(s1)
    daddu a0, s0, zero
L00268228:
    jal func_001EF220
    nop
    daddu a1, v0, zero
    jal func_00274AF0
    addiu a0, s1, 0x1C0
    lw v0, 0x3CC(s0)
    addiu a0, s1, 0x1C0
    addiu v0, v0, 0x7FFF
    jal func_00274B00
    addiu a1, v0, 0x1
    addiu a0, s1, 0x1C0
    daddu a1, s0, zero
    jal func_00274CE0
    daddu a2, zero, zero
    daddu a0, s1, zero
    jal func_00273F10
    daddu a1, s0, zero
    beql v0, zero, L00268284
    daddu a0, s1, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L00268398
    sw v1, 0x4C(sp)
L00268284:
    jal func_002733A0
    daddu a1, s0, zero
    beql v0, zero, L002682A4
    daddu a0, s1, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L00268398
    sw v1, 0x4C(sp)
L002682A4:
    jal func_00273890
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
    jal func_00273170
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
    jal func_00273300
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
    jal func_00272F40
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
    jal func_00272B20
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_00273470
    daddu a2, zero, zero
    bnez v0, L0026838C
    nop
    lwc1 $f1, 0x70(s1)
    lwc1 $f0, -0x7CB4(gp)
    c.le.s $f1, $f0
    bc1tl L00268348
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00272930
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
L00268348:
    jal func_002735A0
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
    jal func_00273880
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
    jal func_00273B50
    daddu a1, s0, zero
    bnez v0, L0026838C
    nop
    daddu a0, s1, zero
    jal func_00273030
    daddu a1, s0, zero
L0026838C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
L00268398:
    ld ra, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

