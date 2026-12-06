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
extern "C" void CMainSeqManager_SqRegisterClassType(void);
extern "C" void func_004106A0(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void CMainSeqManager_SqRegisterClass(void) {
    addiu sp, sp, -0x380
    lui v0, 0x7F
    sd ra, 0x10(sp)
    addiu v0, v0, 0x6FC0
    sq s0, 0x0(sp)
    addiu a0, sp, 0x28
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x20
    sw v0, 0x24(sp)
    jal SquirrelObject_Construct
    sw v1, 0x20(sp)
    lw a1, 0x20(sp)
    addiu a0, sp, 0x370
    lw a2, 0x24(sp)
    daddu a3, zero, zero
    jal CMainSeqManager_SqRegisterClassType
    sw zero, 0x34(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x370
    addiu a0, sp, 0x370
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x2C(sp)
    ldl a1, 0x33(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x41
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x360
    addiu a1, a1, -0x130
    addiu a2, a2, 0x6FD0
    jal CreateFunction
    addiu a3, a3, 0x6FE0
    addiu a0, sp, 0x360
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui a0, 0x89
    lui a1, 0x7F
    addiu a0, a0, 0x2040
    addiu a1, a1, 0x6FF0
    jal func_004106A0
    daddu a2, zero, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3A48(v1)
    lwc1 $f0, 0x3A50(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x350(sp)
    sw v1, 0x218(sp)
    swc1 $f0, 0x358(sp)
    sw v0, 0x21C(sp)
    ld a1, 0x218(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7010
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x350(sp)
    lwc1 $f0, 0x358(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x170(sp)
    jal func_00116E70
    swc1 $f0, 0x178(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x170
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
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
    ld a0, 0x3A58(v1)
    lwc1 $f0, 0x3A60(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x340(sp)
    sw v1, 0x210(sp)
    swc1 $f0, 0x348(sp)
    sw v0, 0x214(sp)
    ld a1, 0x210(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7020
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x340(sp)
    lwc1 $f0, 0x348(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x160(sp)
    jal func_00116E70
    swc1 $f0, 0x168(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x160
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3A68(v1)
    lwc1 $f0, 0x3A70(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x330(sp)
    sw v1, 0x208(sp)
    swc1 $f0, 0x338(sp)
    sw v0, 0x20C(sp)
    ld a1, 0x208(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7030
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x330(sp)
    lwc1 $f0, 0x338(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x150(sp)
    jal func_00116E70
    swc1 $f0, 0x158(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x150
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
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
    ld a0, 0x3A78(v1)
    lwc1 $f0, 0x3A80(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x320(sp)
    sw v1, 0x200(sp)
    swc1 $f0, 0x328(sp)
    sw v0, 0x204(sp)
    ld a1, 0x200(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7048
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x320(sp)
    lwc1 $f0, 0x328(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x140(sp)
    jal func_00116E70
    swc1 $f0, 0x148(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x140
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3A88(v1)
    lwc1 $f0, 0x3A90(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x310(sp)
    sw v1, 0x1F8(sp)
    swc1 $f0, 0x318(sp)
    sw v0, 0x1FC(sp)
    ld a1, 0x1F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7060
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x310(sp)
    lwc1 $f0, 0x318(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x130(sp)
    jal func_00116E70
    swc1 $f0, 0x138(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x130
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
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
    ld a0, 0x3A98(v1)
    lwc1 $f0, 0x3AA0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x300(sp)
    sw v1, 0x1F0(sp)
    swc1 $f0, 0x308(sp)
    sw v0, 0x1F4(sp)
    ld a1, 0x1F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7070
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x300(sp)
    lwc1 $f0, 0x308(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x120(sp)
    jal func_00116E70
    swc1 $f0, 0x128(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x120
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, zero, zero
    jal func_0023FA00
    addiu a1, a1, 0x7080
    lui a1, 0x7F
    addiu a0, zero, 0x1
    jal func_0023FA00
    addiu a1, a1, 0x7090
    lui a1, 0x7F
    addiu a0, zero, 0x2
    jal func_0023FA00
    addiu a1, a1, 0x70A0
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3AA8(v1)
    lwc1 $f0, 0x3AB0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x2F0(sp)
    sw v1, 0x1E8(sp)
    swc1 $f0, 0x2F8(sp)
    sw v0, 0x1EC(sp)
    ld a1, 0x1E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x70B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2F0(sp)
    lwc1 $f0, 0x2F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x110(sp)
    jal func_00116E70
    swc1 $f0, 0x118(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x110
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, zero, zero
    jal func_0023FA00
    addiu a1, a1, 0x70D0
    lui a1, 0x7F
    addiu a0, zero, 0x1
    jal func_0023FA00
    addiu a1, a1, 0x70F0
    lui a1, 0x7F
    addiu a0, zero, 0x2
    jal func_0023FA00
    addiu a1, a1, 0x7110
    lui a1, 0x7F
    addiu a0, zero, 0x3
    jal func_0023FA00
    addiu a1, a1, 0x7130
    lui a1, 0x7F
    addiu a0, zero, 0x4
    jal func_0023FA00
    addiu a1, a1, 0x7150
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3AB8(v1)
    lwc1 $f0, 0x3AC0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x2E0(sp)
    sw v1, 0x1E0(sp)
    swc1 $f0, 0x2E8(sp)
    sw v0, 0x1E4(sp)
    ld a1, 0x1E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7170
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2E0(sp)
    lwc1 $f0, 0x2E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x100(sp)
    jal func_00116E70
    swc1 $f0, 0x108(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x100
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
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
    ld a0, 0x3AC8(v1)
    lwc1 $f0, 0x3AD0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x2D0(sp)
    sw v1, 0x1D8(sp)
    swc1 $f0, 0x2D8(sp)
    sw v0, 0x1DC(sp)
    ld a1, 0x1D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7180
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2D0(sp)
    lwc1 $f0, 0x2D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xF0(sp)
    jal func_00116E70
    swc1 $f0, 0xF8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xF0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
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
    ld a0, 0x3AD8(v1)
    lwc1 $f0, 0x3AE0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x2C0(sp)
    sw v1, 0x1D0(sp)
    swc1 $f0, 0x2C8(sp)
    sw v0, 0x1D4(sp)
    ld a1, 0x1D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7190
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2C0(sp)
    lwc1 $f0, 0x2C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xE0(sp)
    jal func_00116E70
    swc1 $f0, 0xE8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3AE8(v1)
    lwc1 $f0, 0x3AF0(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x2B0(sp)
    sw v1, 0x1C8(sp)
    swc1 $f0, 0x2B8(sp)
    sw v0, 0x1CC(sp)
    ld a1, 0x1C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x71A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2B0(sp)
    lwc1 $f0, 0x2B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xD0(sp)
    jal func_00116E70
    swc1 $f0, 0xD8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3AF8(v1)
    lwc1 $f0, 0x3B00(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x2A0(sp)
    sw v1, 0x1C0(sp)
    swc1 $f0, 0x2A8(sp)
    sw v0, 0x1C4(sp)
    ld a1, 0x1C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x71B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2A0(sp)
    lwc1 $f0, 0x2A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xC0(sp)
    jal func_00116E70
    swc1 $f0, 0xC8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xC0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3B08(v1)
    lwc1 $f0, 0x3B10(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x290(sp)
    sw v1, 0x1B8(sp)
    swc1 $f0, 0x298(sp)
    sw v0, 0x1BC(sp)
    ld a1, 0x1B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x71C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x290(sp)
    lwc1 $f0, 0x298(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xB0(sp)
    jal func_00116E70
    swc1 $f0, 0xB8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xB0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3B18(v1)
    lwc1 $f0, 0x3B20(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x280(sp)
    sw v1, 0x1B0(sp)
    swc1 $f0, 0x288(sp)
    sw v0, 0x1B4(sp)
    ld a1, 0x1B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x71D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x280(sp)
    lwc1 $f0, 0x288(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xA0(sp)
    jal func_00116E70
    swc1 $f0, 0xA8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xA0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3B28(v1)
    lwc1 $f0, 0x3B30(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x270(sp)
    sw v1, 0x1A8(sp)
    swc1 $f0, 0x278(sp)
    sw v0, 0x1AC(sp)
    ld a1, 0x1A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x71F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x270(sp)
    lwc1 $f0, 0x278(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x90(sp)
    jal func_00116E70
    swc1 $f0, 0x98(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x90
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3B38(v1)
    lwc1 $f0, 0x3B40(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x260(sp)
    sw v1, 0x1A0(sp)
    swc1 $f0, 0x268(sp)
    sw v0, 0x1A4(sp)
    ld a1, 0x1A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7208
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x260(sp)
    lwc1 $f0, 0x268(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x80(sp)
    jal func_00116E70
    swc1 $f0, 0x88(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x80
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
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
    ld a0, 0x3B48(v1)
    lwc1 $f0, 0x3B50(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x250(sp)
    sw v1, 0x198(sp)
    swc1 $f0, 0x258(sp)
    sw v0, 0x19C(sp)
    ld a1, 0x198(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7220
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x250(sp)
    lwc1 $f0, 0x258(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x70(sp)
    jal func_00116E70
    swc1 $f0, 0x78(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x70
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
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
    ld a0, 0x3B58(v1)
    lwc1 $f0, 0x3B60(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x240(sp)
    sw v1, 0x190(sp)
    swc1 $f0, 0x248(sp)
    sw v0, 0x194(sp)
    ld a1, 0x190(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7238
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x240(sp)
    lwc1 $f0, 0x248(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x60(sp)
    jal func_00116E70
    swc1 $f0, 0x68(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x60
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x390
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
    ld a0, 0x3B68(v1)
    lwc1 $f0, 0x3B70(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x230(sp)
    sw v1, 0x188(sp)
    swc1 $f0, 0x238(sp)
    sw v0, 0x18C(sp)
    ld a1, 0x188(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7240
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x230(sp)
    lwc1 $f0, 0x238(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x50(sp)
    jal func_00116E70
    swc1 $f0, 0x58(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x50
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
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
    ld a0, 0x3B78(v1)
    lwc1 $f0, 0x3B80(v0)
    lw s0, 0x20(sp)
    lw v1, 0x2C(sp)
    lw v0, 0x30(sp)
    sd a0, 0x220(sp)
    sw v1, 0x180(sp)
    swc1 $f0, 0x228(sp)
    sw v0, 0x184(sp)
    ld a1, 0x180(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x7258
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x220(sp)
    lwc1 $f0, 0x228(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x40(sp)
    jal func_00116E70
    swc1 $f0, 0x48(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x40
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x4F0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, zero, zero
    jal func_0023FA00
    addiu a1, a1, 0x7268
    lui a1, 0x7F
    addiu a0, zero, 0x1
    jal func_0023FA00
    addiu a1, a1, 0x7278
    lui a1, 0x7F
    addiu a0, zero, 0x3
    jal func_0023FA00
    addiu a1, a1, 0x7288
    lui a1, 0x7F
    addiu a0, zero, 0x4
    jal func_0023FA00
    addiu a1, a1, 0x7298
    lui a1, 0x7F
    addiu a0, zero, 0x5
    jal func_0023FA00
    addiu a1, a1, 0x72A8
    lui a1, 0x7F
    addiu a0, zero, 0x6
    jal func_0023FA00
    addiu a1, a1, 0x72B8
    addiu a0, sp, 0x28
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x380
}
#pragma schedule on
/* CMainSeqManager_SqRegisterClass was func_0040EC80 (address 0x0040EC80); evidence: analysis/naming/names.csv */
