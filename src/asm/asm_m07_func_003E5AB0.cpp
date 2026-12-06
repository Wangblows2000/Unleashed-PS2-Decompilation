/* ASM FALLBACK: C attempts did not reproduce the original (array element reload across call) */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003E5100(void);
extern "C" void func_003E7AD0(void);
extern "C" void func_00445C80(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_003E5AB0(void) {
    addiu sp, sp, -0x70
    lui v0, 0x76
    sd ra, 0x30(sp)
    lui v1, 0x76
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lwc1 $f2, 0x2188(v0)
    daddu s0, zero, zero
    lwc1 $f1, 0x218C(v1)
    lui v0, 0x76
    lwc1 $f0, 0x2190(v0)
    swc1 $f2, 0x60(sp)
    swc1 $f1, 0x64(sp)
    b L003E5B74
    swc1 $f0, 0x68(sp)
L003E5AF4:
    lui a2, 0x7F
    addiu a0, s1, 0x4B8
    jal func_00217440
    addiu a2, a2, 0x4BF0
    beql v0, zero, L003E5B74
    addiu s0, s0, 0x1
    addu v0, s2, sp
    addiu a0, s1, 0x4B8
    lw s2, 0x60(v0)
    jal func_002173B0
    daddu a1, s2, zero
    beql v0, zero, L003E5CD4
    ld ra, 0x30(sp)
    lui a3, 0x7F
    daddu a2, s2, zero
    addiu a0, sp, 0x58
    addiu a1, s1, 0x4B8
    addiu a3, a3, 0x4960
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    sltu a1, zero, s0
    jal func_003E5100
    daddu a0, s1, zero
    b L003E5CD0
    nop
    addiu s0, s0, 0x1
L003E5B74:
    sll s2, s0, 2
    addu v0, s2, sp
    lw a1, 0x60(v0)
    bnez a1, L003E5AF4
    nop
    lui a1, 0x7F
    addiu a0, s1, 0x3EC
    jal func_002173B0
    addiu a1, a1, 0x4D80
    beqz v0, L003E5CD0
    nop
    jal func_003E7AD0
    daddu a0, s1, zero
    bnez v0, L003E5CD0
    nop
    lw v1, 0x194(s1)
    bnel v1, zero, L003E5BCC
    lw v0, -0x52B0(gp)
    lbu v1, -0x600C(gp)
    bnez v1, L003E5CD0
    nop
    lw v0, -0x52B0(gp)
L003E5BCC:
    bnel v0, zero, L003E5C20
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L003E5C10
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
L003E5C10:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L003E5C20:
    jal func_000E19A0
    nop
    lw a0, 0x8(v0)
    andi v1, a0, 0x8000
    beql v1, zero, L003E5C84
    lui v1, 0x1
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x50
    addiu a1, s1, 0x4B8
    addiu a2, a2, 0x4BA0
    addiu a3, a3, 0x4BF0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
    jal func_00445C80
    daddu a0, s1, zero
    b L003E5CD0
    nop
    lui v1, 0x1
L003E5C84:
    and v1, a0, v1
    beqz v1, L003E5CD0
    nop
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x48
    addiu a1, s1, 0x4B8
    addiu a2, a2, 0x4BB0
    addiu a3, a3, 0x4BF0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    jal func_00445C80
    daddu a0, s1, zero
L003E5CD0:
    ld ra, 0x30(sp)
L003E5CD4:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

