/* ASM FALLBACK: uses ldl/ldr unaligned by-value struct loads; C not attempted per policy */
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
extern "C" void CAnim2dObject_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void CAnim2dObject_SqRegisterClass(void) {
    addiu sp, sp, -0x510
    lui v0, 0x7C
    sd ra, 0x20(sp)
    addiu v0, v0, 0x5330
    sq s1, 0x10(sp)
    addiu a0, sp, 0xF8
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0xF0
    sw v0, 0xF4(sp)
    jal SquirrelObject_Construct
    sw v1, 0xF0(sp)
    lw a1, 0xF0(sp)
    addiu a0, sp, 0x500
    lw a2, 0xF4(sp)
    daddu a3, zero, zero
    jal CAnim2dObject_SqRegisterClassType
    sw zero, 0x104(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x500
    addiu a0, sp, 0x500
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0xFC(sp)
    ldl a1, 0x103(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x22
    lui a2, 0x7C
    lui a3, 0x7C
    addiu a0, sp, 0x4F0
    addiu a1, a1, -0x35F0
    addiu a2, a2, 0x5340
    jal CreateFunction
    addiu a3, a3, 0x5350
    addiu a0, sp, 0x4F0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2FF0(v1)
    lwc1 $f0, -0x2FE8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x4E0(sp)
    sw v1, 0x358(sp)
    swc1 $f0, 0x4E8(sp)
    sw v0, 0x35C(sp)
    ld a1, 0x358(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5358
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4E0(sp)
    lwc1 $f0, 0x4E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x288(sp)
    jal func_00116E70
    swc1 $f0, 0x290(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x288
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3850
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
    ld a0, -0x2FE0(v1)
    lwc1 $f0, -0x2FD8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x4D0(sp)
    sw v1, 0x350(sp)
    swc1 $f0, 0x4D8(sp)
    sw v0, 0x354(sp)
    ld a1, 0x350(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5368
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4D0(sp)
    lwc1 $f0, 0x4D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x278(sp)
    jal func_00116E70
    swc1 $f0, 0x280(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x278
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x39B0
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
    ld a0, -0x2FD0(v1)
    lwc1 $f0, -0x2FC8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x4C0(sp)
    sw v1, 0x348(sp)
    swc1 $f0, 0x4C8(sp)
    sw v0, 0x34C(sp)
    ld a1, 0x348(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5378
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4C0(sp)
    lwc1 $f0, 0x4C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x268(sp)
    jal func_00116E70
    swc1 $f0, 0x270(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x268
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x39B0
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
    ld a0, -0x2FC0(v1)
    lwc1 $f0, -0x2FB8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x4B0(sp)
    sw v1, 0x340(sp)
    swc1 $f0, 0x4B8(sp)
    sw v0, 0x344(sp)
    ld a1, 0x340(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5388
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4B0(sp)
    lwc1 $f0, 0x4B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x258(sp)
    jal func_00116E70
    swc1 $f0, 0x260(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x258
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x39B0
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
    ld a0, -0x2FB0(v1)
    lwc1 $f0, -0x2FA8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x4A0(sp)
    sw v1, 0x338(sp)
    swc1 $f0, 0x4A8(sp)
    sw v0, 0x33C(sp)
    ld a1, 0x338(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5390
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4A0(sp)
    lwc1 $f0, 0x4A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x248(sp)
    jal func_00116E70
    swc1 $f0, 0x250(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x248
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x39B0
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
    ld a0, -0x2FA0(v1)
    lwc1 $f0, -0x2F98(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x490(sp)
    sw v1, 0x330(sp)
    swc1 $f0, 0x498(sp)
    sw v0, 0x334(sp)
    ld a1, 0x330(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5398
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x490(sp)
    lwc1 $f0, 0x498(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x238(sp)
    jal func_00116E70
    swc1 $f0, 0x240(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x238
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x39B0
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
    ld a0, -0x2F90(v1)
    lwc1 $f0, -0x2F88(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x480(sp)
    sw v1, 0x328(sp)
    swc1 $f0, 0x488(sp)
    sw v0, 0x32C(sp)
    ld a1, 0x328(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x480(sp)
    lwc1 $f0, 0x488(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x228(sp)
    jal func_00116E70
    swc1 $f0, 0x230(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x228
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3B10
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
    ld a0, -0x2F80(v1)
    lwc1 $f0, -0x2F78(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x470(sp)
    sw v1, 0x320(sp)
    swc1 $f0, 0x478(sp)
    sw v0, 0x324(sp)
    ld a1, 0x320(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53A8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x470(sp)
    lwc1 $f0, 0x478(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x218(sp)
    jal func_00116E70
    swc1 $f0, 0x220(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x218
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3B10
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
    ld a0, -0x2F70(v1)
    lwc1 $f0, -0x2F68(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x460(sp)
    sw v1, 0x318(sp)
    swc1 $f0, 0x468(sp)
    sw v0, 0x31C(sp)
    ld a1, 0x318(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x460(sp)
    lwc1 $f0, 0x468(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x208(sp)
    jal func_00116E70
    swc1 $f0, 0x210(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x208
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3C70
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x5350(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0021A910
    addiu s1, sp, 0xB0
    b L0021A92C
    daddu s1, zero, zero
L0021A910:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B18
    jal func_00681140
    addiu a3, a3, 0x5350
L0021A92C:
    beql s1, zero, L0021A94C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0021A94C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2F60(v1)
    lwc1 $f0, -0x2F58(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x450(sp)
    sw v1, 0x310(sp)
    swc1 $f0, 0x458(sp)
    sw v0, 0x314(sp)
    ld a1, 0x310(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53B8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x450(sp)
    lwc1 $f0, 0x458(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1F8(sp)
    jal func_00116E70
    swc1 $f0, 0x200(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1F8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3B10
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
    ld a0, -0x2F50(v1)
    lwc1 $f0, -0x2F48(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x440(sp)
    sw v1, 0x308(sp)
    swc1 $f0, 0x448(sp)
    sw v0, 0x30C(sp)
    ld a1, 0x308(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x440(sp)
    lwc1 $f0, 0x448(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1E8(sp)
    jal func_00116E70
    swc1 $f0, 0x1F0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1E8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3DD0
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
    ld a0, -0x2F40(v1)
    lwc1 $f0, -0x2F38(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x430(sp)
    sw v1, 0x300(sp)
    swc1 $f0, 0x438(sp)
    sw v0, 0x304(sp)
    ld a1, 0x300(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x430(sp)
    lwc1 $f0, 0x438(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1D8(sp)
    jal func_00116E70
    swc1 $f0, 0x1E0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1D8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3F30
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
    ld a0, -0x2F30(v1)
    lwc1 $f0, -0x2F28(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x420(sp)
    sw v1, 0x2F8(sp)
    swc1 $f0, 0x428(sp)
    sw v0, 0x2FC(sp)
    ld a1, 0x2F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53E0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x420(sp)
    lwc1 $f0, 0x428(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1C8(sp)
    jal func_00116E70
    swc1 $f0, 0x1D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x4090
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
    ld a0, -0x2F20(v1)
    lwc1 $f0, -0x2F18(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x410(sp)
    sw v1, 0x2F0(sp)
    swc1 $f0, 0x418(sp)
    sw v0, 0x2F4(sp)
    ld a1, 0x2F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x410(sp)
    lwc1 $f0, 0x418(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1B8(sp)
    jal func_00116E70
    swc1 $f0, 0x1C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x41F0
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
    ld a0, -0x2F10(v1)
    lwc1 $f0, -0x2F08(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x400(sp)
    sw v1, 0x2E8(sp)
    swc1 $f0, 0x408(sp)
    sw v0, 0x2EC(sp)
    ld a1, 0x2E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53F8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x400(sp)
    lwc1 $f0, 0x408(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1A8(sp)
    jal func_00116E70
    swc1 $f0, 0x1B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x4350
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
    ld a0, -0x2F00(v1)
    lwc1 $f0, -0x2EF8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3F0(sp)
    sw v1, 0x2E0(sp)
    swc1 $f0, 0x3F8(sp)
    sw v0, 0x2E4(sp)
    ld a1, 0x2E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5400
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3F0(sp)
    lwc1 $f0, 0x3F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x198(sp)
    jal func_00116E70
    swc1 $f0, 0x1A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x198
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x44B0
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
    ld a0, -0x2EF0(v1)
    lwc1 $f0, -0x2EE8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3E0(sp)
    sw v1, 0x2D8(sp)
    swc1 $f0, 0x3E8(sp)
    sw v0, 0x2DC(sp)
    ld a1, 0x2D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5410
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3E0(sp)
    lwc1 $f0, 0x3E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x188(sp)
    jal func_00116E70
    swc1 $f0, 0x190(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x188
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x4610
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
    ld a0, -0x2EE0(v1)
    lwc1 $f0, -0x2ED8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3D0(sp)
    sw v1, 0x2D0(sp)
    swc1 $f0, 0x3D8(sp)
    sw v0, 0x2D4(sp)
    ld a1, 0x2D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5428
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3D0(sp)
    lwc1 $f0, 0x3D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x178(sp)
    jal func_00116E70
    swc1 $f0, 0x180(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x178
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x4770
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
    ld a0, -0x2ED0(v1)
    lwc1 $f0, -0x2EC8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3C0(sp)
    sw v1, 0x2C8(sp)
    swc1 $f0, 0x3C8(sp)
    sw v0, 0x2CC(sp)
    ld a1, 0x2C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5430
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3C0(sp)
    lwc1 $f0, 0x3C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x168(sp)
    jal func_00116E70
    swc1 $f0, 0x170(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x168
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3C70
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x5350(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0021AFCC
    addiu s1, sp, 0x70
    b L0021AFE8
    daddu s1, zero, zero
L0021AFCC:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B18
    jal func_00681140
    addiu a3, a3, 0x5350
L0021AFE8:
    beql s1, zero, L0021B008
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0021B008:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2EC0(v1)
    lwc1 $f0, -0x2EB8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3B0(sp)
    sw v1, 0x2C0(sp)
    swc1 $f0, 0x3B8(sp)
    sw v0, 0x2C4(sp)
    ld a1, 0x2C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5438
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3B0(sp)
    lwc1 $f0, 0x3B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x158(sp)
    jal func_00116E70
    swc1 $f0, 0x160(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x158
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x48D0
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
    ld a0, -0x2EB0(v1)
    lwc1 $f0, -0x2EA8(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3A0(sp)
    sw v1, 0x2B8(sp)
    swc1 $f0, 0x3A8(sp)
    sw v0, 0x2BC(sp)
    ld a1, 0x2B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5448
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3A0(sp)
    lwc1 $f0, 0x3A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x148(sp)
    jal func_00116E70
    swc1 $f0, 0x150(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x148
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x4A30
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
    ld a0, -0x2EA0(v1)
    lwc1 $f0, -0x2E98(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x390(sp)
    sw v1, 0x2B0(sp)
    swc1 $f0, 0x398(sp)
    sw v0, 0x2B4(sp)
    ld a1, 0x2B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5458
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x390(sp)
    lwc1 $f0, 0x398(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x138(sp)
    jal func_00116E70
    swc1 $f0, 0x140(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x138
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x3C70
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x5350(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0021B20C
    addiu s1, sp, 0x30
    b L0021B228
    daddu s1, zero, zero
L0021B20C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B18
    jal func_00681140
    addiu a3, a3, 0x5350
L0021B228:
    beql s1, zero, L0021B248
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0021B248:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2E90(v1)
    lwc1 $f0, -0x2E88(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x380(sp)
    sw v1, 0x2A8(sp)
    swc1 $f0, 0x388(sp)
    sw v0, 0x2AC(sp)
    ld a1, 0x2A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5468
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x380(sp)
    lwc1 $f0, 0x388(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x128(sp)
    jal func_00116E70
    swc1 $f0, 0x130(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x128
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x4B90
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
    ld a0, -0x2E80(v1)
    lwc1 $f0, -0x2E78(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x370(sp)
    sw v1, 0x2A0(sp)
    swc1 $f0, 0x378(sp)
    sw v0, 0x2A4(sp)
    ld a1, 0x2A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5480
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x370(sp)
    lwc1 $f0, 0x378(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x118(sp)
    jal func_00116E70
    swc1 $f0, 0x120(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x118
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x4B90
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
    ld a0, -0x2E70(v1)
    lwc1 $f0, -0x2E68(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x360(sp)
    sw v1, 0x298(sp)
    swc1 $f0, 0x368(sp)
    sw v0, 0x29C(sp)
    ld a1, 0x298(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5490
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x360(sp)
    lwc1 $f0, 0x368(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x108(sp)
    jal func_00116E70
    swc1 $f0, 0x110(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x108
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x41F0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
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
    addiu sp, sp, 0x510
}
#pragma schedule on
/* CAnim2dObject_SqRegisterClass was func_0021A2A0 (address 0x0021A2A0); evidence: analysis/naming/names.csv */
