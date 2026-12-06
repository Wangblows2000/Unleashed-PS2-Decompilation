/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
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
extern "C" void clNPCBg_RegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void clNPCBg_SqRegisterClass(void) {
    addiu sp, sp, -0x260
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    addiu s3, sp, 0x160
    daddu s4, s3, zero
    lw fp, -0x5000(gp)
    sw fp, 0x0(s4)
    lui v0, 0x80
    addiu v0, v0, -0x6210
    sw v0, 0x4(s4)
    addiu a0, s4, 0x8
    jal SquirrelObject_Construct
    nop
    sw zero, 0x14(s4)
    addiu a0, sp, 0x238
    lw a1, 0x0(s3)
    lw a2, 0x4(s3)
    lw a3, 0x14(s3)
    jal clNPCBg_RegisterClassType
    nop
    addiu a0, s3, 0x8
    addiu a1, sp, 0x238
    jal SquirrelObject_OperatorAssign
    nop
    addiu a0, sp, 0x238
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    nop
    lw a0, -0x5000(gp)
    ldr a1, 0x16C(sp)
    ldl a1, 0x173(sp)
    jal sq_pushobject
    nop
    addiu a0, sp, 0x228
    lui a1, 0x44
    addiu a1, a1, -0x3F20
    lui a2, 0x80
    addiu a2, a2, -0x6208
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal CreateFunction
    nop
    addiu a0, sp, 0x228
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    nop
    lw a0, -0x5000(gp)
    addiu a1, zero, 0x1
    jal func_00119B60
    nop
    lui a0, 0x76
    addiu a0, a0, 0x5110
    addiu v1, sp, 0x218
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    addiu v1, sp, 0x16C
    addiu v0, sp, 0x1F0
    lwc1 $f1, 0x0(v1)
    lwc1 $f0, 0x4(v1)
    swc1 $f1, 0x0(v0)
    swc1 $f0, 0x4(v0)
    lw s2, 0x160(sp)
    addiu a0, sp, 0x218
    addiu v1, sp, 0x1E0
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    daddu a0, s2, zero
    ld a1, 0x1F0(sp)
    jal sq_pushobject
    nop
    daddu a0, s2, zero
    lui a1, 0x80
    addiu a1, a1, -0x5DD0
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    addiu a0, sp, 0x1E0
    addiu v1, sp, 0x1A0
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    daddu a0, s2, zero
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    sw v0, 0x250(sp)
    lw a0, 0x250(sp)
    addiu a1, sp, 0x1A0
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    daddu a0, s2, zero
    lui a1, 0x44
    addiu a1, a1, -0x4220
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu s7, sp, 0x120
    lui v0, 0xFFFE
    ori v0, v0, 0x7961
    sw v0, 0x25C(sp)
    lui v0, 0x80
    lb v0, -0x61F8(v0)
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    addiu v0, zero, 0x2A
    bne v1, v0, L0043BA60
    nop
    daddu s7, zero, zero
    b L0043BA84
    nop
L0043BA60:
    addiu a0, sp, 0x120
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C40
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v0, v0, zero
L0043BA84:
    beqz s7, L0043BAA0
    nop
    daddu a0, s2, zero
    lw a1, 0x25C(sp)
    daddu a2, s7, zero
    jal sq_setparamscheck
    nop
L0043BAA0:
    daddu a0, s2, zero
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a0, s2, zero
    jal func_00119B70
    nop
    lui a0, 0x76
    addiu a0, a0, 0x5120
    addiu v1, sp, 0x208
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    addiu v1, sp, 0x16C
    addiu v0, sp, 0x1D8
    lwc1 $f1, 0x0(v1)
    lwc1 $f0, 0x4(v1)
    swc1 $f1, 0x0(v0)
    swc1 $f0, 0x4(v0)
    lw s1, 0x160(sp)
    addiu a0, sp, 0x208
    addiu v1, sp, 0x1C8
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    daddu a0, s1, zero
    ld a1, 0x1D8(sp)
    jal sq_pushobject
    nop
    daddu a0, s1, zero
    lui a1, 0x80
    addiu a1, a1, -0x5DC8
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    addiu a0, sp, 0x1C8
    addiu v1, sp, 0x190
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    daddu a0, s1, zero
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    sw v0, 0x24C(sp)
    lw a0, 0x24C(sp)
    addiu a1, sp, 0x190
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    daddu a0, s1, zero
    lui a1, 0x44
    addiu a1, a1, -0x4220
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu s6, sp, 0xE0
    lui v0, 0xFFFE
    ori v0, v0, 0x7961
    sw v0, 0x258(sp)
    lui v0, 0x80
    lb v0, -0x61F8(v0)
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    addiu v0, zero, 0x2A
    bne v1, v0, L0043BBC8
    nop
    daddu s6, zero, zero
    b L0043BBEC
    nop
L0043BBC8:
    addiu a0, sp, 0xE0
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C40
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v0, v0, zero
L0043BBEC:
    beqz s6, L0043BC08
    nop
    daddu a0, s1, zero
    lw a1, 0x258(sp)
    daddu a2, s6, zero
    jal sq_setparamscheck
    nop
L0043BC08:
    daddu a0, s1, zero
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a0, s1, zero
    jal func_00119B70
    nop
    lui a0, 0x76
    addiu a0, a0, 0x5130
    addiu v1, sp, 0x1F8
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    addiu v1, sp, 0x16C
    addiu v0, sp, 0x1C0
    lwc1 $f1, 0x0(v1)
    lwc1 $f0, 0x4(v1)
    swc1 $f1, 0x0(v0)
    swc1 $f0, 0x4(v0)
    lw s0, 0x160(sp)
    addiu a0, sp, 0x1F8
    addiu v1, sp, 0x1B0
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    daddu a0, s0, zero
    ld a1, 0x1C0(sp)
    jal sq_pushobject
    nop
    daddu a0, s0, zero
    lui a1, 0x80
    addiu a1, a1, -0x5DC0
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    addiu a0, sp, 0x1B0
    addiu v1, sp, 0x180
    ld v0, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    sw v0, 0x248(sp)
    lw a0, 0x248(sp)
    addiu a1, sp, 0x180
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    daddu a0, s0, zero
    lui a1, 0x44
    addiu a1, a1, -0x4220
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu s5, sp, 0xA0
    lui v0, 0xFFFE
    ori v0, v0, 0x7961
    sw v0, 0x254(sp)
    lui v0, 0x80
    lb v0, -0x61F8(v0)
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    addiu v0, zero, 0x2A
    bne v1, v0, L0043BD30
    nop
    daddu s5, zero, zero
    b L0043BD54
    nop
L0043BD30:
    addiu a0, sp, 0xA0
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C40
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v0, v0, zero
L0043BD54:
    beqz s5, L0043BD70
    nop
    daddu a0, s0, zero
    lw a1, 0x254(sp)
    daddu a2, s5, zero
    jal sq_setparamscheck
    nop
L0043BD70:
    daddu a0, s0, zero
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a0, s0, zero
    jal func_00119B70
    nop
    addiu a0, sp, 0x168
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    nop
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x260
    jr ra
    nop
}
#pragma schedule on
/* clNPCBg_SqRegisterClass was func_0043B870 (address 0x0043B870); evidence: analysis/naming/names.csv */
