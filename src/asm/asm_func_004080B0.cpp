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
extern "C" void TNPCModel_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void TNPCModel_SqRegisterClass(void) {
    addiu sp, sp, -0x410
    lui v0, 0x7F
    sd ra, 0x20(sp)
    addiu v0, v0, 0x6A30
    sq s1, 0x10(sp)
    addiu a0, sp, 0x278
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0x270
    sw v0, 0x274(sp)
    jal SquirrelObject_Construct
    sw v1, 0x270(sp)
    lw a1, 0x270(sp)
    addiu a0, sp, 0x400
    lw a2, 0x274(sp)
    daddu a3, zero, zero
    jal TNPCModel_SqRegisterClassType
    sw zero, 0x284(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x400
    addiu a0, sp, 0x400
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x27C(sp)
    ldl a1, 0x283(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x41
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x3F0
    addiu a1, a1, -0x7370
    addiu a2, a2, 0x6B10
    jal CreateFunction
    addiu a3, a3, 0x6B20
    addiu a0, sp, 0x3F0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x38F8(v1)
    lwc1 $f0, 0x3900(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x3E0(sp)
    sw v1, 0x358(sp)
    swc1 $f0, 0x3E8(sp)
    sw v0, 0x35C(sp)
    ld a1, 0x358(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B28
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3E0(sp)
    lwc1 $f0, 0x3E8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x308(sp)
    jal func_00116E70
    swc1 $f0, 0x310(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x308
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00408200
    addiu s1, sp, 0x230
    b L0040821C
    daddu s1, zero, zero
L00408200:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L0040821C:
    beql s1, zero, L0040823C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0040823C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3908(v1)
    lwc1 $f0, 0x3910(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x3D0(sp)
    sw v1, 0x350(sp)
    swc1 $f0, 0x3D8(sp)
    sw v0, 0x354(sp)
    ld a1, 0x350(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B30
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3D0(sp)
    lwc1 $f0, 0x3D8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2F8(sp)
    jal func_00116E70
    swc1 $f0, 0x300(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2F8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L004082F8
    addiu s1, sp, 0x1F0
    b L00408314
    daddu s1, zero, zero
L004082F8:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L00408314:
    beql s1, zero, L00408334
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00408334:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3918(v1)
    lwc1 $f0, 0x3920(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x3C0(sp)
    sw v1, 0x348(sp)
    swc1 $f0, 0x3C8(sp)
    sw v0, 0x34C(sp)
    ld a1, 0x348(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B40
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3C0(sp)
    lwc1 $f0, 0x3C8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2E8(sp)
    jal func_00116E70
    swc1 $f0, 0x2F0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2E8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L004083F0
    addiu s1, sp, 0x1B0
    b L0040840C
    daddu s1, zero, zero
L004083F0:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L0040840C:
    beql s1, zero, L0040842C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0040842C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3928(v1)
    lwc1 $f0, 0x3930(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x3B0(sp)
    sw v1, 0x340(sp)
    swc1 $f0, 0x3B8(sp)
    sw v0, 0x344(sp)
    ld a1, 0x340(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B50
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3B0(sp)
    lwc1 $f0, 0x3B8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2D8(sp)
    jal func_00116E70
    swc1 $f0, 0x2E0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2D8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L004084E8
    addiu s1, sp, 0x170
    b L00408504
    daddu s1, zero, zero
L004084E8:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L00408504:
    beql s1, zero, L00408524
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00408524:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3938(v1)
    lwc1 $f0, 0x3940(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x3A0(sp)
    sw v1, 0x338(sp)
    swc1 $f0, 0x3A8(sp)
    sw v0, 0x33C(sp)
    ld a1, 0x338(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B60
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3A0(sp)
    lwc1 $f0, 0x3A8(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2C8(sp)
    jal func_00116E70
    swc1 $f0, 0x2D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L004085E0
    addiu s1, sp, 0x130
    b L004085FC
    daddu s1, zero, zero
L004085E0:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L004085FC:
    beql s1, zero, L0040861C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0040861C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3948(v1)
    lwc1 $f0, 0x3950(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x390(sp)
    sw v1, 0x330(sp)
    swc1 $f0, 0x398(sp)
    sw v0, 0x334(sp)
    ld a1, 0x330(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B70
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x390(sp)
    lwc1 $f0, 0x398(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2B8(sp)
    jal func_00116E70
    swc1 $f0, 0x2C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L004086D8
    addiu s1, sp, 0xF0
    b L004086F4
    daddu s1, zero, zero
L004086D8:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L004086F4:
    beql s1, zero, L00408714
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00408714:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3958(v1)
    lwc1 $f0, 0x3960(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x380(sp)
    sw v1, 0x328(sp)
    swc1 $f0, 0x388(sp)
    sw v0, 0x32C(sp)
    ld a1, 0x328(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B80
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x380(sp)
    lwc1 $f0, 0x388(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x2A8(sp)
    jal func_00116E70
    swc1 $f0, 0x2B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x2A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L004087D0
    addiu s1, sp, 0xB0
    b L004087EC
    daddu s1, zero, zero
L004087D0:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L004087EC:
    beql s1, zero, L0040880C
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L0040880C:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3968(v1)
    lwc1 $f0, 0x3970(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x370(sp)
    sw v1, 0x320(sp)
    swc1 $f0, 0x378(sp)
    sw v0, 0x324(sp)
    ld a1, 0x320(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B90
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x370(sp)
    lwc1 $f0, 0x378(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x298(sp)
    jal func_00116E70
    swc1 $f0, 0x2A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x298
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L004088C8
    addiu s1, sp, 0x70
    b L004088E4
    daddu s1, zero, zero
L004088C8:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L004088E4:
    beql s1, zero, L00408904
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00408904:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, 0x3978(v1)
    lwc1 $f0, 0x3980(v0)
    lw s0, 0x270(sp)
    lw v1, 0x27C(sp)
    lw v0, 0x280(sp)
    sd a0, 0x360(sp)
    sw v1, 0x318(sp)
    swc1 $f0, 0x368(sp)
    sw v0, 0x31C(sp)
    ld a1, 0x318(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, 0x6B98
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x360(sp)
    lwc1 $f0, 0x368(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x288(sp)
    jal func_00116E70
    swc1 $f0, 0x290(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x288
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x41
    daddu a0, s0, zero
    addiu a1, a1, -0x75D0
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7F
    lb v1, 0x6B20(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L004089C0
    addiu s1, sp, 0x30
    b L004089DC
    daddu s1, zero, zero
L004089C0:
    lui a2, 0x7F
    lui a3, 0x7F
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x6D50
    jal func_00681140
    addiu a3, a3, 0x6B20
L004089DC:
    beql s1, zero, L004089FC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L004089FC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0x278
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x410
}
#pragma schedule on
/* TNPCModel_SqRegisterClass was func_004080B0 (address 0x004080B0); evidence: analysis/naming/names.csv */
