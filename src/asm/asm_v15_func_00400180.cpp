/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00400800(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00400180(void) {
    addiu sp, sp, -0x60
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    daddu s0, a0, zero
    addiu a0, sp, 0x50
    jal func_001F9D00
    addiu a1, s0, 0xC0
    addiu v1, zero, 0x4
    beql s1, v1, L004006A4
    addiu a0, zero, 0x49
    addiu v1, zero, 0x3
    beql s1, v1, L00400568
    addiu a0, zero, 0x48
    addiu v1, zero, 0x2
    beql s1, v1, L0040042C
    addiu a0, zero, 0x47
    addiu v1, zero, 0x1
    beql s1, v1, L004002F0
    addiu a0, zero, 0x46
    beql s1, zero, L004001EC
    daddu s3, zero, zero
    b L004007D8
    nop
L004001EC:
    sll v1, s3, 3
L004001F0:
    addu v1, s0, v1
    lw a0, 0x22C(v1)
    b L0040021C
    daddu a1, zero, zero
L00400200:
    addu v1, s0, v1
    addiu s2, v1, 0x22C
    lw v1, 0x22C(v1)
    bnel a0, v1, L0040021C
    addiu a1, a1, 0x1
    b L0040022C
    nop
L0040021C:
    slti v1, a1, 0x4
    bnel v1, zero, L00400200
    sll v1, a1, 3
    daddu s2, zero, zero
L0040022C:
    beql s2, zero, L004002DC
    addiu s3, s3, 0x1
    lw s1, 0x4(s2)
    addiu v1, zero, -0x1
    beql s1, v1, L004002D0
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0040029C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0040028C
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
    addiu a2, a2, 0x1F20
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0040028C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0040029C:
    beqz a0, L004002CC
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004002CC
    nop
    lw a0, 0x4(a0)
    beqz a0, L004002CC
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004002CC:
    addiu v1, zero, -0x1
L004002D0:
    sw v1, 0x4(s2)
    sw v1, 0x0(s2)
    addiu s3, s3, 0x1
L004002DC:
    slti v1, s3, 0x4
    bnel v1, zero, L004001F0
    sll v1, s3, 3
    b L004007D8
    nop
L004002F0:
    jal func_00693480
    nop
    daddu s1, v0, zero
    beqz s1, L004007D8
    nop
    lbu a2, 0x8(s1)
    andi v1, a2, 0x1
    beql v1, zero, L0040035C
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s0, 0x22C
    lw a2, 0x0(s1)
    lwc1 $f12, 0xC(s1)
    dsrl32 t1, v0, 31
    jal func_00400800
    addiu a3, sp, 0x50
    lbu v1, 0x8(s1)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L004003F4
    lbu t1, 0x8(s1)
    b L004007D8
    nop
L0040035C:
    dsrl32 v1, v1, 31
    beql v1, zero, L004003E4
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004003B0
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s0, 0x22C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L004003B0:
    addiu a0, s0, 0x22C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L004003E4:
    dsrl32 v1, v1, 31
    beqz v1, L004007D8
    nop
    lbu t1, 0x8(s1)
L004003F4:
    lwc1 $f12, 0xC(s1)
    lw a2, 0x4(s1)
    addiu a0, s0, 0x22C
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L0040042C:
    jal func_00693480
    nop
    daddu s1, v0, zero
    beqz s1, L004007D8
    nop
    lbu a2, 0x8(s1)
    andi v1, a2, 0x1
    beql v1, zero, L00400498
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s0, 0x22C
    lw a2, 0x0(s1)
    lwc1 $f12, 0xC(s1)
    dsrl32 t1, v0, 31
    jal func_00400800
    addiu a3, sp, 0x50
    lbu v1, 0x8(s1)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00400530
    lbu t1, 0x8(s1)
    b L004007D8
    nop
L00400498:
    dsrl32 v1, v1, 31
    beql v1, zero, L00400520
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004004EC
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s0, 0x22C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L004004EC:
    addiu a0, s0, 0x22C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L00400520:
    dsrl32 v1, v1, 31
    beqz v1, L004007D8
    nop
    lbu t1, 0x8(s1)
L00400530:
    lwc1 $f12, 0xC(s1)
    lw a2, 0x4(s1)
    addiu a0, s0, 0x22C
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L00400568:
    jal func_00693480
    nop
    daddu s1, v0, zero
    beqz s1, L004007D8
    nop
    lbu a2, 0x8(s1)
    andi v1, a2, 0x1
    beql v1, zero, L004005D4
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s0, 0x22C
    lw a2, 0x0(s1)
    lwc1 $f12, 0xC(s1)
    dsrl32 t1, v0, 31
    jal func_00400800
    addiu a3, sp, 0x50
    lbu v1, 0x8(s1)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L0040066C
    lbu t1, 0x8(s1)
    b L004007D8
    nop
L004005D4:
    dsrl32 v1, v1, 31
    beql v1, zero, L0040065C
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00400628
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s0, 0x22C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L00400628:
    addiu a0, s0, 0x22C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L0040065C:
    dsrl32 v1, v1, 31
    beqz v1, L004007D8
    nop
    lbu t1, 0x8(s1)
L0040066C:
    lwc1 $f12, 0xC(s1)
    lw a2, 0x4(s1)
    addiu a0, s0, 0x22C
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L004006A4:
    jal func_00693480
    nop
    daddu s1, v0, zero
    beqz s1, L004007D8
    nop
    lbu a2, 0x8(s1)
    andi v1, a2, 0x1
    beql v1, zero, L00400710
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s0, 0x22C
    lw a2, 0x0(s1)
    lwc1 $f12, 0xC(s1)
    dsrl32 t1, v0, 31
    jal func_00400800
    addiu a3, sp, 0x50
    lbu v1, 0x8(s1)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L004007A8
    lbu t1, 0x8(s1)
    b L004007D8
    nop
L00400710:
    dsrl32 v1, v1, 31
    beql v1, zero, L00400798
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00400764
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s0, 0x22C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L00400764:
    addiu a0, s0, 0x22C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00400800
    dsrl32 t1, v0, 31
    b L004007D8
    nop
L00400798:
    dsrl32 v1, v1, 31
    beqz v1, L004007D8
    nop
    lbu t1, 0x8(s1)
L004007A8:
    lwc1 $f12, 0xC(s1)
    lw a2, 0x4(s1)
    addiu a0, s0, 0x22C
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00400800
    dsrl32 t1, v0, 31
L004007D8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

