/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010CE10(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5410(void);
extern "C" void func_00364F90(void);
extern "C" void func_0036CE50(void);
extern "C" void CScenarioPlay_Construct(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00389B60(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    bnez s3, L00389D40
    daddu s0, zero, zero
    jal func_00364F90
    nop
    jal func_0036CE50
    daddu a0, v0, zero
    lui v1, 0x88
    addiu a0, zero, 0x35
    lw v1, -0x850(v1)
    bne v1, a0, L00389BC0
    nop
    bnez v0, L00389BC0
    nop
    b L00389C40
    addiu s0, zero, 0xA
L00389BC0:
    lui v0, 0x88
    addiu v1, zero, 0x1
    lw v0, -0x83C(v0)
    bne v0, v1, L00389C04
    nop
    lui v0, 0x88
    lw v0, -0x844(v0)
    blez v0, L00389BE8
    nop
    addiu s0, s0, 0x1
L00389BE8:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00389C44
    lbu v0, -0x4B68(gp)
    b L00389C40
    addiu s0, s0, 0x2
L00389C04:
    bnez v0, L00389C40
    nop
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beqz v0, L00389C40
    nop
    lui v1, 0x88
    lui v0, 0x88
    lw a1, -0x844(v0)
    jal func_0010CE10
    lw a0, -0x850(v1)
    beql v0, zero, L00389C40
    addiu s0, zero, 0x2
    addiu s0, zero, 0x1
L00389C40:
    lbu v0, -0x4B68(gp)
L00389C44:
    beqz v0, L00389C60
    nop
    lui v0, 0x88
    lw v0, -0x83C(v0)
    bnel v0, zero, L00389C60
    addiu s0, zero, 0x4
    addiu s0, zero, 0x3
L00389C60:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L00389E4C
    addiu a0, zero, 0x240
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00389CCC
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00389CBC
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00389CBC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00389CCC:
    lw v0, 0x4(v1)
    beqz v0, L00389E48
    nop
    bnel v1, zero, L00389D2C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00389D1C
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00389D1C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L00389D2C:
    lw a0, 0x4(v0)
    jal func_002C5410
    addiu a1, zero, 0x1
    b L00389E48
    nop
L00389D40:
    addiu v1, zero, 0x1
    bnel s3, v1, L00389E30
    addiu v0, zero, 0x3
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beqz v0, L00389D64
    nop
    addiu s0, zero, 0x1
L00389D64:
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00389DBC
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00389DAC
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00389DAC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00389DBC:
    lw v0, 0x4(v1)
    beqz v0, L00389E48
    nop
    bnel v1, zero, L00389E1C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00389E0C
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00389E0C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L00389E1C:
    lw a0, 0x4(v0)
    jal func_002C5410
    addiu a1, zero, 0x1
    b L00389E48
    nop
L00389E30:
    bne s3, v0, L00389E48
    nop
    lbu v0, -0x4B64(gp)
    beqz v0, L00389E48
    nop
    daddu s0, v1, zero
L00389E48:
    addiu a0, zero, 0x240
L00389E4C:
    jal func_000D6BD0
    nop
    beql v0, zero, L00389E78
    ld ra, 0x40(sp)
    daddu a1, s3, zero
    daddu a2, s2, zero
    daddu a3, s1, zero
    daddu t0, s0, zero
    jal CScenarioPlay_Construct
    daddu a0, v0, zero
    ld ra, 0x40(sp)
L00389E78:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

