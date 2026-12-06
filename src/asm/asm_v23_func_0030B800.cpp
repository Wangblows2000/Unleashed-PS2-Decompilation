/* ASM FALLBACK: no C attempt: contains ldl/ldr unaligned 8-byte stack copies */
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
extern "C" void CMatrix_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void CMatrix_SqRegisterClass(void) {
    addiu sp, sp, -0x600
    lui v0, 0x7D
    sd ra, 0x20(sp)
    addiu v0, v0, 0x2CA0
    sq s1, 0x10(sp)
    addiu a0, sp, 0x178
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x170
    sw v0, 0x174(sp)
    jal SquirrelObject_Construct
    sw v1, 0x170(sp)
    lw a1, 0x170(sp)
    addiu a0, sp, 0x5E8
    lw a2, 0x174(sp)
    daddu a3, zero, zero
    jal CMatrix_SqRegisterClassType
    sw zero, 0x184(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x5E8
    addiu a0, sp, 0x5E8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    lw s0, 0x170(sp)
    sw v1, 0x420(sp)
    sw v0, 0x424(sp)
    ld a1, 0x420(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2CA8
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, -0x5050
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x5FC(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x5FC
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x1FF0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    lw s0, 0x170(sp)
    sw v1, 0x418(sp)
    sw v0, 0x41C(sp)
    ld a1, 0x418(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2CB8
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, -0x5040
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x5F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x5F8
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x1FF0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    ldr a1, 0x17C(sp)
    ldl a1, 0x183(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x31
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x5D8
    addiu a1, a1, -0x1E80
    addiu a2, a2, 0x2CC0
    jal CreateFunction
    addiu a3, a3, 0x2CD0
    addiu a0, sp, 0x5D8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xB58(v1)
    lwc1 $f0, -0xB50(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x5C8(sp)
    sw v1, 0x410(sp)
    swc1 $f0, 0x5D0(sp)
    sw v0, 0x414(sp)
    ld a1, 0x410(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2CD8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5C8(sp)
    lwc1 $f0, 0x5D0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x330(sp)
    jal func_00116E70
    swc1 $f0, 0x338(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x330
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2150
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
    ld a0, -0xB48(v1)
    lwc1 $f0, -0xB40(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x5B8(sp)
    sw v1, 0x408(sp)
    swc1 $f0, 0x5C0(sp)
    sw v0, 0x40C(sp)
    ld a1, 0x408(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2CE0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5B8(sp)
    lwc1 $f0, 0x5C0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x320(sp)
    jal func_00116E70
    swc1 $f0, 0x328(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x320
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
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
    ld a0, -0xB38(v1)
    lwc1 $f0, -0xB30(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x5A8(sp)
    sw v1, 0x400(sp)
    swc1 $f0, 0x5B0(sp)
    sw v0, 0x404(sp)
    ld a1, 0x400(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2CE8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5A8(sp)
    lwc1 $f0, 0x5B0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x310(sp)
    jal func_00116E70
    swc1 $f0, 0x318(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x310
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2410
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x2CF0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0030BBA8
    addiu s1, sp, 0x130
    b L0030BBC4
    daddu s1, zero, zero
L0030BBA8:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2FB0
    jal func_00681140
    addiu a3, a3, 0x2CF0
L0030BBC4:
    beql s1, zero, L0030BBE4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0030BBE4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xB28(v1)
    lwc1 $f0, -0xB20(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x598(sp)
    sw v1, 0x3F8(sp)
    swc1 $f0, 0x5A0(sp)
    sw v0, 0x3FC(sp)
    ld a1, 0x3F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2CF8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x598(sp)
    lwc1 $f0, 0x5A0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x300(sp)
    jal func_00116E70
    swc1 $f0, 0x308(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x300
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2410
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x2D00(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0030BCA0
    addiu s1, sp, 0xF0
    b L0030BCBC
    daddu s1, zero, zero
L0030BCA0:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2FB0
    jal func_00681140
    addiu a3, a3, 0x2D00
L0030BCBC:
    beql s1, zero, L0030BCDC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0030BCDC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xB18(v1)
    lwc1 $f0, -0xB10(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x588(sp)
    sw v1, 0x3F0(sp)
    swc1 $f0, 0x590(sp)
    sw v0, 0x3F4(sp)
    ld a1, 0x3F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D08
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x588(sp)
    lwc1 $f0, 0x590(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2F0(sp)
    jal func_00116E70
    swc1 $f0, 0x2F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2F0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2570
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
    ld a0, -0xB08(v1)
    lwc1 $f0, -0xB00(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x578(sp)
    sw v1, 0x3E8(sp)
    swc1 $f0, 0x580(sp)
    sw v0, 0x3EC(sp)
    ld a1, 0x3E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D10
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x578(sp)
    lwc1 $f0, 0x580(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2E0(sp)
    jal func_00116E70
    swc1 $f0, 0x2E8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2E0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x26D0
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
    ld a0, -0xAF8(v1)
    lwc1 $f0, -0xAF0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x568(sp)
    sw v1, 0x3E0(sp)
    swc1 $f0, 0x570(sp)
    sw v0, 0x3E4(sp)
    ld a1, 0x3E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D18
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x568(sp)
    lwc1 $f0, 0x570(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2D0(sp)
    jal func_00116E70
    swc1 $f0, 0x2D8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2D0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x26D0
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
    ld a0, -0xAE8(v1)
    lwc1 $f0, -0xAE0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x558(sp)
    sw v1, 0x3D8(sp)
    swc1 $f0, 0x560(sp)
    sw v0, 0x3DC(sp)
    ld a1, 0x3D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D20
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x558(sp)
    lwc1 $f0, 0x560(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2C0(sp)
    jal func_00116E70
    swc1 $f0, 0x2C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2410
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x2CD0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0030BF84
    addiu s1, sp, 0xB0
    b L0030BFA0
    daddu s1, zero, zero
L0030BF84:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2FB0
    jal func_00681140
    addiu a3, a3, 0x2CD0
L0030BFA0:
    beql s1, zero, L0030BFC0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0030BFC0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xAD8(v1)
    lwc1 $f0, -0xAD0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x548(sp)
    sw v1, 0x3D0(sp)
    swc1 $f0, 0x550(sp)
    sw v0, 0x3D4(sp)
    ld a1, 0x3D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D28
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x548(sp)
    lwc1 $f0, 0x550(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2B0(sp)
    jal func_00116E70
    swc1 $f0, 0x2B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2830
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
    ld a0, -0xAC8(v1)
    lwc1 $f0, -0xAC0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x538(sp)
    sw v1, 0x3C8(sp)
    swc1 $f0, 0x540(sp)
    sw v0, 0x3CC(sp)
    ld a1, 0x3C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D38
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x538(sp)
    lwc1 $f0, 0x540(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2A0(sp)
    jal func_00116E70
    swc1 $f0, 0x2A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2990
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
    ld a0, -0xAB8(v1)
    lwc1 $f0, -0xAB0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x528(sp)
    sw v1, 0x3C0(sp)
    swc1 $f0, 0x530(sp)
    sw v0, 0x3C4(sp)
    ld a1, 0x3C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D40
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x528(sp)
    lwc1 $f0, 0x530(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x290(sp)
    jal func_00116E70
    swc1 $f0, 0x298(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x290
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2990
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
    ld a0, -0xAA8(v1)
    lwc1 $f0, -0xAA0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x518(sp)
    sw v1, 0x3B8(sp)
    swc1 $f0, 0x520(sp)
    sw v0, 0x3BC(sp)
    ld a1, 0x3B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D50
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x518(sp)
    lwc1 $f0, 0x520(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x280(sp)
    jal func_00116E70
    swc1 $f0, 0x288(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x280
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2AF0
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
    ld a0, -0xA98(v1)
    lwc1 $f0, -0xA90(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x508(sp)
    sw v1, 0x3B0(sp)
    swc1 $f0, 0x510(sp)
    sw v0, 0x3B4(sp)
    ld a1, 0x3B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D60
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x508(sp)
    lwc1 $f0, 0x510(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x270(sp)
    jal func_00116E70
    swc1 $f0, 0x278(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x270
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2C50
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
    ld a0, -0xA88(v1)
    lwc1 $f0, -0xA80(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x4F8(sp)
    sw v1, 0x3A8(sp)
    swc1 $f0, 0x500(sp)
    sw v0, 0x3AC(sp)
    ld a1, 0x3A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D68
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4F8(sp)
    lwc1 $f0, 0x500(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x260(sp)
    jal func_00116E70
    swc1 $f0, 0x268(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x260
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2DB0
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
    ld a0, -0xA78(v1)
    lwc1 $f0, -0xA70(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x4E8(sp)
    sw v1, 0x3A0(sp)
    swc1 $f0, 0x4F0(sp)
    sw v0, 0x3A4(sp)
    ld a1, 0x3A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D70
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4E8(sp)
    lwc1 $f0, 0x4F0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x250(sp)
    jal func_00116E70
    swc1 $f0, 0x258(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x250
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2990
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
    ld a0, -0xA68(v1)
    lwc1 $f0, -0xA60(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x4D8(sp)
    sw v1, 0x398(sp)
    swc1 $f0, 0x4E0(sp)
    sw v0, 0x39C(sp)
    ld a1, 0x398(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D80
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4D8(sp)
    lwc1 $f0, 0x4E0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x240(sp)
    jal func_00116E70
    swc1 $f0, 0x248(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x240
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2F10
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
    ld a0, -0xA58(v1)
    lwc1 $f0, -0xA50(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x4C8(sp)
    sw v1, 0x390(sp)
    swc1 $f0, 0x4D0(sp)
    sw v0, 0x394(sp)
    ld a1, 0x390(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D88
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4C8(sp)
    lwc1 $f0, 0x4D0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x230(sp)
    jal func_00116E70
    swc1 $f0, 0x238(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x230
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x3070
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
    ld a0, -0xA48(v1)
    lwc1 $f0, -0xA40(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x4B8(sp)
    sw v1, 0x388(sp)
    swc1 $f0, 0x4C0(sp)
    sw v0, 0x38C(sp)
    ld a1, 0x388(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D90
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4B8(sp)
    lwc1 $f0, 0x4C0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x220(sp)
    jal func_00116E70
    swc1 $f0, 0x228(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x220
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x3070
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
    ld a0, -0xA38(v1)
    lwc1 $f0, -0xA30(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x4A8(sp)
    sw v1, 0x380(sp)
    swc1 $f0, 0x4B0(sp)
    sw v0, 0x384(sp)
    ld a1, 0x380(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2D98
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4A8(sp)
    lwc1 $f0, 0x4B0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x210(sp)
    jal func_00116E70
    swc1 $f0, 0x218(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x210
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x3070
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
    ld a0, -0xA28(v1)
    lwc1 $f0, -0xA20(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x498(sp)
    sw v1, 0x378(sp)
    swc1 $f0, 0x4A0(sp)
    sw v0, 0x37C(sp)
    ld a1, 0x378(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2DA0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x498(sp)
    lwc1 $f0, 0x4A0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x200(sp)
    jal func_00116E70
    swc1 $f0, 0x208(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x200
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2410
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x2CD0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0030C788
    addiu s1, sp, 0x70
    b L0030C7A4
    daddu s1, zero, zero
L0030C788:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2FB0
    jal func_00681140
    addiu a3, a3, 0x2CD0
L0030C7A4:
    beql s1, zero, L0030C7C4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0030C7C4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xA18(v1)
    lwc1 $f0, -0xA10(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x488(sp)
    sw v1, 0x370(sp)
    swc1 $f0, 0x490(sp)
    sw v0, 0x374(sp)
    ld a1, 0x370(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2DA8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x488(sp)
    lwc1 $f0, 0x490(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1F0(sp)
    jal func_00116E70
    swc1 $f0, 0x1F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1F0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2DB0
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
    ld a0, -0xA08(v1)
    lwc1 $f0, -0xA00(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x478(sp)
    sw v1, 0x368(sp)
    swc1 $f0, 0x480(sp)
    sw v0, 0x36C(sp)
    ld a1, 0x368(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2DA0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x478(sp)
    lwc1 $f0, 0x480(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1E0(sp)
    jal func_00116E70
    swc1 $f0, 0x1E8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1E0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2410
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x2CD0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0030C924
    addiu s1, sp, 0x30
    b L0030C940
    daddu s1, zero, zero
L0030C924:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2FB0
    jal func_00681140
    addiu a3, a3, 0x2CD0
L0030C940:
    beql s1, zero, L0030C960
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0030C960:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x9F8(v1)
    lwc1 $f0, -0x9F0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x468(sp)
    sw v1, 0x360(sp)
    swc1 $f0, 0x470(sp)
    sw v0, 0x364(sp)
    ld a1, 0x360(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2DB8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x468(sp)
    lwc1 $f0, 0x470(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1D0(sp)
    jal func_00116E70
    swc1 $f0, 0x1D8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1D0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2DB0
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
    ld a0, -0x9E8(v1)
    lwc1 $f0, -0x9E0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x458(sp)
    sw v1, 0x358(sp)
    swc1 $f0, 0x460(sp)
    sw v0, 0x35C(sp)
    ld a1, 0x358(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2DC8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x458(sp)
    lwc1 $f0, 0x460(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1C0(sp)
    jal func_00116E70
    swc1 $f0, 0x1C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x2C50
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
    ld a0, -0x9D8(v1)
    lwc1 $f0, -0x9D0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x448(sp)
    sw v1, 0x350(sp)
    swc1 $f0, 0x450(sp)
    sw v0, 0x354(sp)
    ld a1, 0x350(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2DE0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x448(sp)
    lwc1 $f0, 0x450(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1B0(sp)
    jal func_00116E70
    swc1 $f0, 0x1B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x31D0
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
    ld a0, -0x9C8(v1)
    lwc1 $f0, -0x9C0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x438(sp)
    sw v1, 0x348(sp)
    swc1 $f0, 0x440(sp)
    sw v0, 0x34C(sp)
    ld a1, 0x348(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2E00
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x438(sp)
    lwc1 $f0, 0x440(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1A0(sp)
    jal func_00116E70
    swc1 $f0, 0x1A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x31D0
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
    ld a0, -0x9B8(v1)
    lwc1 $f0, -0x9B0(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x428(sp)
    sw v1, 0x340(sp)
    swc1 $f0, 0x430(sp)
    sw v0, 0x344(sp)
    ld a1, 0x340(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2E10
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x428(sp)
    lwc1 $f0, 0x430(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x190(sp)
    jal func_00116E70
    swc1 $f0, 0x198(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x190
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, -0x3330
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0x178
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x600
}
#pragma schedule on
/* CMatrix_SqRegisterClass was func_0030B800 (address 0x0030B800); evidence: analysis/naming/names.csv */
