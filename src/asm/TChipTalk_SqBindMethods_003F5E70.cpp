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
extern "C" void TChipTalk_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void TChipTalk_SqBindMethods(void) {
    addiu sp, sp, -0x4E0
    lui v0, 0x7F
    sd ra, 0x20(sp)
    addiu v0, v0, 0x5800
    sq s1, 0x10(sp)
    addiu a0, sp, 0x2F8
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x2F0
    sw v0, 0x2F4(sp)
    jal SquirrelObject_Construct
    sw v1, 0x2F0(sp)
    lw a1, 0x2F0(sp)
    addiu a0, sp, 0x4D0
    lw a2, 0x2F4(sp)
    daddu a3, zero, zero
    jal TChipTalk_SqRegisterClassType
    sw zero, 0x304(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x4D0
    addiu a0, sp, 0x4D0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x2FC(sp)
    ldl a1, 0x303(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x3F
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x4C0
    addiu a1, a1, 0x6C40
    addiu a2, a2, 0x5968
    jal CreateFunction
    addiu a3, a3, 0x5978
    addiu a0, sp, 0x4C0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x33B0(v1)
    lwc1 $f0, 0x33B8(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x4B0(sp)
    sw v1, 0x408(sp)
    swc1 $f0, 0x4B8(sp)
    sw v0, 0x40C(sp)
    ld a1, 0x408(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x5980
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4B0(sp)
    lwc1 $f0, 0x4B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x3A8(sp)
    jal func_00116E70
    swc1 $f0, 0x3B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x3A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F5FC0
    addiu s1, sp, 0x2B0
    b L003F5FDC
    daddu s1, zero, zero
L003F5FC0:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F5FDC:
    beql s1, zero, L003F5FFC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F5FFC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x33C0(v1)
    lwc1 $f0, 0x33C8(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x4A0(sp)
    sw v1, 0x400(sp)
    swc1 $f0, 0x4A8(sp)
    sw v0, 0x404(sp)
    ld a1, 0x400(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x5990
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x4A0(sp)
    lwc1 $f0, 0x4A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x398(sp)
    jal func_00116E70
    swc1 $f0, 0x3A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x398
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F60B8
    addiu s1, sp, 0x270
    b L003F60D4
    daddu s1, zero, zero
L003F60B8:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F60D4:
    beql s1, zero, L003F60F4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F60F4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x33D0(v1)
    lwc1 $f0, 0x33D8(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x490(sp)
    sw v1, 0x3F8(sp)
    swc1 $f0, 0x498(sp)
    sw v0, 0x3FC(sp)
    ld a1, 0x3F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x59A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x490(sp)
    lwc1 $f0, 0x498(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x388(sp)
    jal func_00116E70
    swc1 $f0, 0x390(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x388
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F61B0
    addiu s1, sp, 0x230
    b L003F61CC
    daddu s1, zero, zero
L003F61B0:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F61CC:
    beql s1, zero, L003F61EC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F61EC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x33E0(v1)
    lwc1 $f0, 0x33E8(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x480(sp)
    sw v1, 0x3F0(sp)
    swc1 $f0, 0x488(sp)
    sw v0, 0x3F4(sp)
    ld a1, 0x3F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x59B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x480(sp)
    lwc1 $f0, 0x488(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x378(sp)
    jal func_00116E70
    swc1 $f0, 0x380(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x378
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F62A8
    addiu s1, sp, 0x1F0
    b L003F62C4
    daddu s1, zero, zero
L003F62A8:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F62C4:
    beql s1, zero, L003F62E4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F62E4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x33F0(v1)
    lwc1 $f0, 0x33F8(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x470(sp)
    sw v1, 0x3E8(sp)
    swc1 $f0, 0x478(sp)
    sw v0, 0x3EC(sp)
    ld a1, 0x3E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x59C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x470(sp)
    lwc1 $f0, 0x478(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x368(sp)
    jal func_00116E70
    swc1 $f0, 0x370(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x368
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F63A0
    addiu s1, sp, 0x1B0
    b L003F63BC
    daddu s1, zero, zero
L003F63A0:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F63BC:
    beql s1, zero, L003F63DC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F63DC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3400(v1)
    lwc1 $f0, 0x3408(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x460(sp)
    sw v1, 0x3E0(sp)
    swc1 $f0, 0x468(sp)
    sw v0, 0x3E4(sp)
    ld a1, 0x3E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x59D8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x460(sp)
    lwc1 $f0, 0x468(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x358(sp)
    jal func_00116E70
    swc1 $f0, 0x360(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x358
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F6498
    addiu s1, sp, 0x170
    b L003F64B4
    daddu s1, zero, zero
L003F6498:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F64B4:
    beql s1, zero, L003F64D4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F64D4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3410(v1)
    lwc1 $f0, 0x3418(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x450(sp)
    sw v1, 0x3D8(sp)
    swc1 $f0, 0x458(sp)
    sw v0, 0x3DC(sp)
    ld a1, 0x3D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x59E8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x450(sp)
    lwc1 $f0, 0x458(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x348(sp)
    jal func_00116E70
    swc1 $f0, 0x350(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x348
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F6590
    addiu s1, sp, 0x130
    b L003F65AC
    daddu s1, zero, zero
L003F6590:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F65AC:
    beql s1, zero, L003F65CC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F65CC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3420(v1)
    lwc1 $f0, 0x3428(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x440(sp)
    sw v1, 0x3D0(sp)
    swc1 $f0, 0x448(sp)
    sw v0, 0x3D4(sp)
    ld a1, 0x3D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x59F8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x440(sp)
    lwc1 $f0, 0x448(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x338(sp)
    jal func_00116E70
    swc1 $f0, 0x340(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x338
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F6688
    addiu s1, sp, 0xF0
    b L003F66A4
    daddu s1, zero, zero
L003F6688:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F66A4:
    beql s1, zero, L003F66C4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F66C4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3430(v1)
    lwc1 $f0, 0x3438(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x430(sp)
    sw v1, 0x3C8(sp)
    swc1 $f0, 0x438(sp)
    sw v0, 0x3CC(sp)
    ld a1, 0x3C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x5A08
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x430(sp)
    lwc1 $f0, 0x438(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x328(sp)
    jal func_00116E70
    swc1 $f0, 0x330(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x328
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F6780
    addiu s1, sp, 0xB0
    b L003F679C
    daddu s1, zero, zero
L003F6780:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F679C:
    beql s1, zero, L003F67BC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F67BC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3440(v1)
    lwc1 $f0, 0x3448(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x420(sp)
    sw v1, 0x3C0(sp)
    swc1 $f0, 0x428(sp)
    sw v0, 0x3C4(sp)
    ld a1, 0x3C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x5A10
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x420(sp)
    lwc1 $f0, 0x428(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x318(sp)
    jal func_00116E70
    swc1 $f0, 0x320(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x318
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F6878
    addiu s1, sp, 0x70
    b L003F6894
    daddu s1, zero, zero
L003F6878:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F6894:
    beql s1, zero, L003F68B4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F68B4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3450(v1)
    lwc1 $f0, 0x3458(v0)
    lw s0, 0x2F0(sp)
    lw v1, 0x2FC(sp)
    lw v0, 0x300(sp)
    sd a0, 0x410(sp)
    sw v1, 0x3B8(sp)
    swc1 $f0, 0x418(sp)
    sw v0, 0x3BC(sp)
    ld a1, 0x3B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x5A18
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x410(sp)
    lwc1 $f0, 0x418(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x308(sp)
    jal func_00116E70
    swc1 $f0, 0x310(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x308
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x3F
    daddu a0, s0, zero
    addiu a1, a1, 0x69E0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x5978(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L003F6970
    addiu s1, sp, 0x30
    b L003F698C
    daddu s1, zero, zero
L003F6970:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x5B68
    jal func_00681140
    addiu a3, a3, 0x5978
L003F698C:
    beql s1, zero, L003F69AC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L003F69AC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0x2F8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x4E0
}
#pragma schedule on
/* TChipTalk_SqBindMethods was func_003F5E70 (address 0x003F5E70); evidence: analysis/naming/names.csv */
