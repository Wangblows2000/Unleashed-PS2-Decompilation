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
extern "C" void func_0023FA00(void);
extern "C" void CScenarioManager_SqRegisterClassType(void);
extern "C" void func_00377100(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void CScenarioManager_SqRegisterClass(void) {
    addiu sp, sp, -0xDD0
    lui v0, 0x7F
    sd ra, 0x10(sp)
    addiu v0, v0, -0x4060
    sq s0, 0x0(sp)
    addiu a0, sp, 0x28
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x20
    sw v0, 0x24(sp)
    jal SquirrelObject_Construct
    sw v1, 0x20(sp)
    lw a1, 0x20(sp)
    addiu a0, sp, 0xDC0
    lw a2, 0x24(sp)
    daddu a3, zero, zero
    jal CScenarioManager_SqRegisterClassType
    sw zero, 0x34(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xDC0
    addiu a0, sp, 0xDC0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x2C(sp)
    ldl a1, 0x33(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x37
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xDB0
    addiu a1, a1, 0x6DA0
    addiu a2, a2, -0x4048
    jal CreateFunction
    addiu a3, a3, -0x4038
    addiu a0, sp, 0xDB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0xA90(v1)
    lwc1 $f0, 0xA98(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xDA0(sp)
    sw v1, 0x848(sp)
    swc1 $f0, 0xDA8(sp)
    sw v0, 0x84C(sp)
    ld a1, 0x848(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x4030
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xDA0(sp)
    lwc1 $f0, 0xDA8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x590(sp)
    jal func_00116E70
    swc1 $f0, 0x598(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x590
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xAA0(v1)
    lwc1 $f0, 0xAA8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD90(sp)
    sw v1, 0x840(sp)
    swc1 $f0, 0xD98(sp)
    sw v0, 0x844(sp)
    ld a1, 0x840(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x4020
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD90(sp)
    lwc1 $f0, 0xD98(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x580(sp)
    jal func_00116E70
    swc1 $f0, 0x588(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x580
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xAB0(v1)
    lwc1 $f0, 0xAB8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD80(sp)
    sw v1, 0x838(sp)
    swc1 $f0, 0xD88(sp)
    sw v0, 0x83C(sp)
    ld a1, 0x838(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x4010
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD80(sp)
    lwc1 $f0, 0xD88(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x570(sp)
    jal func_00116E70
    swc1 $f0, 0x578(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x570
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xAC0(v1)
    lwc1 $f0, 0xAC8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD70(sp)
    sw v1, 0x830(sp)
    swc1 $f0, 0xD78(sp)
    sw v0, 0x834(sp)
    ld a1, 0x830(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x4000
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD70(sp)
    lwc1 $f0, 0xD78(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x560(sp)
    jal func_00116E70
    swc1 $f0, 0x568(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x560
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xAD0(v1)
    lwc1 $f0, 0xAD8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD60(sp)
    sw v1, 0x828(sp)
    swc1 $f0, 0xD68(sp)
    sw v0, 0x82C(sp)
    ld a1, 0x828(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3FF0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD60(sp)
    lwc1 $f0, 0xD68(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x550(sp)
    jal func_00116E70
    swc1 $f0, 0x558(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x550
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xAE0(v1)
    lwc1 $f0, 0xAE8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD50(sp)
    sw v1, 0x820(sp)
    swc1 $f0, 0xD58(sp)
    sw v0, 0x824(sp)
    ld a1, 0x820(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3FE0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD50(sp)
    lwc1 $f0, 0xD58(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x540(sp)
    jal func_00116E70
    swc1 $f0, 0x548(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x540
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xAF0(v1)
    lwc1 $f0, 0xAF8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD40(sp)
    sw v1, 0x818(sp)
    swc1 $f0, 0xD48(sp)
    sw v0, 0x81C(sp)
    ld a1, 0x818(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3FD0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD40(sp)
    lwc1 $f0, 0xD48(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x530(sp)
    jal func_00116E70
    swc1 $f0, 0x538(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x530
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xB00(v1)
    lwc1 $f0, 0xB08(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD30(sp)
    sw v1, 0x810(sp)
    swc1 $f0, 0xD38(sp)
    sw v0, 0x814(sp)
    ld a1, 0x810(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3FC0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD30(sp)
    lwc1 $f0, 0xD38(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x520(sp)
    jal func_00116E70
    swc1 $f0, 0x528(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x520
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xB10(v1)
    lwc1 $f0, 0xB18(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD20(sp)
    sw v1, 0x808(sp)
    swc1 $f0, 0xD28(sp)
    sw v0, 0x80C(sp)
    ld a1, 0x808(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3FB0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD20(sp)
    lwc1 $f0, 0xD28(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x510(sp)
    jal func_00116E70
    swc1 $f0, 0x518(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x510
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xB20(v1)
    lwc1 $f0, 0xB28(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD10(sp)
    sw v1, 0x800(sp)
    swc1 $f0, 0xD18(sp)
    sw v0, 0x804(sp)
    ld a1, 0x800(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3FA0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD10(sp)
    lwc1 $f0, 0xD18(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x500(sp)
    jal func_00116E70
    swc1 $f0, 0x508(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x500
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xB30(v1)
    lwc1 $f0, 0xB38(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xD00(sp)
    sw v1, 0x7F8(sp)
    swc1 $f0, 0xD08(sp)
    sw v0, 0x7FC(sp)
    ld a1, 0x7F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3F80
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xD00(sp)
    lwc1 $f0, 0xD08(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4F0(sp)
    jal func_00116E70
    swc1 $f0, 0x4F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4F0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xB40(v1)
    lwc1 $f0, 0xB48(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xCF0(sp)
    sw v1, 0x7F0(sp)
    swc1 $f0, 0xCF8(sp)
    sw v0, 0x7F4(sp)
    ld a1, 0x7F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3F60
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xCF0(sp)
    lwc1 $f0, 0xCF8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4E0(sp)
    jal func_00116E70
    swc1 $f0, 0x4E8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4E0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xB50(v1)
    lwc1 $f0, 0xB58(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xCE0(sp)
    sw v1, 0x7E8(sp)
    swc1 $f0, 0xCE8(sp)
    sw v0, 0x7EC(sp)
    ld a1, 0x7E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3F50
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xCE0(sp)
    lwc1 $f0, 0xCE8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4D0(sp)
    jal func_00116E70
    swc1 $f0, 0x4D8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4D0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xB60(v1)
    lwc1 $f0, 0xB68(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xCD0(sp)
    sw v1, 0x7E0(sp)
    swc1 $f0, 0xCD8(sp)
    sw v0, 0x7E4(sp)
    ld a1, 0x7E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3F40
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xCD0(sp)
    lwc1 $f0, 0xCD8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4C0(sp)
    jal func_00116E70
    swc1 $f0, 0x4C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xB70(v1)
    lwc1 $f0, 0xB78(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xCC0(sp)
    sw v1, 0x7D8(sp)
    swc1 $f0, 0xCC8(sp)
    sw v0, 0x7DC(sp)
    ld a1, 0x7D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3F20
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xCC0(sp)
    lwc1 $f0, 0xCC8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4B0(sp)
    jal func_00116E70
    swc1 $f0, 0x4B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xB80(v1)
    lwc1 $f0, 0xB88(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xCB0(sp)
    sw v1, 0x7D0(sp)
    swc1 $f0, 0xCB8(sp)
    sw v0, 0x7D4(sp)
    ld a1, 0x7D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3F08
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xCB0(sp)
    lwc1 $f0, 0xCB8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4A0(sp)
    jal func_00116E70
    swc1 $f0, 0x4A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xB90(v1)
    lwc1 $f0, 0xB98(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xCA0(sp)
    sw v1, 0x7C8(sp)
    swc1 $f0, 0xCA8(sp)
    sw v0, 0x7CC(sp)
    ld a1, 0x7C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3EF8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xCA0(sp)
    lwc1 $f0, 0xCA8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x490(sp)
    jal func_00116E70
    swc1 $f0, 0x498(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x490
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xBA0(v1)
    lwc1 $f0, 0xBA8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC90(sp)
    sw v1, 0x7C0(sp)
    swc1 $f0, 0xC98(sp)
    sw v0, 0x7C4(sp)
    ld a1, 0x7C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3EE0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC90(sp)
    lwc1 $f0, 0xC98(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x480(sp)
    jal func_00116E70
    swc1 $f0, 0x488(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x480
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xBB0(v1)
    lwc1 $f0, 0xBB8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC80(sp)
    sw v1, 0x7B8(sp)
    swc1 $f0, 0xC88(sp)
    sw v0, 0x7BC(sp)
    ld a1, 0x7B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3EC0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC80(sp)
    lwc1 $f0, 0xC88(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x470(sp)
    jal func_00116E70
    swc1 $f0, 0x478(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x470
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xBC0(v1)
    lwc1 $f0, 0xBC8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC70(sp)
    sw v1, 0x7B0(sp)
    swc1 $f0, 0xC78(sp)
    sw v0, 0x7B4(sp)
    ld a1, 0x7B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3EA0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC70(sp)
    lwc1 $f0, 0xC78(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x460(sp)
    jal func_00116E70
    swc1 $f0, 0x468(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x460
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xBD0(v1)
    lwc1 $f0, 0xBD8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC60(sp)
    sw v1, 0x7A8(sp)
    swc1 $f0, 0xC68(sp)
    sw v0, 0x7AC(sp)
    ld a1, 0x7A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3E88
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC60(sp)
    lwc1 $f0, 0xC68(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x450(sp)
    jal func_00116E70
    swc1 $f0, 0x458(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x450
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xBE0(v1)
    lwc1 $f0, 0xBE8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC50(sp)
    sw v1, 0x7A0(sp)
    swc1 $f0, 0xC58(sp)
    sw v0, 0x7A4(sp)
    ld a1, 0x7A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3E78
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC50(sp)
    lwc1 $f0, 0xC58(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x440(sp)
    jal func_00116E70
    swc1 $f0, 0x448(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x440
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xBF0(v1)
    lwc1 $f0, 0xBF8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC40(sp)
    sw v1, 0x798(sp)
    swc1 $f0, 0xC48(sp)
    sw v0, 0x79C(sp)
    ld a1, 0x798(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3E60
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC40(sp)
    lwc1 $f0, 0xC48(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x430(sp)
    jal func_00116E70
    swc1 $f0, 0x438(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x430
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xC00(v1)
    lwc1 $f0, 0xC08(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC30(sp)
    sw v1, 0x790(sp)
    swc1 $f0, 0xC38(sp)
    sw v0, 0x794(sp)
    ld a1, 0x790(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3E40
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC30(sp)
    lwc1 $f0, 0xC38(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x420(sp)
    jal func_00116E70
    swc1 $f0, 0x428(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x420
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xC10(v1)
    lwc1 $f0, 0xC18(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC20(sp)
    sw v1, 0x788(sp)
    swc1 $f0, 0xC28(sp)
    sw v0, 0x78C(sp)
    ld a1, 0x788(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3E28
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC20(sp)
    lwc1 $f0, 0xC28(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x410(sp)
    jal func_00116E70
    swc1 $f0, 0x418(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x410
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xC20(v1)
    lwc1 $f0, 0xC28(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC10(sp)
    sw v1, 0x780(sp)
    swc1 $f0, 0xC18(sp)
    sw v0, 0x784(sp)
    ld a1, 0x780(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3E10
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC10(sp)
    lwc1 $f0, 0xC18(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x400(sp)
    jal func_00116E70
    swc1 $f0, 0x408(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x400
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xC30(v1)
    lwc1 $f0, 0xC38(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xC00(sp)
    sw v1, 0x778(sp)
    swc1 $f0, 0xC08(sp)
    sw v0, 0x77C(sp)
    ld a1, 0x778(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3DF0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xC00(sp)
    lwc1 $f0, 0xC08(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3F0(sp)
    jal func_00116E70
    swc1 $f0, 0x3F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3F0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xC40(v1)
    lwc1 $f0, 0xC48(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xBF0(sp)
    sw v1, 0x770(sp)
    swc1 $f0, 0xBF8(sp)
    sw v0, 0x774(sp)
    ld a1, 0x770(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3DD0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xBF0(sp)
    lwc1 $f0, 0xBF8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3E0(sp)
    jal func_00116E70
    swc1 $f0, 0x3E8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3E0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xC50(v1)
    lwc1 $f0, 0xC58(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xBE0(sp)
    sw v1, 0x768(sp)
    swc1 $f0, 0xBE8(sp)
    sw v0, 0x76C(sp)
    ld a1, 0x768(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3DB0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xBE0(sp)
    lwc1 $f0, 0xBE8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3D0(sp)
    jal func_00116E70
    swc1 $f0, 0x3D8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3D0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xC60(v1)
    lwc1 $f0, 0xC68(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xBD0(sp)
    sw v1, 0x760(sp)
    swc1 $f0, 0xBD8(sp)
    sw v0, 0x764(sp)
    ld a1, 0x760(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3D90
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xBD0(sp)
    lwc1 $f0, 0xBD8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3C0(sp)
    jal func_00116E70
    swc1 $f0, 0x3C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xC70(v1)
    lwc1 $f0, 0xC78(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xBC0(sp)
    sw v1, 0x758(sp)
    swc1 $f0, 0xBC8(sp)
    sw v0, 0x75C(sp)
    ld a1, 0x758(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3D78
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xBC0(sp)
    lwc1 $f0, 0xBC8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3B0(sp)
    jal func_00116E70
    swc1 $f0, 0x3B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xC80(v1)
    lwc1 $f0, 0xC88(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xBB0(sp)
    sw v1, 0x750(sp)
    swc1 $f0, 0xBB8(sp)
    sw v0, 0x754(sp)
    ld a1, 0x750(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3D68
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xBB0(sp)
    lwc1 $f0, 0xBB8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3A0(sp)
    jal func_00116E70
    swc1 $f0, 0x3A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xC90(v1)
    lwc1 $f0, 0xC98(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xBA0(sp)
    sw v1, 0x748(sp)
    swc1 $f0, 0xBA8(sp)
    sw v0, 0x74C(sp)
    ld a1, 0x748(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3D58
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xBA0(sp)
    lwc1 $f0, 0xBA8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x390(sp)
    jal func_00116E70
    swc1 $f0, 0x398(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x390
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xCA0(v1)
    lwc1 $f0, 0xCA8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB90(sp)
    sw v1, 0x740(sp)
    swc1 $f0, 0xB98(sp)
    sw v0, 0x744(sp)
    ld a1, 0x740(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3D48
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB90(sp)
    lwc1 $f0, 0xB98(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x380(sp)
    jal func_00116E70
    swc1 $f0, 0x388(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x380
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6880
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui a0, 0x88
    lui a1, 0x7F
    addiu a0, a0, 0x6BA0
    addiu a1, a1, -0x3D30
    jal func_00377100
    daddu a2, zero, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0xCB0(v1)
    lwc1 $f0, 0xCB8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB80(sp)
    sw v1, 0x738(sp)
    swc1 $f0, 0xB88(sp)
    sw v0, 0x73C(sp)
    ld a1, 0x738(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3D18
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB80(sp)
    lwc1 $f0, 0xB88(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x370(sp)
    jal func_00116E70
    swc1 $f0, 0x378(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x370
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xCC0(v1)
    lwc1 $f0, 0xCC8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB70(sp)
    sw v1, 0x730(sp)
    swc1 $f0, 0xB78(sp)
    sw v0, 0x734(sp)
    ld a1, 0x730(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3D08
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB70(sp)
    lwc1 $f0, 0xB78(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x360(sp)
    jal func_00116E70
    swc1 $f0, 0x368(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x360
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xCD0(v1)
    lwc1 $f0, 0xCD8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB60(sp)
    sw v1, 0x728(sp)
    swc1 $f0, 0xB68(sp)
    sw v0, 0x72C(sp)
    ld a1, 0x728(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3CF8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB60(sp)
    lwc1 $f0, 0xB68(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x350(sp)
    jal func_00116E70
    swc1 $f0, 0x358(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x350
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xCE0(v1)
    lwc1 $f0, 0xCE8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB50(sp)
    sw v1, 0x720(sp)
    swc1 $f0, 0xB58(sp)
    sw v0, 0x724(sp)
    ld a1, 0x720(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3CE8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB50(sp)
    lwc1 $f0, 0xB58(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x340(sp)
    jal func_00116E70
    swc1 $f0, 0x348(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x340
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xCF0(v1)
    lwc1 $f0, 0xCF8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB40(sp)
    sw v1, 0x718(sp)
    swc1 $f0, 0xB48(sp)
    sw v0, 0x71C(sp)
    ld a1, 0x718(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3CD8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB40(sp)
    lwc1 $f0, 0xB48(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x330(sp)
    jal func_00116E70
    swc1 $f0, 0x338(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x330
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD00(v1)
    lwc1 $f0, 0xD08(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB30(sp)
    sw v1, 0x710(sp)
    swc1 $f0, 0xB38(sp)
    sw v0, 0x714(sp)
    ld a1, 0x710(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3CC8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB30(sp)
    lwc1 $f0, 0xB38(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x320(sp)
    jal func_00116E70
    swc1 $f0, 0x328(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x320
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD10(v1)
    lwc1 $f0, 0xD18(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB20(sp)
    sw v1, 0x708(sp)
    swc1 $f0, 0xB28(sp)
    sw v0, 0x70C(sp)
    ld a1, 0x708(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3CB8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB20(sp)
    lwc1 $f0, 0xB28(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x310(sp)
    jal func_00116E70
    swc1 $f0, 0x318(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x310
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD20(v1)
    lwc1 $f0, 0xD28(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB10(sp)
    sw v1, 0x700(sp)
    swc1 $f0, 0xB18(sp)
    sw v0, 0x704(sp)
    ld a1, 0x700(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3CA8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB10(sp)
    lwc1 $f0, 0xB18(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x300(sp)
    jal func_00116E70
    swc1 $f0, 0x308(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x300
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD30(v1)
    lwc1 $f0, 0xD38(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xB00(sp)
    sw v1, 0x6F8(sp)
    swc1 $f0, 0xB08(sp)
    sw v0, 0x6FC(sp)
    ld a1, 0x6F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C98
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xB00(sp)
    lwc1 $f0, 0xB08(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2F0(sp)
    jal func_00116E70
    swc1 $f0, 0x2F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2F0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xD40(v1)
    lwc1 $f0, 0xD48(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xAF0(sp)
    sw v1, 0x6F0(sp)
    swc1 $f0, 0xAF8(sp)
    sw v0, 0x6F4(sp)
    ld a1, 0x6F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C88
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xAF0(sp)
    lwc1 $f0, 0xAF8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2E0(sp)
    jal func_00116E70
    swc1 $f0, 0x2E8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2E0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD50(v1)
    lwc1 $f0, 0xD58(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xAE0(sp)
    sw v1, 0x6E8(sp)
    swc1 $f0, 0xAE8(sp)
    sw v0, 0x6EC(sp)
    ld a1, 0x6E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C78
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xAE0(sp)
    lwc1 $f0, 0xAE8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2D0(sp)
    jal func_00116E70
    swc1 $f0, 0x2D8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2D0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD60(v1)
    lwc1 $f0, 0xD68(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xAD0(sp)
    sw v1, 0x6E0(sp)
    swc1 $f0, 0xAD8(sp)
    sw v0, 0x6E4(sp)
    ld a1, 0x6E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C68
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xAD0(sp)
    lwc1 $f0, 0xAD8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2C0(sp)
    jal func_00116E70
    swc1 $f0, 0x2C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD70(v1)
    lwc1 $f0, 0xD78(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xAC0(sp)
    sw v1, 0x6D8(sp)
    swc1 $f0, 0xAC8(sp)
    sw v0, 0x6DC(sp)
    ld a1, 0x6D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C58
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xAC0(sp)
    lwc1 $f0, 0xAC8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2B0(sp)
    jal func_00116E70
    swc1 $f0, 0x2B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD80(v1)
    lwc1 $f0, 0xD88(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xAB0(sp)
    sw v1, 0x6D0(sp)
    swc1 $f0, 0xAB8(sp)
    sw v0, 0x6D4(sp)
    ld a1, 0x6D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C48
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xAB0(sp)
    lwc1 $f0, 0xAB8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2A0(sp)
    jal func_00116E70
    swc1 $f0, 0x2A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xD90(v1)
    lwc1 $f0, 0xD98(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xAA0(sp)
    sw v1, 0x6C8(sp)
    swc1 $f0, 0xAA8(sp)
    sw v0, 0x6CC(sp)
    ld a1, 0x6C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C38
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xAA0(sp)
    lwc1 $f0, 0xAA8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x290(sp)
    jal func_00116E70
    swc1 $f0, 0x298(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x290
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xDA0(v1)
    lwc1 $f0, 0xDA8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA90(sp)
    sw v1, 0x6C0(sp)
    swc1 $f0, 0xA98(sp)
    sw v0, 0x6C4(sp)
    ld a1, 0x6C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C20
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA90(sp)
    lwc1 $f0, 0xA98(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x280(sp)
    jal func_00116E70
    swc1 $f0, 0x288(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x280
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xDB0(v1)
    lwc1 $f0, 0xDB8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA80(sp)
    sw v1, 0x6B8(sp)
    swc1 $f0, 0xA88(sp)
    sw v0, 0x6BC(sp)
    ld a1, 0x6B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3C08
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA80(sp)
    lwc1 $f0, 0xA88(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x270(sp)
    jal func_00116E70
    swc1 $f0, 0x278(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x270
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xDC0(v1)
    lwc1 $f0, 0xDC8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA70(sp)
    sw v1, 0x6B0(sp)
    swc1 $f0, 0xA78(sp)
    sw v0, 0x6B4(sp)
    ld a1, 0x6B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3BF8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA70(sp)
    lwc1 $f0, 0xA78(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x260(sp)
    jal func_00116E70
    swc1 $f0, 0x268(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x260
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xDD0(v1)
    lwc1 $f0, 0xDD8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA60(sp)
    sw v1, 0x6A8(sp)
    swc1 $f0, 0xA68(sp)
    sw v0, 0x6AC(sp)
    ld a1, 0x6A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3BE8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA60(sp)
    lwc1 $f0, 0xA68(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x250(sp)
    jal func_00116E70
    swc1 $f0, 0x258(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x250
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xDE0(v1)
    lwc1 $f0, 0xDE8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA50(sp)
    sw v1, 0x6A0(sp)
    swc1 $f0, 0xA58(sp)
    sw v0, 0x6A4(sp)
    ld a1, 0x6A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3BD8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA50(sp)
    lwc1 $f0, 0xA58(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x240(sp)
    jal func_00116E70
    swc1 $f0, 0x248(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x240
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xDF0(v1)
    lwc1 $f0, 0xDF8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA40(sp)
    sw v1, 0x698(sp)
    swc1 $f0, 0xA48(sp)
    sw v0, 0x69C(sp)
    ld a1, 0x698(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3BC8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA40(sp)
    lwc1 $f0, 0xA48(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x230(sp)
    jal func_00116E70
    swc1 $f0, 0x238(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x230
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xE00(v1)
    lwc1 $f0, 0xE08(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA30(sp)
    sw v1, 0x690(sp)
    swc1 $f0, 0xA38(sp)
    sw v0, 0x694(sp)
    ld a1, 0x690(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3BB0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA30(sp)
    lwc1 $f0, 0xA38(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x220(sp)
    jal func_00116E70
    swc1 $f0, 0x228(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x220
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xE10(v1)
    lwc1 $f0, 0xE18(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA20(sp)
    sw v1, 0x688(sp)
    swc1 $f0, 0xA28(sp)
    sw v0, 0x68C(sp)
    ld a1, 0x688(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3B90
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA20(sp)
    lwc1 $f0, 0xA28(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x210(sp)
    jal func_00116E70
    swc1 $f0, 0x218(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x210
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xE20(v1)
    lwc1 $f0, 0xE28(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA10(sp)
    sw v1, 0x680(sp)
    swc1 $f0, 0xA18(sp)
    sw v0, 0x684(sp)
    ld a1, 0x680(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3B70
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA10(sp)
    lwc1 $f0, 0xA18(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x200(sp)
    jal func_00116E70
    swc1 $f0, 0x208(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x200
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xE30(v1)
    lwc1 $f0, 0xE38(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0xA00(sp)
    sw v1, 0x678(sp)
    swc1 $f0, 0xA08(sp)
    sw v0, 0x67C(sp)
    ld a1, 0x678(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3B50
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0xA00(sp)
    lwc1 $f0, 0xA08(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1F0(sp)
    jal func_00116E70
    swc1 $f0, 0x1F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1F0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xE40(v1)
    lwc1 $f0, 0xE48(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x9F0(sp)
    sw v1, 0x670(sp)
    swc1 $f0, 0x9F8(sp)
    sw v0, 0x674(sp)
    ld a1, 0x670(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3B38
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x9F0(sp)
    lwc1 $f0, 0x9F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1E0(sp)
    jal func_00116E70
    swc1 $f0, 0x1E8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1E0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xE50(v1)
    lwc1 $f0, 0xE58(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x9E0(sp)
    sw v1, 0x668(sp)
    swc1 $f0, 0x9E8(sp)
    sw v0, 0x66C(sp)
    ld a1, 0x668(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3B20
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x9E0(sp)
    lwc1 $f0, 0x9E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1D0(sp)
    jal func_00116E70
    swc1 $f0, 0x1D8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1D0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xE60(v1)
    lwc1 $f0, 0xE68(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x9D0(sp)
    sw v1, 0x660(sp)
    swc1 $f0, 0x9D8(sp)
    sw v0, 0x664(sp)
    ld a1, 0x660(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3B10
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x9D0(sp)
    lwc1 $f0, 0x9D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1C0(sp)
    jal func_00116E70
    swc1 $f0, 0x1C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xE70(v1)
    lwc1 $f0, 0xE78(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x9C0(sp)
    sw v1, 0x658(sp)
    swc1 $f0, 0x9C8(sp)
    sw v0, 0x65C(sp)
    ld a1, 0x658(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3AF8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x9C0(sp)
    lwc1 $f0, 0x9C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1B0(sp)
    jal func_00116E70
    swc1 $f0, 0x1B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xE80(v1)
    lwc1 $f0, 0xE88(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x9B0(sp)
    sw v1, 0x650(sp)
    swc1 $f0, 0x9B8(sp)
    sw v0, 0x654(sp)
    ld a1, 0x650(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3AE0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x9B0(sp)
    lwc1 $f0, 0x9B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1A0(sp)
    jal func_00116E70
    swc1 $f0, 0x1A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xE90(v1)
    lwc1 $f0, 0xE98(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x9A0(sp)
    sw v1, 0x648(sp)
    swc1 $f0, 0x9A8(sp)
    sw v0, 0x64C(sp)
    ld a1, 0x648(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3AC8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x9A0(sp)
    lwc1 $f0, 0x9A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x190(sp)
    jal func_00116E70
    swc1 $f0, 0x198(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x190
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xEA0(v1)
    lwc1 $f0, 0xEA8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x990(sp)
    sw v1, 0x640(sp)
    swc1 $f0, 0x998(sp)
    sw v0, 0x644(sp)
    ld a1, 0x640(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3AB8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x990(sp)
    lwc1 $f0, 0x998(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x180(sp)
    jal func_00116E70
    swc1 $f0, 0x188(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x180
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xEB0(v1)
    lwc1 $f0, 0xEB8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x980(sp)
    sw v1, 0x638(sp)
    swc1 $f0, 0x988(sp)
    sw v0, 0x63C(sp)
    ld a1, 0x638(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3AA8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x980(sp)
    lwc1 $f0, 0x988(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x170(sp)
    jal func_00116E70
    swc1 $f0, 0x178(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x170
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xEC0(v1)
    lwc1 $f0, 0xEC8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x970(sp)
    sw v1, 0x630(sp)
    swc1 $f0, 0x978(sp)
    sw v0, 0x634(sp)
    ld a1, 0x630(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3A98
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x970(sp)
    lwc1 $f0, 0x978(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x160(sp)
    jal func_00116E70
    swc1 $f0, 0x168(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x160
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xED0(v1)
    lwc1 $f0, 0xED8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x960(sp)
    sw v1, 0x628(sp)
    swc1 $f0, 0x968(sp)
    sw v0, 0x62C(sp)
    ld a1, 0x628(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3A88
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x960(sp)
    lwc1 $f0, 0x968(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x150(sp)
    jal func_00116E70
    swc1 $f0, 0x158(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x150
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xEE0(v1)
    lwc1 $f0, 0xEE8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x950(sp)
    sw v1, 0x620(sp)
    swc1 $f0, 0x958(sp)
    sw v0, 0x624(sp)
    ld a1, 0x620(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3A78
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x950(sp)
    lwc1 $f0, 0x958(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x140(sp)
    jal func_00116E70
    swc1 $f0, 0x148(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x140
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xEF0(v1)
    lwc1 $f0, 0xEF8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x940(sp)
    sw v1, 0x618(sp)
    swc1 $f0, 0x948(sp)
    sw v0, 0x61C(sp)
    ld a1, 0x618(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3A68
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x940(sp)
    lwc1 $f0, 0x948(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x130(sp)
    jal func_00116E70
    swc1 $f0, 0x138(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x130
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6880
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
    ld a0, 0xF00(v1)
    lwc1 $f0, 0xF08(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x930(sp)
    sw v1, 0x610(sp)
    swc1 $f0, 0x938(sp)
    sw v0, 0x614(sp)
    ld a1, 0x610(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3A58
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x930(sp)
    lwc1 $f0, 0x938(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x120(sp)
    jal func_00116E70
    swc1 $f0, 0x128(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x120
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xF10(v1)
    lwc1 $f0, 0xF18(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x920(sp)
    sw v1, 0x608(sp)
    swc1 $f0, 0x928(sp)
    sw v0, 0x60C(sp)
    ld a1, 0x608(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3A40
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x920(sp)
    lwc1 $f0, 0x928(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x110(sp)
    jal func_00116E70
    swc1 $f0, 0x118(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x110
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui a1, 0x7F
    addiu a0, zero, 0x2C
    jal func_0023FA00
    addiu a1, a1, -0x3A20
    lui a1, 0x7F
    addiu a0, zero, 0x12
    jal func_0023FA00
    addiu a1, a1, -0x3A00
    lui a1, 0x7F
    addiu a0, zero, 0x13
    jal func_0023FA00
    addiu a1, a1, -0x39E0
    lui a1, 0x7F
    addiu a0, zero, 0xD
    jal func_0023FA00
    addiu a1, a1, -0x39C0
    lui a1, 0x7F
    addiu a0, zero, 0x10
    jal func_0023FA00
    addiu a1, a1, -0x39A0
    lui a1, 0x7F
    addiu a0, zero, 0x17
    jal func_0023FA00
    addiu a1, a1, -0x3980
    lui a1, 0x7F
    addiu a0, zero, 0x18
    jal func_0023FA00
    addiu a1, a1, -0x3960
    lui a1, 0x7F
    addiu a0, zero, 0x1F
    jal func_0023FA00
    addiu a1, a1, -0x3940
    lui a1, 0x7F
    addiu a0, zero, 0xA
    jal func_0023FA00
    addiu a1, a1, -0x3920
    lui a1, 0x7F
    addiu a0, zero, 0xB
    jal func_0023FA00
    addiu a1, a1, -0x3900
    lui a1, 0x7F
    addiu a0, zero, 0x3D
    jal func_0023FA00
    addiu a1, a1, -0x38E0
    lui a1, 0x7F
    addiu a0, zero, 0x45
    jal func_0023FA00
    addiu a1, a1, -0x38C0
    lui a1, 0x7F
    addiu a0, zero, 0x4D
    jal func_0023FA00
    addiu a1, a1, -0x38A0
    lui a1, 0x7F
    daddu a0, zero, zero
    jal func_0023FA00
    addiu a1, a1, -0x3880
    lui a1, 0x7F
    addiu a0, zero, 0x1
    jal func_0023FA00
    addiu a1, a1, -0x3860
    lui a1, 0x7F
    addiu a0, zero, 0x2
    jal func_0023FA00
    addiu a1, a1, -0x3840
    lui a1, 0x7F
    addiu a0, zero, 0x3
    jal func_0023FA00
    addiu a1, a1, -0x3820
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0xF20(v1)
    lwc1 $f0, 0xF28(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x910(sp)
    sw v1, 0x600(sp)
    swc1 $f0, 0x918(sp)
    sw v0, 0x604(sp)
    ld a1, 0x600(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3808
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x910(sp)
    lwc1 $f0, 0x918(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x100(sp)
    jal func_00116E70
    swc1 $f0, 0x108(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x100
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6720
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
    ld a0, 0xF30(v1)
    lwc1 $f0, 0xF38(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x900(sp)
    sw v1, 0x5F8(sp)
    swc1 $f0, 0x908(sp)
    sw v0, 0x5FC(sp)
    ld a1, 0x5F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3800
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x900(sp)
    lwc1 $f0, 0x908(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xF0(sp)
    jal func_00116E70
    swc1 $f0, 0xF8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xF0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x65C0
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
    ld a0, 0xF40(v1)
    lwc1 $f0, 0xF48(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x8F0(sp)
    sw v1, 0x5F0(sp)
    swc1 $f0, 0x8F8(sp)
    sw v0, 0x5F4(sp)
    ld a1, 0x5F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x37F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x8F0(sp)
    lwc1 $f0, 0x8F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xE0(sp)
    jal func_00116E70
    swc1 $f0, 0xE8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    ld a0, 0xF50(v1)
    lwc1 $f0, 0xF58(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x8E0(sp)
    sw v1, 0x5E8(sp)
    swc1 $f0, 0x8E8(sp)
    sw v0, 0x5EC(sp)
    ld a1, 0x5E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x37E0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x8E0(sp)
    lwc1 $f0, 0x8E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xD0(sp)
    jal func_00116E70
    swc1 $f0, 0xD8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xF60(v1)
    lwc1 $f0, 0xF68(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x8D0(sp)
    sw v1, 0x5E0(sp)
    swc1 $f0, 0x8D8(sp)
    sw v0, 0x5E4(sp)
    ld a1, 0x5E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x37D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x8D0(sp)
    lwc1 $f0, 0x8D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xC0(sp)
    jal func_00116E70
    swc1 $f0, 0xC8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xC0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xF70(v1)
    lwc1 $f0, 0xF78(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x8C0(sp)
    sw v1, 0x5D8(sp)
    swc1 $f0, 0x8C8(sp)
    sw v0, 0x5DC(sp)
    ld a1, 0x5D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x37B8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x8C0(sp)
    lwc1 $f0, 0x8C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xB0(sp)
    jal func_00116E70
    swc1 $f0, 0xB8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xB0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xF80(v1)
    lwc1 $f0, 0xF88(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x8B0(sp)
    sw v1, 0x5D0(sp)
    swc1 $f0, 0x8B8(sp)
    sw v0, 0x5D4(sp)
    ld a1, 0x5D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x37A8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x8B0(sp)
    lwc1 $f0, 0x8B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xA0(sp)
    jal func_00116E70
    swc1 $f0, 0xA8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xA0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xF90(v1)
    lwc1 $f0, 0xF98(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x8A0(sp)
    sw v1, 0x5C8(sp)
    swc1 $f0, 0x8A8(sp)
    sw v0, 0x5CC(sp)
    ld a1, 0x5C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x37A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x8A0(sp)
    lwc1 $f0, 0x8A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x90(sp)
    jal func_00116E70
    swc1 $f0, 0x98(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x90
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xFA0(v1)
    lwc1 $f0, 0xFA8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x890(sp)
    sw v1, 0x5C0(sp)
    swc1 $f0, 0x898(sp)
    sw v0, 0x5C4(sp)
    ld a1, 0x5C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3798
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x890(sp)
    lwc1 $f0, 0x898(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x80(sp)
    jal func_00116E70
    swc1 $f0, 0x88(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x80
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xFB0(v1)
    lwc1 $f0, 0xFB8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x880(sp)
    sw v1, 0x5B8(sp)
    swc1 $f0, 0x888(sp)
    sw v0, 0x5BC(sp)
    ld a1, 0x5B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3780
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x880(sp)
    lwc1 $f0, 0x888(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x70(sp)
    jal func_00116E70
    swc1 $f0, 0x78(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x70
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xFC0(v1)
    lwc1 $f0, 0xFC8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x870(sp)
    sw v1, 0x5B0(sp)
    swc1 $f0, 0x878(sp)
    sw v0, 0x5B4(sp)
    ld a1, 0x5B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3760
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x870(sp)
    lwc1 $f0, 0x878(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x60(sp)
    jal func_00116E70
    swc1 $f0, 0x68(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x60
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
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
    ld a0, 0xFD0(v1)
    lwc1 $f0, 0xFD8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x860(sp)
    sw v1, 0x5A8(sp)
    swc1 $f0, 0x868(sp)
    sw v0, 0x5AC(sp)
    ld a1, 0x5A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3740
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x860(sp)
    lwc1 $f0, 0x868(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x50(sp)
    jal func_00116E70
    swc1 $f0, 0x58(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x50
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x6880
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
    ld a0, 0xFE0(v1)
    lwc1 $f0, 0xFE8(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x850(sp)
    sw v1, 0x5A0(sp)
    swc1 $f0, 0x858(sp)
    sw v0, 0x5A4(sp)
    ld a1, 0x5A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x3728
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x850(sp)
    lwc1 $f0, 0x858(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x40(sp)
    jal func_00116E70
    swc1 $f0, 0x48(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x40
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x37
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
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
    addiu sp, sp, 0xDD0
}
#pragma schedule on
/* CScenarioManager_SqRegisterClass was func_00372CC0 (address 0x00372CC0); evidence: analysis/naming/names.csv */
