/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void sq_pushstring(void);
extern "C" void func_00116E70(void);
extern "C" void func_00117E60(void);
extern "C" void func_00119B70(void);
extern "C" void sq_newslot(void);
extern "C" void sq_pushobject(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void CPadInfo_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void CPadInfo_SqRegisterClass(void) {
    addiu sp, sp, -0x160
    lui v0, 0x7D
    sd ra, 0x10(sp)
    addiu v0, v0, 0x3618
    sq s0, 0x0(sp)
    addiu a0, sp, 0x28
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x20
    sw v0, 0x24(sp)
    jal SquirrelObject_Construct
    sw v1, 0x20(sp)
    lw a1, 0x20(sp)
    addiu a0, sp, 0x150
    lw a2, 0x24(sp)
    daddu a3, zero, zero
    jal CPadInfo_SqRegisterClassType
    sw zero, 0x34(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x150
    addiu a0, sp, 0x150
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x6C8(v1)
    lwc1 $f0, -0x6C0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x140(sp)
    sw v1, 0xD8(sp)
    swc1 $f0, 0x148(sp)
    sw v0, 0xDC(sp)
    ld a1, 0xD8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3628
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x140(sp)
    lwc1 $f0, 0x148(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x98(sp)
    jal func_00116E70
    swc1 $f0, 0xA0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x98
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x3B90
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
    ld a0, -0x6B8(v1)
    lwc1 $f0, -0x6B0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x130(sp)
    sw v1, 0xD0(sp)
    swc1 $f0, 0x138(sp)
    sw v0, 0xD4(sp)
    ld a1, 0xD0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3630
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x130(sp)
    lwc1 $f0, 0x138(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x88(sp)
    jal func_00116E70
    swc1 $f0, 0x90(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x88
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x3CF0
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
    ld a0, -0x6A8(v1)
    lwc1 $f0, -0x6A0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x120(sp)
    sw v1, 0xC8(sp)
    swc1 $f0, 0x128(sp)
    sw v0, 0xCC(sp)
    ld a1, 0xC8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3640
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x120(sp)
    lwc1 $f0, 0x128(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x78(sp)
    jal func_00116E70
    swc1 $f0, 0x80(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x78
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x3CF0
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
    ld a0, -0x698(v1)
    lwc1 $f0, -0x690(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x110(sp)
    sw v1, 0xC0(sp)
    swc1 $f0, 0x118(sp)
    sw v0, 0xC4(sp)
    ld a1, 0xC0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3650
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x110(sp)
    lwc1 $f0, 0x118(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x68(sp)
    jal func_00116E70
    swc1 $f0, 0x70(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x68
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x3E50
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
    ld a0, -0x688(v1)
    lwc1 $f0, -0x680(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x100(sp)
    sw v1, 0xB8(sp)
    swc1 $f0, 0x108(sp)
    sw v0, 0xBC(sp)
    ld a1, 0xB8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3660
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x100(sp)
    lwc1 $f0, 0x108(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x58(sp)
    jal func_00116E70
    swc1 $f0, 0x60(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x58
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x3CF0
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
    ld a0, -0x678(v1)
    lwc1 $f0, -0x670(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xF0(sp)
    sw v1, 0xB0(sp)
    swc1 $f0, 0xF8(sp)
    sw v0, 0xB4(sp)
    ld a1, 0xB0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3670
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xF0(sp)
    lwc1 $f0, 0xF8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x48(sp)
    jal func_00116E70
    swc1 $f0, 0x50(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x48
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x3CF0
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
    ld a0, -0x668(v1)
    lwc1 $f0, -0x660(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xE0(sp)
    sw v1, 0xA8(sp)
    swc1 $f0, 0xE8(sp)
    sw v0, 0xAC(sp)
    ld a1, 0xA8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3680
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xE0(sp)
    lwc1 $f0, 0xE8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x38(sp)
    jal func_00116E70
    swc1 $f0, 0x40(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x38
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x3CF0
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
    addiu sp, sp, 0x160
}
#pragma schedule on
/* CPadInfo_SqRegisterClass was func_0031BCB0 (address 0x0031BCB0); evidence: analysis/naming/names.csv */
