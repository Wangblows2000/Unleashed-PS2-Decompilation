/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D9360(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016F6E0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA410(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFA30(void);
extern "C" void func_002AFC50(void);
extern "C" void func_0037AD60(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0037A990(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x20(sp)
    mtc1 zero, $f0
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    lwc1 $f1, 0x70(a0)
    c.le.s $f1, $f0
    bc1t L0037ACB0
    mov.s $f20, $f12
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xEC(sp)
    lw v1, 0x74(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L0037AA10
    addiu v0, zero, 0x5
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x50
    addiu a1, sp, 0xE0
    jal func_000DB420
    addiu a2, v0, 0xF0
    lwc1 $f1, 0xE4(sp)
    lui v0, 0x85
    lwc1 $f0, -0x7DF8(gp)
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    add.s $f0, $f1, $f0
    b L0037AA98
    swc1 $f0, 0xE4(sp)
L0037AA10:
    bnel v1, v0, L0037AA54
    lw v0, -0x5028(gp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x40
    addiu a1, sp, 0xE0
    jal func_000DB420
    addiu a2, v0, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    lwc1 $f1, 0xE4(sp)
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    add.s $f0, $f1, $f0
    b L0037AA98
    swc1 $f0, 0xE4(sp)
L0037AA54:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xD0
    sw v1, 0xDC(sp)
    jal func_001F9760
    addiu a1, v0, 0xD0
    lwc1 $f1, -0x7DF4(gp)
    lui v0, 0x85
    lwc1 $f0, 0xD4(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f2, 0xD0(sp)
    sw v0, 0xDC(sp)
    add.s $f1, $f1, $f0
    lwc1 $f0, 0xD8(sp)
    swc1 $f2, 0xE0(sp)
    swc1 $f1, 0xE4(sp)
    swc1 $f0, 0xE8(sp)
L0037AA98:
    jal func_000D9360
    nop
    daddu a1, v0, zero
    jal func_001F9D00
    addiu a0, sp, 0xC0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xC0
    jal func_000ED2F0
    addiu a2, sp, 0xE0
    jal Vec3_Normalize
    addiu a0, sp, 0xB0
    lwc1 $f12, -0x7DF0(gp)
    addiu a0, sp, 0x30
    jal func_0016F6E0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xE0
    jal func_000ED300
    addiu a2, sp, 0x30
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA0
    jal func_001FA410
    sw v0, 0x3C(sp)
    lw v1, 0x7C(s0)
    addiu v0, zero, -0x1
    bnel v1, v0, L0037AC28
    lw v0, -0x4D3C(gp)
    lw v1, 0x74(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L0037ABA4
    lw v0, -0x4D3C(gp)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0037AB74
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0037AB64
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
    addiu a2, a2, 0xC80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0037AB64:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0037AB74:
    addiu a1, zero, 0x5B
    addiu a2, sp, 0x60
    daddu a3, zero, zero
    jal func_002AF780
    daddu t0, zero, zero
    sw v0, 0x7C(s0)
    daddu a0, s0, zero
    lui v0, 0x3
    jal func_0037AD60
    ori a1, v0, 0xAA9
    b L0037AC8C
    lwc1 $f0, 0x70(s0)
L0037ABA4:
    bnel v0, zero, L0037ABF8
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0037ABE8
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
    addiu a2, a2, 0xC80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0037ABE8:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0037ABF8:
    addiu a1, zero, 0x5C
    addiu a2, sp, 0x60
    daddu a3, zero, zero
    jal func_002AF780
    daddu t0, zero, zero
    sw v0, 0x7C(s0)
    daddu a0, s0, zero
    lui v0, 0x1
    jal func_0037AD60
    ori a1, v0, 0xAA9
    b L0037AC88
    nop
L0037AC28:
    bnel v0, zero, L0037AC7C
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0037AC6C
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
    addiu a2, a2, 0xC80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0037AC6C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0037AC7C:
    lw a1, 0x7C(s0)
    jal func_002AFA30
    addiu a2, sp, 0x60
L0037AC88:
    lwc1 $f0, 0x70(s0)
L0037AC8C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sub.s $f0, $f0, $f20
    swc1 $f0, 0x70(s0)
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
    sw v1, 0xCC(sp)
    b L0037AD28
    sw v1, 0xEC(sp)
L0037ACB0:
    lw a0, 0x7C(s0)
    addiu v1, zero, -0x1
    beql a0, v1, L0037AD2C
    ld ra, 0x20(sp)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0037AD18
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0037AD08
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
    addiu a2, a2, 0xC80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0037AD08:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0037AD18:
    jal func_002AFC50
    lw a1, 0x7C(s0)
    addiu v1, zero, -0x1
    sw v1, 0x7C(s0)
L0037AD28:
    ld ra, 0x20(sp)
L0037AD2C:
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

