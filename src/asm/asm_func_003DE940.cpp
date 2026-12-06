/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003432D0(void);
extern "C" void func_003DDB30(void);
extern "C" void func_003DE250(void);
extern "C" void func_003DE460(void);
extern "C" void func_003DE680(void);
extern "C" void func_003E3DC0(void);
extern "C" void func_003E4450(void);
extern "C" void func_00445F00(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003DE940(void) {
    addiu sp, sp, -0x80
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x8D8(a0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnez v1, L003DECCC
    daddu s1, a0, zero
    lw v0, -0x52B0(gp)
    bnel v0, zero, L003DE9C0
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L003DE9B0
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x14A0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L003DE9B0:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L003DE9C0:
    jal func_000E19A0
    nop
    lw a0, 0x8(v0)
    andi v1, a0, 0x20
    beqz v1, L003DEAD8
    lw s0, 0x918(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, a1, 0x4A78
    jal func_00217440
    addiu a2, a2, 0x4A60
    bnel v0, zero, L003DECD0
    ld ra, 0x30(sp)
    jal func_00445F00
    daddu a0, s1, zero
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x78
    addiu a1, s1, 0x4FC
    addiu a2, a2, 0x4A68
    addiu a3, a3, 0x4A60
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    addiu s0, s0, 0x1
    slti at, s0, 0x4
    bnel at, zero, L003DEC3C
    lw v1, 0x918(s1)
    lw v0, 0x92C(s1)
    addiu a0, v0, -0x4
    bgtz a0, L003DEA60
    addiu s0, zero, 0x3
    b L003DEA88
    daddu v0, zero, zero
L003DEA60:
    lw v1, 0x910(s1)
    addiu v0, v1, -0x1
    bgezl v0, L003DEA78
    addiu v0, v1, 0x1
    b L003DEA88
    daddu v0, zero, zero
L003DEA78:
    slt at, a0, v0
    beql at, zero, L003DEA88
    daddiu v0, zero, 0x1
    daddu v0, zero, zero
L003DEA88:
    beql v0, zero, L003DEAC8
    daddu a0, s1, zero
    jal func_003432D0
    lw a0, 0x2E0(s1)
    daddu a0, s1, zero
    jal func_003E3DC0
    daddu a1, zero, zero
    lbu v0, -0x6050(gp)
    beql v0, zero, L003DEABC
    daddu a0, s1, zero
    jal func_003E4450
    daddu a0, s1, zero
    daddu a0, s1, zero
L003DEABC:
    jal func_003DDB30
    daddu a1, zero, zero
    daddu a0, s1, zero
L003DEAC8:
    jal func_003DE250
    nop
    b L003DEC38
    nop
L003DEAD8:
    andi v1, a0, 0x10
    beqz v1, L003DEC38
    nop
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, a1, 0x4A68
    jal func_00217440
    addiu a2, a2, 0x4A60
    bnez v0, L003DECCC
    nop
    jal func_00445F00
    daddu a0, s1, zero
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x70
    addiu a1, s1, 0x4FC
    addiu a2, a2, 0x4A78
    addiu a3, a3, 0x4A60
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    addiu s0, s0, -0x1
    bgez s0, L003DEC38
    nop
    lw v0, 0x92C(s1)
    addiu a0, v0, -0x4
    bgtz a0, L003DEB68
    daddu s0, zero, zero
    b L003DEB90
    daddu v0, zero, zero
L003DEB68:
    lw v1, 0x910(s1)
    addiu v0, v1, -0x1
    bgezl v0, L003DEB80
    addiu v0, v1, 0x1
    b L003DEB90
    daddu v0, zero, zero
L003DEB80:
    slt at, a0, v0
    beql at, zero, L003DEB90
    daddiu v0, zero, 0x1
    daddu v0, zero, zero
L003DEB90:
    beql v0, zero, L003DEBD0
    lw v0, 0x910(s1)
    jal func_003432D0
    lw a0, 0x2E0(s1)
    daddu a0, s1, zero
    jal func_003E3DC0
    daddu a1, zero, zero
    lbu v0, -0x6050(gp)
    beql v0, zero, L003DEBC4
    daddu a0, s1, zero
    jal func_003E4450
    daddu a0, s1, zero
    daddu a0, s1, zero
L003DEBC4:
    jal func_003DDB30
    daddu a1, zero, zero
    lw v0, 0x910(s1)
L003DEBD0:
    addiu s2, v0, -0x1
    bgtzl s2, L003DEBF8
    lui a1, 0x7F
    lui a1, 0x7F
    addiu a0, s1, 0x4FC
    addiu a1, a1, 0x4A78
    jal func_002178B0
    daddu s2, zero, zero
    b L003DEC08
    lw v1, 0x910(s1)
L003DEBF8:
    addiu a0, s1, 0x4FC
    jal func_00217920
    addiu a1, a1, 0x4A68
    lw v1, 0x910(s1)
L003DEC08:
    beq s2, v1, L003DEC38
    nop
    lbu a1, -0x4A0C(gp)
    daddu a0, s1, zero
    sw v1, 0x8E8(s1)
    jal func_003DE460
    sw s2, 0x910(s1)
    lbu v1, -0x6070(gp)
    beqz v1, L003DEC38
    nop
    jal func_003DE680
    daddu a0, s1, zero
L003DEC38:
    lw v1, 0x918(s1)
L003DEC3C:
    beq s0, v1, L003DECCC
    nop
    lw v1, 0x92C(s1)
    slt at, s0, v1
    beqz at, L003DECCC
    nop
    daddu s2, zero, zero
L003DEC58:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a3, s2, 0x1
    addiu a0, sp, 0x40
    addiu a1, a1, 0x48F0
    jal func_00681230
    addiu a2, a2, 0x48A0
    lui a3, 0x7F
    addiu a0, sp, 0x68
    addiu a1, s1, 0x4FC
    addiu a2, sp, 0x40
    addiu a3, a3, 0x4960
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    addiu s2, s2, 0x1
    sltiu v1, s2, 0x4
    bnez v1, L003DEC58
    nop
    lbu v1, -0x604C(gp)
    beqz v1, L003DECCC
    sw s0, 0x918(s1)
    jal func_003DE680
    daddu a0, s1, zero
L003DECCC:
    ld ra, 0x30(sp)
L003DECD0:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

