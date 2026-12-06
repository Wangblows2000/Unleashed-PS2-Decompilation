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
extern "C" void MovieInitializeParameter_SqRegisterClass(void);
extern "C" void MovieManager_SqRegisterClassType(void);
extern "C" void func_0023FA00(void);
extern "C" void func_0023FA60(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void MovieManager_SqRegisterClass(void) {
    addiu sp, sp, -0x830
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    jal MovieInitializeParameter_SqRegisterClass
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    lui v0, 0x7C
    addiu v0, v0, 0x7478
    addiu a0, sp, 0x438
    sw v0, 0x434(sp)
    addiu s0, sp, 0x430
    jal SquirrelObject_Construct
    sw v1, 0x430(sp)
    lw a1, 0x430(sp)
    addiu a0, sp, 0x820
    lw a2, 0x434(sp)
    daddu a3, zero, zero
    jal MovieManager_SqRegisterClassType
    sw zero, 0x444(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x820
    addiu a0, sp, 0x820
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x43C(sp)
    ldl a1, 0x443(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x24
    lui a2, 0x7C
    lui a3, 0x7C
    addiu a0, sp, 0x810
    addiu a1, a1, -0x1940
    addiu a2, a2, 0x73D0
    jal CreateFunction
    addiu a3, a3, 0x73E0
    addiu a0, sp, 0x810
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2C30(v1)
    lwc1 $f0, -0x2C28(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x800(sp)
    sw v1, 0x688(sp)
    swc1 $f0, 0x808(sp)
    sw v0, 0x68C(sp)
    ld a1, 0x688(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7488
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x800(sp)
    lwc1 $f0, 0x808(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x5C0(sp)
    jal func_00116E70
    swc1 $f0, 0x5C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x5C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x1BD0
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
    ld a0, -0x2C20(v1)
    lwc1 $f0, -0x2C18(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x7F0(sp)
    sw v1, 0x680(sp)
    swc1 $f0, 0x7F8(sp)
    sw v0, 0x684(sp)
    ld a1, 0x680(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7498
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x7F0(sp)
    lwc1 $f0, 0x7F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x5B0(sp)
    jal func_00116E70
    swc1 $f0, 0x5B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x5B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x1BD0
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
    ld a0, -0x2C10(v1)
    lwc1 $f0, -0x2C08(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x7E0(sp)
    sw v1, 0x678(sp)
    swc1 $f0, 0x7E8(sp)
    sw v0, 0x67C(sp)
    ld a1, 0x678(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x7E0(sp)
    lwc1 $f0, 0x7E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x5A0(sp)
    jal func_00116E70
    swc1 $f0, 0x5A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x5A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x1D30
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
    ld a0, -0x2C00(v1)
    lwc1 $f0, -0x2BF8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x7D0(sp)
    sw v1, 0x670(sp)
    swc1 $f0, 0x7D8(sp)
    sw v0, 0x674(sp)
    ld a1, 0x670(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x7D0(sp)
    lwc1 $f0, 0x7D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x590(sp)
    jal func_00116E70
    swc1 $f0, 0x598(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x590
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x1E90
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
    ld a0, -0x2BF0(v1)
    lwc1 $f0, -0x2BE8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x7C0(sp)
    sw v1, 0x668(sp)
    swc1 $f0, 0x7C8(sp)
    sw v0, 0x66C(sp)
    ld a1, 0x668(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74B8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x7C0(sp)
    lwc1 $f0, 0x7C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x580(sp)
    jal func_00116E70
    swc1 $f0, 0x588(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x580
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x1E90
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
    ld a0, -0x2BE0(v1)
    lwc1 $f0, -0x2BD8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x7B0(sp)
    sw v1, 0x660(sp)
    swc1 $f0, 0x7B8(sp)
    sw v0, 0x664(sp)
    ld a1, 0x660(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x7B0(sp)
    lwc1 $f0, 0x7B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x570(sp)
    jal func_00116E70
    swc1 $f0, 0x578(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x570
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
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
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2BD0(v1)
    lwc1 $f0, -0x2BC8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x7A0(sp)
    sw v1, 0x658(sp)
    swc1 $f0, 0x7A8(sp)
    sw v0, 0x65C(sp)
    ld a1, 0x658(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74C8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x7A0(sp)
    lwc1 $f0, 0x7A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x560(sp)
    jal func_00116E70
    swc1 $f0, 0x568(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x560
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x1BD0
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
    ld a0, -0x2BC0(v1)
    lwc1 $f0, -0x2BB8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x790(sp)
    sw v1, 0x650(sp)
    swc1 $f0, 0x798(sp)
    sw v0, 0x654(sp)
    ld a1, 0x650(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x790(sp)
    lwc1 $f0, 0x798(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x550(sp)
    jal func_00116E70
    swc1 $f0, 0x558(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x550
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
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
    ld a0, -0x2BB0(v1)
    lwc1 $f0, -0x2BA8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x780(sp)
    sw v1, 0x648(sp)
    swc1 $f0, 0x788(sp)
    sw v0, 0x64C(sp)
    ld a1, 0x648(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74D8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x780(sp)
    lwc1 $f0, 0x788(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x540(sp)
    jal func_00116E70
    swc1 $f0, 0x548(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x540
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023CDB4
    addiu s1, sp, 0x3F0
    b L0023CDD0
    daddu s1, zero, zero
L0023CDB4:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023CDD0:
    beql s1, zero, L0023CDF0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023CDF0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2BA0(v1)
    lwc1 $f0, -0x2B98(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x770(sp)
    sw v1, 0x640(sp)
    swc1 $f0, 0x778(sp)
    sw v0, 0x644(sp)
    ld a1, 0x640(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74E8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x770(sp)
    lwc1 $f0, 0x778(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x530(sp)
    jal func_00116E70
    swc1 $f0, 0x538(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x530
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023CEAC
    addiu s1, sp, 0x3B0
    b L0023CEC8
    daddu s1, zero, zero
L0023CEAC:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023CEC8:
    beql s1, zero, L0023CEE8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023CEE8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B90(v1)
    lwc1 $f0, -0x2B88(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x760(sp)
    sw v1, 0x638(sp)
    swc1 $f0, 0x768(sp)
    sw v0, 0x63C(sp)
    ld a1, 0x638(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x760(sp)
    lwc1 $f0, 0x768(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x520(sp)
    jal func_00116E70
    swc1 $f0, 0x528(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x520
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023CFA4
    addiu s1, sp, 0x370
    b L0023CFC0
    daddu s1, zero, zero
L0023CFA4:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023CFC0:
    beql s1, zero, L0023CFE0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023CFE0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B80(v1)
    lwc1 $f0, -0x2B78(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x750(sp)
    sw v1, 0x630(sp)
    swc1 $f0, 0x758(sp)
    sw v0, 0x634(sp)
    ld a1, 0x630(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x74F8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x750(sp)
    lwc1 $f0, 0x758(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x510(sp)
    jal func_00116E70
    swc1 $f0, 0x518(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x510
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D09C
    addiu s1, sp, 0x330
    b L0023D0B8
    daddu s1, zero, zero
L0023D09C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D0B8:
    beql s1, zero, L0023D0D8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D0D8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B70(v1)
    lwc1 $f0, -0x2B68(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x740(sp)
    sw v1, 0x628(sp)
    swc1 $f0, 0x748(sp)
    sw v0, 0x62C(sp)
    ld a1, 0x628(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7500
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x740(sp)
    lwc1 $f0, 0x748(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x500(sp)
    jal func_00116E70
    swc1 $f0, 0x508(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x500
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D194
    addiu s1, sp, 0x2F0
    b L0023D1B0
    daddu s1, zero, zero
L0023D194:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D1B0:
    beql s1, zero, L0023D1D0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D1D0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B60(v1)
    lwc1 $f0, -0x2B58(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x730(sp)
    sw v1, 0x620(sp)
    swc1 $f0, 0x738(sp)
    sw v0, 0x624(sp)
    ld a1, 0x620(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7508
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x730(sp)
    lwc1 $f0, 0x738(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4F0(sp)
    jal func_00116E70
    swc1 $f0, 0x4F8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4F0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D28C
    addiu s1, sp, 0x2B0
    b L0023D2A8
    daddu s1, zero, zero
L0023D28C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D2A8:
    beql s1, zero, L0023D2C8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D2C8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B50(v1)
    lwc1 $f0, -0x2B48(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x720(sp)
    sw v1, 0x618(sp)
    swc1 $f0, 0x728(sp)
    sw v0, 0x61C(sp)
    ld a1, 0x618(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7518
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x720(sp)
    lwc1 $f0, 0x728(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4E0(sp)
    jal func_00116E70
    swc1 $f0, 0x4E8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4E0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D384
    addiu s1, sp, 0x270
    b L0023D3A0
    daddu s1, zero, zero
L0023D384:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D3A0:
    beql s1, zero, L0023D3C0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D3C0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B40(v1)
    lwc1 $f0, -0x2B38(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x710(sp)
    sw v1, 0x610(sp)
    swc1 $f0, 0x718(sp)
    sw v0, 0x614(sp)
    ld a1, 0x610(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7528
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x710(sp)
    lwc1 $f0, 0x718(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4D0(sp)
    jal func_00116E70
    swc1 $f0, 0x4D8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4D0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D47C
    addiu s1, sp, 0x230
    b L0023D498
    daddu s1, zero, zero
L0023D47C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D498:
    beql s1, zero, L0023D4B8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D4B8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B30(v1)
    lwc1 $f0, -0x2B28(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x700(sp)
    sw v1, 0x608(sp)
    swc1 $f0, 0x708(sp)
    sw v0, 0x60C(sp)
    ld a1, 0x608(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7538
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x700(sp)
    lwc1 $f0, 0x708(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4C0(sp)
    jal func_00116E70
    swc1 $f0, 0x4C8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4C0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D574
    addiu s1, sp, 0x1F0
    b L0023D590
    daddu s1, zero, zero
L0023D574:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D590:
    beql s1, zero, L0023D5B0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D5B0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B20(v1)
    lwc1 $f0, -0x2B18(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x6F0(sp)
    sw v1, 0x600(sp)
    swc1 $f0, 0x6F8(sp)
    sw v0, 0x604(sp)
    ld a1, 0x600(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7540
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6F0(sp)
    lwc1 $f0, 0x6F8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4B0(sp)
    jal func_00116E70
    swc1 $f0, 0x4B8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4B0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D66C
    addiu s1, sp, 0x1B0
    b L0023D688
    daddu s1, zero, zero
L0023D66C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D688:
    beql s1, zero, L0023D6A8
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D6A8:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B10(v1)
    lwc1 $f0, -0x2B08(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x6E0(sp)
    sw v1, 0x5F8(sp)
    swc1 $f0, 0x6E8(sp)
    sw v0, 0x5FC(sp)
    ld a1, 0x5F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7548
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6E0(sp)
    lwc1 $f0, 0x6E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x4A0(sp)
    jal func_00116E70
    swc1 $f0, 0x4A8(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x4A0
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D764
    addiu s1, sp, 0x170
    b L0023D780
    daddu s1, zero, zero
L0023D764:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D780:
    beql s1, zero, L0023D7A0
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D7A0:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2B00(v1)
    lwc1 $f0, -0x2AF8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x6D0(sp)
    sw v1, 0x5F0(sp)
    swc1 $f0, 0x6D8(sp)
    sw v0, 0x5F4(sp)
    ld a1, 0x5F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7550
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6D0(sp)
    lwc1 $f0, 0x6D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x490(sp)
    jal func_00116E70
    swc1 $f0, 0x498(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x490
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D85C
    addiu s1, sp, 0x130
    b L0023D878
    daddu s1, zero, zero
L0023D85C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D878:
    beql s1, zero, L0023D898
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D898:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2AF0(v1)
    lwc1 $f0, -0x2AE8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x6C0(sp)
    sw v1, 0x5E8(sp)
    swc1 $f0, 0x6C8(sp)
    sw v0, 0x5EC(sp)
    ld a1, 0x5E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7560
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6C0(sp)
    lwc1 $f0, 0x6C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x480(sp)
    jal func_00116E70
    swc1 $f0, 0x488(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x480
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023D954
    addiu s1, sp, 0xF0
    b L0023D970
    daddu s1, zero, zero
L0023D954:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023D970:
    beql s1, zero, L0023D990
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023D990:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2AE0(v1)
    lwc1 $f0, -0x2AD8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x6B0(sp)
    sw v1, 0x5E0(sp)
    swc1 $f0, 0x6B8(sp)
    sw v0, 0x5E4(sp)
    ld a1, 0x5E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7570
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6B0(sp)
    lwc1 $f0, 0x6B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x470(sp)
    jal func_00116E70
    swc1 $f0, 0x478(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x470
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023DA4C
    addiu s1, sp, 0xB0
    b L0023DA68
    daddu s1, zero, zero
L0023DA4C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023DA68:
    beql s1, zero, L0023DA88
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023DA88:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2AD0(v1)
    lwc1 $f0, -0x2AC8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x6A0(sp)
    sw v1, 0x5D8(sp)
    swc1 $f0, 0x6A8(sp)
    sw v0, 0x5DC(sp)
    ld a1, 0x5D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7580
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x6A0(sp)
    lwc1 $f0, 0x6A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x460(sp)
    jal func_00116E70
    swc1 $f0, 0x468(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x460
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023DB44
    addiu s1, sp, 0x70
    b L0023DB60
    daddu s1, zero, zero
L0023DB44:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023DB60:
    beql s1, zero, L0023DB80
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023DB80:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x2AC0(v1)
    lwc1 $f0, -0x2AB8(v0)
    lw s0, 0x430(sp)
    lw v1, 0x43C(sp)
    lw v0, 0x440(sp)
    sd a0, 0x690(sp)
    sw v1, 0x5D0(sp)
    swc1 $f0, 0x698(sp)
    sw v0, 0x5D4(sp)
    ld a1, 0x5D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7C
    daddu a0, s0, zero
    addiu a1, a1, 0x7590
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x690(sp)
    lwc1 $f0, 0x698(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x450(sp)
    jal func_00116E70
    swc1 $f0, 0x458(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x450
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x24
    daddu a0, s0, zero
    addiu a1, a1, -0x22B0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7C
    lb v1, 0x73E0(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L0023DC3C
    addiu s1, sp, 0x30
    b L0023DC58
    daddu s1, zero, zero
L0023DC3C:
    lui a2, 0x7C
    lui a3, 0x7C
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x76B8
    jal func_00681140
    addiu a3, a3, 0x73E0
L0023DC58:
    beql s1, zero, L0023DC78
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0023DC78:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L0023DD00
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0023DCF0
    nop
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, 0xE30
    lui v0, 0x88
    sw v1, 0xEFC(v0)
    lui a1, 0x24
    lui v0, 0x88
    lui a2, 0x88
    sb zero, 0xE78(v0)
    addiu a0, a0, 0xE70
    lui v0, 0x88
    addiu a1, a1, -0x4670
    sw zero, 0xE74(v0)
    addiu a2, a2, 0xE58
    lui v0, 0x88
    jal func_00539F80
    sb zero, 0xE70(v0)
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0023DCF0:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L0023DD00:
    lui a1, 0x7C
    addiu a1, a1, 0x75A0
    jal func_0023FA60
    daddu a2, zero, zero
    lui a1, 0x7C
    daddu a0, zero, zero
    jal func_0023FA00
    addiu a1, a1, 0x75B0
    lui a1, 0x7C
    addiu a0, zero, 0x1
    jal func_0023FA00
    addiu a1, a1, 0x75D0
    addiu a0, sp, 0x438
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x830
}
#pragma schedule on
/* MovieManager_SqRegisterClass was func_0023C740 (address 0x0023C740); evidence: analysis/naming/names.csv */
