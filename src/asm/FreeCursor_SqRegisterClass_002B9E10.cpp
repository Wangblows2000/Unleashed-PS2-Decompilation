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
extern "C" void FreeCursor_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void FreeCursor_SqRegisterClass(void) {
    addiu sp, sp, -0x390
    lui v0, 0x7D
    sd ra, 0x20(sp)
    addiu v0, v0, -0x1FA8
    sq s1, 0x10(sp)
    addiu a0, sp, 0xB8
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0xB0
    sw v0, 0xB4(sp)
    jal SquirrelObject_Construct
    sw v1, 0xB0(sp)
    lw a1, 0xB0(sp)
    addiu a0, sp, 0x380
    lw a2, 0xB4(sp)
    daddu a3, zero, zero
    jal FreeCursor_SqRegisterClassType
    sw zero, 0xC4(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x380
    addiu a0, sp, 0x380
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0xBC(sp)
    ldl a1, 0xC3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x2C
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x370
    addiu a1, a1, -0x4550
    addiu a2, a2, -0x1F98
    jal CreateFunction
    addiu a3, a3, -0x1F88
    addiu a0, sp, 0x370
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x1178(v1)
    lwc1 $f0, -0x1170(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x360(sp)
    sw v1, 0x258(sp)
    swc1 $f0, 0x368(sp)
    sw v0, 0x25C(sp)
    ld a1, 0x258(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F80
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x360(sp)
    lwc1 $f0, 0x368(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1C8(sp)
    jal func_00116E70
    swc1 $f0, 0x1D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x47D0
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
    ld a0, -0x1168(v1)
    lwc1 $f0, -0x1160(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x350(sp)
    sw v1, 0x250(sp)
    swc1 $f0, 0x358(sp)
    sw v0, 0x254(sp)
    ld a1, 0x250(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F70
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x350(sp)
    lwc1 $f0, 0x358(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1B8(sp)
    jal func_00116E70
    swc1 $f0, 0x1C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4930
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
    ld a0, -0x1158(v1)
    lwc1 $f0, -0x1150(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x340(sp)
    sw v1, 0x248(sp)
    swc1 $f0, 0x348(sp)
    sw v0, 0x24C(sp)
    ld a1, 0x248(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F60
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x340(sp)
    lwc1 $f0, 0x348(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1A8(sp)
    jal func_00116E70
    swc1 $f0, 0x1B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4A90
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
    ld a0, -0x1148(v1)
    lwc1 $f0, -0x1140(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x330(sp)
    sw v1, 0x240(sp)
    swc1 $f0, 0x338(sp)
    sw v0, 0x244(sp)
    ld a1, 0x240(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F50
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x330(sp)
    lwc1 $f0, 0x338(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x198(sp)
    jal func_00116E70
    swc1 $f0, 0x1A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x198
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4BF0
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
    ld a0, -0x1138(v1)
    lwc1 $f0, -0x1130(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x320(sp)
    sw v1, 0x238(sp)
    swc1 $f0, 0x328(sp)
    sw v0, 0x23C(sp)
    ld a1, 0x238(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F40
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x320(sp)
    lwc1 $f0, 0x328(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x188(sp)
    jal func_00116E70
    swc1 $f0, 0x190(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x188
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4D50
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
    ld a0, -0x1128(v1)
    lwc1 $f0, -0x1120(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x310(sp)
    sw v1, 0x230(sp)
    swc1 $f0, 0x318(sp)
    sw v0, 0x234(sp)
    ld a1, 0x230(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F38
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x310(sp)
    lwc1 $f0, 0x318(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x178(sp)
    jal func_00116E70
    swc1 $f0, 0x180(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x178
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4D50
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
    ld a0, -0x1118(v1)
    lwc1 $f0, -0x1110(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x300(sp)
    sw v1, 0x228(sp)
    swc1 $f0, 0x308(sp)
    sw v0, 0x22C(sp)
    ld a1, 0x228(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F30
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x300(sp)
    lwc1 $f0, 0x308(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x168(sp)
    jal func_00116E70
    swc1 $f0, 0x170(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x168
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4D50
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
    ld a0, -0x1108(v1)
    lwc1 $f0, -0x1100(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2F0(sp)
    sw v1, 0x220(sp)
    swc1 $f0, 0x2F8(sp)
    sw v0, 0x224(sp)
    ld a1, 0x220(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F20
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2F0(sp)
    lwc1 $f0, 0x2F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x158(sp)
    jal func_00116E70
    swc1 $f0, 0x160(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x158
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4D50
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
    ld a0, -0x10F8(v1)
    lwc1 $f0, -0x10F0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2E0(sp)
    sw v1, 0x218(sp)
    swc1 $f0, 0x2E8(sp)
    sw v0, 0x21C(sp)
    ld a1, 0x218(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F18
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2E0(sp)
    lwc1 $f0, 0x2E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x148(sp)
    jal func_00116E70
    swc1 $f0, 0x150(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x148
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4EB0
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
    ld a0, -0x10E8(v1)
    lwc1 $f0, -0x10E0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2D0(sp)
    sw v1, 0x210(sp)
    swc1 $f0, 0x2D8(sp)
    sw v0, 0x214(sp)
    ld a1, 0x210(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1F00
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2D0(sp)
    lwc1 $f0, 0x2D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x138(sp)
    jal func_00116E70
    swc1 $f0, 0x140(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x138
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x5010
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
    ld a0, -0x10D8(v1)
    lwc1 $f0, -0x10D0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2C0(sp)
    sw v1, 0x208(sp)
    swc1 $f0, 0x2C8(sp)
    sw v0, 0x20C(sp)
    ld a1, 0x208(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1EE0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2C0(sp)
    lwc1 $f0, 0x2C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x128(sp)
    jal func_00116E70
    swc1 $f0, 0x130(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x128
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x5170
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
    ld a0, -0x10C8(v1)
    lwc1 $f0, -0x10C0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2B0(sp)
    sw v1, 0x200(sp)
    swc1 $f0, 0x2B8(sp)
    sw v0, 0x204(sp)
    ld a1, 0x200(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1EC8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2B0(sp)
    lwc1 $f0, 0x2B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x118(sp)
    jal func_00116E70
    swc1 $f0, 0x120(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x118
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x52D0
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
    ld a0, -0x10B8(v1)
    lwc1 $f0, -0x10B0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2A0(sp)
    sw v1, 0x1F8(sp)
    swc1 $f0, 0x2A8(sp)
    sw v0, 0x1FC(sp)
    ld a1, 0x1F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1EB0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2A0(sp)
    lwc1 $f0, 0x2A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x108(sp)
    jal func_00116E70
    swc1 $f0, 0x110(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x108
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x47D0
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
    ld a0, -0x10A8(v1)
    lwc1 $f0, -0x10A0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x290(sp)
    sw v1, 0x1F0(sp)
    swc1 $f0, 0x298(sp)
    sw v0, 0x1F4(sp)
    ld a1, 0x1F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1EA0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x290(sp)
    lwc1 $f0, 0x298(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xF8(sp)
    jal func_00116E70
    swc1 $f0, 0x100(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xF8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x5430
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
    ld a0, -0x1098(v1)
    lwc1 $f0, -0x1090(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x280(sp)
    sw v1, 0x1E8(sp)
    swc1 $f0, 0x288(sp)
    sw v0, 0x1EC(sp)
    ld a1, 0x1E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1E90
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x280(sp)
    lwc1 $f0, 0x288(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xE8(sp)
    jal func_00116E70
    swc1 $f0, 0xF0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x4D50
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
    ld a0, -0x1088(v1)
    lwc1 $f0, -0x1080(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x270(sp)
    sw v1, 0x1E0(sp)
    swc1 $f0, 0x278(sp)
    sw v0, 0x1E4(sp)
    ld a1, 0x1E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1E80
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x270(sp)
    lwc1 $f0, 0x278(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xD8(sp)
    jal func_00116E70
    swc1 $f0, 0xE0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x5590
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, -0x1F88(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002BA8FC
    addiu s1, sp, 0x70
    b L002BA918
    daddu s1, zero, zero
L002BA8FC:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x1CF0
    jal func_00681140
    addiu a3, a3, -0x1F88
L002BA918:
    beql s1, zero, L002BA938
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002BA938:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x1078(v1)
    lwc1 $f0, -0x1070(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x260(sp)
    sw v1, 0x1D8(sp)
    swc1 $f0, 0x268(sp)
    sw v0, 0x1DC(sp)
    ld a1, 0x1D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x1E78
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x260(sp)
    lwc1 $f0, 0x268(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xC8(sp)
    jal func_00116E70
    swc1 $f0, 0xD0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xC8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2C
    daddu a0, s0, zero
    addiu a1, a1, -0x5590
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, -0x1F88(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002BA9F4
    addiu s1, sp, 0x30
    b L002BAA10
    daddu s1, zero, zero
L002BA9F4:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x1CF0
    jal func_00681140
    addiu a3, a3, -0x1F88
L002BAA10:
    beql s1, zero, L002BAA30
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002BAA30:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0xB8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x390
}
#pragma schedule on
/* FreeCursor_SqRegisterClass was func_002B9E10 (address 0x002B9E10); evidence: analysis/naming/names.csv */
