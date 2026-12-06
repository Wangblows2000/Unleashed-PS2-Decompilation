/* ASM FALLBACK: no C attempt: unaligned ldl/ldr by-value struct copy */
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
extern "C" void ModeSwitch_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void ModeSwitch_SqRegisterClass(void) {
    addiu sp, sp, -0xE0
    lui v0, 0x7F
    sd ra, 0x10(sp)
    addiu v0, v0, 0x2858
    sq s0, 0x0(sp)
    addiu a0, sp, 0x28
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x20
    sw v0, 0x24(sp)
    jal SquirrelObject_Construct
    sw v1, 0x20(sp)
    lw a1, 0x20(sp)
    addiu a0, sp, 0xD0
    lw a2, 0x24(sp)
    daddu a3, zero, zero
    jal ModeSwitch_SqRegisterClassType
    sw zero, 0x34(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xD0
    addiu a0, sp, 0xD0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x2C(sp)
    ldl a1, 0x33(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x3D
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC0
    addiu a1, a1, -0x7680
    addiu a2, a2, 0x2868
    jal CreateFunction
    addiu a3, a3, 0x2878
    addiu a0, sp, 0xC0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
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
    addiu a1, a1, 0x2880
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x3C
    daddu a0, s0, zero
    addiu v0, v0, 0x7FF0
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0xDC(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xDC
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x3D
    daddu a0, s0, zero
    addiu a1, a1, -0x77F0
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
    ld a0, 0x1D30(v1)
    lwc1 $f0, 0x1D38(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB0(sp)
    sw v1, 0x80(sp)
    swc1 $f0, 0xB8(sp)
    sw v0, 0x84(sp)
    ld a1, 0x80(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x2890
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB0(sp)
    lwc1 $f0, 0xB8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x60(sp)
    jal func_00116E70
    swc1 $f0, 0x68(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x60
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3D
    daddu a0, s0, zero
    addiu a1, a1, -0x7950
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
    ld a0, 0x1D40(v1)
    lwc1 $f0, 0x1D48(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA0(sp)
    sw v1, 0x78(sp)
    swc1 $f0, 0xA8(sp)
    sw v0, 0x7C(sp)
    ld a1, 0x78(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x28A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA0(sp)
    lwc1 $f0, 0xA8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x50(sp)
    jal func_00116E70
    swc1 $f0, 0x58(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x50
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3D
    daddu a0, s0, zero
    addiu a1, a1, -0x7950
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
    ld a0, 0x1D50(v1)
    lwc1 $f0, 0x1D58(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x90(sp)
    sw v1, 0x70(sp)
    swc1 $f0, 0x98(sp)
    sw v0, 0x74(sp)
    ld a1, 0x70(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x28C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x90(sp)
    lwc1 $f0, 0x98(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x40(sp)
    jal func_00116E70
    swc1 $f0, 0x48(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x40
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3D
    daddu a0, s0, zero
    addiu a1, a1, -0x7950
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
    addiu sp, sp, 0xE0
}
#pragma schedule on
/* ModeSwitch_SqRegisterClass was func_003C8370 (address 0x003C8370); evidence: analysis/naming/names.csv */
