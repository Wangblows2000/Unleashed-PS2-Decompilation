/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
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
extern "C" void clNPCScreenEffect_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void clNPCScreenEffect_SqRegisterClass(void) {
    addiu sp, sp, -0x1A0
    lui v0, 0x80
    sd ra, 0x20(sp)
    addiu v0, v0, -0x7120
    sq s1, 0x10(sp)
    addiu a0, sp, 0xF8
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0xF0
    sw v0, 0xF4(sp)
    jal SquirrelObject_Construct
    sw v1, 0xF0(sp)
    lw a1, 0xF0(sp)
    addiu a0, sp, 0x190
    lw a2, 0xF4(sp)
    daddu a3, zero, zero
    jal clNPCScreenEffect_SqRegisterClassType
    sw zero, 0x104(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x190
    addiu a0, sp, 0x190
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0xFC(sp)
    ldl a1, 0x103(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x43
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x180
    addiu a1, a1, -0x3330
    addiu a2, a2, -0x70C8
    jal CreateFunction
    addiu a3, a3, -0x70B8
    addiu a0, sp, 0x180
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x4880(v1)
    lwc1 $f0, 0x4888(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x170(sp)
    sw v1, 0x148(sp)
    swc1 $f0, 0x178(sp)
    sw v0, 0x14C(sp)
    ld a1, 0x148(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x80
    daddu a0, s0, zero
    addiu a1, a1, -0x70B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x170(sp)
    lwc1 $f0, 0x178(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x128(sp)
    jal func_00116E70
    swc1 $f0, 0x130(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x128
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x43
    daddu a0, s0, zero
    addiu a1, a1, -0x3590
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x80
    lb v1, -0x70B8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0042C810
    addiu s1, sp, 0xB0
    b L0042C82C
    daddu s1, zero, zero
L0042C810:
    lui a2, 0x80
    lui a3, 0x80
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x7028
    jal func_00681140
    addiu a3, a3, -0x70B8
L0042C82C:
    beql s1, zero, L0042C84C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0042C84C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x4890(v1)
    lwc1 $f0, 0x4898(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x160(sp)
    sw v1, 0x140(sp)
    swc1 $f0, 0x168(sp)
    sw v0, 0x144(sp)
    ld a1, 0x140(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x80
    daddu a0, s0, zero
    addiu a1, a1, -0x70A8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x160(sp)
    lwc1 $f0, 0x168(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x118(sp)
    jal func_00116E70
    swc1 $f0, 0x120(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x118
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x43
    daddu a0, s0, zero
    addiu a1, a1, -0x3590
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x80
    lb v1, -0x70B8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0042C908
    addiu s1, sp, 0x70
    b L0042C924
    daddu s1, zero, zero
L0042C908:
    lui a2, 0x80
    lui a3, 0x80
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x7028
    jal func_00681140
    addiu a3, a3, -0x70B8
L0042C924:
    beql s1, zero, L0042C944
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0042C944:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x48A0(v1)
    lwc1 $f0, 0x48A8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x150(sp)
    sw v1, 0x138(sp)
    swc1 $f0, 0x158(sp)
    sw v0, 0x13C(sp)
    ld a1, 0x138(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x80
    daddu a0, s0, zero
    addiu a1, a1, -0x70A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x150(sp)
    lwc1 $f0, 0x158(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x108(sp)
    jal func_00116E70
    swc1 $f0, 0x110(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x108
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x43
    daddu a0, s0, zero
    addiu a1, a1, -0x3590
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x80
    lb v1, -0x70B8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0042CA00
    addiu s1, sp, 0x30
    b L0042CA1C
    daddu s1, zero, zero
L0042CA00:
    lui a2, 0x80
    lui a3, 0x80
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x7028
    jal func_00681140
    addiu a3, a3, -0x70B8
L0042CA1C:
    beql s1, zero, L0042CA3C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0042CA3C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0xF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1A0
}
#pragma schedule on
/* clNPCScreenEffect_SqRegisterClass was func_0042C6C0 (address 0x0042C6C0); evidence: analysis/naming/names.csv */
