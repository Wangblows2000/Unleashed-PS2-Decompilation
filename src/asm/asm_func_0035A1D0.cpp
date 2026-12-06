/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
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
extern "C" void HeapManager_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void HeapManager_SqRegisterClass(void) {
    addiu sp, sp, -0xF0
    lui v0, 0x7F
    sd ra, 0x10(sp)
    addiu v0, v0, -0x6488
    sq s0, 0x0(sp)
    addiu a0, sp, 0x28
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x20
    sw v0, 0x24(sp)
    jal SquirrelObject_Construct
    sw v1, 0x20(sp)
    lw a1, 0x20(sp)
    addiu a0, sp, 0xB0
    lw a2, 0x24(sp)
    daddu a3, zero, zero
    jal HeapManager_SqRegisterClassType
    sw zero, 0x34(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xB0
    addiu a0, sp, 0xB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x98(sp)
    sw v0, 0x9C(sp)
    ld a1, 0x98(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6478
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x60F0
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xEC(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xEC
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x53E0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x90(sp)
    sw v0, 0x94(sp)
    ld a1, 0x90(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6468
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x60E0
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xE8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE8
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x5450
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x88(sp)
    sw v0, 0x8C(sp)
    ld a1, 0x88(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6450
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x60D0
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xE4(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE4
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x5450
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x80(sp)
    sw v0, 0x84(sp)
    ld a1, 0x80(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6440
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x60C0
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xE0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE0
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x5450
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x78(sp)
    sw v0, 0x7C(sp)
    ld a1, 0x78(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6420
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x60B0
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xDC(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xDC
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x53E0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x70(sp)
    sw v0, 0x74(sp)
    ld a1, 0x70(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6400
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x60A0
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xD8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD8
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x54C0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x68(sp)
    sw v0, 0x6C(sp)
    ld a1, 0x68(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x63E0
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x6090
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xD4(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD4
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x5530
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x60(sp)
    sw v0, 0x64(sp)
    ld a1, 0x60(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x63C8
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x6080
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xD0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD0
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x53E0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x58(sp)
    sw v0, 0x5C(sp)
    ld a1, 0x58(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x63B8
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x6070
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xCC(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xCC
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x53E0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x50(sp)
    sw v0, 0x54(sp)
    ld a1, 0x50(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x63A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x6060
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xC8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xC8
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x53E0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x48(sp)
    sw v0, 0x4C(sp)
    ld a1, 0x48(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6390
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x6040
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xC4(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xC4
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x55A0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x40(sp)
    sw v0, 0x44(sp)
    ld a1, 0x40(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6380
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x6030
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xC0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xC0
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x5610
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    ldr a1, 0x2C(sp)
    ldl a1, 0x33(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x36
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xA0
    addiu a1, a1, -0x5270
    addiu a2, a2, -0x6378
    jal CreateFunction
    addiu a3, a3, -0x6370
    addiu a0, sp, 0xA0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    lw s0, 0x20(sp)
    sw v1, 0x38(sp)
    sw v0, 0x3C(sp)
    ld a1, 0x38(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6368
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x36
    daddu a0, s0, zero
    addiu v0, v0, -0x6020
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xBC(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xBC
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x36
    daddu a0, s0, zero
    addiu a1, a1, -0x5680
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
    addiu sp, sp, 0xF0
}
#pragma schedule on
/* HeapManager_SqRegisterClass was func_0035A1D0 (address 0x0035A1D0); evidence: analysis/naming/names.csv */
