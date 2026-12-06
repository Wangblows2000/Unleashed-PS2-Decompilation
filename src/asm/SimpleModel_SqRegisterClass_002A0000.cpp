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
extern "C" void SimpleModel_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void SimpleModel_SqRegisterClass(void) {
    addiu sp, sp, -0x3E0
    lui v0, 0x7D
    sd ra, 0x20(sp)
    addiu v0, v0, -0x3518
    sq s1, 0x10(sp)
    addiu a0, sp, 0x178
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x170
    sw v0, 0x174(sp)
    jal SquirrelObject_Construct
    sw v1, 0x170(sp)
    lw a1, 0x170(sp)
    addiu a0, sp, 0x3D0
    lw a2, 0x174(sp)
    daddu a3, zero, zero
    jal SimpleModel_SqRegisterClassType
    sw zero, 0x184(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x3D0
    addiu a0, sp, 0x3D0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x17C(sp)
    ldl a1, 0x183(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x2A
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x3C0
    addiu a1, a1, 0x1770
    addiu a2, a2, -0x3508
    jal CreateFunction
    addiu a3, a3, -0x34F8
    addiu a0, sp, 0x3C0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x1CB0(v1)
    lwc1 $f0, -0x1CA8(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x3B0(sp)
    sw v1, 0x2D8(sp)
    swc1 $f0, 0x3B8(sp)
    sw v0, 0x2DC(sp)
    ld a1, 0x2D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x34F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3B0(sp)
    lwc1 $f0, 0x3B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x260(sp)
    jal func_00116E70
    swc1 $f0, 0x268(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x260
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x1510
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
    ld a0, -0x1CA0(v1)
    lwc1 $f0, -0x1C98(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x3A0(sp)
    sw v1, 0x2D0(sp)
    swc1 $f0, 0x3A8(sp)
    sw v0, 0x2D4(sp)
    ld a1, 0x2D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x34E8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3A0(sp)
    lwc1 $f0, 0x3A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x250(sp)
    jal func_00116E70
    swc1 $f0, 0x258(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x250
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x13B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, -0x34F8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002A01F4
    addiu s1, sp, 0x130
    b L002A0210
    daddu s1, zero, zero
L002A01F4:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x32B8
    jal func_00681140
    addiu a3, a3, -0x34F8
L002A0210:
    beql s1, zero, L002A0230
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002A0230:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x1C90(v1)
    lwc1 $f0, -0x1C88(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x390(sp)
    sw v1, 0x2C8(sp)
    swc1 $f0, 0x398(sp)
    sw v0, 0x2CC(sp)
    ld a1, 0x2C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x34E0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x390(sp)
    lwc1 $f0, 0x398(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x240(sp)
    jal func_00116E70
    swc1 $f0, 0x248(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x240
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x13B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, -0x34F8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002A02EC
    addiu s1, sp, 0xF0
    b L002A0308
    daddu s1, zero, zero
L002A02EC:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x32B8
    jal func_00681140
    addiu a3, a3, -0x34F8
L002A0308:
    beql s1, zero, L002A0328
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002A0328:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x1C80(v1)
    lwc1 $f0, -0x1C78(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x380(sp)
    sw v1, 0x2C0(sp)
    swc1 $f0, 0x388(sp)
    sw v0, 0x2C4(sp)
    ld a1, 0x2C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x34D8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x380(sp)
    lwc1 $f0, 0x388(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x230(sp)
    jal func_00116E70
    swc1 $f0, 0x238(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x230
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x1250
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
    ld a0, -0x1C70(v1)
    lwc1 $f0, -0x1C68(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x370(sp)
    sw v1, 0x2B8(sp)
    swc1 $f0, 0x378(sp)
    sw v0, 0x2BC(sp)
    ld a1, 0x2B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x34D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x370(sp)
    lwc1 $f0, 0x378(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x220(sp)
    jal func_00116E70
    swc1 $f0, 0x228(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x220
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x13B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, -0x34F8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002A0488
    addiu s1, sp, 0xB0
    b L002A04A4
    daddu s1, zero, zero
L002A0488:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x32B8
    jal func_00681140
    addiu a3, a3, -0x34F8
L002A04A4:
    beql s1, zero, L002A04C4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002A04C4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x1C60(v1)
    lwc1 $f0, -0x1C58(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x360(sp)
    sw v1, 0x2B0(sp)
    swc1 $f0, 0x368(sp)
    sw v0, 0x2B4(sp)
    ld a1, 0x2B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x34C8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x360(sp)
    lwc1 $f0, 0x368(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x210(sp)
    jal func_00116E70
    swc1 $f0, 0x218(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x210
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x13B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, -0x34F8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002A0580
    addiu s1, sp, 0x70
    b L002A059C
    daddu s1, zero, zero
L002A0580:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x32B8
    jal func_00681140
    addiu a3, a3, -0x34F8
L002A059C:
    beql s1, zero, L002A05BC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002A05BC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x1C50(v1)
    lwc1 $f0, -0x1C48(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x350(sp)
    sw v1, 0x2A8(sp)
    swc1 $f0, 0x358(sp)
    sw v0, 0x2AC(sp)
    ld a1, 0x2A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x34B8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x350(sp)
    lwc1 $f0, 0x358(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x200(sp)
    jal func_00116E70
    swc1 $f0, 0x208(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x200
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x10F0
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
    ld a0, -0x1C40(v1)
    lwc1 $f0, -0x1C38(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x340(sp)
    sw v1, 0x2A0(sp)
    swc1 $f0, 0x348(sp)
    sw v0, 0x2A4(sp)
    ld a1, 0x2A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x34A8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x340(sp)
    lwc1 $f0, 0x348(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1F0(sp)
    jal func_00116E70
    swc1 $f0, 0x1F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1F0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0xF90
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
    ld a0, -0x1C30(v1)
    lwc1 $f0, -0x1C28(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x330(sp)
    sw v1, 0x298(sp)
    swc1 $f0, 0x338(sp)
    sw v0, 0x29C(sp)
    ld a1, 0x298(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x3498
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x330(sp)
    lwc1 $f0, 0x338(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1E0(sp)
    jal func_00116E70
    swc1 $f0, 0x1E8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1E0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x10F0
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
    ld a0, -0x1C20(v1)
    lwc1 $f0, -0x1C18(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x320(sp)
    sw v1, 0x290(sp)
    swc1 $f0, 0x328(sp)
    sw v0, 0x294(sp)
    ld a1, 0x290(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x3488
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x320(sp)
    lwc1 $f0, 0x328(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1D0(sp)
    jal func_00116E70
    swc1 $f0, 0x1D8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1D0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0xF90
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
    ld a0, -0x1C10(v1)
    lwc1 $f0, -0x1C08(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x310(sp)
    sw v1, 0x288(sp)
    swc1 $f0, 0x318(sp)
    sw v0, 0x28C(sp)
    ld a1, 0x288(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x3478
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x310(sp)
    lwc1 $f0, 0x318(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1C0(sp)
    jal func_00116E70
    swc1 $f0, 0x1C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0x13B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, -0x34F8(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L002A0908
    addiu s1, sp, 0x30
    b L002A0924
    daddu s1, zero, zero
L002A0908:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x32B8
    jal func_00681140
    addiu a3, a3, -0x34F8
L002A0924:
    beql s1, zero, L002A0944
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L002A0944:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x1C00(v1)
    lwc1 $f0, -0x1BF8(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x300(sp)
    sw v1, 0x280(sp)
    swc1 $f0, 0x308(sp)
    sw v0, 0x284(sp)
    ld a1, 0x280(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x3468
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x300(sp)
    lwc1 $f0, 0x308(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1B0(sp)
    jal func_00116E70
    swc1 $f0, 0x1B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0xE30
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
    ld a0, -0x1BF0(v1)
    lwc1 $f0, -0x1BE8(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x2F0(sp)
    sw v1, 0x278(sp)
    swc1 $f0, 0x2F8(sp)
    sw v0, 0x27C(sp)
    ld a1, 0x278(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x3458
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2F0(sp)
    lwc1 $f0, 0x2F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1A0(sp)
    jal func_00116E70
    swc1 $f0, 0x1A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0xCD0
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
    ld a0, -0x1BE0(v1)
    lwc1 $f0, -0x1BD8(v0)
    lw s0, 0x170(sp)
    lw v1, 0x17C(sp)
    lw v0, 0x180(sp)
    sd a0, 0x2E0(sp)
    sw v1, 0x270(sp)
    swc1 $f0, 0x2E8(sp)
    sw v0, 0x274(sp)
    ld a1, 0x270(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x3448
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x2E0(sp)
    lwc1 $f0, 0x2E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x190(sp)
    jal func_00116E70
    swc1 $f0, 0x198(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x190
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x2A
    daddu a0, s0, zero
    addiu a1, a1, 0xB70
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
    addiu sp, sp, 0x3E0
}
#pragma schedule on
/* SimpleModel_SqRegisterClass was func_002A0000 (address 0x002A0000); evidence: analysis/naming/names.csv */
