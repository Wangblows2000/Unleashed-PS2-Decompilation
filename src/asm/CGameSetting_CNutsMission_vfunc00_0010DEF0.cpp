/* ASM FALLBACK: no C attempt: ldl/ldr unaligned loads */
#include "common.h"
extern "C" void HeapStack_Push(void);
extern "C" void HeapStack_Pop(void);
extern "C" void func_000D6BE0(void);
extern "C" void func_000D6C10(void);
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_getinteger_Wrapper(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
extern "C" void ScriptTable_GetFloatAtKeyKey(void);
extern "C" void ScriptTable_GetInt(void);
#pragma schedule off
extern "C" asm void CGameSetting_CNutsMission_vfunc00(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    addiu a0, zero, 0xB
    jal HeapStack_Push
    sq s0, 0x0(sp)
    lw a0, 0xC(s4)
    beqz a0, L0010DF40
    nop
    beql a0, zero, L0010DF40
    sw zero, 0x10(s4)
    jal func_000D6C10
    nop
    sw zero, 0xC(s4)
    sw zero, 0x10(s4)
L0010DF40:
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, -0x6818
    beqz v0, L0010E2D4
    nop
    lui a2, 0x7B
    addiu a0, sp, 0x98
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, -0x6818
    jal SqObject_GetSize
    addiu a0, sp, 0x98
    sw v0, 0x10(s4)
    addiu a0, sp, 0x98
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal HeapStack_Push
    addiu a0, zero, 0x1
    lw v1, 0x10(s4)
    sll v0, v1, 4
    subu v0, v0, v1
    jal func_000D6BE0
    sll a0, v0, 2
    jal HeapStack_Pop
    sw v0, 0xC(s4)
    b L0010E2C4
    daddu s2, zero, zero
L0010DFB0:
    addiu a0, sp, 0x88
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, -0x6818
    addiu a0, sp, 0xA8
    addiu a1, sp, 0x88
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x88
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v1, s2, 4
    lw v0, 0xC(s4)
    subu v1, v1, s2
    lui a2, 0x7B
    sll v1, v1, 2
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addu s0, v0, v1
    addiu a2, a2, -0x6808
    jal ScriptTable_GetInt
    addiu a3, zero, -0x1
    lui a2, 0x7B
    sh v0, 0x0(s0)
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x6800
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7B
    sh v0, 0x2(s0)
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x67F0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7B
    sh v0, 0x6(s0)
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x67E0
    jal ScriptTable_GetInt
    addiu a3, zero, -0x1
    lui a2, 0x7B
    sw v0, 0x8(s0)
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x67D0
    jal ScriptTable_GetInt
    addiu a3, zero, -0x1
    lui a2, 0x7B
    sh v0, 0x4(s0)
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x67C8
    jal ScriptTable_GetInt
    addiu a3, zero, 0x12C
    mtc1 v0, $f0
    lui a2, 0x7B
    cvt.s.w $f0, $f0
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x67B8
    addiu a3, zero, 0x1
    jal ScriptTable_GetInt
    swc1 $f0, 0xC(s0)
    sh v0, 0x30(s0)
    daddu s1, zero, zero
    addiu v0, s1, 0x41
L0010E0C4:
    lui a2, 0x7B
    daddu a0, s4, zero
    sb v0, 0xBF(sp)
    mtc1 zero, $f12
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x67A8
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, sp, 0xBF
    sll v0, s1, 2
    addu v0, s0, v0
    addiu s1, s1, 0x1
    swc1 $f0, 0x10(v0)
    slti v0, s1, 0x6
    bnel v0, zero, L0010E0C4
    addiu v0, s1, 0x41
    lui a1, 0x7B
    addiu a0, sp, 0xA8
    jal func_001F5230
    addiu a1, a1, -0x6798
    beql v0, zero, L0010E180
    sw zero, 0x28(s0)
    lui a2, 0x7B
    addiu a0, sp, 0x78
    addiu a1, sp, 0xA8
    jal func_001F5340
    addiu a2, a2, -0x6798
    ldr a1, 0x7C(sp)
    ldl a1, 0x83(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    dsll32 s1, v0, 24
    jal func_00119B70
    dsra32 s1, s1, 24
    addiu a0, sp, 0x78
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    dsll32 v0, s1, 24
    dsra32 v0, v0, 24
    addiu v0, v0, -0x41
    sw v0, 0x28(s0)
L0010E180:
    lui a1, 0x7B
    addiu a0, sp, 0xA8
    jal func_001F5230
    addiu a1, a1, -0x6788
    beql v0, zero, L0010E204
    lw v0, 0x28(s0)
    lui a2, 0x7B
    addiu a0, sp, 0x68
    addiu a1, sp, 0xA8
    jal func_001F5340
    addiu a2, a2, -0x6788
    ldr a1, 0x6C(sp)
    ldl a1, 0x73(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    dsll32 s1, v0, 24
    jal func_00119B70
    dsra32 s1, s1, 24
    addiu a0, sp, 0x68
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    dsll32 v0, s1, 24
    dsra32 v0, v0, 24
    addiu v0, v0, -0x41
    b L0010E208
    sw v0, 0x2C(s0)
L0010E204:
    sw v0, 0x2C(s0)
L0010E208:
    lui a2, 0x7B
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x6780
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7B
    sh v0, 0x32(s0)
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x6770
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7B
    sh v0, 0x34(s0)
    daddu a0, s4, zero
    addiu a1, sp, 0xA8
    addiu a2, a2, -0x6760
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    sh v0, 0x36(s0)
    lui v1, 0x7B
    lh a0, 0x4(s0)
    daddu a1, zero, zero
    b L0010E288
    addiu v1, v1, -0x6B20
L0010E270:
    addu v0, v1, v0
    lw v0, 0x0(v0)
    bnel a0, v0, L0010E288
    addiu a1, a1, 0x1
    b L0010E29C
    sw a1, 0x38(s0)
L0010E288:
    slti v0, a1, 0x5A
    bnel v0, zero, L0010E270
    sll v0, a1, 3
    addiu a1, zero, 0x5A
    sw a1, 0x38(s0)
L0010E29C:
    addiu v0, zero, 0x50
    lhu v1, 0x0(s0)
    bnel v1, v0, L0010E2B8
    addiu a0, sp, 0xA8
    addiu v0, zero, 0x1
    sh v0, 0x36(s0)
    addiu a0, sp, 0xA8
L0010E2B8:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L0010E2C4:
    lw v0, 0x10(s4)
    sltu v0, s2, v0
    bnel v0, zero, L0010DFB0
    lui a2, 0x7B
L0010E2D4:
    jal HeapStack_Pop
    nop
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on
/* CGameSetting_CNutsMission_vfunc00 was func_0010DEF0 (address 0x0010DEF0); evidence: analysis/naming/names.csv */
