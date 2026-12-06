/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void CPlayerContext_Destruct(void);
extern "C" void func_00190830(void);
extern "C" void func_00193BD0(void);
extern "C" void func_00193F20(void);
extern "C" void func_00193F80(void);
extern "C" void func_002D5A10(void);
extern "C" void func_002F17D0(void);
extern "C" void func_005396D0(void);
#pragma schedule off
extern "C" asm void CPlayerSpeedContext_Destruct(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L0017F464
    daddu s0, a1, zero
    lui v0, 0x85
    addiu v0, v0, -0x3B00
    sw v0, 0x0(s1)
    lw a0, 0x6B0(s1)
    beql a0, zero, L0017E710
    lw v1, 0x6B8(s1)
    beqz a0, L0017E70C
    nop
    jal func_000D6BF0
    nop
    sw zero, 0x6B0(s1)
L0017E70C:
    lw v1, 0x6B8(s1)
L0017E710:
    beql v1, zero, L0017E72C
    daddu a0, s1, zero
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x6B8(s1)
    daddu a0, s1, zero
L0017E72C:
    jal func_00190830
    nop
    addiu a0, s1, 0xD68
    beqz a0, L0017E770
    nop
    jal func_00193F20
    nop
    addiu a0, s1, 0xD68
    beqz a0, L0017E770
    nop
    beqz a0, L0017E770
    nop
    lw a1, 0xD6C(s1)
    beqz a1, L0017E770
    nop
    jal func_00193BD0
    nop
L0017E770:
    lui a1, 0x18
    addiu a0, s1, 0x6E0
    addiu a1, a1, -0x1A80
    addiu a2, zero, 0x40
    jal func_005396D0
    addiu a3, zero, 0x1A
    addiu v0, s1, 0x6A0
    beql v0, zero, L0017E7A4
    addiu v0, s1, 0x680
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6AC(s1)
    addiu v0, s1, 0x680
L0017E7A4:
    beql v0, zero, L0017E808
    addiu v0, s1, 0x670
    addiu v0, s1, 0x684
    beqz v0, L0017E804
    nop
    lw s2, 0x684(s1)
    beqz s2, L0017E804
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017E804
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017E804
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017E804:
    addiu v0, s1, 0x670
L0017E808:
    beql v0, zero, L0017E820
    addiu v0, s1, 0x650
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x67C(s1)
    addiu v0, s1, 0x650
L0017E820:
    beql v0, zero, L0017E838
    addiu v0, s1, 0x640
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x65C(s1)
    addiu v0, s1, 0x640
L0017E838:
    beql v0, zero, L0017E850
    addiu v0, s1, 0x620
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x64C(s1)
    addiu v0, s1, 0x620
L0017E850:
    beql v0, zero, L0017E868
    addiu v0, s1, 0x610
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x62C(s1)
    addiu v0, s1, 0x610
L0017E868:
    beql v0, zero, L0017E880
    addiu v0, s1, 0x600
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x61C(s1)
    addiu v0, s1, 0x600
L0017E880:
    beql v0, zero, L0017E898
    addiu v0, s1, 0x5E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x60C(s1)
    addiu v0, s1, 0x5E0
L0017E898:
    beql v0, zero, L0017E8B0
    addiu v0, s1, 0x5D0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5EC(s1)
    addiu v0, s1, 0x5D0
L0017E8B0:
    beql v0, zero, L0017E8C8
    addiu v0, s1, 0x560
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5DC(s1)
    addiu v0, s1, 0x560
L0017E8C8:
    beql v0, zero, L0017E8E0
    addiu v0, s1, 0x550
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x56C(s1)
    addiu v0, s1, 0x550
L0017E8E0:
    beql v0, zero, L0017E8F8
    addiu v0, s1, 0x540
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x55C(s1)
    addiu v0, s1, 0x540
L0017E8F8:
    beql v0, zero, L0017E910
    addiu v0, s1, 0x520
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x54C(s1)
    addiu v0, s1, 0x520
L0017E910:
    beql v0, zero, L0017E928
    addiu v0, s1, 0x504
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x52C(s1)
    addiu v0, s1, 0x504
L0017E928:
    beql v0, zero, L0017E98C
    addiu v0, s1, 0x4FC
    addiu v0, s1, 0x508
    beqz v0, L0017E988
    nop
    lw s2, 0x508(s1)
    beqz s2, L0017E988
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017E988
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017E988
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017E988:
    addiu v0, s1, 0x4FC
L0017E98C:
    beql v0, zero, L0017E9F0
    addiu v0, s1, 0x4EC
    addiu v0, s1, 0x500
    beqz v0, L0017E9EC
    nop
    lw s2, 0x500(s1)
    beqz s2, L0017E9EC
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017E9EC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017E9EC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017E9EC:
    addiu v0, s1, 0x4EC
L0017E9F0:
    beql v0, zero, L0017EA54
    addiu v0, s1, 0x4E4
    addiu v0, s1, 0x4F0
    beqz v0, L0017EA50
    nop
    lw s2, 0x4F0(s1)
    beqz s2, L0017EA50
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EA50
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EA50
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EA50:
    addiu v0, s1, 0x4E4
L0017EA54:
    beql v0, zero, L0017EAB8
    addiu v0, s1, 0x4DC
    addiu v0, s1, 0x4E8
    beqz v0, L0017EAB4
    nop
    lw s2, 0x4E8(s1)
    beqz s2, L0017EAB4
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EAB4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EAB4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EAB4:
    addiu v0, s1, 0x4DC
L0017EAB8:
    beql v0, zero, L0017EB1C
    addiu v0, s1, 0x4D4
    addiu v0, s1, 0x4E0
    beqz v0, L0017EB18
    nop
    lw s2, 0x4E0(s1)
    beqz s2, L0017EB18
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EB18
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EB18
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EB18:
    addiu v0, s1, 0x4D4
L0017EB1C:
    beql v0, zero, L0017EB80
    addiu v0, s1, 0x4CC
    addiu v0, s1, 0x4D8
    beqz v0, L0017EB7C
    nop
    lw s2, 0x4D8(s1)
    beqz s2, L0017EB7C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EB7C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EB7C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EB7C:
    addiu v0, s1, 0x4CC
L0017EB80:
    beql v0, zero, L0017EBE4
    addiu v0, s1, 0x4C4
    addiu v0, s1, 0x4D0
    beqz v0, L0017EBE0
    nop
    lw s2, 0x4D0(s1)
    beqz s2, L0017EBE0
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EBE0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EBE0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EBE0:
    addiu v0, s1, 0x4C4
L0017EBE4:
    beql v0, zero, L0017EC48
    addiu v0, s1, 0x4BC
    addiu v0, s1, 0x4C8
    beqz v0, L0017EC44
    nop
    lw s2, 0x4C8(s1)
    beqz s2, L0017EC44
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EC44
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EC44
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EC44:
    addiu v0, s1, 0x4BC
L0017EC48:
    beql v0, zero, L0017ECAC
    addiu v0, s1, 0x4B4
    addiu v0, s1, 0x4C0
    beqz v0, L0017ECA8
    nop
    lw s2, 0x4C0(s1)
    beqz s2, L0017ECA8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017ECA8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017ECA8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017ECA8:
    addiu v0, s1, 0x4B4
L0017ECAC:
    beql v0, zero, L0017ED10
    addiu v0, s1, 0x4AC
    addiu v0, s1, 0x4B8
    beqz v0, L0017ED0C
    nop
    lw s2, 0x4B8(s1)
    beqz s2, L0017ED0C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017ED0C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017ED0C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017ED0C:
    addiu v0, s1, 0x4AC
L0017ED10:
    beql v0, zero, L0017ED74
    addiu v0, s1, 0x4A4
    addiu v0, s1, 0x4B0
    beqz v0, L0017ED70
    nop
    lw s2, 0x4B0(s1)
    beqz s2, L0017ED70
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017ED70
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017ED70
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017ED70:
    addiu v0, s1, 0x4A4
L0017ED74:
    beql v0, zero, L0017EDD8
    addiu v0, s1, 0x49C
    addiu v0, s1, 0x4A8
    beqz v0, L0017EDD4
    nop
    lw s2, 0x4A8(s1)
    beqz s2, L0017EDD4
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EDD4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EDD4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EDD4:
    addiu v0, s1, 0x49C
L0017EDD8:
    beql v0, zero, L0017EE3C
    addiu v0, s1, 0x494
    addiu v0, s1, 0x4A0
    beqz v0, L0017EE38
    nop
    lw s2, 0x4A0(s1)
    beqz s2, L0017EE38
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EE38
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EE38
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EE38:
    addiu v0, s1, 0x494
L0017EE3C:
    beql v0, zero, L0017EEA0
    addiu v0, s1, 0x48C
    addiu v0, s1, 0x498
    beqz v0, L0017EE9C
    nop
    lw s2, 0x498(s1)
    beqz s2, L0017EE9C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EE9C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EE9C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EE9C:
    addiu v0, s1, 0x48C
L0017EEA0:
    beql v0, zero, L0017EF04
    addiu v0, s1, 0x480
    addiu v0, s1, 0x490
    beqz v0, L0017EF00
    nop
    lw s2, 0x490(s1)
    beqz s2, L0017EF00
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EF00
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EF00
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EF00:
    addiu v0, s1, 0x480
L0017EF04:
    beql v0, zero, L0017EF68
    addiu v0, s1, 0x478
    addiu v0, s1, 0x484
    beqz v0, L0017EF64
    nop
    lw s2, 0x484(s1)
    beqz s2, L0017EF64
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EF64
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EF64
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EF64:
    addiu v0, s1, 0x478
L0017EF68:
    beql v0, zero, L0017EFCC
    addiu a0, s1, 0x468
    addiu v0, s1, 0x47C
    beqz v0, L0017EFC8
    nop
    lw s2, 0x47C(s1)
    beqz s2, L0017EFC8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EFC8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017EFC8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017EFC8:
    addiu a0, s1, 0x468
L0017EFCC:
    beql a0, zero, L0017EFFC
    addiu v0, s1, 0x450
    beqz a0, L0017EFF8
    nop
    beqz a0, L0017EFF8
    nop
    lw a1, 0x46C(s1)
    beqz a1, L0017EFF8
    nop
    jal func_00193F80
    nop
L0017EFF8:
    addiu v0, s1, 0x450
L0017EFFC:
    beql v0, zero, L0017F014
    addiu v0, s1, 0x440
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x45C(s1)
    addiu v0, s1, 0x440
L0017F014:
    beql v0, zero, L0017F02C
    addiu v0, s1, 0x420
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x44C(s1)
    addiu v0, s1, 0x420
L0017F02C:
    beql v0, zero, L0017F044
    addiu a0, s1, 0x410
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x42C(s1)
    addiu a0, s1, 0x410
L0017F044:
    jal func_002F17D0
    addiu a1, zero, -0x1
    addiu a0, s1, 0x3FC
    jal func_002D5A10
    addiu a1, zero, -0x1
    addiu v0, s1, 0x3E0
    beql v0, zero, L0017F074
    addiu v0, s1, 0x3C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3EC(s1)
    addiu v0, s1, 0x3C0
L0017F074:
    beql v0, zero, L0017F0A4
    addiu v0, s1, 0x3B4
    beqz v0, L0017F0A0
    nop
    beqz v0, L0017F0A0
    nop
    lw a0, 0x3C8(s1)
    beqz a0, L0017F0A0
    nop
    jal func_000D6BF0
    nop
L0017F0A0:
    addiu v0, s1, 0x3B4
L0017F0A4:
    beql v0, zero, L0017F0D4
    addiu v0, s1, 0x3A0
    beqz v0, L0017F0D0
    nop
    beqz v0, L0017F0D0
    nop
    lw a0, 0x3BC(s1)
    beqz a0, L0017F0D0
    nop
    jal func_000D6BF0
    nop
L0017F0D0:
    addiu v0, s1, 0x3A0
L0017F0D4:
    beql v0, zero, L0017F0EC
    addiu v0, s1, 0x37C
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3AC(s1)
    addiu v0, s1, 0x37C
L0017F0EC:
    beql v0, zero, L0017F114
    addiu v0, s1, 0x370
    lw a0, 0x37C(s1)
    beqz a0, L0017F110
    nop
    lw t9, 0xC(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0017F110:
    addiu v0, s1, 0x370
L0017F114:
    beql v0, zero, L0017F178
    addiu v0, s1, 0x368
    addiu v0, s1, 0x374
    beqz v0, L0017F174
    nop
    lw s2, 0x374(s1)
    beqz s2, L0017F174
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017F174
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017F174
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017F174:
    addiu v0, s1, 0x368
L0017F178:
    beql v0, zero, L0017F1DC
    addiu v0, s1, 0x360
    addiu v0, s1, 0x36C
    beqz v0, L0017F1D8
    nop
    lw s2, 0x36C(s1)
    beqz s2, L0017F1D8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017F1D8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017F1D8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017F1D8:
    addiu v0, s1, 0x360
L0017F1DC:
    beql v0, zero, L0017F240
    addiu v0, s1, 0x350
    addiu v0, s1, 0x364
    beqz v0, L0017F23C
    nop
    lw s2, 0x364(s1)
    beqz s2, L0017F23C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017F23C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0017F23C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0017F23C:
    addiu v0, s1, 0x350
L0017F240:
    beql v0, zero, L0017F258
    addiu v0, s1, 0x310
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x35C(s1)
    addiu v0, s1, 0x310
L0017F258:
    beql v0, zero, L0017F270
    addiu v0, s1, 0x2F0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x31C(s1)
    addiu v0, s1, 0x2F0
L0017F270:
    beql v0, zero, L0017F288
    addiu v0, s1, 0x2E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2FC(s1)
    addiu v0, s1, 0x2E0
L0017F288:
    beql v0, zero, L0017F2A0
    addiu v0, s1, 0x2D0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2EC(s1)
    addiu v0, s1, 0x2D0
L0017F2A0:
    beql v0, zero, L0017F2B8
    addiu v0, s1, 0x2B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2DC(s1)
    addiu v0, s1, 0x2B0
L0017F2B8:
    beql v0, zero, L0017F2D0
    addiu v0, s1, 0x2A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2BC(s1)
    addiu v0, s1, 0x2A0
L0017F2D0:
    beql v0, zero, L0017F2E8
    addiu v0, s1, 0x290
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(s1)
    addiu v0, s1, 0x290
L0017F2E8:
    beql v0, zero, L0017F300
    addiu v0, s1, 0x240
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x29C(s1)
    addiu v0, s1, 0x240
L0017F300:
    beql v0, zero, L0017F33C
    addiu v0, s1, 0x230
    addiu v0, s1, 0x260
    beql v0, zero, L0017F324
    addiu v0, s1, 0x250
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x26C(s1)
    addiu v0, s1, 0x250
L0017F324:
    beqz v0, L0017F338
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x25C(s1)
L0017F338:
    addiu v0, s1, 0x230
L0017F33C:
    beql v0, zero, L0017F354
    addiu v0, s1, 0x1A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(s1)
    addiu v0, s1, 0x1A0
L0017F354:
    beql v0, zero, L0017F36C
    addiu v0, s1, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(s1)
    addiu v0, s1, 0x190
L0017F36C:
    beql v0, zero, L0017F384
    addiu v0, s1, 0x180
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(s1)
    addiu v0, s1, 0x180
L0017F384:
    beql v0, zero, L0017F39C
    addiu v0, s1, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(s1)
    addiu v0, s1, 0x170
L0017F39C:
    beql v0, zero, L0017F3B4
    addiu v0, s1, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(s1)
    addiu v0, s1, 0x160
L0017F3B4:
    beql v0, zero, L0017F3CC
    addiu v0, s1, 0x150
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x16C(s1)
    addiu v0, s1, 0x150
L0017F3CC:
    beql v0, zero, L0017F3E4
    addiu v0, s1, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(s1)
    addiu v0, s1, 0x140
L0017F3E4:
    beql v0, zero, L0017F3FC
    addiu v0, s1, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(s1)
    addiu v0, s1, 0x130
L0017F3FC:
    beql v0, zero, L0017F414
    addiu v0, s1, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(s1)
    addiu v0, s1, 0x120
L0017F414:
    beql v0, zero, L0017F444
    daddu a0, s1, zero
    beqz v0, L0017F440
    nop
    lw a0, 0x120(s1)
    beqz a0, L0017F440
    nop
    lw t9, 0xC(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0017F440:
    daddu a0, s1, zero
L0017F444:
    jal CPlayerContext_Destruct
    daddu a1, zero, zero
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blezl v0, L0017F468
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L0017F464:
    daddu v0, s1, zero
L0017F468:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* CPlayerSpeedContext_Destruct was func_0017E6C0 (address 0x0017E6C0); evidence: analysis/naming/names.csv */
