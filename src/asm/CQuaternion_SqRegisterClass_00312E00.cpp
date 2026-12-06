/* ASM FALLBACK: contains ldl/ldr unaligned 8-byte loads (by-value struct copies) that C cannot be relied on to reproduce */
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
extern "C" void CQuaternion_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void CQuaternion_SqRegisterClass(void) {
    addiu sp, sp, -0x590
    lui v0, 0x7D
    sd ra, 0x20(sp)
    addiu v0, v0, 0x2FE8
    sq s1, 0x10(sp)
    addiu a0, sp, 0x138
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x130
    sw v0, 0x134(sp)
    jal SquirrelObject_Construct
    sw v1, 0x130(sp)
    lw a1, 0x130(sp)
    addiu a0, sp, 0x570
    lw a2, 0x134(sp)
    daddu a3, zero, zero
    jal CQuaternion_SqRegisterClassType
    sw zero, 0x144(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x570
    addiu a0, sp, 0x570
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    lw s0, 0x130(sp)
    sw v1, 0x3B8(sp)
    sw v0, 0x3BC(sp)
    ld a1, 0x3B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2FF8
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, 0x2470
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x58C(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x58C
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x5290
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    lw s0, 0x130(sp)
    sw v1, 0x3B0(sp)
    sw v0, 0x3B4(sp)
    ld a1, 0x3B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3008
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, 0x2480
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x588(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x588
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x5290
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    ldr a1, 0x13C(sp)
    ldl a1, 0x143(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x31
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x560
    addiu a1, a1, 0x5400
    addiu a2, a2, 0x3010
    jal CreateFunction
    addiu a3, a3, 0x3020
    addiu a0, sp, 0x560
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x9A8(v1)
    lwc1 $f0, -0x9A0(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x550(sp)
    sw v1, 0x3A8(sp)
    swc1 $f0, 0x558(sp)
    sw v0, 0x3AC(sp)
    ld a1, 0x3A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3028
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x550(sp)
    lwc1 $f0, 0x558(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2C8(sp)
    jal func_00116E70
    swc1 $f0, 0x2D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x5130
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x3030(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00313060
    addiu s1, sp, 0xF0
    b L0031307C
    daddu s1, zero, zero
L00313060:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x3318
    jal func_00681140
    addiu a3, a3, 0x3030
L0031307C:
    beql s1, zero, L0031309C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0031309C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x998(v1)
    lwc1 $f0, -0x990(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x540(sp)
    sw v1, 0x3A0(sp)
    swc1 $f0, 0x548(sp)
    sw v0, 0x3A4(sp)
    ld a1, 0x3A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3038
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x540(sp)
    lwc1 $f0, 0x548(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2B8(sp)
    jal func_00116E70
    swc1 $f0, 0x2C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x5130
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x3040(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00313158
    addiu s1, sp, 0xB0
    b L00313174
    daddu s1, zero, zero
L00313158:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x3318
    jal func_00681140
    addiu a3, a3, 0x3040
L00313174:
    beql s1, zero, L00313194
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00313194:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x988(v1)
    lwc1 $f0, -0x980(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x530(sp)
    sw v1, 0x398(sp)
    swc1 $f0, 0x538(sp)
    sw v0, 0x39C(sp)
    ld a1, 0x398(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3048
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x530(sp)
    lwc1 $f0, 0x538(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2A8(sp)
    jal func_00116E70
    swc1 $f0, 0x2B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4FD0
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
    ld a0, -0x978(v1)
    lwc1 $f0, -0x970(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x520(sp)
    sw v1, 0x390(sp)
    swc1 $f0, 0x528(sp)
    sw v0, 0x394(sp)
    ld a1, 0x390(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3050
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x520(sp)
    lwc1 $f0, 0x528(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x298(sp)
    jal func_00116E70
    swc1 $f0, 0x2A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x298
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4E70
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
    ld a0, -0x968(v1)
    lwc1 $f0, -0x960(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x510(sp)
    sw v1, 0x388(sp)
    swc1 $f0, 0x518(sp)
    sw v0, 0x38C(sp)
    ld a1, 0x388(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3058
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x510(sp)
    lwc1 $f0, 0x518(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x288(sp)
    jal func_00116E70
    swc1 $f0, 0x290(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x288
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4E70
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
    ld a0, -0x958(v1)
    lwc1 $f0, -0x950(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x500(sp)
    sw v1, 0x380(sp)
    swc1 $f0, 0x508(sp)
    sw v0, 0x384(sp)
    ld a1, 0x380(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3060
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x500(sp)
    lwc1 $f0, 0x508(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x278(sp)
    jal func_00116E70
    swc1 $f0, 0x280(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x278
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x5130
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x3020(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0031343C
    addiu s1, sp, 0x70
    b L00313458
    daddu s1, zero, zero
L0031343C:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x3318
    jal func_00681140
    addiu a3, a3, 0x3020
L00313458:
    beql s1, zero, L00313478
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00313478:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x948(v1)
    lwc1 $f0, -0x940(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x4F0(sp)
    sw v1, 0x378(sp)
    swc1 $f0, 0x4F8(sp)
    sw v0, 0x37C(sp)
    ld a1, 0x378(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3068
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4F0(sp)
    lwc1 $f0, 0x4F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x268(sp)
    jal func_00116E70
    swc1 $f0, 0x270(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x268
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x5130
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x3020(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00313534
    addiu s1, sp, 0x30
    b L00313550
    daddu s1, zero, zero
L00313534:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x3318
    jal func_00681140
    addiu a3, a3, 0x3020
L00313550:
    beql s1, zero, L00313570
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00313570:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x938(v1)
    lwc1 $f0, -0x930(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x4E0(sp)
    sw v1, 0x370(sp)
    swc1 $f0, 0x4E8(sp)
    sw v0, 0x374(sp)
    ld a1, 0x370(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3070
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4E0(sp)
    lwc1 $f0, 0x4E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x258(sp)
    jal func_00116E70
    swc1 $f0, 0x260(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x258
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4D10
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
    ld a0, -0x928(v1)
    lwc1 $f0, -0x920(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x4D0(sp)
    sw v1, 0x368(sp)
    swc1 $f0, 0x4D8(sp)
    sw v0, 0x36C(sp)
    ld a1, 0x368(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3078
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4D0(sp)
    lwc1 $f0, 0x4D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x248(sp)
    jal func_00116E70
    swc1 $f0, 0x250(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x248
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4BB0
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
    ld a0, -0x918(v1)
    lwc1 $f0, -0x910(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x4C0(sp)
    sw v1, 0x360(sp)
    swc1 $f0, 0x4C8(sp)
    sw v0, 0x364(sp)
    ld a1, 0x360(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3088
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4C0(sp)
    lwc1 $f0, 0x4C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x238(sp)
    jal func_00116E70
    swc1 $f0, 0x240(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x238
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4A50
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
    ld a0, -0x908(v1)
    lwc1 $f0, -0x900(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x4B0(sp)
    sw v1, 0x358(sp)
    swc1 $f0, 0x4B8(sp)
    sw v0, 0x35C(sp)
    ld a1, 0x358(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3098
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4B0(sp)
    lwc1 $f0, 0x4B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x228(sp)
    jal func_00116E70
    swc1 $f0, 0x230(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x228
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4D10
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
    ld a0, -0x8F8(v1)
    lwc1 $f0, -0x8F0(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x4A0(sp)
    sw v1, 0x350(sp)
    swc1 $f0, 0x4A8(sp)
    sw v0, 0x354(sp)
    ld a1, 0x350(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4A0(sp)
    lwc1 $f0, 0x4A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x218(sp)
    jal func_00116E70
    swc1 $f0, 0x220(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x218
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x48F0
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
    ld a0, -0x8E8(v1)
    lwc1 $f0, -0x8E0(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x490(sp)
    sw v1, 0x348(sp)
    swc1 $f0, 0x498(sp)
    sw v0, 0x34C(sp)
    ld a1, 0x348(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30A8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x490(sp)
    lwc1 $f0, 0x498(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x208(sp)
    jal func_00116E70
    swc1 $f0, 0x210(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x208
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4A50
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
    ld a0, -0x8D8(v1)
    lwc1 $f0, -0x8D0(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x480(sp)
    sw v1, 0x340(sp)
    swc1 $f0, 0x488(sp)
    sw v0, 0x344(sp)
    ld a1, 0x340(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x480(sp)
    lwc1 $f0, 0x488(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1F8(sp)
    jal func_00116E70
    swc1 $f0, 0x200(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1F8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4A50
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
    ld a0, -0x8C8(v1)
    lwc1 $f0, -0x8C0(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x470(sp)
    sw v1, 0x338(sp)
    swc1 $f0, 0x478(sp)
    sw v0, 0x33C(sp)
    ld a1, 0x338(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30B8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x470(sp)
    lwc1 $f0, 0x478(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1E8(sp)
    jal func_00116E70
    swc1 $f0, 0x1F0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1E8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4BB0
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
    ld a0, -0x8B8(v1)
    lwc1 $f0, -0x8B0(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x460(sp)
    sw v1, 0x330(sp)
    swc1 $f0, 0x468(sp)
    sw v0, 0x334(sp)
    ld a1, 0x330(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x460(sp)
    lwc1 $f0, 0x468(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1D8(sp)
    jal func_00116E70
    swc1 $f0, 0x1E0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1D8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4790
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
    ld a0, -0x8A8(v1)
    lwc1 $f0, -0x8A0(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x450(sp)
    sw v1, 0x328(sp)
    swc1 $f0, 0x458(sp)
    sw v0, 0x32C(sp)
    ld a1, 0x328(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30C8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x450(sp)
    lwc1 $f0, 0x458(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1C8(sp)
    jal func_00116E70
    swc1 $f0, 0x1D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4790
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
    ld a0, -0x898(v1)
    lwc1 $f0, -0x890(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x440(sp)
    sw v1, 0x320(sp)
    swc1 $f0, 0x448(sp)
    sw v0, 0x324(sp)
    ld a1, 0x320(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30D8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x440(sp)
    lwc1 $f0, 0x448(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1B8(sp)
    jal func_00116E70
    swc1 $f0, 0x1C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4D10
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
    ld a0, -0x888(v1)
    lwc1 $f0, -0x880(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x430(sp)
    sw v1, 0x318(sp)
    swc1 $f0, 0x438(sp)
    sw v0, 0x31C(sp)
    ld a1, 0x318(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30E8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x430(sp)
    lwc1 $f0, 0x438(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1A8(sp)
    jal func_00116E70
    swc1 $f0, 0x1B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4A50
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
    ld a0, -0x878(v1)
    lwc1 $f0, -0x870(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x420(sp)
    sw v1, 0x310(sp)
    swc1 $f0, 0x428(sp)
    sw v0, 0x314(sp)
    ld a1, 0x310(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x30F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x420(sp)
    lwc1 $f0, 0x428(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x198(sp)
    jal func_00116E70
    swc1 $f0, 0x1A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x198
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4BB0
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
    ld a0, -0x868(v1)
    lwc1 $f0, -0x860(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x410(sp)
    sw v1, 0x308(sp)
    swc1 $f0, 0x418(sp)
    sw v0, 0x30C(sp)
    ld a1, 0x308(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3100
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x410(sp)
    lwc1 $f0, 0x418(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x188(sp)
    jal func_00116E70
    swc1 $f0, 0x190(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x188
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4630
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
    ld a0, -0x858(v1)
    lwc1 $f0, -0x850(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x400(sp)
    sw v1, 0x300(sp)
    swc1 $f0, 0x408(sp)
    sw v0, 0x304(sp)
    ld a1, 0x300(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3108
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x400(sp)
    lwc1 $f0, 0x408(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x178(sp)
    jal func_00116E70
    swc1 $f0, 0x180(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x178
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4BB0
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
    ld a0, -0x848(v1)
    lwc1 $f0, -0x840(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x3F0(sp)
    sw v1, 0x2F8(sp)
    swc1 $f0, 0x3F8(sp)
    sw v0, 0x2FC(sp)
    ld a1, 0x2F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3118
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3F0(sp)
    lwc1 $f0, 0x3F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x168(sp)
    jal func_00116E70
    swc1 $f0, 0x170(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x168
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4D10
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
    ld a0, -0x838(v1)
    lwc1 $f0, -0x830(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x3E0(sp)
    sw v1, 0x2F0(sp)
    swc1 $f0, 0x3E8(sp)
    sw v0, 0x2F4(sp)
    ld a1, 0x2F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3128
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3E0(sp)
    lwc1 $f0, 0x3E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x158(sp)
    jal func_00116E70
    swc1 $f0, 0x160(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x158
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x44D0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    lw s0, 0x130(sp)
    sw v1, 0x2E8(sp)
    sw v0, 0x2EC(sp)
    ld a1, 0x2E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3138
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, 0x2920
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x584(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x584
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4460
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    ldr a1, 0x13C(sp)
    ldl a1, 0x143(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x31
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x3D0
    addiu a1, a1, 0x63B0
    addiu a2, a2, 0x3140
    jal CreateFunction
    addiu a3, a3, 0x3020
    addiu a0, sp, 0x3D0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    lw s0, 0x130(sp)
    sw v1, 0x2E0(sp)
    sw v0, 0x2E4(sp)
    ld a1, 0x2E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3150
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, 0x2B00
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x580(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x580
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x43F0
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
    ld a0, -0x828(v1)
    lwc1 $f0, -0x820(v0)
    lw s0, 0x130(sp)
    lw v1, 0x13C(sp)
    lw v0, 0x140(sp)
    sd a0, 0x3C0(sp)
    sw v1, 0x2D8(sp)
    swc1 $f0, 0x3C8(sp)
    sw v0, 0x2DC(sp)
    ld a1, 0x2D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3168
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3C0(sp)
    lwc1 $f0, 0x3C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x148(sp)
    jal func_00116E70
    swc1 $f0, 0x150(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x148
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x31
    daddu a0, s0, zero
    addiu a1, a1, 0x4290
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0x138
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x590
}
#pragma schedule on
/* CQuaternion_SqRegisterClass was func_00312E00 (address 0x00312E00); evidence: analysis/naming/names.csv */
