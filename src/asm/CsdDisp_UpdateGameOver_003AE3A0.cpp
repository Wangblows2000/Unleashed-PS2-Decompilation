/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_001ED970(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_00217920(void);
extern "C" void func_00217A50(void);
extern "C" void func_00218350(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void Message_MsgTellCSD_MakeSharedPtr(void);
extern "C" void func_003B3130(void);
extern "C" void func_003B31E0(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void CsdDisp_UpdateGameOver(void) {
    addiu sp, sp, -0xB0
    lui a1, 0x7F
    sd ra, 0x20(sp)
    addiu a1, a1, 0x7E8
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_00681230
    addiu a0, sp, 0x70
    addiu a0, s0, 0x66C
    jal func_00217A50
    addiu a1, sp, 0x70
    bnel v0, zero, L003AE558
    lw a0, -0x5028(gp)
    lbu v1, -0x4AFC(gp)
    beql v1, zero, L003AE6CC
    ld ra, 0x20(sp)
    lui a2, 0x7F
    addiu a0, s0, 0x66C
    addiu a1, sp, 0x70
    jal func_00217530
    addiu a2, a2, -0x128
    beql v0, zero, L003AE42C
    addiu a0, s0, 0x66C
    addiu a0, s0, 0x66C
    addiu a1, sp, 0x70
    jal func_00218350
    daddu a2, zero, zero
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003B3130
    daddu a0, v0, zero
    b L003AE54C
    nop
    addiu a0, s0, 0x66C
L003AE42C:
    addiu a1, sp, 0x70
    jal func_00217440
    daddu a2, zero, zero
    beqz v0, L003AE6C8
    nop
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003B31E0
    daddu a0, v0, zero
    beqz v0, L003AE6C8
    nop
    addiu v0, zero, 0x1
    lw s1, -0x4B78(gp)
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x98
    lw s0, 0x0(s0)
    jal Message_MsgTellCSD_MakeSharedPtr
    addiu a1, sp, 0xAC
    lw v1, 0x98(sp)
    lw v0, 0x9C(sp)
    sw v1, 0x90(sp)
    beqz v0, L003AE498
    sw v0, 0x94(sp)
    lw v1, 0x94(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003AE498:
    lui a1, 0x7F
    addiu a0, s0, 0x20
    daddu a3, s1, zero
    addiu a1, a1, 0x1E8
    addiu a2, zero, 0xA0A
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x90
    lw s0, 0x94(sp)
    beql s0, zero, L003AE504
    lw s0, 0x9C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003AE500
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003AE500
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003AE500:
    lw s0, 0x9C(sp)
L003AE504:
    beqz s0, L003AE6C8
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003AE6C8
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003AE6C8
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003AE54C:
    b L003AE6C8
    nop
    lw a0, -0x5028(gp)
L003AE558:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnez v0, L003AE600
    nop
    lui a2, 0x76
    addiu a1, sp, 0x50
    addiu a2, a2, 0x1730
    addiu a0, zero, 0x3
L003AE57C:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003AE57C
    addiu a1, a1, 0x8
    b L003AE5E4
    daddu s1, zero, zero
    lbu v0, -0x630C(gp)
L003AE5A8:
    beqz v0, L003AE5C8
    nop
    jal func_002173B0
    addiu a0, s0, 0x66C
    bnel v0, zero, L003AE5E4
    addiu s1, s1, 0x1
    b L003AE6C8
    nop
L003AE5C8:
    lui a2, 0x7F
    addiu a0, s0, 0x66C
    jal func_00217530
    addiu a2, a2, -0x130
    beqz v0, L003AE6C8
    nop
    addiu s1, s1, 0x1
L003AE5E4:
    sll v0, s1, 2
    addu v0, v0, sp
    lw a1, 0x50(v0)
    bnel a1, zero, L003AE5A8
    lbu v0, -0x630C(gp)
    b L003AE68C
    addiu a0, s0, 0x66C
L003AE600:
    lui a1, 0x76
    addiu a0, sp, 0x30
    addiu a1, a1, 0x1750
    addiu v1, zero, 0x5
L003AE610:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L003AE610
    nop
    b L003AE674
    daddu s1, zero, zero
    lbu v0, -0x630C(gp)
L003AE638:
    beqz v0, L003AE658
    nop
    jal func_002173B0
    addiu a0, s0, 0x66C
    bnel v0, zero, L003AE674
    addiu s1, s1, 0x1
    b L003AE6C8
    nop
L003AE658:
    lui a2, 0x7F
    addiu a0, s0, 0x66C
    jal func_00217530
    addiu a2, a2, -0x130
    beqz v0, L003AE6C8
    nop
    addiu s1, s1, 0x1
L003AE674:
    sll v0, s1, 2
    addu v0, v0, sp
    lw a1, 0x30(v0)
    bnel a1, zero, L003AE638
    lbu v0, -0x630C(gp)
    addiu a0, s0, 0x66C
L003AE68C:
    jal func_00217920
    addiu a1, sp, 0x70
    lui a3, 0x7F
    addiu a1, s0, 0x66C
    addiu a0, sp, 0xA0
    addiu a2, sp, 0x70
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
L003AE6C8:
    ld ra, 0x20(sp)
L003AE6CC:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on
/* CsdDisp_UpdateGameOver was func_003AE3A0 (address 0x003AE3A0); evidence: analysis/naming/names.csv */
