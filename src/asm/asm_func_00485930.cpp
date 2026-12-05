/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA070(void);
extern "C" void func_001FA490(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_003D8380(void);
extern "C" void func_003D8390(void);
extern "C" void func_00485210(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00485930(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    addiu a0, s2, 0x1F0
    jal func_003D8380
    swc1 $f20, 0x0(sp)
    mov.s $f20, $f0
    jal func_003D8390
    addiu a0, s2, 0x1F0
    sub.s $f1, $f20, $f0
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1tl L00485CDC
    ld ra, 0x40(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x80
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lw v1, 0x19C(s2)
    lui v0, 0x80
    addiu v0, v0, -0x181C
    sll v1, v1, 5
    addu v0, v0, v1
    lw v0, 0x0(v0)
    beql v0, zero, L004859BC
    addiu a0, sp, 0x70
    addiu a0, sp, 0x80
    jal func_001FA490
    addiu a1, s2, 0xC0
    b L004859E0
    lw a1, 0x19C(s2)
L004859BC:
    jal func_001F9D00
    addiu a1, s2, 0xC0
    addiu a0, sp, 0x80
    jal func_001F9D70
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    lw a1, 0x19C(s2)
L004859E0:
    jal func_00485210
    addiu a0, sp, 0x60
    addiu a0, sp, 0x80
    jal func_001FA070
    addiu a1, sp, 0x60
    lui v0, 0x85
    lui v1, 0x80
    addiu v0, v0, -0x5D40
    addiu v1, v1, -0x182C
    sw v0, 0x6C(sp)
    lw a0, 0x19C(s2)
    lw v0, -0x4D3C(gp)
    sll a0, a0, 5
    addu v1, v1, a0
    bnez v0, L00485A68
    lw s0, 0x0(v1)
    lb v0, -0x5284(gp)
    bnez v0, L00485A5C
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
    addiu a2, a2, -0x7F50
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00485A5C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L00485A68:
    lw a0, -0x4D3C(gp)
    daddu a1, s0, zero
    addiu a2, sp, 0x80
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    addiu v1, zero, -0x1
    lui v0, 0x80
    sw v1, 0xC8(sp)
    addiu v0, v0, -0x1818
    sw v1, 0xCC(sp)
    lw v1, 0x19C(s2)
    sll v1, v1, 5
    addu v0, v0, v1
    jal func_00693480
    lw a0, 0x0(v0)
    daddu s0, v0, zero
    addiu a0, sp, 0x50
    jal func_001F9D00
    addiu a1, s2, 0xC0
    beqz s0, L00485BE0
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L00485B18
    dsll32 v1, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0xC8
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x50
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00485BB0
    lbu t1, 0x8(s0)
    b L00485BE0
    nop
L00485B18:
    dsrl32 v1, v1, 31
    beql v1, zero, L00485BA0
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00485B6C
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, sp, 0xC8
    jal func_00327F90
    addiu a3, sp, 0x50
    b L00485BE0
    nop
L00485B6C:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0xC8
    jal func_00327F90
    addiu a3, sp, 0x50
    b L00485BE0
    nop
L00485BA0:
    dsrl32 v1, v1, 31
    beqz v1, L00485BE0
    nop
    lbu t1, 0x8(s0)
L00485BB0:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, sp, 0xC8
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00485BE0:
    lui v1, 0x85
    lw a0, 0xC8(sp)
    addiu v1, v1, -0x5D40
    daddu a1, zero, zero
    b L00485C14
    sw v1, 0x5C(sp)
L00485BF8:
    addu v1, v1, sp
    addiu s1, v1, 0xC8
    lw v1, 0x0(s1)
    bnel a0, v1, L00485C14
    addiu a1, a1, 0x1
    b L00485C20
    nop
L00485C14:
    blezl a1, L00485BF8
    sll v1, a1, 3
    daddu s1, zero, zero
L00485C20:
    beql s1, zero, L00485CD0
    lbu v1, 0x219(s2)
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00485CC4
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00485C90
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00485C80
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
    addiu a2, a2, -0x7F40
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00485C80:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00485C90:
    beqz a0, L00485CC0
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00485CC0
    nop
    lw a0, 0x4(a0)
    beqz a0, L00485CC0
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00485CC0:
    addiu v1, zero, -0x1
L00485CC4:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
    lbu v1, 0x219(s2)
L00485CD0:
    addiu v1, v1, 0x1
    sb v1, 0x219(s2)
    ld ra, 0x40(sp)
L00485CDC:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

