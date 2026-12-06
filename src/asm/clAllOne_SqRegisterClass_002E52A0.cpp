/* ASM FALLBACK: no C attempt: ldl/ldr unaligned by-value struct loads */
#include "common.h"
extern "C" void sq_pushstring(void);
extern "C" void func_00116E70(void);
extern "C" void func_00117E60(void);
extern "C" void func_00119B60(void);
extern "C" void func_00119B70(void);
extern "C" void sq_newslot(void);
extern "C" void sq_pushobject(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void CreateFunction(void);
extern "C" void clAllOne_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void clAllOne_SqRegisterClass(void) {
    addiu sp, sp, -0x120
    lui v0, 0x7D
    sd ra, 0x10(sp)
    addiu v0, v0, 0x150
    sq s0, 0x0(sp)
    addiu a0, sp, 0x28
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x20
    sw v0, 0x24(sp)
    jal SquirrelObject_Construct
    sw v1, 0x20(sp)
    lw a1, 0x20(sp)
    addiu a0, sp, 0x110
    lw a2, 0x24(sp)
    daddu a3, zero, zero
    jal clAllOne_SqRegisterClassType
    sw zero, 0x34(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x110
    addiu a0, sp, 0x110
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x2C(sp)
    ldl a1, 0x33(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x2E
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x100
    addiu a1, a1, 0x5E80
    addiu a2, a2, 0x30
    jal CreateFunction
    addiu a3, a3, 0x40
    addiu a0, sp, 0x100
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xDD0(v1)
    lwc1 $f0, -0xDC8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xF0(sp)
    sw v1, 0xA8(sp)
    swc1 $f0, 0xF8(sp)
    sw v0, 0xAC(sp)
    ld a1, 0xA8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x48
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xF0(sp)
    lwc1 $f0, 0xF8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x78(sp)
    jal func_00116E70
    swc1 $f0, 0x80(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x78
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x5C20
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
    ld a0, -0xDC0(v1)
    lwc1 $f0, -0xDB8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xE0(sp)
    sw v1, 0xA0(sp)
    swc1 $f0, 0xE8(sp)
    sw v0, 0xA4(sp)
    ld a1, 0xA0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x160
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xE0(sp)
    lwc1 $f0, 0xE8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x68(sp)
    jal func_00116E70
    swc1 $f0, 0x70(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x68
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x5AC0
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
    ld a0, -0xDB0(v1)
    lwc1 $f0, -0xDA8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD0(sp)
    sw v1, 0x98(sp)
    swc1 $f0, 0xD8(sp)
    sw v0, 0x9C(sp)
    ld a1, 0x98(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x58
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD0(sp)
    lwc1 $f0, 0xD8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x58(sp)
    jal func_00116E70
    swc1 $f0, 0x60(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x58
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x5960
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
    ld a0, -0xDA0(v1)
    lwc1 $f0, -0xD98(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC0(sp)
    sw v1, 0x90(sp)
    swc1 $f0, 0xC8(sp)
    sw v0, 0x94(sp)
    ld a1, 0x90(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x168
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC0(sp)
    lwc1 $f0, 0xC8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x48(sp)
    jal func_00116E70
    swc1 $f0, 0x50(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x48
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x5800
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
    ld a0, -0xD90(v1)
    lwc1 $f0, -0xD88(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB0(sp)
    sw v1, 0x88(sp)
    swc1 $f0, 0xB8(sp)
    sw v0, 0x8C(sp)
    ld a1, 0x88(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x68
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB0(sp)
    lwc1 $f0, 0xB8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x38(sp)
    jal func_00116E70
    swc1 $f0, 0x40(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x38
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2E
    daddu a0, s0, zero
    addiu a1, a1, 0x56A0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0x28
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on
/* clAllOne_SqRegisterClass was func_002E52A0 (address 0x002E52A0); evidence: analysis/naming/names.csv */
