/* ASM FALLBACK: C attempts reached 168/194 words; constant register choice (a2 vs v1) for the argument-count compare did not reproduce */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00119AD0(void);
extern "C" void sq_pushobject(void);
extern "C" void func_0011AB60(void);
extern "C" void sq_throwerror(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void func_002E2220(void);
extern "C" void func_002E27B0(void);
extern "C" void func_002E4660(void);
extern "C" void func_0030A6E0(void);
extern "C" void func_0030A710(void);
#pragma schedule off
extern "C" asm void clOneFileSp_SqAt(void) {
    addiu sp, sp, -0x70
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    jal func_00119AD0
    daddu a0, s0, zero
    addiu a2, zero, 0x2
    bne v0, a2, L002E4634
    nop
    addiu a0, sp, 0x6C
    daddu a1, s0, zero
    sw zero, 0x6C(sp)
    jal func_0030A6E0
    sw zero, 0x68(sp)
    beql v0, zero, L002E44D0
    addiu a0, sp, 0x68
    lw a2, 0x6C(sp)
    daddu a1, s1, zero
    jal func_002E2220
    addiu a0, sp, 0x64
    lui v0, 0x85
    addiu a0, sp, 0x54
    addiu v0, v0, -0xBF0
    jal func_0011AB60
    sw v0, 0x50(sp)
    addiu a0, sp, 0x50
    jal func_002E4660
    addiu a1, sp, 0x64
    lw v1, 0x64(sp)
    beql v1, zero, L002E44B0
    ldr a1, 0x54(sp)
    addiu v0, v1, 0xC
    beql v0, zero, L002E443C
    lw v1, 0x64(sp)
    addiu v0, v1, 0x10
    beqz v0, L002E4438
    nop
    lw s1, 0x0(v0)
    beqz s1, L002E4438
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002E4438
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002E4438
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002E4438:
    lw v1, 0x64(sp)
L002E443C:
    addiu v0, v1, 0x4
    beql v0, zero, L002E44A4
    lw a0, 0x64(sp)
    addiu v0, v1, 0x8
    beqz v0, L002E44A0
    nop
    lw s1, 0x0(v0)
    beqz s1, L002E44A0
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002E44A0
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002E44A0
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002E44A0:
    lw a0, 0x64(sp)
L002E44A4:
    jal func_000D6BF0
    nop
    ldr a1, 0x54(sp)
L002E44B0:
    ldl a1, 0x5B(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    addiu a0, sp, 0x50
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002E4644
    addiu v0, zero, 0x1
L002E44D0:
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x2
    beqz v0, L002E4634
    nop
    lw a1, 0x68(sp)
    jal func_000DCC90
    addiu a0, sp, 0x30
    daddu a1, s1, zero
    addiu a0, sp, 0x60
    jal func_002E27B0
    addiu a2, sp, 0x30
    lui v0, 0x85
    addiu a0, sp, 0x44
    addiu v0, v0, -0xBF0
    jal func_0011AB60
    sw v0, 0x40(sp)
    addiu a0, sp, 0x40
    jal func_002E4660
    addiu a1, sp, 0x60
    lw v1, 0x60(sp)
    beql v1, zero, L002E4608
    addiu a0, sp, 0x30
    addiu v0, v1, 0xC
    beql v0, zero, L002E4594
    lw v1, 0x60(sp)
    addiu v0, v1, 0x10
    beqz v0, L002E4590
    nop
    lw s1, 0x0(v0)
    beqz s1, L002E4590
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002E4590
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002E4590
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002E4590:
    lw v1, 0x60(sp)
L002E4594:
    addiu v0, v1, 0x4
    beql v0, zero, L002E45FC
    lw a0, 0x60(sp)
    addiu v0, v1, 0x8
    beqz v0, L002E45F8
    nop
    lw s1, 0x0(v0)
    beqz s1, L002E45F8
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002E45F8
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002E45F8
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002E45F8:
    lw a0, 0x60(sp)
L002E45FC:
    jal func_000D6BF0
    nop
    addiu a0, sp, 0x30
L002E4608:
    jal func_000D2760
    addiu a1, zero, -0x1
    ldr a1, 0x44(sp)
    ldl a1, 0x4B(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    addiu a0, sp, 0x40
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002E4644
    addiu v0, zero, 0x1
L002E4634:
    lui a1, 0x7D
    daddu a0, s0, zero
    jal sq_throwerror
    addiu a1, a1, 0xF0
L002E4644:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on
/* clOneFileSp_SqAt was func_002E4350 (address 0x002E4350); evidence: analysis/naming/names.csv */
