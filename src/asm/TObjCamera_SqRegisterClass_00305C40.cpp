/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void sq_pushstring(void);
extern "C" void func_00116E70(void);
extern "C" void func_00117E60(void);
extern "C" void sq_setparamscheck(void);
extern "C" void func_00119B70(void);
extern "C" void sq_newslot(void);
extern "C" void sq_pushobject(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void TObjCamera_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void TObjCamera_SqRegisterClass(void) {
    addiu sp, sp, -0x1F0
    lui v0, 0x7D
    sd ra, 0x20(sp)
    addiu v0, v0, 0x26C0
    sq s1, 0x10(sp)
    addiu a0, sp, 0xB8
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0xB0
    sw v0, 0xB4(sp)
    jal SquirrelObject_Construct
    sw v1, 0xB0(sp)
    lw a1, 0xB0(sp)
    addiu a0, sp, 0x1E0
    lw a2, 0xB4(sp)
    daddu a3, zero, zero
    jal TObjCamera_SqRegisterClassType
    sw zero, 0xC4(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x1E0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xBC8(v1)
    lwc1 $f0, -0xBC0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x1D0(sp)
    sw v1, 0x168(sp)
    swc1 $f0, 0x1D8(sp)
    sw v0, 0x16C(sp)
    ld a1, 0x168(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x26D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x1D0(sp)
    lwc1 $f0, 0x1D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x128(sp)
    jal func_00116E70
    swc1 $f0, 0x130(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x128
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x30
    daddu a0, s0, zero
    addiu a1, a1, 0x68D0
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
    ld a0, -0xBB8(v1)
    lwc1 $f0, -0xBB0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x1C0(sp)
    sw v1, 0x160(sp)
    swc1 $f0, 0x1C8(sp)
    sw v0, 0x164(sp)
    ld a1, 0x160(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x26D8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x1C0(sp)
    lwc1 $f0, 0x1C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x118(sp)
    jal func_00116E70
    swc1 $f0, 0x120(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x118
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x30
    daddu a0, s0, zero
    addiu a1, a1, 0x6770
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
    ld a0, -0xBA8(v1)
    lwc1 $f0, -0xBA0(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x1B0(sp)
    sw v1, 0x158(sp)
    swc1 $f0, 0x1B8(sp)
    sw v0, 0x15C(sp)
    ld a1, 0x158(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x26E0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x1B0(sp)
    lwc1 $f0, 0x1B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x108(sp)
    jal func_00116E70
    swc1 $f0, 0x110(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x108
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x30
    daddu a0, s0, zero
    addiu a1, a1, 0x6610
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x2648(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00305E90
    addiu s1, sp, 0x70
    b L00305EAC
    daddu s1, zero, zero
L00305E90:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2798
    jal func_00681140
    addiu a3, a3, 0x2648
L00305EAC:
    beql s1, zero, L00305ECC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00305ECC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xB98(v1)
    lwc1 $f0, -0xB90(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x1A0(sp)
    sw v1, 0x150(sp)
    swc1 $f0, 0x1A8(sp)
    sw v0, 0x154(sp)
    ld a1, 0x150(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x26F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x1A0(sp)
    lwc1 $f0, 0x1A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xF8(sp)
    jal func_00116E70
    swc1 $f0, 0x100(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xF8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x30
    daddu a0, s0, zero
    addiu a1, a1, 0x6610
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x2648(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00305F88
    addiu s1, sp, 0x30
    b L00305FA4
    daddu s1, zero, zero
L00305F88:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x2798
    jal func_00681140
    addiu a3, a3, 0x2648
L00305FA4:
    beql s1, zero, L00305FC4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00305FC4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0xB88(v1)
    lwc1 $f0, -0xB80(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x190(sp)
    sw v1, 0x148(sp)
    swc1 $f0, 0x198(sp)
    sw v0, 0x14C(sp)
    ld a1, 0x148(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2708
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x190(sp)
    lwc1 $f0, 0x198(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xE8(sp)
    jal func_00116E70
    swc1 $f0, 0xF0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xE8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x30
    daddu a0, s0, zero
    addiu a1, a1, 0x64B0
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
    ld a0, -0xB78(v1)
    lwc1 $f0, -0xB70(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x180(sp)
    sw v1, 0x140(sp)
    swc1 $f0, 0x188(sp)
    sw v0, 0x144(sp)
    ld a1, 0x140(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2718
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x180(sp)
    lwc1 $f0, 0x188(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xD8(sp)
    jal func_00116E70
    swc1 $f0, 0xE0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xD8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x30
    daddu a0, s0, zero
    addiu a1, a1, 0x6350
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
    ld a0, -0xB68(v1)
    lwc1 $f0, -0xB60(v0)
    lw s0, 0xB0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0xC0(sp)
    sd a0, 0x170(sp)
    sw v1, 0x138(sp)
    swc1 $f0, 0x178(sp)
    sw v0, 0x13C(sp)
    ld a1, 0x138(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x2728
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x170(sp)
    lwc1 $f0, 0x178(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0xC8(sp)
    jal func_00116E70
    swc1 $f0, 0xD0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0xC8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x30
    daddu a0, s0, zero
    addiu a1, a1, 0x61F0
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
    addiu sp, sp, 0x1F0
}
#pragma schedule on
/* TObjCamera_SqRegisterClass was func_00305C40 (address 0x00305C40); evidence: analysis/naming/names.csv */
