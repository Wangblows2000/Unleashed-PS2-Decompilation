/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010DBC0(void);
extern "C" void func_002C1300(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_002C2510(void);
extern "C" void func_00368520(void);
extern "C" void func_0036A800(void);
extern "C" void func_0036B9E0(void);
extern "C" void func_0036C240(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E5B0(void);
extern "C" void func_0040E5C0(void);
extern "C" void func_0042D1F0(void);
extern "C" void func_0042D330(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00367AC0(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    daddu s1, a3, zero
    jal func_0042D1F0
    sq s0, 0x0(sp)
    jal func_0042D330
    daddu a0, v0, zero
    lui a2, 0x76
    daddiu s0, zero, 0x7
    addiu a2, a2, 0x6C0
    addiu a1, sp, 0x60
    addiu a0, zero, 0xE
L00367B0C:
    lh v1, 0x0(a2)
    addiu a0, a0, -0x1
    lh v0, 0x2(a2)
    sh v1, 0x0(a1)
    sh v0, 0x2(a1)
    addiu a2, a2, 0x4
    bgtz a0, L00367B0C
    addiu a1, a1, 0x4
    addiu v0, zero, 0x59
    beql s3, v0, L00367B84
    daddiu v1, zero, 0x6
    addiu v0, zero, 0x53
    beql s3, v0, L00367B84
    daddiu v1, zero, 0x5
    addiu v0, zero, 0x4D
    beql s3, v0, L00367B84
    daddiu v1, zero, 0x4
    addiu v0, zero, 0x47
    beql s3, v0, L00367B84
    daddiu v1, zero, 0x3
    addiu v0, zero, 0x41
    beql s3, v0, L00367B84
    daddiu v1, zero, 0x2
    addiu v0, zero, 0x3B
    beql s3, v0, L00367B84
    daddiu v1, zero, 0x1
    addiu v0, zero, 0x35
    beql s3, v0, L00367B84
    daddu v1, zero, zero
    daddu v1, zero, zero
L00367B84:
    addiu v0, zero, 0x59
    beql s3, v0, L00367BDC
    addiu a1, zero, 0x1
    addiu v0, zero, 0x53
    beql s3, v0, L00367BDC
    addiu a1, zero, 0x6
    addiu v0, zero, 0x4D
    beql s3, v0, L00367BDC
    addiu a1, zero, 0x5
    addiu v0, zero, 0x47
    beql s3, v0, L00367BDC
    addiu a1, zero, 0x4
    addiu v0, zero, 0x41
    beql s3, v0, L00367BDC
    addiu a1, zero, 0x3
    addiu v0, zero, 0x3B
    beql s3, v0, L00367BDC
    addiu a1, zero, 0x2
    addiu v0, zero, 0x35
    beql s3, v0, L00367BDC
    daddu a1, zero, zero
    daddu a1, zero, zero
L00367BDC:
    addiu v0, zero, 0x3
    beql s2, v0, L00367C68
    andi v0, v1, 0xFFFF
    addiu v0, zero, 0x2
    beql s2, v0, L00367C44
    daddu a0, s4, zero
    addiu v0, zero, 0x1
    beql s2, v0, L00367C20
    daddu a0, s4, zero
    beql s2, zero, L00367C10
    andi v0, v1, 0xFFFF
    b L00367C84
    lui v0, 0x1
L00367C10:
    sll v0, v0, 3
    addu v0, v0, sp
    b L00367C80
    lhu s0, 0x60(v0)
L00367C20:
    daddu a2, zero, zero
    jal func_0036A800
    daddu a3, zero, zero
    andi s0, v0, 0xFFFF
    daddu a0, s4, zero
    jal func_0036B9E0
    addiu a1, zero, 0x2
    b L00367C80
    nop
L00367C44:
    addiu a2, zero, 0x1
    jal func_0036A800
    daddu a3, zero, zero
    andi s0, v0, 0xFFFF
    daddu a0, s4, zero
    jal func_0036B9E0
    addiu a1, zero, 0x2
    b L00367C80
    nop
L00367C68:
    daddu a0, s4, zero
    sll v0, v0, 3
    addu v0, v0, sp
    lhu s0, 0x66(v0)
    jal func_0036B9E0
    addiu a1, zero, 0x2
L00367C80:
    lui v0, 0x1
L00367C84:
    andi a0, s0, 0xFFFF
    addu v0, s4, v0
    addiu v1, zero, 0x69
    beq a0, v1, L00367D68
    sh s0, -0x5FCA(v0)
    addiu v0, zero, 0x65
    beq a0, v0, L00367D40
    nop
    beqz a0, L00367CB4
    nop
    b L00367D90
    nop
L00367CB4:
    beql s1, zero, L00367CC4
    daddu a0, s4, zero
    b L00367CCC
    addiu v0, zero, 0x8
L00367CC4:
    jal func_00368520
    nop
L00367CCC:
    sltiu at, v0, 0x7
    beql at, zero, L00367D10
    daddu a0, s4, zero
    lui a0, 0x7F
    sll v1, v0, 2
    addiu a0, a0, -0x4780
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    daddu a0, s4, zero
    daddu a1, v0, zero
    jal func_0036C240
    addiu a2, zero, 0xF
    b L00367D1C
    nop
    daddu a0, s4, zero
L00367D10:
    addiu a1, zero, 0x8
    jal func_0036C240
    daddu a2, zero, zero
L00367D1C:
    jal func_0040E580
    nop
    addiu v1, zero, 0x6
    lui a0, 0x88
    addiu a0, a0, -0x850
    jal func_0010DBC0
    sw v1, 0x4(v0)
    b L00367DB4
    lw v1, -0x4D0C(gp)
L00367D40:
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E5C0
    addiu a1, zero, 0xA
    lui a0, 0x88
    jal func_0010DBC0
    addiu a0, a0, -0x850
    b L00367DB0
    nop
L00367D68:
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E5C0
    addiu a1, zero, 0x33
    lui a0, 0x88
    jal func_0010DBC0
    addiu a0, a0, -0x850
    b L00367DB0
    nop
L00367D90:
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E5B0
    daddu a1, s0, zero
    lui a0, 0x88
    jal func_0010DBC0
    addiu a0, a0, -0x850
L00367DB0:
    lw v1, -0x4D0C(gp)
L00367DB4:
    bnel v1, zero, L00367E08
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00367DF8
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
    addiu a2, a2, 0xBF8
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00367DF8:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00367E08:
    lw v1, 0x8(a0)
    beql v1, zero, L00367EDC
    ld ra, 0x50(sp)
    bnel a0, zero, L00367E68
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00367E58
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
    addiu a2, a2, 0xBF8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00367E58:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L00367E68:
    jal func_002C1300
    lw a0, 0x8(v0)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00367EC8
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00367EB8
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
    addiu a2, a2, 0xBF8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00367EB8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L00367EC8:
    addiu a1, zero, 0x9
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    ld ra, 0x50(sp)
L00367EDC:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

