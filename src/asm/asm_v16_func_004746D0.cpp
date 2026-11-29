/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E18A0(void);
extern "C" void func_00474A10(void);
extern "C" void func_004CC780(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004746D0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x70(sp)
    mtc1 zero, $f0
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lwc1 $f1, 0x5F0(a0)
    c.le.s $f1, $f0
    bc1t L004749E0
    daddu s0, a0, zero
    lw v0, -0x52B0(gp)
    bnel v0, zero, L00474760
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L00474750
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7F50
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00474750:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L00474760:
    daddu a1, zero, zero
    jal func_000E18A0
    addiu a2, zero, -0x1
    lwc1 $f1, -0x76C8(gp)
    lwc1 $f0, 0x98(v0)
    neg.s $f2, $f1
    c.lt.s $f0, $f2
    bc1t L00474788
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L00474788:
    lwc1 $f1, 0x94(v0)
    andi a2, v1, 0xFF
    lwc1 $f0, -0x76C8(gp)
    c.le.s $f1, $f0
    bc1f L004747A4
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L004747A4:
    c.lt.s $f1, $f2
    andi s5, v1, 0xFF
    bc1t L004747B8
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L004747B8:
    andi s6, v1, 0xFF
    sb zero, 0x574(s0)
    lw v1, 0x664(s0)
    daddiu s4, zero, 0x1
    lbu v1, 0x2F3(v1)
    beqz v1, L004747EC
    daddu s3, s4, zero
    lw a0, 0x650(s0)
    addiu v1, zero, 0xA
    beql a0, v1, L004747F0
    daddu s2, zero, zero
    daddu s4, zero, zero
    daddiu s3, zero, 0x3
L004747EC:
    daddu s2, zero, zero
L004747F0:
    beqz s4, L00474828
    daddu s1, zero, zero
    lw a0, 0x0(v0)
    andi v0, a0, 0x80
    andi v1, a0, 0x20
    sltu s1, zero, v0
    andi v0, a0, 0x10
    beqz v0, L0047486C
    sltu s2, zero, v1
    addiu v0, zero, 0x1
    daddu s2, zero, zero
    sb v0, 0x574(s0)
    b L0047486C
    daddu s1, zero, zero
L00474828:
    lbu v0, 0x577(s0)
    bnez v0, L00474844
    daddu s3, zero, zero
    addiu v0, zero, 0x2
    andi s2, s5, 0xFF
    b L0047484C
    sb v0, 0x577(s0)
L00474844:
    addiu v0, v0, -0x1
    sb v0, 0x577(s0)
L0047484C:
    lbu v0, 0x578(s0)
    bnel v0, zero, L00474868
    addiu v0, v0, -0x1
    addiu v0, zero, 0x2
    andi s1, s6, 0xFF
    b L0047486C
    sb v0, 0x578(s0)
L00474868:
    sb v0, 0x578(s0)
L0047486C:
    daddu a0, s0, zero
    jal func_00474A10
    addiu a1, s0, 0x56F
    daddu a2, s5, zero
    daddu a0, s0, zero
    jal func_00474A10
    addiu a1, s0, 0x570
    daddu a2, s6, zero
    daddu a0, s0, zero
    jal func_00474A10
    addiu a1, s0, 0x571
    daddu a2, s2, zero
    daddu a0, s0, zero
    jal func_00474A10
    addiu a1, s0, 0x572
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal func_00474A10
    addiu a1, s0, 0x573
    lbu v1, 0x572(s0)
    andi v1, v1, 0x1
    beql v1, zero, L004748EC
    sb zero, 0x575(s0)
    lbu a0, 0x575(s0)
    andi v1, s3, 0xFF
    slt v1, a0, v1
    bnel v1, zero, L004748E4
    addiu v1, a0, 0x1
    b L004748EC
    sb zero, 0x575(s0)
L004748E4:
    sb v1, 0x575(s0)
    sb zero, 0x572(s0)
L004748EC:
    lbu v1, 0x573(s0)
    andi v1, v1, 0x1
    beql v1, zero, L00474920
    sb zero, 0x576(s0)
    lbu a0, 0x576(s0)
    andi v1, s3, 0xFF
    slt v1, a0, v1
    bnel v1, zero, L00474918
    addiu v1, a0, 0x1
    b L00474920
    sb zero, 0x576(s0)
L00474918:
    sb v1, 0x576(s0)
    sb zero, 0x573(s0)
L00474920:
    lbu v1, 0x570(s0)
    beql v1, zero, L00474934
    lbu v1, 0x571(s0)
    b L00474960
    sb zero, 0x56A(s0)
L00474934:
    beql v1, zero, L00474948
    lbu v1, 0x56F(s0)
    addiu v1, zero, 0x1
    b L00474960
    sb v1, 0x56A(s0)
L00474948:
    beql v1, zero, L0047495C
    addiu v1, zero, 0x3
    addiu v1, zero, 0x2
    b L00474960
    sb v1, 0x56A(s0)
L0047495C:
    sb v1, 0x56A(s0)
L00474960:
    beql s4, zero, L004749B4
    lbu v1, 0x572(s0)
    lbu v1, 0x56C(s0)
    addiu a0, zero, 0x3
    bnel v1, a0, L004749E4
    ld ra, 0x70(sp)
    lbu v1, 0x574(s0)
    beql v1, zero, L00474990
    lbu v1, 0x572(s0)
    addiu v1, zero, 0x2
    b L004749E0
    sb v1, 0x56C(s0)
L00474990:
    beql v1, zero, L004749A0
    lbu v1, 0x573(s0)
    b L004749E0
    sb zero, 0x56C(s0)
L004749A0:
    beql v1, zero, L004749E0
    sb a0, 0x56C(s0)
    addiu v1, zero, 0x1
    b L004749E0
    sb v1, 0x56C(s0)
L004749B4:
    beql v1, zero, L004749CC
    lbu v1, 0x573(s0)
    addiu a0, s0, 0x650
    jal func_004CC780
    daddu a1, zero, zero
    lbu v1, 0x573(s0)
L004749CC:
    beqz v1, L004749E0
    nop
    addiu a0, s0, 0x650
    jal func_004CC780
    addiu a1, zero, 0x1
L004749E0:
    ld ra, 0x70(sp)
L004749E4:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

