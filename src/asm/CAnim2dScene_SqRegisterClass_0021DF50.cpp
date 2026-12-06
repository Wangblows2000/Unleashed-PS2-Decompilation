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
extern "C" void CAnim2dScene_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void CAnim2dScene_SqRegisterClass(void) {
    addiu sp, sp, -0x2F0
    lui v0, 0x7C
    sd ra, 0x20(sp)
    addiu v0, v0, 0x5600
    sq s1, 0x10(sp)
    addiu a0, sp, 0xB8
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0xB0
    sw v0, 0xB4(sp)
    jal SquirrelObject_Construct
    sw v1, 0xB0(sp)
    lw a1, 0xB0(sp)
    addiu a0, sp, 0x2E0
    lw a2, 0xB4(sp)
    daddu a3, zero, zero
    jal CAnim2dScene_SqRegisterClassType
    sw zero, 0xC4(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x2E0
    addiu a0, sp, 0x2E0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0xBC(sp)
    ldl a1, 0xC3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x22
    lui a2, 0x7C
    lui a3, 0x7C
    addiu a0, sp, 0x2D0
    addiu a1, a1, -0x820
    addiu a2, a2, 0x5340
    jal CreateFunction
    addiu a3, a3, 0x5350
    addiu a0, sp, 0x2D0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2E60(v1)
    lwc1 $f0, -0x2E58(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2C0(sp)
    sw v1, 0x1F8(sp)
    swc1 $f0, 0x2C8(sp)
    sw v0, 0x1FC(sp)
    ld a1, 0x1F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2C0(sp)
    lwc1 $f0, 0x2C8(sp)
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
    addiu a1, a1, -0xA80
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
    ld a0, -0x2E50(v1)
    lwc1 $f0, -0x2E48(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2B0(sp)
    sw v1, 0x1F0(sp)
    swc1 $f0, 0x2B8(sp)
    sw v0, 0x1F4(sp)
    ld a1, 0x1F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53A8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2B0(sp)
    lwc1 $f0, 0x2B8(sp)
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
    addiu a1, a1, -0xA80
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
    ld a0, -0x2E40(v1)
    lwc1 $f0, -0x2E38(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x2A0(sp)
    sw v1, 0x1E8(sp)
    swc1 $f0, 0x2A8(sp)
    sw v0, 0x1EC(sp)
    ld a1, 0x1E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5438
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2A0(sp)
    lwc1 $f0, 0x2A8(sp)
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
    addiu a1, a1, -0xBE0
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
    ld a0, -0x2E30(v1)
    lwc1 $f0, -0x2E28(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x290(sp)
    sw v1, 0x1E0(sp)
    swc1 $f0, 0x298(sp)
    sw v0, 0x1E4(sp)
    ld a1, 0x1E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x290(sp)
    lwc1 $f0, 0x298(sp)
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
    addiu a1, a1, -0xD40
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x5350(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0021E28C
    addiu s1, sp, 0x70
    b L0021E2A8
    daddu s1, zero, zero
L0021E28C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5A80
    jal func_00681140
    addiu a3, a3, 0x5350
L0021E2A8:
    beql s1, zero, L0021E2C8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0021E2C8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2E20(v1)
    lwc1 $f0, -0x2E18(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x280(sp)
    sw v1, 0x1D8(sp)
    swc1 $f0, 0x288(sp)
    sw v0, 0x1DC(sp)
    ld a1, 0x1D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53B8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x280(sp)
    lwc1 $f0, 0x288(sp)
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
    addiu a1, a1, -0xA80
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
    ld a0, -0x2E10(v1)
    lwc1 $f0, -0x2E08(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x270(sp)
    sw v1, 0x1D0(sp)
    swc1 $f0, 0x278(sp)
    sw v0, 0x1D4(sp)
    ld a1, 0x1D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x270(sp)
    lwc1 $f0, 0x278(sp)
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
    addiu a1, a1, -0xEA0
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
    ld a0, -0x2E00(v1)
    lwc1 $f0, -0x2DF8(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x260(sp)
    sw v1, 0x1C8(sp)
    swc1 $f0, 0x268(sp)
    sw v0, 0x1CC(sp)
    ld a1, 0x1C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x260(sp)
    lwc1 $f0, 0x268(sp)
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
    addiu a1, a1, -0x1000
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
    ld a0, -0x2DF0(v1)
    lwc1 $f0, -0x2DE8(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x250(sp)
    sw v1, 0x1C0(sp)
    swc1 $f0, 0x258(sp)
    sw v0, 0x1C4(sp)
    ld a1, 0x1C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53E0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x250(sp)
    lwc1 $f0, 0x258(sp)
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
    addiu a1, a1, -0x1160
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
    ld a0, -0x2DE0(v1)
    lwc1 $f0, -0x2DD8(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x240(sp)
    sw v1, 0x1B8(sp)
    swc1 $f0, 0x248(sp)
    sw v0, 0x1BC(sp)
    ld a1, 0x1B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x240(sp)
    lwc1 $f0, 0x248(sp)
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
    addiu a1, a1, -0xD40
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x5350(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0021E614
    addiu s1, sp, 0x30
    b L0021E630
    daddu s1, zero, zero
L0021E614:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5A80
    jal func_00681140
    addiu a3, a3, 0x5350
L0021E630:
    beql s1, zero, L0021E650
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0021E650:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2DD0(v1)
    lwc1 $f0, -0x2DC8(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x230(sp)
    sw v1, 0x1B0(sp)
    swc1 $f0, 0x238(sp)
    sw v0, 0x1B4(sp)
    ld a1, 0x1B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5400
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x230(sp)
    lwc1 $f0, 0x238(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xF8(sp)
    jal func_00116E70
    swc1 $f0, 0x100(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xF8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x12C0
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
    ld a0, -0x2DC0(v1)
    lwc1 $f0, -0x2DB8(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x220(sp)
    sw v1, 0x1A8(sp)
    swc1 $f0, 0x228(sp)
    sw v0, 0x1AC(sp)
    ld a1, 0x1A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5410
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x220(sp)
    lwc1 $f0, 0x228(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xE8(sp)
    jal func_00116E70
    swc1 $f0, 0xF0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x1420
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
    ld a0, -0x2DB0(v1)
    lwc1 $f0, -0x2DA8(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x210(sp)
    sw v1, 0x1A0(sp)
    swc1 $f0, 0x218(sp)
    sw v0, 0x1A4(sp)
    ld a1, 0x1A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x53F8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x210(sp)
    lwc1 $f0, 0x218(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xD8(sp)
    jal func_00116E70
    swc1 $f0, 0xE0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x1580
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
    ld a0, -0x2DA0(v1)
    lwc1 $f0, -0x2D98(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x200(sp)
    sw v1, 0x198(sp)
    swc1 $f0, 0x208(sp)
    sw v0, 0x19C(sp)
    ld a1, 0x198(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x5610
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x200(sp)
    lwc1 $f0, 0x208(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xC8(sp)
    jal func_00116E70
    swc1 $f0, 0xD0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xC8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x22
    daddu a0, s0, zero
    addiu a1, a1, -0x16E0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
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
    addiu sp, sp, 0x2F0
}
#pragma schedule on
/* CAnim2dScene_SqRegisterClass was func_0021DF50 (address 0x0021DF50); evidence: analysis/naming/names.csv */
