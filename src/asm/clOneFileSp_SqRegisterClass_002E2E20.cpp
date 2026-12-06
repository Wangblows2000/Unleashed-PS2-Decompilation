/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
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
extern "C" void clOneFileSp_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void clOneFileSp_SqRegisterClass(void) {
    addiu sp, sp, -0x2D0
    lui v0, 0x7D
    sd ra, 0x20(sp)
    addiu v0, v0, 0x20
    sq s1, 0x10(sp)
    addiu a0, sp, 0x138
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x130
    sw v0, 0x134(sp)
    jal SquirrelObject_Construct
    sw v1, 0x130(sp)
    lw a1, 0x130(sp)
    addiu a0, sp, 0x2C0
    lw a2, 0x134(sp)
    daddu a3, zero, zero
    jal clOneFileSp_SqRegisterClassType
    sw zero, 0x144(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x2C0
    addiu a0, sp, 0x2C0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x13C(sp)
    ldl a1, 0x143(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x2E
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x2B0
    addiu a1, a1, 0x3DE0
    addiu a2, a2, 0x30
    jal CreateFunction
    addiu a3, a3, 0x40
    addiu a0, sp, 0x2B0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xE60(v1)
    lwc1 $f0, -0xE58(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x2A0(sp)
    sw v1, 0x218(sp)
    swc1 $f0, 0x2A8(sp)
    sw v0, 0x21C(sp)
    ld a1, 0x218(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x48
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2A0(sp)
    lwc1 $f0, 0x2A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1C8(sp)
    jal func_00116E70
    swc1 $f0, 0x1D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x3B80
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x40(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002E2F70
    addiu s1, sp, 0xF0
    b L002E2F8C
    daddu s1, zero, zero
L002E2F70:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2E0
    jal func_00681140
    addiu a3, a3, 0x40
L002E2F8C:
    beql s1, zero, L002E2FAC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002E2FAC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xE50(v1)
    lwc1 $f0, -0xE48(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x290(sp)
    sw v1, 0x210(sp)
    swc1 $f0, 0x298(sp)
    sw v0, 0x214(sp)
    ld a1, 0x210(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x50
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x290(sp)
    lwc1 $f0, 0x298(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1B8(sp)
    jal func_00116E70
    swc1 $f0, 0x1C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x3A20
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xE40(v1)
    lwc1 $f0, -0xE38(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x280(sp)
    sw v1, 0x208(sp)
    swc1 $f0, 0x288(sp)
    sw v0, 0x20C(sp)
    ld a1, 0x208(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x58
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x280(sp)
    lwc1 $f0, 0x288(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1A8(sp)
    jal func_00116E70
    swc1 $f0, 0x1B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x38C0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xE30(v1)
    lwc1 $f0, -0xE28(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x270(sp)
    sw v1, 0x200(sp)
    swc1 $f0, 0x278(sp)
    sw v0, 0x204(sp)
    ld a1, 0x200(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x60
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x270(sp)
    lwc1 $f0, 0x278(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x198(sp)
    jal func_00116E70
    swc1 $f0, 0x1A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x198
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x3760
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xE20(v1)
    lwc1 $f0, -0xE18(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x260(sp)
    sw v1, 0x1F8(sp)
    swc1 $f0, 0x268(sp)
    sw v0, 0x1FC(sp)
    ld a1, 0x1F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x68
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x260(sp)
    lwc1 $f0, 0x268(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x188(sp)
    jal func_00116E70
    swc1 $f0, 0x190(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x188
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x3B80
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x40(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002E3254
    addiu s1, sp, 0xB0
    b L002E3270
    daddu s1, zero, zero
L002E3254:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2E0
    jal func_00681140
    addiu a3, a3, 0x40
L002E3270:
    beql s1, zero, L002E3290
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002E3290:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xE10(v1)
    lwc1 $f0, -0xE08(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x250(sp)
    sw v1, 0x1F0(sp)
    swc1 $f0, 0x258(sp)
    sw v0, 0x1F4(sp)
    ld a1, 0x1F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x70
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x250(sp)
    lwc1 $f0, 0x258(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x178(sp)
    jal func_00116E70
    swc1 $f0, 0x180(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x178
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x3600
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xE00(v1)
    lwc1 $f0, -0xDF8(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x240(sp)
    sw v1, 0x1E8(sp)
    swc1 $f0, 0x248(sp)
    sw v0, 0x1EC(sp)
    ld a1, 0x1E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x80
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x240(sp)
    lwc1 $f0, 0x248(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x168(sp)
    jal func_00116E70
    swc1 $f0, 0x170(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x168
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x3600
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xDF0(v1)
    lwc1 $f0, -0xDE8(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x230(sp)
    sw v1, 0x1E0(sp)
    swc1 $f0, 0x238(sp)
    sw v0, 0x1E4(sp)
    ld a1, 0x1E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x90
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x230(sp)
    lwc1 $f0, 0x238(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x158(sp)
    jal func_00116E70
    swc1 $f0, 0x160(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x158
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x3B80
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x40(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002E3494
    addiu s1, sp, 0x70
    b L002E34B0
    daddu s1, zero, zero
L002E3494:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2E0
    jal func_00681140
    addiu a3, a3, 0x40
L002E34B0:
    beql s1, zero, L002E34D0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002E34D0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xDE0(v1)
    lwc1 $f0, -0xDD8(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x220(sp)
    sw v1, 0x1D8(sp)
    swc1 $f0, 0x228(sp)
    sw v0, 0x1DC(sp)
    ld a1, 0x1D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0xA0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x220(sp)
    lwc1 $f0, 0x228(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x148(sp)
    jal func_00116E70
    swc1 $f0, 0x150(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x148
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x3B80
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x40(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002E358C
    addiu s1, sp, 0x30
    b L002E35A8
    daddu s1, zero, zero
L002E358C:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2E0
    jal func_00681140
    addiu a3, a3, 0x40
L002E35A8:
    beql s1, zero, L002E35C8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002E35C8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0x138
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x2D0
}
#pragma schedule on
/* clOneFileSp_SqRegisterClass was func_002E2E20 (address 0x002E2E20); evidence: analysis/naming/names.csv */
