/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00100740(void);
extern "C" void func_0016E820(void);
extern "C" void func_001DB1A0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFA30(void);
extern "C" void func_002AFBD0(void);
extern "C" void func_002AFC50(void);
extern "C" void func_0049CA50(void);
extern "C" void func_0049F3B0(void);
extern "C" void func_0049F3F0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0049ECB0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x40(sp)
    addiu a1, sp, 0xD0
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    jal func_0049F3B0
    mov.s $f20, $f12
    jal func_0016E820
    daddu a0, s1, zero
    lw a1, -0x58E4(gp)
    daddu s2, v0, zero
    daddu a0, s2, zero
    jal func_00100740
    daddiu s0, zero, 0x1
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    bnel v0, zero, L0049ED28
    daddu a0, s1, zero
    lw a1, -0x58E0(gp)
    jal func_00100740
    daddu a0, s2, zero
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    bnez v0, L0049ED24
    nop
    daddu s0, zero, zero
L0049ED24:
    daddu a0, s1, zero
L0049ED28:
    jal func_001DB1A0
    nop
    sltiu at, v0, 0x6
    beql at, zero, L0049EE3C
    lw s2, 0x1350(s1)
    bnez s0, L0049EE38
    nop
    lw v1, 0x1404(s1)
    addiu v0, zero, -0x1
    beql v1, v0, L0049EDC0
    lw v1, 0x1408(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049EDAC
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049ED9C
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049ED9C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049EDAC:
    jal func_002AFBD0
    lw a1, 0x1404(s1)
    addiu v0, zero, -0x1
    sw v0, 0x1404(s1)
    lw v1, 0x1408(s1)
L0049EDC0:
    addiu v0, zero, -0x1
    beql v1, v0, L0049F06C
    lw v1, 0x1400(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049EE24
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049EE14
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049EE14:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049EE24:
    jal func_002AFBD0
    lw a1, 0x1408(s1)
    addiu v0, zero, -0x1
    b L0049F068
    sw v0, 0x1408(s1)
L0049EE38:
    lw s2, 0x1350(s1)
L0049EE3C:
    jal func_001DB1A0
    daddu a0, s1, zero
    addiu v1, s2, 0x1
    sltu at, v0, v1
    beql at, zero, L0049EF68
    lw v1, 0x1404(s1)
    bnez s0, L0049EF64
    nop
    lw v1, 0x1408(s1)
    addiu v0, zero, -0x1
    beql v1, v0, L0049EED8
    lw v1, 0x1404(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049EEC4
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049EEB4
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049EEB4:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049EEC4:
    jal func_002AFBD0
    lw a1, 0x1408(s1)
    addiu v0, zero, -0x1
    sw v0, 0x1408(s1)
    lw v1, 0x1404(s1)
L0049EED8:
    addiu v0, zero, -0x1
    bne v1, v0, L0049F068
    nop
    daddu a0, s1, zero
    jal func_0049F3F0
    addiu a1, sp, 0xD0
    lw v0, -0x4D3C(gp)
    bnez v0, L0049EF44
    lw s0, 0xD0(s1)
    lb v0, -0x5284(gp)
    bnez v0, L0049EF38
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049EF38:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L0049EF44:
    lw a0, -0x4D3C(gp)
    daddu a3, s0, zero
    addiu a1, zero, 0x156
    addiu a2, sp, 0xD0
    jal func_002AF780
    daddu t0, zero, zero
    b L0049F068
    sw v0, 0x1404(s1)
L0049EF64:
    lw v1, 0x1404(s1)
L0049EF68:
    addiu v0, zero, -0x1
    beql v1, v0, L0049EFE0
    lw v1, 0x1408(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049EFCC
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049EFBC
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049EFBC:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049EFCC:
    jal func_002AFBD0
    lw a1, 0x1404(s1)
    addiu v0, zero, -0x1
    sw v0, 0x1404(s1)
    lw v1, 0x1408(s1)
L0049EFE0:
    addiu v0, zero, -0x1
    bne v1, v0, L0049F068
    nop
    daddu a0, s1, zero
    jal func_0049F3F0
    addiu a1, sp, 0xD0
    lw v0, -0x4D3C(gp)
    bnez v0, L0049F04C
    lw s0, 0xD0(s1)
    lb v0, -0x5284(gp)
    bnez v0, L0049F040
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049F040:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L0049F04C:
    lw a0, -0x4D3C(gp)
    daddu a3, s0, zero
    addiu a1, zero, 0x157
    addiu a2, sp, 0xD0
    jal func_002AF780
    daddu t0, zero, zero
    sw v0, 0x1408(s1)
L0049F068:
    lw v1, 0x1400(s1)
L0049F06C:
    addiu v0, zero, -0x1
    beql v1, v0, L0049F0E0
    lw v1, 0x1404(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049F0D0
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049F0C0
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049F0C0:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049F0D0:
    lw a1, 0x1400(s1)
    jal func_002AFA30
    addiu a2, sp, 0xD0
    lw v1, 0x1404(s1)
L0049F0E0:
    addiu v0, zero, -0x1
    beql v1, v0, L0049F160
    lw v1, 0x1408(s1)
    daddu a0, s1, zero
    jal func_0049F3F0
    addiu a1, sp, 0x90
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049F150
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049F140
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049F140:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049F150:
    lw a1, 0x1404(s1)
    jal func_002AFA30
    addiu a2, sp, 0x90
    lw v1, 0x1408(s1)
L0049F160:
    addiu v0, zero, -0x1
    beql v1, v0, L0049F1E0
    lw v1, 0x140C(s1)
    daddu a0, s1, zero
    jal func_0049F3F0
    addiu a1, sp, 0x50
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049F1D0
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049F1C0
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049F1C0:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049F1D0:
    lw a1, 0x1408(s1)
    jal func_002AFA30
    addiu a2, sp, 0x50
    lw v1, 0x140C(s1)
L0049F1E0:
    addiu v0, zero, -0x1
    beql v1, v0, L0049F2E4
    lw v1, 0x1410(s1)
    lwc1 $f1, 0x1414(s1)
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    add.s $f1, $f1, $f20
    c.le.s $f1, $f0
    bc1f L0049F278
    swc1 $f1, 0x1414(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049F264
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049F254
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049F254:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049F264:
    lw a1, 0x140C(s1)
    jal func_002AFA30
    addiu a2, sp, 0xD0
    b L0049F2E0
    nop
L0049F278:
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049F2D0
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049F2C0
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049F2C0:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049F2D0:
    jal func_002AFC50
    lw a1, 0x140C(s1)
    addiu v0, zero, -0x1
    sw v0, 0x140C(s1)
L0049F2E0:
    lw v1, 0x1410(s1)
L0049F2E4:
    addiu v0, zero, -0x1
    beql v1, v0, L0049F364
    lw a1, 0x1450(s1)
    addiu a0, sp, 0xD0
    jal func_001F9F50
    addiu a1, zero, 0x7FFF
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0049F354
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0049F344
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7D80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0049F344:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0049F354:
    lw a1, 0x1410(s1)
    jal func_002AFA30
    addiu a2, sp, 0xD0
    lw a1, 0x1450(s1)
L0049F364:
    lui v0, 0x3F80
    daddu a0, s1, zero
    mtc1 v0, $f12
    jal func_0049CA50
    daddu a2, zero, zero
    lw a1, 0x1454(s1)
    lui v0, 0x3F80
    daddu a0, s1, zero
    mtc1 v0, $f12
    jal func_0049CA50
    addiu a2, zero, 0x1
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

