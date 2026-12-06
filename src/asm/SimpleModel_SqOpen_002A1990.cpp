/* ASM FALLBACK: C attempts reached 153/195 words; 0x30 bytes of unexplained stack frame did not reproduce */
#include "common.h"
extern "C" void func_00116D20(void);
extern "C" void func_00119AD0(void);
extern "C" void sq_throwerror(void);
extern "C" void func_00224C90(void);
extern "C" void func_0029E830(void);
extern "C" void sq_getinstanceup_Wrapper6(void);
extern "C" void func_002E1F60(void);
extern "C" void func_002E20B0(void);
#pragma schedule off
extern "C" asm void SimpleModel_SqOpen(void) {
    addiu sp, sp, -0x90
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu a0, s3, zero
    jal func_00119AD0
    sq s0, 0x0(sp)
    addiu a1, zero, 0x2
    bnel v0, a1, L002A1A74
    addiu v1, zero, 0x3
    jal sq_getinstanceup_Wrapper6
    daddu a0, s3, zero
    beql v0, zero, L002A19EC
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal func_00224C90
    addiu a1, zero, 0x2
    daddu s2, v0, zero
    daddiu v0, zero, 0x1
L002A19EC:
    beqz v0, L002A1C6C
    nop
    lw s0, 0x110(s4)
    daddu a1, s2, zero
    addiu a0, s0, 0xC
    jal func_002E1F60
    sb zero, 0x6(s0)
    addiu a0, s0, 0x10
    jal func_002E1F60
    daddu a1, s2, zero
    daddu a1, s2, zero
    jal func_002E1F60
    addiu a0, s0, 0x14
    addiu a0, s0, 0xC
    jal func_002E20B0
    sh zero, 0x4(s0)
    bnel v0, zero, L002A1A58
    daddu a0, s0, zero
    jal func_002E20B0
    addiu a0, s0, 0x10
    bnez v0, L002A1A54
    nop
    jal func_002E20B0
    addiu a0, s0, 0x14
    beql v0, zero, L002A1A64
    daddu a0, s3, zero
L002A1A54:
    daddu a0, s0, zero
L002A1A58:
    jal func_0029E830
    nop
    daddu a0, s3, zero
L002A1A64:
    jal func_00116D20
    addiu a1, zero, 0x1
    b L002A1C7C
    addiu v0, zero, 0x1
L002A1A74:
    bnel v0, v1, L002A1B58
    addiu v1, zero, 0x4
    jal sq_getinstanceup_Wrapper6
    daddu a0, s3, zero
    beql v0, zero, L002A1AA0
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal func_00224C90
    addiu a1, zero, 0x2
    daddu s2, v0, zero
    daddiu v0, zero, 0x1
L002A1AA0:
    beqz v0, L002A1C6C
    nop
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper6
    addiu a1, zero, 0x3
    beql v0, zero, L002A1AD0
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal func_00224C90
    addiu a1, zero, 0x3
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L002A1AD0:
    beqz v0, L002A1C6C
    nop
    lw s0, 0x110(s4)
    daddu a1, s2, zero
    addiu a0, s0, 0xC
    jal func_002E1F60
    sb zero, 0x6(s0)
    daddu a1, s1, zero
    jal func_002E1F60
    addiu a0, s0, 0x10
    daddu a1, s2, zero
    jal func_002E1F60
    addiu a0, s0, 0x14
    addiu a0, s0, 0xC
    jal func_002E20B0
    sh zero, 0x4(s0)
    bnel v0, zero, L002A1B3C
    daddu a0, s0, zero
    jal func_002E20B0
    addiu a0, s0, 0x10
    bnez v0, L002A1B38
    nop
    jal func_002E20B0
    addiu a0, s0, 0x14
    beql v0, zero, L002A1B48
    daddu a0, s3, zero
L002A1B38:
    daddu a0, s0, zero
L002A1B3C:
    jal func_0029E830
    nop
    daddu a0, s3, zero
L002A1B48:
    jal func_00116D20
    addiu a1, zero, 0x1
    b L002A1C7C
    addiu v0, zero, 0x1
L002A1B58:
    bne v0, v1, L002A1C6C
    nop
    jal sq_getinstanceup_Wrapper6
    daddu a0, s3, zero
    beql v0, zero, L002A1B84
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal func_00224C90
    addiu a1, zero, 0x2
    daddu s2, v0, zero
    daddiu v0, zero, 0x1
L002A1B84:
    beqz v0, L002A1C6C
    nop
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper6
    addiu a1, zero, 0x3
    beql v0, zero, L002A1BB4
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal func_00224C90
    addiu a1, zero, 0x3
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L002A1BB4:
    beqz v0, L002A1C6C
    nop
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper6
    addiu a1, zero, 0x4
    beql v0, zero, L002A1BE4
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal func_00224C90
    addiu a1, zero, 0x4
    daddu s0, v0, zero
    daddiu v0, zero, 0x1
L002A1BE4:
    beqz v0, L002A1C6C
    nop
    lw s4, 0x110(s4)
    daddu a1, s2, zero
    addiu a0, s4, 0xC
    jal func_002E1F60
    sb zero, 0x6(s4)
    daddu a1, s1, zero
    jal func_002E1F60
    addiu a0, s4, 0x10
    daddu a1, s0, zero
    jal func_002E1F60
    addiu a0, s4, 0x14
    addiu a0, s4, 0xC
    jal func_002E20B0
    sh zero, 0x4(s4)
    bnel v0, zero, L002A1C50
    daddu a0, s4, zero
    jal func_002E20B0
    addiu a0, s4, 0x10
    bnez v0, L002A1C4C
    nop
    jal func_002E20B0
    addiu a0, s4, 0x14
    beql v0, zero, L002A1C5C
    daddu a0, s3, zero
L002A1C4C:
    daddu a0, s4, zero
L002A1C50:
    jal func_0029E830
    nop
    daddu a0, s3, zero
L002A1C5C:
    jal func_00116D20
    addiu a1, zero, 0x1
    b L002A1C7C
    addiu v0, zero, 0x1
L002A1C6C:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal sq_throwerror
    addiu a1, a1, -0x3430
L002A1C7C:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on
/* SimpleModel_SqOpen was func_002A1990 (address 0x002A1990); evidence: analysis/naming/names.csv */
