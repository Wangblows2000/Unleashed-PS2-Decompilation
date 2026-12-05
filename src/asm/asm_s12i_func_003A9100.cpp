/* ASM FALLBACK: 5 C attempts did not reproduce the original (materialised xori/sltiu bool test) */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void func_00216E60(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_00218430(void);
extern "C" void func_002184A0(void);
extern "C" void func_003A8AB0(void);
extern "C" void func_003A8DA0(void);
extern "C" void func_003ADD20(void);
extern "C" void func_003B3220(void);
extern "C" void func_003B6150(void);
extern "C" void func_003C9B10(void);
extern "C" void func_003CAD00(void);
extern "C" void func_003CBEF0(void);
extern "C" void func_00445400(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B168(void);
#pragma schedule off
extern "C" asm void func_003A9100(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x0(a0)
    lhu v1, 0x4(v1)
    andi v1, v1, 0x4
    bnez v1, L003A9528
    daddu s0, a0, zero
    jal func_003B6150
    nop
    beql v0, zero, L003A91AC
    lui v0, 0x3F80
    jal func_003CAD00
    daddu a0, s0, zero
    lbu v0, -0x633C(gp)
    beqz v0, L003A91A8
    nop
    lui v0, 0x88
    addiu v1, zero, 0x2E
    lw v0, -0x850(v0)
    bnel v0, v1, L003A91A0
    daddu a0, s0, zero
    lui v0, 0x88
    lw v0, -0x844(v0)
    bnez v0, L003A91A8
    nop
    lw a0, 0x87C(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x3D8
    jal func_00217530
    addiu a2, a2, -0x130
    bnez v0, L003A91A8
    nop
    jal func_003C9B10
    daddu a0, s0, zero
    jal func_003CBEF0
    daddu a0, s0, zero
    b L003A91A8
    nop
L003A91A0:
    jal func_003C9B10
    nop
L003A91A8:
    lui v0, 0x3F80
L003A91AC:
    addiu a0, s0, 0x1C4
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x1C4
    lui v0, 0x3F80
    lw a0, 0x878(s0)
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lw a0, 0x878(s0)
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_002184A0
    mov.s $f14, $f0
    jal func_003A8AB0
    daddu a0, s0, zero
    lui v0, 0x3F80
    addiu a0, s0, 0x7DC
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x7DC
    lui v0, 0x3F80
    addiu a0, s0, 0x83C
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x83C
    lui v0, 0x3F80
    addiu a0, s0, 0x7F4
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x7F4
    jal func_00445400
    daddu a0, s0, zero
    lui v0, 0x3F80
    addiu a0, s0, 0x628
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x628
    lui v0, 0x3F80
    addiu a0, s0, 0x5E4
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x5E4
    jal func_003A8DA0
    daddu a0, s0, zero
    lui v0, 0x3F80
    addiu a0, s0, 0x208
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x208
    lui v0, 0x3F80
    addiu a0, s0, 0x3A8
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x3A8
    lw a0, 0x7C(s0)
    beql a0, zero, L003A9400
    lui v0, 0x3F80
    jal func_00216E60
    nop
    beqz v0, L003A93FC
    nop
    jal func_00218430
    lw a0, 0x7C(s0)
    jal func_0067B168
    nop
    lw a0, 0x7C(s0)
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x80
    mtc1 v0, $f12
    jal func_002184A0
    mov.s $f14, $f0
L003A93FC:
    lui v0, 0x3F80
L003A9400:
    addiu a0, s0, 0x570
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x570
    lw v1, -0x5368(gp)
    bnel v1, zero, L003A948C
    lw v1, -0x5368(gp)
    lb v1, -0x536C(gp)
    bnez v1, L003A947C
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0xFB0
    addiu v1, zero, 0x1
    sb v1, -0x536C(gp)
L003A947C:
    lui v1, 0x87
    addiu v1, v1, 0x4500
    sw v1, -0x5368(gp)
    lw v1, -0x5368(gp)
L003A948C:
    lw v1, 0x28(v1)
    xori v1, v1, 0x4
    sltiu v1, v1, 0x1
    beql v1, zero, L003A9510
    lw a0, 0xA28(s0)
    lui v0, 0x3F80
    addiu a0, s0, 0x66C
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_002184A0
    mov.s $f14, $f13
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x3F80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s0, 0x66C
    jal func_003ADD20
    daddu a0, s0, zero
    beqz v0, L003A950C
    nop
    lui a1, 0x7F
    addiu a0, s0, 0x66C
    addiu a1, a1, 0x7E8
    jal func_00217440
    daddu a2, zero, zero
    beqz v0, L003A950C
    nop
    jal func_003B3220
    lw a0, 0x0(s0)
L003A950C:
    lw a0, 0xA28(s0)
L003A9510:
    beql a0, zero, L003A952C
    ld ra, 0x10(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L003A9528:
    ld ra, 0x10(sp)
L003A952C:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

