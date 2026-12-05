/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0024AD80(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_002676A0(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFA30(void);
extern "C" void func_002AFC50(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_003EB3B0(void);
extern "C" void func_003EB3C0(void);
extern "C" void func_003EB3D0(void);
extern "C" void func_003ED230(void);
extern "C" void func_003ED290(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_003EAFB0(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw v1, 0x0(a0)
    beqz v1, L003EB328
    daddu s0, a1, zero
    lwc1 $f1, 0x8(s1)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1fl L003EB1E4
    lwc1 $f0, 0x3E0(s0)
    lw v1, 0x4(s1)
    beql v1, zero, L003EB05C
    lw a0, 0x0(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003EB04C
    lw a1, 0x4(s1)
    lb v0, -0x5284(gp)
    bnez v0, L003EB03C
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x14E0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003EB03C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x4(s1)
L003EB04C:
    jal func_002AFC50
    lw a0, -0x4D3C(gp)
    sw zero, 0x4(s1)
    lw a0, 0x0(s1)
L003EB05C:
    addiu v1, zero, 0x2
    bnel a0, v1, L003EB13C
    sw zero, 0x0(s1)
    lui v0, 0x88
    addiu v1, zero, 0x3A
    lw v0, -0x850(v0)
    bnel v0, v1, L003EB090
    lui v0, 0x4D
    lui v0, 0x16
    daddu a0, s0, zero
    jal func_0024AD80
    ori a1, v0, 0x1FAE
    lui v0, 0x4D
L003EB090:
    daddu a0, s0, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    lw a0, 0x340C(s0)
    beql a0, zero, L003EB0B4
    addiu a0, s0, 0xA50
    jal func_003ED230
    daddu a1, zero, zero
    addiu a0, s0, 0xA50
L003EB0B4:
    jal func_002676A0
    daddu a1, zero, zero
    daddu a0, s1, zero
    addiu a1, sp, 0xB0
    jal func_003EB3D0
    daddu a2, s0, zero
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003EB124
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L003EB114
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x14E0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003EB114:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L003EB124:
    addiu a1, zero, 0x14D
    addiu a2, sp, 0xB0
    daddu a3, s0, zero
    jal func_002AF780
    daddu t0, zero, zero
    sw zero, 0x0(s1)
L003EB13C:
    lui v1, 0x3F80
    sw v1, 0x3EC(s0)
    lw s0, 0xC(s1)
    bltzl s0, L003EB32C
    ld ra, 0x20(sp)
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L003EB1A8
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L003EB198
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
    addiu a2, a2, 0x14F0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L003EB198:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L003EB1A8:
    beql a0, zero, L003EB1DC
    addiu v1, zero, -0x1
    lbu v1, 0x0(a0)
    beqz v1, L003EB1D8
    nop
    lw a0, 0x4(a0)
    beqz a0, L003EB1D8
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003EB1D8:
    addiu v1, zero, -0x1
L003EB1DC:
    b L003EB328
    sw v1, 0xC(s1)
L003EB1E4:
    sub.s $f0, $f1, $f0
    jal func_003EB3B0
    swc1 $f0, 0x8(s1)
    beql v0, zero, L003EB274
    daddu a0, s1, zero
    daddu a2, s0, zero
    daddu a0, s1, zero
    jal func_003EB3D0
    addiu a1, sp, 0x70
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003EB260
    lw a1, 0x4(s1)
    lb v0, -0x5284(gp)
    bnez v0, L003EB250
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x14E0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003EB250:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x4(s1)
L003EB260:
    lw a0, -0x4D3C(gp)
    jal func_002AFA30
    addiu a2, sp, 0x70
    b L003EB328
    nop
L003EB274:
    jal func_003EB3C0
    nop
    beqz v0, L003EB328
    nop
    daddu a0, s1, zero
    addiu a1, sp, 0x30
    jal func_003EB3D0
    daddu a2, s0, zero
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003EB2EC
    lw a1, 0x4(s1)
    lb v0, -0x5284(gp)
    bnez v0, L003EB2DC
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x14E0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003EB2DC:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x4(s1)
L003EB2EC:
    lw a0, -0x4D3C(gp)
    jal func_002AFA30
    addiu a2, sp, 0x30
    lw s1, 0x340C(s0)
    beql s1, zero, L003EB320
    addiu a0, s0, 0xA50
    daddu a0, s1, zero
    jal func_003ED230
    addiu a1, zero, 0x1
    daddu a0, s1, zero
    jal func_003ED290
    addiu a1, s0, 0x80
    addiu a0, s0, 0xA50
L003EB320:
    jal func_002676A0
    addiu a1, zero, 0x1
L003EB328:
    ld ra, 0x20(sp)
L003EB32C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

