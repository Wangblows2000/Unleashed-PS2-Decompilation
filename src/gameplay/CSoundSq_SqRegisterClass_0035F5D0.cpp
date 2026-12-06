/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void sq_pushstring(void);
extern "C" void func_00116E70(void);
extern "C" void func_00117E60(void);
extern "C" void sq_setparamscheck(void);
extern "C" void func_00119B60(void);
extern "C" void func_00119B70(void);
extern "C" void sq_newslot(void);
extern "C" void sq_pushobject(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void CreateFunction(void);
extern "C" void CSoundSq_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
extern "C" asm void CSoundSq_SqRegisterClass(void) {
    addiu sp, sp, -0x140
    lui v0, 0x7F
    sd ra, 0x20(sp)
    addiu v0, v0, -0x5418
    sq s1, 0x10(sp)
    addiu a0, sp, 0xB8
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0xB0
    sw v0, 0xB4(sp)
    jal SquirrelObject_Construct
    sw v1, 0xB0(sp)
    lw a1, 0xB0(sp)
    addiu a0, sp, 0x130
    lw a2, 0xB4(sp)
    daddu a3, zero, zero
    jal CSoundSq_SqRegisterClassType
    sw zero, 0xC4(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x130
    addiu a0, sp, 0x130
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0xBC(sp)
    ldl a1, 0xC3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x36
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x120
    addiu a1, a1, -0x510
    addiu a2, a2, -0x5408
    jal CreateFunction
    addiu a3, a3, -0x53F8
    addiu a0, sp, 0x120
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x480(v1)
    lwc1 $f0, 0x488(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x110(sp)
    sw v1, 0xF8(sp)
    swc1 $f0, 0x118(sp)
    sw v0, 0xFC(sp)
    ld a1, 0xF8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x53F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x110(sp)
    lwc1 $f0, 0x118(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xE0(sp)
    jal func_00116E70
    swc1 $f0, 0xE8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x770
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x53F8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L_0035F720
    addiu s1, sp, 0x70
    b L_0035F73C
    daddu s1, zero, zero
L_0035F720:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x5348
    jal func_00681140
    addiu a3, a3, -0x53F8
L_0035F73C:
    beql s1, zero, L_0035F75C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L_0035F75C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x490(v1)
    lwc1 $f0, 0x498(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x100(sp)
    sw v1, 0xF0(sp)
    swc1 $f0, 0x108(sp)
    sw v0, 0xF4(sp)
    ld a1, 0xF0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x53E8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x100(sp)
    lwc1 $f0, 0x108(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xD0(sp)
    jal func_00116E70
    swc1 $f0, 0xD8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x770
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x53F8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L_0035F818
    addiu s1, sp, 0x30
    b L_0035F834
    daddu s1, zero, zero
L_0035F818:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x5348
    jal func_00681140
    addiu a3, a3, -0x53F8
L_0035F834:
    beql s1, zero, L_0035F854
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L_0035F854:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0xB8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x140
}
/* CSoundSq_SqRegisterClass was func_0035F5D0 (address 0x0035F5D0); evidence: analysis/naming/names.csv */
