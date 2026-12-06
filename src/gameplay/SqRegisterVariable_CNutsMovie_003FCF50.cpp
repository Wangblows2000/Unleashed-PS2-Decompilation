/* ASM FALLBACK: 6 C attempts; stack slot layout of the type temp not reproduced */
#include "common.h"
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_CopyConstruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void func_001F4940(void);
extern "C" void func_001F4A20(void);
extern "C" void func_001F4B40(void);
extern "C" void func_001F4BE0(void);
extern "C" void SqObject_RawSetStringObject(void);
extern "C" void func_001F4E40(void);
extern "C" void func_001F4F10(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5B10(void);
extern "C" void func_001F5C00(void);
extern "C" void CreateFunction_InObject(void);
#pragma schedule off
extern "C" asm void SqRegisterVariable_CNutsMovie(void) {
    addiu sp, sp, -0x210
    addiu v1, zero, 0x5F
    sd ra, 0x60(sp)
    addiu v0, zero, 0x76
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a3, zero
    sq s1, 0x10(sp)
    addiu s2, sp, 0x71
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    sb zero, 0x70(sp)
    daddu s0, a1, zero
    sb zero, 0x71(sp)
    daddu a0, zero, zero
    sb v1, 0x71(sp)
    sw zero, 0x208(sp)
    b L003FCFAC
    sb v0, 0x72(sp)
L003FCFA4:
    sb v1, 0x2(v0)
    addiu a0, a0, 0x1
L003FCFAC:
    addu v0, a2, a0
    lb v1, 0x0(v0)
    sltu v0, zero, v1
    xori v0, v0, 0x1
    bnel v0, zero, L003FCFD4
    addu v0, a0, s2
    slti v0, a0, 0xFF
    bnel v0, zero, L003FCFA4
    addu v0, s2, a0
    addu v0, a0, s2
L003FCFD4:
    daddu a1, s2, zero
    daddu a0, s1, zero
    sb zero, 0x2(v0)
    addiu a2, sp, 0x208
    jal func_001F4F10
    daddu a3, zero, zero
    bnel v0, zero, L003FD020
    dsll32 s2, s3, 16
    daddu a0, s1, zero
    daddu a1, s2, zero
    addiu a2, zero, 0x18
    jal func_001F4E40
    daddu a3, zero, zero
    daddu a1, s2, zero
    daddu a0, s1, zero
    addiu a2, sp, 0x208
    jal func_001F4F10
    daddu a3, zero, zero
    dsll32 s2, s3, 16
L003FD020:
    addiu v0, zero, 0x7
    lw s3, 0x208(sp)
    lui s5, 0x7F
    lui s4, 0x40
    sw v0, 0x184(sp)
    dsra32 s2, s2, 16
    addiu s5, s5, 0x5E88
    jal func_001F5C00
    addiu s4, s4, -0x3B70
    lui a2, 0x7C
    daddu a1, v0, zero
    addiu a0, sp, 0x1B8
    jal func_001F5340
    addiu a2, a2, 0x77A0
    jal func_001F4B40
    addiu a0, sp, 0x1B8
    beql v0, zero, L003FD0C0
    dsll32 a2, s5, 0
    jal func_001F5B10
    addiu a0, sp, 0x198
    addiu a0, sp, 0x1B8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x198
    addiu a0, sp, 0x198
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_001F5C00
    nop
    daddu a1, v0, zero
    jal SquirrelObject_CopyConstruct
    addiu a0, sp, 0x1A8
    lui a1, 0x7C
    addiu a0, sp, 0x1A8
    addiu a1, a1, 0x7790
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0x1B8
    addiu a0, sp, 0x1A8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    dsll32 a2, s5, 0
L003FD0C0:
    addiu a0, sp, 0x1B8
    daddu a1, s4, zero
    jal func_001F4BE0
    dsra32 a2, a2, 0
    addiu a0, sp, 0x1B8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a2, 0x184(sp)
    dsll32 v0, s5, 0
    sw s0, 0x0(s3)
    addiu v1, zero, 0x840
    dsra32 v0, v0, 0
    addiu a0, sp, 0x1F8
    sw a2, 0x4(s3)
    daddu a1, s1, zero
    sw zero, 0x8(s3)
    sw s4, 0xC(s3)
    sh v1, 0x10(s3)
    sh s2, 0x12(s3)
    jal func_001F4A20
    sw v0, 0x14(s3)
    lui a1, 0x7C
    addiu a0, sp, 0x1F8
    jal func_001F5230
    addiu a1, a1, 0x7788
    bnel v0, zero, L003FD1BC
    addiu a0, sp, 0x1F8
    jal func_001F5B10
    addiu a0, sp, 0x1E8
    addiu a0, sp, 0x1F8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x1E8
    addiu a0, sp, 0x1E8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x1F
    lui a3, 0x7C
    lui t0, 0x7C
    addiu a0, sp, 0x1D8
    addiu a1, sp, 0x1F8
    addiu a2, a2, 0x3F50
    addiu a3, a3, 0x7780
    jal CreateFunction_InObject
    addiu t0, t0, 0x7778
    addiu a0, sp, 0x1D8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x1F
    lui a3, 0x7C
    lui t0, 0x7C
    addiu a0, sp, 0x1C8
    addiu a1, sp, 0x1F8
    addiu a2, a2, 0x3FD0
    addiu a3, a3, 0x7770
    jal CreateFunction_InObject
    addiu t0, t0, 0x7768
    addiu a0, sp, 0x1C8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a0, s1, zero
    jal func_001F4940
    addiu a1, sp, 0x1F8
    addiu a0, sp, 0x1F8
L003FD1BC:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x210
}
/* SqRegisterVariable_CNutsMovie was func_003FCF50 (address 0x003FCF50); evidence: analysis/naming/names.csv */
