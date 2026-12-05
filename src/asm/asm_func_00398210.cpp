/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C50D0(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00398210(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    addiu a0, sp, 0x40
    daddu s0, a1, zero
    jal func_001F9D00
    addiu a1, s2, 0x1F0
    addiu v1, zero, 0x2
    beql s0, v1, L003985FC
    addiu a0, zero, 0x53
    addiu v1, zero, 0x1
    beql s0, v1, L00398340
    addiu a0, zero, 0x52
    beql s0, zero, L00398260
    lw a0, 0x2B0(s2)
    b L00398730
    nop
L00398260:
    b L00398284
    daddu a1, zero, zero
L00398268:
    addu v1, s2, v1
    addiu s1, v1, 0x2B0
    lw v1, 0x2B0(v1)
    bnel a0, v1, L00398284
    addiu a1, a1, 0x1
    b L00398290
    nop
L00398284:
    blezl a1, L00398268
    sll v1, a1, 3
    daddu s1, zero, zero
L00398290:
    beqz s1, L00398730
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00398334
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00398300
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L003982F0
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
    addiu a2, a2, 0xEA0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L003982F0:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00398300:
    beqz a0, L00398330
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00398330
    nop
    lw a0, 0x4(a0)
    beqz a0, L00398330
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00398330:
    addiu v1, zero, -0x1
L00398334:
    sw v1, 0x4(s1)
    b L00398730
    sw v1, 0x0(s1)
L00398340:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beql s0, zero, L003983E4
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L003983A0
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L0039838C
    daddu a1, zero, zero
L00398370:
    addu v1, s2, v1
    addiu a2, v1, 0x2B0
    lw v1, 0x2B0(v1)
    bnel a0, v1, L0039838C
    addiu a1, a1, 0x1
    b L00398398
    nop
L0039838C:
    blezl a1, L00398370
    sll v1, a1, 3
    daddu a2, zero, zero
L00398398:
    b L003983D0
    nop
L003983A0:
    b L003983C4
    daddu a1, zero, zero
L003983A8:
    addu v1, s2, v1
    addiu a2, v1, 0x2B0
    lw v1, 0x2B0(v1)
    bnel a0, v1, L003983C4
    addiu a1, a1, 0x1
    b L003983D0
    nop
L003983C4:
    blezl a1, L003983A8
    sll v1, a1, 3
    daddu a2, zero, zero
L003983D0:
    beqz a2, L003983E0
    nop
    b L003983E4
    addiu v1, zero, 0x1
L003983E0:
    daddu v1, zero, zero
L003983E4:
    beqz v1, L003984CC
    nop
    beqz s0, L00398438
    daddu a2, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beqz v1, L00398438
    nop
    lw a0, 0x0(s0)
    b L0039842C
    daddu a1, zero, zero
L00398410:
    addu v1, s2, v1
    addiu a2, v1, 0x2B0
    lw v1, 0x2B0(v1)
    bnel a0, v1, L0039842C
    addiu a1, a1, 0x1
    b L00398438
    nop
L0039842C:
    blezl a1, L00398410
    sll v1, a1, 3
    daddu a2, zero, zero
L00398438:
    beqz a2, L00398730
    nop
    lw v1, -0x4D0C(gp)
    bnez v1, L00398494
    lw s0, 0x4(a2)
    lb v1, -0x5344(gp)
    bnez v1, L00398488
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
    addiu a2, a2, 0xEA0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00398488:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
L00398494:
    lw a0, -0x4D0C(gp)
    beqz a0, L00398730
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00398730
    nop
    lw a0, 0x4(a0)
    beqz a0, L00398730
    nop
    daddu a1, s0, zero
    jal func_002C50D0
    addiu a2, sp, 0x40
    b L00398730
    nop
L003984CC:
    beqz s0, L00398730
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L0039852C
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x2B0
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003985C4
    lbu t1, 0x8(s0)
    b L00398730
    nop
L0039852C:
    dsrl32 v1, v1, 31
    beql v1, zero, L003985B4
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00398580
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x2B0
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x40
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00398730
    nop
L00398580:
    addiu a0, s2, 0x2B0
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x40
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00398730
    nop
L003985B4:
    dsrl32 v1, v1, 31
    beqz v1, L00398730
    nop
    lbu t1, 0x8(s0)
L003985C4:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x2B0
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00398730
    nop
L003985FC:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L00398730
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00398668
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x2B0
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00398700
    lbu t1, 0x8(s0)
    b L00398730
    nop
L00398668:
    dsrl32 v1, v1, 31
    beql v1, zero, L003986F0
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003986BC
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x2B0
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x40
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00398730
    nop
L003986BC:
    addiu a0, s2, 0x2B0
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x40
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00398730
    nop
L003986F0:
    dsrl32 v1, v1, 31
    beqz v1, L00398730
    nop
    lbu t1, 0x8(s0)
L00398700:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x2B0
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00398730:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

