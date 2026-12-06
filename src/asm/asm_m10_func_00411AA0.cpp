/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001ED750(void);
extern "C" void func_001F8190(void);
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void Message_MsgEndEvilAction_MakeSharedPtr(void);
extern "C" void func_003EC5F0(void);
extern "C" void func_00412400(void);
extern "C" void func_004124B0(void);
extern "C" void func_00412570(void);
extern "C" void func_00412620(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693BA0(void);
#pragma schedule off
extern "C" asm void func_00411AA0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    daddu s0, a0, zero
    swc1 $f20, 0x0(sp)
    lw v1, 0x230(a0)
    lw v0, 0x234(a0)
    mtc1 zero, $f20
    sltu at, v0, v1
    bnez at, L00411F74
    mov.s $f21, $f12
    lbu v0, 0x21A(s0)
    beql v0, zero, L00411C1C
    lbu v1, 0x218(s0)
    jal func_003EC5F0
    nop
    mtc1 zero, $f1
    nop
    c.eq.s $f1, $f0
    bc1f L00411C18
    mov.s $f20, $f0
    daddu a0, s0, zero
    jal func_00412570
    sb zero, 0x219(s0)
    beqz v0, L00411C18
    nop
    lui a1, 0x7F
    addiu a0, sp, 0x68
    addiu a1, a1, 0x73A0
    jal Message_MsgEndEvilAction_MakeSharedPtr
    sb zero, 0x21A(s0)
    lw v1, 0x68(sp)
    lw v0, 0x6C(sp)
    sw v1, 0x60(sp)
    beqz v0, L00411B4C
    sw v0, 0x64(sp)
    lw v1, 0x64(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00411B4C:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s0, 0x20
    addiu a1, a1, 0x73B0
    addiu a2, zero, 0x10F
    daddu a3, v0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x60
    lw s0, 0x64(sp)
    beql s0, zero, L00411BC8
    lw s0, 0x6C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00411BC4
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00411BC4
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00411BC4:
    lw s0, 0x6C(sp)
L00411BC8:
    beql s0, zero, L004123DC
    ld ra, 0x40(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004123D8
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004123D8
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
    b L004123D8
    nop
L00411C18:
    lbu v1, 0x218(s0)
L00411C1C:
    addiu v0, zero, 0x1
    beql v1, v0, L00411DD0
    mov.s $f12, $f20
    beql v1, zero, L00411C3C
    mov.s $f12, $f20
    b L00411F78
    lwc1 $f1, 0x224(s0)
    mov.s $f12, $f20
L00411C3C:
    daddu a0, s0, zero
    jal func_00412400
    mov.s $f13, $f21
    lwc1 $f1, 0x220(s0)
    add.s $f1, $f1, $f0
    swc1 $f1, 0x220(s0)
    lwc1 $f1, 0x224(s0)
    add.s $f1, $f1, $f0
    swc1 $f1, 0x224(s0)
    lw a0, 0x230(s0)
    bltz a0, L00411C78
    lwc1 $f2, 0x22C(s0)
    mtc1 a0, $f1
    b L00411C94
    cvt.s.w $f1, $f1
L00411C78:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f1
    nop
    cvt.s.w $f1, $f1
    add.s $f1, $f1, $f1
L00411C94:
    sub.s $f2, $f2, $f1
    lui v0, 0x3F80
    mtc1 v0, $f3
    nop
    c.le.s $f2, $f3
    bc1fl L00411D54
    lwc1 $f2, 0x220(s0)
    lwc1 $f3, 0x220(s0)
    c.lt.s $f3, $f2
    bc1t L00411CEC
    nop
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1t L00411CEC
    nop
    swc1 $f2, 0x220(s0)
    daddu a0, s0, zero
    jal func_00412620
    mov.s $f12, $f0
    b L00411F74
    nop
L00411CEC:
    mtc1 zero, $f1
    nop
    c.lt.s $f3, $f1
    bc1f L00411F74
    nop
    c.lt.s $f0, $f1
    bc1f L00411F74
    nop
    beql a0, zero, L00411D3C
    swc1 $f1, 0x220(s0)
    lw v1, 0x230(s0)
    lui v0, 0x3F80
    mtc1 v0, $f0
    addiu v0, v1, -0x1
    sw v0, 0x230(s0)
    lwc1 $f1, 0x220(s0)
    add.s $f0, $f1, $f0
    b L00411F74
    swc1 $f0, 0x220(s0)
    swc1 $f1, 0x220(s0)
L00411D3C:
    daddu a0, s0, zero
    jal func_00412620
    mov.s $f12, $f0
    b L00411F74
    nop
    lwc1 $f2, 0x220(s0)
L00411D54:
    c.le.s $f2, $f3
    bc1t L00411D7C
    nop
    lw v0, 0x230(s0)
    addiu v0, v0, 0x1
    sw v0, 0x230(s0)
    lwc1 $f0, 0x220(s0)
    sub.s $f0, $f0, $f3
    b L00411F74
    swc1 $f0, 0x220(s0)
L00411D7C:
    mtc1 zero, $f1
    nop
    c.lt.s $f2, $f1
    bc1f L00411F74
    nop
    beql a0, zero, L00411DB8
    swc1 $f1, 0x220(s0)
    lw v0, 0x230(s0)
    addiu v0, v0, -0x1
    sw v0, 0x230(s0)
    lwc1 $f0, 0x220(s0)
    add.s $f0, $f0, $f3
    b L00411F74
    swc1 $f0, 0x220(s0)
    swc1 $f1, 0x220(s0)
L00411DB8:
    daddu a0, s0, zero
    jal func_00412620
    mov.s $f12, $f0
    b L00411F74
    nop
    mov.s $f12, $f20
L00411DD0:
    daddu a0, s0, zero
    jal func_00412400
    mov.s $f13, $f21
    lwc1 $f2, 0x220(s0)
    lui v0, 0xBF80
    mtc1 zero, $f1
    mtc1 v0, $f3
    nop
    add.s $f2, $f2, $f0
    swc1 $f2, 0x220(s0)
    lwc1 $f2, 0x224(s0)
    adda.s $f1, $f2
    madd.s $f1, $f3, $f0
    swc1 $f1, 0x224(s0)
    lw a0, 0x230(s0)
    bltz a0, L00411E20
    lwc1 $f2, 0x22C(s0)
    mtc1 a0, $f1
    b L00411E3C
    cvt.s.w $f1, $f1
L00411E20:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f1
    nop
    cvt.s.w $f1, $f1
    add.s $f1, $f1, $f1
L00411E3C:
    sub.s $f1, $f2, $f1
    lui v0, 0x3F80
    mtc1 v0, $f3
    nop
    c.le.s $f1, $f3
    bc1fl L00411F04
    lwc1 $f2, 0x220(s0)
    sub.s $f2, $f3, $f1
    lwc1 $f3, 0x220(s0)
    c.le.s $f3, $f2
    bc1fl L00411E9C
    lui v0, 0x3F80
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L00411E98
    nop
    swc1 $f2, 0x220(s0)
    daddu a0, s0, zero
    jal func_00412620
    mov.s $f12, $f0
    b L00411F74
    nop
L00411E98:
    lui v0, 0x3F80
L00411E9C:
    mtc1 v0, $f2
    nop
    c.le.s $f3, $f2
    bc1t L00411F74
    nop
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1t L00411F74
    nop
    beql a0, zero, L00411EEC
    swc1 $f2, 0x220(s0)
    lw v0, 0x230(s0)
    addiu v0, v0, -0x1
    sw v0, 0x230(s0)
    lwc1 $f0, 0x220(s0)
    sub.s $f0, $f0, $f2
    b L00411F74
    swc1 $f0, 0x220(s0)
    swc1 $f2, 0x220(s0)
L00411EEC:
    daddu a0, s0, zero
    jal func_00412620
    mov.s $f12, $f0
    b L00411F74
    nop
    lwc1 $f2, 0x220(s0)
L00411F04:
    mtc1 zero, $f1
    nop
    c.lt.s $f2, $f1
    bc1f L00411F34
    nop
    lw v0, 0x230(s0)
    addiu v0, v0, 0x1
    sw v0, 0x230(s0)
    lwc1 $f0, 0x220(s0)
    add.s $f0, $f0, $f3
    b L00411F74
    swc1 $f0, 0x220(s0)
L00411F34:
    c.le.s $f2, $f3
    bc1t L00411F74
    nop
    beql a0, zero, L00411F68
    swc1 $f3, 0x220(s0)
    lw v0, 0x230(s0)
    addiu v0, v0, -0x1
    sw v0, 0x230(s0)
    lwc1 $f0, 0x220(s0)
    sub.s $f0, $f0, $f3
    b L00411F74
    swc1 $f0, 0x220(s0)
    swc1 $f3, 0x220(s0)
L00411F68:
    daddu a0, s0, zero
    jal func_00412620
    mov.s $f12, $f0
L00411F74:
    lwc1 $f1, 0x224(s0)
L00411F78:
    lwc1 $f0, 0x228(s0)
    c.eq.s $f1, $f0
    bc1tl L004122B4
    lw v1, 0x290(s0)
    swc1 $f1, 0x228(s0)
    lwc1 $f1, 0x224(s0)
    lwc1 $f0, 0x22C(s0)
    c.eq.s $f1, $f0
    bc1tl L004121C8
    lw v1, 0x290(s0)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1t L004121C4
    nop
    jal func_00693BA0
    nop
    daddu s1, v0, zero
    beql s1, zero, L0041206C
    daddu v0, zero, zero
    lbu v0, 0x8(s1)
    andi v0, v0, 0x1
    beql v0, zero, L00412020
    lw v1, 0x4(s1)
    lw v1, 0x0(s1)
    b L00412008
    daddu a0, zero, zero
    sll v0, a0, 3
L00411FE8:
    addu v0, s0, v0
    addiu a1, v0, 0x290
    lw v0, 0x290(v0)
    bnel v1, v0, L00412008
    addiu a0, a0, 0x1
    b L00412014
    nop
    addiu a0, a0, 0x1
L00412008:
    blezl a0, L00411FE8
    sll v0, a0, 3
    daddu a1, zero, zero
L00412014:
    b L00412058
    nop
    lw v1, 0x4(s1)
L00412020:
    b L0041204C
    daddu a0, zero, zero
    sll v0, a0, 3
L0041202C:
    addu v0, s0, v0
    addiu a1, v0, 0x290
    lw v0, 0x290(v0)
    bnel v1, v0, L0041204C
    addiu a0, a0, 0x1
    b L00412058
    nop
    addiu a0, a0, 0x1
L0041204C:
    blezl a0, L0041202C
    sll v0, a0, 3
    daddu a1, zero, zero
L00412058:
    beqz a1, L00412068
    nop
    b L0041206C
    addiu v0, zero, 0x1
L00412068:
    daddu v0, zero, zero
L0041206C:
    bnel v0, zero, L0041239C
    lwc1 $f12, 0x220(s0)
    addiu a0, sp, 0x50
    jal func_001F9D00
    addiu a1, s0, 0xC0
    beqz s1, L004121B4
    nop
    lbu a0, 0x8(s1)
    andi v0, a0, 0x1
    beql v0, zero, L004120E4
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s1)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s1)
    addiu a0, s0, 0x290
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x50
    lbu v0, 0x8(s1)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L00412184
    lbu t1, 0x8(s1)
    b L004121B4
    nop
    dsll32 v0, a0, 30
L004120E4:
    dsrl32 v0, v0, 31
    beql v0, zero, L00412174
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0041213C
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s1)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s1)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, s0, 0x290
    jal func_00327F90
    addiu a3, sp, 0x50
    b L004121B4
    nop
    dsll32 v0, a0, 27
L0041213C:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s1)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s1)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, s0, 0x290
    jal func_00327F90
    addiu a3, sp, 0x50
    b L004121B4
    nop
    dsll32 v0, a0, 29
L00412174:
    dsrl32 v0, v0, 31
    beqz v0, L004121B4
    nop
    lbu t1, 0x8(s1)
L00412184:
    lwc1 $f12, 0xC(s1)
    lw a2, 0x4(s1)
    addiu a0, s0, 0x290
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L004121B4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00412398
    sw v0, 0x5C(sp)
L004121C4:
    lw v1, 0x290(s0)
L004121C8:
    b L004121F4
    daddu a0, zero, zero
    sll v0, a0, 3
L004121D4:
    addu v0, s0, v0
    addiu s2, v0, 0x290
    lw v0, 0x290(v0)
    bnel v1, v0, L004121F4
    addiu a0, a0, 0x1
    b L00412200
    nop
    addiu a0, a0, 0x1
L004121F4:
    blezl a0, L004121D4
    sll v0, a0, 3
    daddu s2, zero, zero
L00412200:
    beqz s2, L00412398
    nop
    lw s1, 0x4(s2)
    addiu v0, zero, -0x1
    beql s1, v0, L004122A4
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00412270
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00412260
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x20E0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00412260:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00412270:
    beqz v1, L004122A0
    nop
    lbu v0, 0x0(v1)
    beqz v0, L004122A0
    nop
    lw a0, 0x4(v1)
    beqz a0, L004122A0
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004122A0:
    addiu v0, zero, -0x1
L004122A4:
    sw v0, 0x4(s2)
    b L00412398
    sw v0, 0x0(s2)
    lw v1, 0x290(s0)
L004122B4:
    b L004122E0
    daddu a0, zero, zero
    sll v0, a0, 3
L004122C0:
    addu v0, s0, v0
    addiu s2, v0, 0x290
    lw v0, 0x290(v0)
    bnel v1, v0, L004122E0
    addiu a0, a0, 0x1
    b L004122EC
    nop
    addiu a0, a0, 0x1
L004122E0:
    blezl a0, L004122C0
    sll v0, a0, 3
    daddu s2, zero, zero
L004122EC:
    beqz s2, L00412398
    nop
    lw s1, 0x4(s2)
    addiu v0, zero, -0x1
    beql s1, v0, L00412390
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0041235C
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0041234C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x20E0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0041234C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0041235C:
    beqz v1, L0041238C
    nop
    lbu v0, 0x0(v1)
    beqz v0, L0041238C
    nop
    lw a0, 0x4(v1)
    beqz a0, L0041238C
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L0041238C:
    addiu v0, zero, -0x1
L00412390:
    sw v0, 0x4(s2)
    sw v0, 0x0(s2)
L00412398:
    lwc1 $f12, 0x220(s0)
L0041239C:
    jal func_004124B0
    daddu a0, s0, zero
    lwc1 $f1, 0x22C(s0)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1t L004123D8
    nop
    lwc1 $f0, 0x224(s0)
    lw a0, 0x1B0(s0)
    div.s $f12, $f0, $f1
    nop
    nop
    jal func_001F8190
    nop
L004123D8:
    ld ra, 0x40(sp)
L004123DC:
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

