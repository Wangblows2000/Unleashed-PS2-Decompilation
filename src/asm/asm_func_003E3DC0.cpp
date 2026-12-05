/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_00218A70(void);
extern "C" void func_003E43A0(void);
extern "C" void func_003E43E0(void);
extern "C" void func_00420340(void);
extern "C" void func_00420460(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003E3DC0(void) {
    addiu sp, sp, -0x170
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    beqz a1, L003E3E0C
    sq s0, 0x0(sp)
    lbu a0, 0x8D8(s5)
    dsll32 v1, a0, 27
    dsrl32 v1, v1, 31
    bnel v1, zero, L003E437C
    ld ra, 0x60(sp)
    dsll32 v1, a0, 29
    dsrl32 v1, v1, 31
    bnez v1, L003E4378
    nop
L003E3E0C:
    lw s1, 0x90C(s5)
    daddu s4, zero, zero
    daddu a0, s5, zero
L003E3E18:
    jal func_003E43A0
    daddu a1, s4, zero
    jal func_00420340
    daddu s0, v0, zero
    andi a3, s0, 0xFF
    daddu a1, v0, zero
    andi a2, s1, 0xFF
    jal func_00420460
    addiu a0, sp, 0xD0
    addiu a2, sp, 0xD0
    addiu a1, sp, 0x100
    addiu a0, zero, 0x6
L003E3E48:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E3E48
    addiu a1, a1, 0x8
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a3, s4, 0x1
    addiu a0, sp, 0x130
    addiu a1, a1, 0x48F0
    jal func_00681230
    addiu a2, a2, 0x48C0
    daddu s0, zero, zero
L003E3E88:
    lui a1, 0x7F
    addiu a2, s0, 0x1
    addiu a0, sp, 0x150
    jal func_00681230
    addiu a1, a1, 0x4CE0
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, sp, 0x150
    jal func_00218A70
    daddu a3, zero, zero
    lui a1, 0x7F
    addiu a2, s0, 0x1
    addiu a0, sp, 0x150
    jal func_00681230
    addiu a1, a1, 0x4CF0
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, sp, 0x150
    jal func_00218A70
    daddu a3, zero, zero
    addiu s0, s0, 0x1
    sltiu v0, s0, 0x3
    bnez v0, L003E3E88
    nop
    daddu a0, s5, zero
    jal func_003E43E0
    daddu a1, s4, zero
    lbu v1, 0x100(sp)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003E3F0C
    addiu s3, zero, 0x1
    addiu s3, zero, 0x2
L003E3F0C:
    addiu v0, v0, -0x1
    sltiu at, v0, 0x2
    beqz at, L003E3F7C
    nop
    bnel v1, zero, L003E3F50
    lbu v0, 0x112(sp)
    lbu v0, 0x12E(sp)
    beql v0, zero, L003E40BC
    addiu s4, s4, 0x1
    lui a2, 0x7F
    daddu a3, s3, zero
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    jal func_00218A70
    addiu a2, a2, 0x4D00
    b L003E40B8
    nop
L003E3F50:
    andi v0, v0, 0x1
    beqz v0, L003E40B8
    nop
    lui a2, 0x7F
    daddu a3, s3, zero
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    jal func_00218A70
    addiu a2, a2, 0x4D00
    b L003E40B8
    nop
L003E3F7C:
    bnel v1, zero, L003E3FF4
    lbu v0, 0x112(sp)
    lbu s0, 0x12E(sp)
    b L003E3FE0
    daddu s2, zero, zero
L003E3F90:
    addiu a2, s2, 0x1
    addiu a0, sp, 0x150
    jal func_00681230
    addiu a1, a1, 0x4CE0
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, sp, 0x150
    jal func_00218A70
    daddu a3, s3, zero
    lui a1, 0x7F
    addiu a2, s2, 0x1
    addiu a0, sp, 0x150
    jal func_00681230
    addiu a1, a1, 0x4CF0
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, sp, 0x150
    jal func_00218A70
    daddu a3, s3, zero
    addiu s2, s2, 0x1
L003E3FE0:
    sltu v0, s2, s0
    bnel v0, zero, L003E3F90
    lui a1, 0x7F
    b L003E40B8
    nop
L003E3FF4:
    andi v0, v0, 0x1
    beql v0, zero, L003E4034
    lbu v0, 0x112(sp)
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, a2, 0x4CC0
    jal func_00218A70
    daddu a3, s3, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, a2, 0x4D10
    jal func_00218A70
    daddu a3, s3, zero
    lbu v0, 0x112(sp)
L003E4034:
    dsll32 v0, v0, 30
    dsrl32 v0, v0, 31
    beql v0, zero, L003E4078
    lbu v0, 0x112(sp)
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, a2, 0x4CD0
    jal func_00218A70
    daddu a3, s3, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, a2, 0x4D20
    jal func_00218A70
    daddu a3, s3, zero
    lbu v0, 0x112(sp)
L003E4078:
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    beqz v0, L003E40B8
    nop
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    addiu a2, a2, 0x4D00
    jal func_00218A70
    daddu a3, s3, zero
    lui a2, 0x7F
    daddu a3, s3, zero
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x130
    jal func_00218A70
    addiu a2, a2, 0x4D30
L003E40B8:
    addiu s4, s4, 0x1
L003E40BC:
    sltiu v0, s4, 0x4
    bnel v0, zero, L003E3E18
    daddu a0, s5, zero
    daddu s0, zero, zero
    daddu a0, s5, zero
L003E40D0:
    jal func_003E43E0
    daddu a1, s0, zero
    addiu v1, zero, 0x2
    beql v0, v1, L003E4290
    lui a1, 0x7F
    addiu v1, zero, 0x1
    beql v0, v1, L003E41B0
    lui a1, 0x7F
    beql v0, zero, L003E4100
    lui a1, 0x7F
    b L003E436C
    addiu s0, s0, 0x1
L003E4100:
    lui a2, 0x7F
    addiu a3, s0, 0x1
    addiu a0, sp, 0xB0
    addiu a1, a1, 0x48F0
    jal func_00681230
    addiu a2, a2, 0x48C0
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0xB0
    addiu a2, a2, 0x4AA8
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0xB0
    addiu a2, a2, 0x4AB8
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0xB0
    addiu a2, a2, 0x4AC0
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0xB0
    addiu a2, a2, 0x4AC8
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0xB0
    addiu a2, a2, 0x4AD0
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0xB0
    addiu a2, a2, 0x4AE0
    jal func_00218A70
    daddu a3, zero, zero
    b L003E4368
    nop
L003E41B0:
    lui a2, 0x7F
    addiu a3, s0, 0x1
    addiu a0, sp, 0x90
    addiu a1, a1, 0x48F0
    jal func_00681230
    addiu a2, a2, 0x48C0
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x90
    addiu a2, a2, 0x4CC0
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x90
    addiu a2, a2, 0x4CD0
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x90
    addiu a2, a2, 0x4AA8
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x90
    addiu a2, a2, 0x4AB8
    jal func_00218A70
    addiu a3, zero, 0x1
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x90
    addiu a2, a2, 0x4AC0
    jal func_00218A70
    addiu a3, zero, 0x1
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x90
    addiu a2, a2, 0x4AC8
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x90
    addiu a2, a2, 0x4AD0
    jal func_00218A70
    addiu a3, zero, 0x1
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x90
    addiu a2, a2, 0x4AE0
    jal func_00218A70
    addiu a3, zero, 0x1
    b L003E4368
    nop
L003E4290:
    lui a2, 0x7F
    addiu a3, s0, 0x1
    addiu a0, sp, 0x70
    addiu a1, a1, 0x48F0
    jal func_00681230
    addiu a2, a2, 0x48C0
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x70
    addiu a2, a2, 0x4CC0
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x70
    addiu a2, a2, 0x4CD0
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x70
    addiu a2, a2, 0x4AA8
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x70
    addiu a2, a2, 0x4AB8
    jal func_00218A70
    addiu a3, zero, 0x1
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x70
    addiu a2, a2, 0x4AC0
    jal func_00218A70
    addiu a3, zero, 0x1
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x70
    addiu a2, a2, 0x4AC8
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x70
    addiu a2, a2, 0x4AD0
    jal func_00218A70
    addiu a3, zero, 0x2
    lui a2, 0x7F
    addiu a0, s5, 0x4FC
    addiu a1, sp, 0x70
    addiu a2, a2, 0x4AE0
    jal func_00218A70
    addiu a3, zero, 0x2
L003E4368:
    addiu s0, s0, 0x1
L003E436C:
    sltiu v1, s0, 0x4
    bnel v1, zero, L003E40D0
    daddu a0, s5, zero
L003E4378:
    ld ra, 0x60(sp)
L003E437C:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

