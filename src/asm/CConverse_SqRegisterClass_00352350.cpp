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
extern "C" void CConverse_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void CConverse_SqRegisterClass(void) {
    addiu sp, sp, -0x790
    lui v0, 0x7F
    sd ra, 0x20(sp)
    addiu v0, v0, -0x6AC0
    sq s1, 0x10(sp)
    addiu a0, sp, 0x238
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x230
    sw v0, 0x234(sp)
    jal SquirrelObject_Construct
    sw v1, 0x230(sp)
    lw a1, 0x230(sp)
    addiu a0, sp, 0x780
    lw a2, 0x234(sp)
    daddu a3, zero, zero
    jal CConverse_SqRegisterClassType
    sw zero, 0x244(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x780
    addiu a0, sp, 0x780
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x23C(sp)
    ldl a1, 0x243(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x35
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x770
    addiu a1, a1, 0x52E0
    addiu a2, a2, -0x6AB0
    jal CreateFunction
    addiu a3, a3, -0x6AA0
    addiu a0, sp, 0x770
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x250(v1)
    lwc1 $f0, 0x258(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x760(sp)
    sw v1, 0x558(sp)
    swc1 $f0, 0x768(sp)
    sw v0, 0x55C(sp)
    ld a1, 0x558(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A98
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x760(sp)
    lwc1 $f0, 0x768(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x448(sp)
    jal func_00116E70
    swc1 $f0, 0x450(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x448
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x5080
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x6AA0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003524A0
    addiu s1, sp, 0x1F0
    b L003524BC
    daddu s1, zero, zero
L003524A0:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x66A8
    jal func_00681140
    addiu a3, a3, -0x6AA0
L003524BC:
    beql s1, zero, L003524DC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003524DC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x260(v1)
    lwc1 $f0, 0x268(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x750(sp)
    sw v1, 0x550(sp)
    swc1 $f0, 0x758(sp)
    sw v0, 0x554(sp)
    ld a1, 0x550(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A88
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x750(sp)
    lwc1 $f0, 0x758(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x438(sp)
    jal func_00116E70
    swc1 $f0, 0x440(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x438
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x5080
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x6AA0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00352598
    addiu s1, sp, 0x1B0
    b L003525B4
    daddu s1, zero, zero
L00352598:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x66A8
    jal func_00681140
    addiu a3, a3, -0x6AA0
L003525B4:
    beql s1, zero, L003525D4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003525D4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x270(v1)
    lwc1 $f0, 0x278(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x740(sp)
    sw v1, 0x548(sp)
    swc1 $f0, 0x748(sp)
    sw v0, 0x54C(sp)
    ld a1, 0x548(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A78
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x740(sp)
    lwc1 $f0, 0x748(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x428(sp)
    jal func_00116E70
    swc1 $f0, 0x430(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x428
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4F20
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
    ld a0, 0x280(v1)
    lwc1 $f0, 0x288(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x730(sp)
    sw v1, 0x540(sp)
    swc1 $f0, 0x738(sp)
    sw v0, 0x544(sp)
    ld a1, 0x540(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A60
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x730(sp)
    lwc1 $f0, 0x738(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x418(sp)
    jal func_00116E70
    swc1 $f0, 0x420(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x418
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4DC0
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
    ld a0, 0x290(v1)
    lwc1 $f0, 0x298(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x720(sp)
    sw v1, 0x538(sp)
    swc1 $f0, 0x728(sp)
    sw v0, 0x53C(sp)
    ld a1, 0x538(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A48
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x720(sp)
    lwc1 $f0, 0x728(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x408(sp)
    jal func_00116E70
    swc1 $f0, 0x410(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x408
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4C60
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
    ld a0, 0x2A0(v1)
    lwc1 $f0, 0x2A8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x710(sp)
    sw v1, 0x530(sp)
    swc1 $f0, 0x718(sp)
    sw v0, 0x534(sp)
    ld a1, 0x530(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A38
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x710(sp)
    lwc1 $f0, 0x718(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3F8(sp)
    jal func_00116E70
    swc1 $f0, 0x400(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3F8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4B00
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
    ld a0, 0x2B0(v1)
    lwc1 $f0, 0x2B8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x700(sp)
    sw v1, 0x528(sp)
    swc1 $f0, 0x708(sp)
    sw v0, 0x52C(sp)
    ld a1, 0x528(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A28
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x700(sp)
    lwc1 $f0, 0x708(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3E8(sp)
    jal func_00116E70
    swc1 $f0, 0x3F0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3E8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x49A0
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
    ld a0, 0x2C0(v1)
    lwc1 $f0, 0x2C8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x6F0(sp)
    sw v1, 0x520(sp)
    swc1 $f0, 0x6F8(sp)
    sw v0, 0x524(sp)
    ld a1, 0x520(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A18
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6F0(sp)
    lwc1 $f0, 0x6F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3D8(sp)
    jal func_00116E70
    swc1 $f0, 0x3E0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3D8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4C60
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
    ld a0, 0x2D0(v1)
    lwc1 $f0, 0x2D8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x6E0(sp)
    sw v1, 0x518(sp)
    swc1 $f0, 0x6E8(sp)
    sw v0, 0x51C(sp)
    ld a1, 0x518(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6A08
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6E0(sp)
    lwc1 $f0, 0x6E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3C8(sp)
    jal func_00116E70
    swc1 $f0, 0x3D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4840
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
    ld a0, 0x2E0(v1)
    lwc1 $f0, 0x2E8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x6D0(sp)
    sw v1, 0x510(sp)
    swc1 $f0, 0x6D8(sp)
    sw v0, 0x514(sp)
    ld a1, 0x510(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x69F8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6D0(sp)
    lwc1 $f0, 0x6D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3B8(sp)
    jal func_00116E70
    swc1 $f0, 0x3C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x46E0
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
    ld a0, 0x2F0(v1)
    lwc1 $f0, 0x2F8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x6C0(sp)
    sw v1, 0x508(sp)
    swc1 $f0, 0x6C8(sp)
    sw v0, 0x50C(sp)
    ld a1, 0x508(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x69E8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6C0(sp)
    lwc1 $f0, 0x6C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3A8(sp)
    jal func_00116E70
    swc1 $f0, 0x3B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4580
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
    ld a0, 0x300(v1)
    lwc1 $f0, 0x308(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x6B0(sp)
    sw v1, 0x500(sp)
    swc1 $f0, 0x6B8(sp)
    sw v0, 0x504(sp)
    ld a1, 0x500(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x69D8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6B0(sp)
    lwc1 $f0, 0x6B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x398(sp)
    jal func_00116E70
    swc1 $f0, 0x3A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x398
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4420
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
    ld a0, 0x310(v1)
    lwc1 $f0, 0x318(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x6A0(sp)
    sw v1, 0x4F8(sp)
    swc1 $f0, 0x6A8(sp)
    sw v0, 0x4FC(sp)
    ld a1, 0x4F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x69C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6A0(sp)
    lwc1 $f0, 0x6A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x388(sp)
    jal func_00116E70
    swc1 $f0, 0x390(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x388
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x42C0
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
    ld a0, 0x320(v1)
    lwc1 $f0, 0x328(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x690(sp)
    sw v1, 0x4F0(sp)
    swc1 $f0, 0x698(sp)
    sw v0, 0x4F4(sp)
    ld a1, 0x4F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x69A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x690(sp)
    lwc1 $f0, 0x698(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x378(sp)
    jal func_00116E70
    swc1 $f0, 0x380(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x378
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4160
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
    ld a0, 0x330(v1)
    lwc1 $f0, 0x338(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x680(sp)
    sw v1, 0x4E8(sp)
    swc1 $f0, 0x688(sp)
    sw v0, 0x4EC(sp)
    ld a1, 0x4E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6980
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x680(sp)
    lwc1 $f0, 0x688(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x368(sp)
    jal func_00116E70
    swc1 $f0, 0x370(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x368
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x42C0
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
    ld a0, 0x340(v1)
    lwc1 $f0, 0x348(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x670(sp)
    sw v1, 0x4E0(sp)
    swc1 $f0, 0x678(sp)
    sw v0, 0x4E4(sp)
    ld a1, 0x4E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6968
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x670(sp)
    lwc1 $f0, 0x678(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x358(sp)
    jal func_00116E70
    swc1 $f0, 0x360(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x358
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x42C0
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
    ld a0, 0x350(v1)
    lwc1 $f0, 0x358(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x660(sp)
    sw v1, 0x4D8(sp)
    swc1 $f0, 0x668(sp)
    sw v0, 0x4DC(sp)
    ld a1, 0x4D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6950
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x660(sp)
    lwc1 $f0, 0x668(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x348(sp)
    jal func_00116E70
    swc1 $f0, 0x350(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x348
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x42C0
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
    ld a0, 0x360(v1)
    lwc1 $f0, 0x368(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x650(sp)
    sw v1, 0x4D0(sp)
    swc1 $f0, 0x658(sp)
    sw v0, 0x4D4(sp)
    ld a1, 0x4D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6930
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x650(sp)
    lwc1 $f0, 0x658(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x338(sp)
    jal func_00116E70
    swc1 $f0, 0x340(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x338
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x42C0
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
    ld a0, 0x370(v1)
    lwc1 $f0, 0x378(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x640(sp)
    sw v1, 0x4C8(sp)
    swc1 $f0, 0x648(sp)
    sw v0, 0x4CC(sp)
    ld a1, 0x4C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6910
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x640(sp)
    lwc1 $f0, 0x648(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x328(sp)
    jal func_00116E70
    swc1 $f0, 0x330(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x328
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x42C0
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
    ld a0, 0x380(v1)
    lwc1 $f0, 0x388(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x630(sp)
    sw v1, 0x4C0(sp)
    swc1 $f0, 0x638(sp)
    sw v0, 0x4C4(sp)
    ld a1, 0x4C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x68F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x630(sp)
    lwc1 $f0, 0x638(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x318(sp)
    jal func_00116E70
    swc1 $f0, 0x320(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x318
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x42C0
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
    ld a0, 0x390(v1)
    lwc1 $f0, 0x398(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x620(sp)
    sw v1, 0x4B8(sp)
    swc1 $f0, 0x628(sp)
    sw v0, 0x4BC(sp)
    ld a1, 0x4B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x68D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x620(sp)
    lwc1 $f0, 0x628(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x308(sp)
    jal func_00116E70
    swc1 $f0, 0x310(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x308
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x42C0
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
    ld a0, 0x3A0(v1)
    lwc1 $f0, 0x3A8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x610(sp)
    sw v1, 0x4B0(sp)
    swc1 $f0, 0x618(sp)
    sw v0, 0x4B4(sp)
    ld a1, 0x4B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x68B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x610(sp)
    lwc1 $f0, 0x618(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2F8(sp)
    jal func_00116E70
    swc1 $f0, 0x300(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2F8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4000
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
    ld a0, 0x3B0(v1)
    lwc1 $f0, 0x3B8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x600(sp)
    sw v1, 0x4A8(sp)
    swc1 $f0, 0x608(sp)
    sw v0, 0x4AC(sp)
    ld a1, 0x4A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6890
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x600(sp)
    lwc1 $f0, 0x608(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2E8(sp)
    jal func_00116E70
    swc1 $f0, 0x2F0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2E8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x3EA0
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
    ld a0, 0x3C0(v1)
    lwc1 $f0, 0x3C8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x5F0(sp)
    sw v1, 0x4A0(sp)
    swc1 $f0, 0x5F8(sp)
    sw v0, 0x4A4(sp)
    ld a1, 0x4A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6870
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5F0(sp)
    lwc1 $f0, 0x5F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2D8(sp)
    jal func_00116E70
    swc1 $f0, 0x2E0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2D8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x3D40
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
    ld a0, 0x3D0(v1)
    lwc1 $f0, 0x3D8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x5E0(sp)
    sw v1, 0x498(sp)
    swc1 $f0, 0x5E8(sp)
    sw v0, 0x49C(sp)
    ld a1, 0x498(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6858
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5E0(sp)
    lwc1 $f0, 0x5E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2C8(sp)
    jal func_00116E70
    swc1 $f0, 0x2D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x3D40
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
    ld a0, 0x3E0(v1)
    lwc1 $f0, 0x3E8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x5D0(sp)
    sw v1, 0x490(sp)
    swc1 $f0, 0x5D8(sp)
    sw v0, 0x494(sp)
    ld a1, 0x490(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6848
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5D0(sp)
    lwc1 $f0, 0x5D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2B8(sp)
    jal func_00116E70
    swc1 $f0, 0x2C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x3BE0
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
    ld a0, 0x3F0(v1)
    lwc1 $f0, 0x3F8(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x5C0(sp)
    sw v1, 0x488(sp)
    swc1 $f0, 0x5C8(sp)
    sw v0, 0x48C(sp)
    ld a1, 0x488(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6838
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5C0(sp)
    lwc1 $f0, 0x5C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2A8(sp)
    jal func_00116E70
    swc1 $f0, 0x2B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x4F20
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
    ld a0, 0x400(v1)
    lwc1 $f0, 0x408(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x5B0(sp)
    sw v1, 0x480(sp)
    swc1 $f0, 0x5B8(sp)
    sw v0, 0x484(sp)
    ld a1, 0x480(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6820
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5B0(sp)
    lwc1 $f0, 0x5B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x298(sp)
    jal func_00116E70
    swc1 $f0, 0x2A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x298
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x5080
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x6AA0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00353694
    addiu s1, sp, 0x170
    b L003536B0
    daddu s1, zero, zero
L00353694:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x66A8
    jal func_00681140
    addiu a3, a3, -0x6AA0
L003536B0:
    beql s1, zero, L003536D0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003536D0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x410(v1)
    lwc1 $f0, 0x418(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x5A0(sp)
    sw v1, 0x478(sp)
    swc1 $f0, 0x5A8(sp)
    sw v0, 0x47C(sp)
    ld a1, 0x478(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x6800
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x5A0(sp)
    lwc1 $f0, 0x5A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x288(sp)
    jal func_00116E70
    swc1 $f0, 0x290(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x288
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x5080
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x6AA0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0035378C
    addiu s1, sp, 0x130
    b L003537A8
    daddu s1, zero, zero
L0035378C:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x66A8
    jal func_00681140
    addiu a3, a3, -0x6AA0
L003537A8:
    beql s1, zero, L003537C8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003537C8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x420(v1)
    lwc1 $f0, 0x428(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x590(sp)
    sw v1, 0x470(sp)
    swc1 $f0, 0x598(sp)
    sw v0, 0x474(sp)
    ld a1, 0x470(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x67E0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x590(sp)
    lwc1 $f0, 0x598(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x278(sp)
    jal func_00116E70
    swc1 $f0, 0x280(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x278
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x5080
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x6AA0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00353884
    addiu s1, sp, 0xF0
    b L003538A0
    daddu s1, zero, zero
L00353884:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x66A8
    jal func_00681140
    addiu a3, a3, -0x6AA0
L003538A0:
    beql s1, zero, L003538C0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003538C0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x430(v1)
    lwc1 $f0, 0x438(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x580(sp)
    sw v1, 0x468(sp)
    swc1 $f0, 0x588(sp)
    sw v0, 0x46C(sp)
    ld a1, 0x468(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x67C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x580(sp)
    lwc1 $f0, 0x588(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x268(sp)
    jal func_00116E70
    swc1 $f0, 0x270(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x268
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x5080
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x6AA0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0035397C
    addiu s1, sp, 0xB0
    b L00353998
    daddu s1, zero, zero
L0035397C:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x66A8
    jal func_00681140
    addiu a3, a3, -0x6AA0
L00353998:
    beql s1, zero, L003539B8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003539B8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x440(v1)
    lwc1 $f0, 0x448(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x570(sp)
    sw v1, 0x460(sp)
    swc1 $f0, 0x578(sp)
    sw v0, 0x464(sp)
    ld a1, 0x460(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x67B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x570(sp)
    lwc1 $f0, 0x578(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x258(sp)
    jal func_00116E70
    swc1 $f0, 0x260(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x258
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x5080
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x6AA0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00353A74
    addiu s1, sp, 0x70
    b L00353A90
    daddu s1, zero, zero
L00353A74:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x66A8
    jal func_00681140
    addiu a3, a3, -0x6AA0
L00353A90:
    beql s1, zero, L00353AB0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00353AB0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x450(v1)
    lwc1 $f0, 0x458(v0)
    lw s0, 0x230(sp)
    lw v1, 0x23C(sp)
    lw v0, 0x240(sp)
    sd a0, 0x560(sp)
    sw v1, 0x458(sp)
    swc1 $f0, 0x568(sp)
    sw v0, 0x45C(sp)
    ld a1, 0x458(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x67A8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x560(sp)
    lwc1 $f0, 0x568(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x248(sp)
    jal func_00116E70
    swc1 $f0, 0x250(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x248
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x35
    daddu a0, s0, zero
    addiu a1, a1, 0x5080
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, -0x6AA0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00353B6C
    addiu s1, sp, 0x30
    b L00353B88
    daddu s1, zero, zero
L00353B6C:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, -0x66A8
    jal func_00681140
    addiu a3, a3, -0x6AA0
L00353B88:
    beql s1, zero, L00353BA8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00353BA8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0x238
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x790
}
#pragma schedule on
/* CConverse_SqRegisterClass was func_00352350 (address 0x00352350); evidence: analysis/naming/names.csv */
