/* ASM FALLBACK: 4 C attempts did not reproduce the original (argument load order around inline singleton getter) */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_001FA090(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFC50(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C5D30(void);
extern "C" void Message_MsgShakeCamera_MakeSharedPtr_2(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004A6CD0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0xA00(v0)
    lw v1, -0x4D3C(gp)
    lwc1 $f1, -0x7B08(gp)
    daddu s0, v0, zero
    bnez v1, L004A6D48
    mul.s $f20, $f1, $f0
    lb v0, -0x5284(gp)
    bnez v0, L004A6D3C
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
    addiu a2, a2, -0x7CD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004A6D3C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L004A6D48:
    lw a0, -0x4D3C(gp)
    jal func_002AFC50
    lw a1, 0xA90(s0)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L004A6DAC
    lw a1, 0xA94(s0)
    lb v0, -0x5284(gp)
    bnez v0, L004A6D9C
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
    addiu a2, a2, -0x7CD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004A6D9C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0xA94(s0)
L004A6DAC:
    jal func_002AFC50
    lw a0, -0x4D3C(gp)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L004A6E0C
    lw a1, 0xA98(s0)
    lb v0, -0x5284(gp)
    bnez v0, L004A6DFC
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
    addiu a2, a2, -0x7CD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004A6DFC:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0xA98(s0)
L004A6E0C:
    jal func_002AFC50
    lw a0, -0x4D3C(gp)
    addiu v0, zero, -0x1
    sw v0, 0xA90(s0)
    sw v0, 0xA94(s0)
    sw v0, 0xA98(s0)
    lw v0, -0x4D0C(gp)
    bnez v0, L004A6E78
    lw s1, 0xB38(s0)
    lb v0, -0x5344(gp)
    bnez v0, L004A6E6C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7CC0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004A6E6C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
L004A6E78:
    lw v1, -0x4D0C(gp)
    beql v1, zero, L004A6EB0
    addiu a0, s0, 0x4D0
    lbu v0, 0x0(v1)
    beqz v0, L004A6EAC
    nop
    lw a0, 0x4(v1)
    beqz a0, L004A6EAC
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004A6EAC:
    addiu a0, s0, 0x4D0
L004A6EB0:
    mov.s $f12, $f20
    mov.s $f13, $f20
    jal func_001FA090
    mov.s $f14, $f20
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L004A6F18
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L004A6F08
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
    addiu a2, a2, -0x7CD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004A6F08:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L004A6F18:
    addiu a1, zero, 0xDA
    addiu a2, s0, 0x4D0
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    lui v0, 0x6
    addiu a1, s0, 0x520
    mtc1 zero, $f12
    ori a0, v0, 0x25AE
    daddu a2, zero, zero
    jal func_002C5D30
    daddu a3, zero, zero
    lwc1 $f1, -0x7830(gp)
    lui v1, 0x85
    lwc1 $f0, 0xA14(s0)
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    addiu a0, sp, 0x58
    addiu a1, sp, 0x6C
    addiu a2, sp, 0x68
    mul.s $f0, $f1, $f0
    addiu a3, sp, 0x64
    addiu t0, sp, 0x40
    addiu t1, sp, 0x60
    swc1 $f0, 0x6C(sp)
    lwc1 $f0, 0xA18(s0)
    swc1 $f0, 0x68(sp)
    lw t2, 0xA1C(s0)
    sw t2, 0x64(sp)
    lwc1 $f0, 0xA20(s0)
    swc1 $f0, 0x60(sp)
    sw v1, 0x4C(sp)
    sw v0, 0x44(sp)
    sw zero, 0x40(sp)
    jal Message_MsgShakeCamera_MakeSharedPtr_2
    sw zero, 0x48(sp)
    lw v1, 0x58(sp)
    lw v0, 0x5C(sp)
    sw v1, 0x50(sp)
    beqz v0, L004A6FCC
    sw v0, 0x54(sp)
    lw v1, 0x54(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004A6FCC:
    lw v0, -0x5028(gp)
    lui a1, 0x80
    addiu a0, s0, 0x20
    addiu a1, a1, 0x1FC0
    addiu a2, zero, 0x348
    lw a3, 0xC4(v0)
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x50
    lw s0, 0x54(sp)
    beql s0, zero, L004A703C
    lw s0, 0x5C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004A7038
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004A7038
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004A7038:
    lw s0, 0x5C(sp)
L004A703C:
    beqz s0, L004A7084
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004A7084
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004A7084
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004A7084:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

