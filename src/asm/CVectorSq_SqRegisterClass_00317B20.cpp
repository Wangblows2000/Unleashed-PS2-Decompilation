/* ASM FALLBACK: ldl/ldr unaligned 8-byte loads and by-value temporaries not reproducible in C */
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
extern "C" void CVectorSq_SqRegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void CVectorSq_SqRegisterClass(void) {
    addiu sp, sp, -0x490
    lui v0, 0x7D
    sd ra, 0x20(sp)
    addiu v0, v0, 0x3340
    sq s1, 0x10(sp)
    addiu a0, sp, 0xF8
    sq s0, 0x0(sp)
    lw v1, -0x5000(gp)
    addiu s0, sp, 0xF0
    sw v0, 0xF4(sp)
    jal SquirrelObject_Construct
    sw v1, 0xF0(sp)
    lw a1, 0xF0(sp)
    addiu a0, sp, 0x478
    lw a2, 0xF4(sp)
    daddu a3, zero, zero
    jal CVectorSq_SqRegisterClassType
    sw zero, 0x104(sp)
    addiu a0, s0, 0x8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x478
    addiu a0, sp, 0x478
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0xFC(sp)
    ldl a1, 0x103(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lui a1, 0x32
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x468
    addiu a1, a1, -0x5EF0
    addiu a2, a2, 0x3348
    jal CreateFunction
    addiu a3, a3, 0x3358
    addiu a0, sp, 0x468
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x818(v1)
    lwc1 $f0, -0x810(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x458(sp)
    sw v1, 0x310(sp)
    swc1 $f0, 0x460(sp)
    sw v0, 0x314(sp)
    ld a1, 0x310(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3360
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x458(sp)
    lwc1 $f0, 0x460(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x248(sp)
    jal func_00116E70
    swc1 $f0, 0x250(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x248
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6150
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x3368(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00317C70
    addiu s1, sp, 0xB0
    b L00317C8C
    daddu s1, zero, zero
L00317C70:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x3540
    jal func_00681140
    addiu a3, a3, 0x3368
L00317C8C:
    beql s1, zero, L00317CAC
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00317CAC:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x808(v1)
    lwc1 $f0, -0x800(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x448(sp)
    sw v1, 0x308(sp)
    swc1 $f0, 0x450(sp)
    sw v0, 0x30C(sp)
    ld a1, 0x308(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3370
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x448(sp)
    lwc1 $f0, 0x450(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x238(sp)
    jal func_00116E70
    swc1 $f0, 0x240(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x238
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6150
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x3378(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00317D68
    addiu s1, sp, 0x70
    b L00317D84
    daddu s1, zero, zero
L00317D68:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x3540
    jal func_00681140
    addiu a3, a3, 0x3378
L00317D84:
    beql s1, zero, L00317DA4
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00317DA4:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x7F8(v1)
    lwc1 $f0, -0x7F0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x438(sp)
    sw v1, 0x300(sp)
    swc1 $f0, 0x440(sp)
    sw v0, 0x304(sp)
    ld a1, 0x300(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3380
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x438(sp)
    lwc1 $f0, 0x440(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x228(sp)
    jal func_00116E70
    swc1 $f0, 0x230(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x228
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x62B0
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
    ld a0, -0x7E8(v1)
    lwc1 $f0, -0x7E0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x428(sp)
    sw v1, 0x2F8(sp)
    swc1 $f0, 0x430(sp)
    sw v0, 0x2FC(sp)
    ld a1, 0x2F8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3390
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x428(sp)
    lwc1 $f0, 0x430(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x218(sp)
    jal func_00116E70
    swc1 $f0, 0x220(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x218
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6410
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
    ld a0, -0x7D8(v1)
    lwc1 $f0, -0x7D0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x418(sp)
    sw v1, 0x2F0(sp)
    swc1 $f0, 0x420(sp)
    sw v0, 0x2F4(sp)
    ld a1, 0x2F0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3398
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x418(sp)
    lwc1 $f0, 0x420(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x208(sp)
    jal func_00116E70
    swc1 $f0, 0x210(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x208
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6570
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
    ld a0, -0x7C8(v1)
    lwc1 $f0, -0x7C0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x408(sp)
    sw v1, 0x2E8(sp)
    swc1 $f0, 0x410(sp)
    sw v0, 0x2EC(sp)
    ld a1, 0x2E8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33A0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x408(sp)
    lwc1 $f0, 0x410(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1F8(sp)
    jal func_00116E70
    swc1 $f0, 0x200(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1F8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x66D0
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
    ld a0, -0x7B8(v1)
    lwc1 $f0, -0x7B0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3F8(sp)
    sw v1, 0x2E0(sp)
    swc1 $f0, 0x400(sp)
    sw v0, 0x2E4(sp)
    ld a1, 0x2E0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33A8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3F8(sp)
    lwc1 $f0, 0x400(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1E8(sp)
    jal func_00116E70
    swc1 $f0, 0x1F0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1E8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6830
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
    ld a0, -0x7A8(v1)
    lwc1 $f0, -0x7A0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3E8(sp)
    sw v1, 0x2D8(sp)
    swc1 $f0, 0x3F0(sp)
    sw v0, 0x2DC(sp)
    ld a1, 0x2D8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33B0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3E8(sp)
    lwc1 $f0, 0x3F0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1D8(sp)
    jal func_00116E70
    swc1 $f0, 0x1E0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1D8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6830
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
    ld a0, -0x798(v1)
    lwc1 $f0, -0x790(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3D8(sp)
    sw v1, 0x2D0(sp)
    swc1 $f0, 0x3E0(sp)
    sw v0, 0x2D4(sp)
    ld a1, 0x2D0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33B8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3D8(sp)
    lwc1 $f0, 0x3E0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1C8(sp)
    jal func_00116E70
    swc1 $f0, 0x1D0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1C8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6150
    jal func_00117E60
    addiu a2, zero, 0x1
    lui v0, 0x7D
    lb v1, 0x3358(v0)
    addiu v0, zero, 0x2A
    bne v1, v0, L00318238
    addiu s1, sp, 0x30
    b L00318254
    daddu s1, zero, zero
L00318238:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s1, zero
    addiu a1, zero, 0x40
    addiu a2, a2, 0x3540
    jal func_00681140
    addiu a3, a3, 0x3358
L00318254:
    beql s1, zero, L00318274
    daddu a0, s0, zero
    lui v0, 0xFFFE
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setparamscheck
    ori a1, v0, 0x7961
    daddu a0, s0, zero
L00318274:
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lui v1, 0x76
    lui v0, 0x76
    ld a0, -0x788(v1)
    lwc1 $f0, -0x780(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3C8(sp)
    sw v1, 0x2C8(sp)
    swc1 $f0, 0x3D0(sp)
    sw v0, 0x2CC(sp)
    ld a1, 0x2C8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33C0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3C8(sp)
    lwc1 $f0, 0x3D0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1B8(sp)
    jal func_00116E70
    swc1 $f0, 0x1C0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1B8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6990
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
    ld a0, -0x778(v1)
    lwc1 $f0, -0x770(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3B8(sp)
    sw v1, 0x2C0(sp)
    swc1 $f0, 0x3C0(sp)
    sw v0, 0x2C4(sp)
    ld a1, 0x2C0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33C8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3B8(sp)
    lwc1 $f0, 0x3C0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x1A8(sp)
    jal func_00116E70
    swc1 $f0, 0x1B0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x1A8
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6AF0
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
    ld a0, -0x768(v1)
    lwc1 $f0, -0x760(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x3A8(sp)
    sw v1, 0x2B8(sp)
    swc1 $f0, 0x3B0(sp)
    sw v0, 0x2BC(sp)
    ld a1, 0x2B8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33D0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x3A8(sp)
    lwc1 $f0, 0x3B0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x198(sp)
    jal func_00116E70
    swc1 $f0, 0x1A0(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x198
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6AF0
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
    ld a0, -0x758(v1)
    lwc1 $f0, -0x750(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x398(sp)
    sw v1, 0x2B0(sp)
    swc1 $f0, 0x3A0(sp)
    sw v0, 0x2B4(sp)
    ld a1, 0x2B0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33E0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x398(sp)
    lwc1 $f0, 0x3A0(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x188(sp)
    jal func_00116E70
    swc1 $f0, 0x190(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x188
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6C50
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
    ld a0, -0x748(v1)
    lwc1 $f0, -0x740(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x388(sp)
    sw v1, 0x2A8(sp)
    swc1 $f0, 0x390(sp)
    sw v0, 0x2AC(sp)
    ld a1, 0x2A8(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33E8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x388(sp)
    lwc1 $f0, 0x390(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x178(sp)
    jal func_00116E70
    swc1 $f0, 0x180(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x178
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6830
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
    ld a0, -0x738(v1)
    lwc1 $f0, -0x730(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x378(sp)
    sw v1, 0x2A0(sp)
    swc1 $f0, 0x380(sp)
    sw v0, 0x2A4(sp)
    ld a1, 0x2A0(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33F0
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x378(sp)
    lwc1 $f0, 0x380(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x168(sp)
    jal func_00116E70
    swc1 $f0, 0x170(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x168
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6DB0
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
    ld a0, -0x728(v1)
    lwc1 $f0, -0x720(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x368(sp)
    sw v1, 0x298(sp)
    swc1 $f0, 0x370(sp)
    sw v0, 0x29C(sp)
    ld a1, 0x298(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x33F8
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x368(sp)
    lwc1 $f0, 0x370(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x158(sp)
    jal func_00116E70
    swc1 $f0, 0x160(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x158
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6DB0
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
    ld a0, -0x718(v1)
    lwc1 $f0, -0x710(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x358(sp)
    sw v1, 0x290(sp)
    swc1 $f0, 0x360(sp)
    sw v0, 0x294(sp)
    ld a1, 0x290(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3408
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x358(sp)
    lwc1 $f0, 0x360(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x148(sp)
    jal func_00116E70
    swc1 $f0, 0x150(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x148
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x66D0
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
    ld a0, -0x708(v1)
    lwc1 $f0, -0x700(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x348(sp)
    sw v1, 0x288(sp)
    swc1 $f0, 0x350(sp)
    sw v0, 0x28C(sp)
    ld a1, 0x288(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3410
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x348(sp)
    lwc1 $f0, 0x350(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x138(sp)
    jal func_00116E70
    swc1 $f0, 0x140(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x138
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x6F10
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
    ld a0, -0x6F8(v1)
    lwc1 $f0, -0x6F0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x338(sp)
    sw v1, 0x280(sp)
    swc1 $f0, 0x340(sp)
    sw v0, 0x284(sp)
    ld a1, 0x280(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3420
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x338(sp)
    lwc1 $f0, 0x340(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x128(sp)
    jal func_00116E70
    swc1 $f0, 0x130(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x128
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x7070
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
    ld a0, -0x6E8(v1)
    lwc1 $f0, -0x6E0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x328(sp)
    sw v1, 0x278(sp)
    swc1 $f0, 0x330(sp)
    sw v0, 0x27C(sp)
    ld a1, 0x278(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3428
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x328(sp)
    lwc1 $f0, 0x330(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x118(sp)
    jal func_00116E70
    swc1 $f0, 0x120(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x118
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x71D0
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
    ld a0, -0x6D8(v1)
    lwc1 $f0, -0x6D0(v0)
    lw s0, 0xF0(sp)
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    sd a0, 0x318(sp)
    sw v1, 0x270(sp)
    swc1 $f0, 0x320(sp)
    sw v0, 0x274(sp)
    ld a1, 0x270(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3430
    jal sq_pushstring
    addiu a2, zero, -0x1
    ld v0, 0x318(sp)
    lwc1 $f0, 0x320(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    sd v0, 0x108(sp)
    jal func_00116E70
    swc1 $f0, 0x110(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x108
    jal func_0067EB10
    addiu a2, zero, 0xC
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x7330
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    lw s0, 0xF0(sp)
    sw v1, 0x268(sp)
    sw v0, 0x26C(sp)
    ld a1, 0x268(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3440
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, 0x7750
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x48C(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x48C
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x73A0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    lw s0, 0xF0(sp)
    sw v1, 0x260(sp)
    sw v0, 0x264(sp)
    ld a1, 0x260(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3450
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, 0x7760
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x488(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x488
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x73A0
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    lw v1, 0xFC(sp)
    lw v0, 0x100(sp)
    lw s0, 0xF0(sp)
    sw v1, 0x258(sp)
    sw v0, 0x25C(sp)
    ld a1, 0x258(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, 0x3460
    jal sq_pushstring
    addiu a2, zero, -0x1
    lui v0, 0x31
    daddu a0, s0, zero
    addiu v0, v0, 0x7770
    addiu a1, zero, 0x4
    jal func_00116E70
    sw v0, 0x484(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x484
    jal func_0067EB10
    addiu a2, zero, 0x4
    lui a1, 0x32
    daddu a0, s0, zero
    addiu a1, a1, -0x7410
    jal func_00117E60
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    jal sq_newslot
    daddu a2, zero, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0xF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x490
}
#pragma schedule on
/* CVectorSq_SqRegisterClass was func_00317B20 (address 0x00317B20); evidence: analysis/naming/names.csv */
