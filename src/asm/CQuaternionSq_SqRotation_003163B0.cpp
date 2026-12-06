/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void func_00119AD0(void);
extern "C" void sq_throwerror(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void sq_getinstanceup_Wrapper(void);
extern "C" void sq_getinstanceup_Wrapper2(void);
extern "C" void func_00223900(void);
extern "C" void func_0030A700(void);
extern "C" void sq_getinstanceup_Wrapper17(void);
extern "C" void sq_getinstanceup_Wrapper18(void);
extern "C" void func_00312990(void);
extern "C" void func_003129E0(void);
extern "C" void func_00312A20(void);
extern "C" void func_00312A80(void);
extern "C" void sq_pushobject_Wrapper(void);
extern "C" void func_003160A0(void);
extern "C" void func_00316240(void);
#pragma schedule off
extern "C" asm void CQuaternionSq_SqRotation(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    jal func_00119AD0
    sq s0, 0x0(sp)
    addiu a1, zero, 0x2
    bnel v0, a1, L00316468
    addiu v1, zero, 0x3
    jal sq_getinstanceup_Wrapper18
    daddu a0, s3, zero
    beql v0, zero, L00316400
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper17
    addiu a1, zero, 0x2
    daddu s0, v0, zero
    daddiu v0, zero, 0x1
L00316400:
    beqz v0, L003166D8
    nop
    daddu a1, s0, zero
    jal func_003129E0
    addiu a0, sp, 0xF8
    jal func_00316240
    addiu a0, sp, 0xF8
    daddu a2, v0, zero
    addiu a0, sp, 0xA8
    daddu a1, s3, zero
    jal func_003160A0
    addiu a3, sp, 0xF8
    daddu a1, s3, zero
    jal func_00223900
    addiu a0, sp, 0xA0
    daddu a0, v0, zero
    jal sq_pushobject_Wrapper
    addiu a1, sp, 0xA8
    daddu s0, v0, zero
    addiu a0, sp, 0xA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_000D6BF0
    lw a0, 0xF8(sp)
    b L003166E8
    daddu v0, s0, zero
L00316468:
    bnel v0, v1, L003165DC
    addiu v1, zero, 0x4
    jal sq_getinstanceup_Wrapper
    daddu a0, s3, zero
    beql v0, zero, L00316494
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper2
    addiu a1, zero, 0x2
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L00316494:
    beql v0, zero, L0031651C
    daddu a0, s3, zero
    addiu a0, sp, 0xFC
    daddu a1, s3, zero
    jal func_0030A700
    addiu a2, zero, 0x3
    beqz v0, L00316518
    nop
    lwc1 $f12, 0xFC(sp)
    daddu a1, s1, zero
    jal func_00312990
    addiu a0, sp, 0xF4
    jal func_00316240
    addiu a0, sp, 0xF4
    daddu a2, v0, zero
    addiu a0, sp, 0x90
    daddu a1, s3, zero
    jal func_003160A0
    addiu a3, sp, 0xF4
    daddu a1, s3, zero
    jal func_00223900
    addiu a0, sp, 0x88
    daddu a0, v0, zero
    jal sq_pushobject_Wrapper
    addiu a1, sp, 0x90
    daddu s0, v0, zero
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_000D6BF0
    lw a0, 0xF4(sp)
    b L003166E8
    daddu v0, s0, zero
L00316518:
    daddu a0, s3, zero
L0031651C:
    jal sq_getinstanceup_Wrapper
    addiu a1, zero, 0x2
    beql v0, zero, L00316540
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper2
    addiu a1, zero, 0x2
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L00316540:
    beqz v0, L003166D8
    nop
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper
    addiu a1, zero, 0x3
    beql v0, zero, L00316570
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper2
    addiu a1, zero, 0x3
    daddu s0, v0, zero
    daddiu v0, zero, 0x1
L00316570:
    beqz v0, L003166D8
    nop
    daddu a1, s1, zero
    daddu a2, s0, zero
    jal func_00312A20
    addiu a0, sp, 0xF0
    jal func_00316240
    addiu a0, sp, 0xF0
    daddu a2, v0, zero
    addiu a0, sp, 0x78
    daddu a1, s3, zero
    jal func_003160A0
    addiu a3, sp, 0xF0
    daddu a1, s3, zero
    jal func_00223900
    addiu a0, sp, 0x70
    daddu a0, v0, zero
    jal sq_pushobject_Wrapper
    addiu a1, sp, 0x78
    daddu s0, v0, zero
    addiu a0, sp, 0x78
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_000D6BF0
    lw a0, 0xF0(sp)
    b L003166E8
    daddu v0, s0, zero
L003165DC:
    bne v0, v1, L003166D8
    nop
    jal sq_getinstanceup_Wrapper
    daddu a0, s3, zero
    beql v0, zero, L00316608
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper2
    addiu a1, zero, 0x2
    daddu s2, v0, zero
    daddiu v0, zero, 0x1
L00316608:
    beqz v0, L003166D8
    nop
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper
    addiu a1, zero, 0x3
    beql v0, zero, L00316638
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper2
    addiu a1, zero, 0x3
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L00316638:
    beqz v0, L003166D8
    nop
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper
    addiu a1, zero, 0x4
    beql v0, zero, L00316668
    daddu v0, zero, zero
    daddu a0, s3, zero
    jal sq_getinstanceup_Wrapper2
    addiu a1, zero, 0x4
    daddu s0, v0, zero
    daddiu v0, zero, 0x1
L00316668:
    beqz v0, L003166D8
    nop
    daddu a1, s2, zero
    daddu a2, s1, zero
    daddu a3, s0, zero
    jal func_00312A80
    addiu a0, sp, 0xEC
    jal func_00316240
    addiu a0, sp, 0xEC
    daddu a2, v0, zero
    addiu a0, sp, 0x60
    daddu a1, s3, zero
    jal func_003160A0
    addiu a3, sp, 0xEC
    daddu a1, s3, zero
    jal func_00223900
    addiu a0, sp, 0x58
    daddu a0, v0, zero
    jal sq_pushobject_Wrapper
    addiu a1, sp, 0x60
    daddu s0, v0, zero
    addiu a0, sp, 0x60
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_000D6BF0
    lw a0, 0xEC(sp)
    b L003166E8
    daddu v0, s0, zero
L003166D8:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal sq_throwerror
    addiu a1, a1, 0x3290
L003166E8:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on
/* CQuaternionSq_SqRotation was func_003163B0 (address 0x003163B0); evidence: analysis/naming/names.csv */
