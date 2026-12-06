/* ASM FALLBACK: no C attempt: ldl/ldr unaligned loads */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void sq_gettypetag(void);
extern "C" void sq_setinstanceup(void);
extern "C" void func_00119AD0(void);
extern "C" void func_00119B70(void);
extern "C" void func_0011A930(void);
extern "C" void sq_pushobject(void);
extern "C" void func_0011AB60(void);
extern "C" void sq_throwerror(void);
extern "C" void sq_setreleasehook(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_ConstructFromHandle(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SqObject_RawSetStringObject(void);
extern "C" void SqObject_RawSetIntUserPointer(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5B10(void);
extern "C" void func_00224C90(void);
extern "C" void sq_getinstanceup_Wrapper6(void);
extern "C" void func_002E1E10(void);
#pragma schedule off
extern "C" asm void clOneFileSp_SqCtor(void) {
    addiu sp, sp, -0x120
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00119AD0
    daddu s0, a0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L002E3F94
    addiu a1, zero, 0x2
    jal func_000D6BD0
    addiu a0, zero, 0x4
    daddu s1, v0, zero
    beql s1, zero, L002E3E38
    daddu a0, s0, zero
    jal func_002E1E10
    daddu a0, s1, zero
    daddu s1, v0, zero
    daddu a0, s0, zero
L002E3E38:
    jal func_00119AD0
    nop
    blezl v0, L002E3E64
    lw v1, 0xDC(sp)
    jal func_0011AB60
    addiu a0, sp, 0xD8
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0xD8
    lw v1, 0xDC(sp)
L002E3E64:
    lw v0, 0xD8(sp)
    sw v1, 0xFC(sp)
    sw v0, 0xF8(sp)
    ld a1, 0xF8(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x100
    jal func_001F5B10
    addiu a0, sp, 0xC8
    lui a1, 0x22
    addiu a0, sp, 0xC8
    addiu a1, a1, 0x4C80
    jal SqObject_RawSetIntUserPointer
    daddu a2, s1, zero
    lui a1, 0x7D
    addiu a0, sp, 0x100
    addiu a1, a1, 0x2F0
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xC8
    lui a2, 0x7D
    addiu a0, sp, 0xB8
    addiu a1, sp, 0x100
    jal func_001F5340
    addiu a2, a2, 0x2E8
    jal SqObject_GetSize
    addiu a0, sp, 0xB8
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnel at, zero, L002E3F48
    addiu a0, sp, 0xB8
    b L002E3F34
    daddu s3, zero, zero
L002E3EE0:
    addiu a1, sp, 0xB8
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0xAC(sp)
    ldl a1, 0xB3(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    daddu a0, s0, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x114
    lw a1, 0x114(sp)
    addiu a0, sp, 0xC8
    jal SqObject_RawSetIntUserPointer
    daddu a2, s1, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0xA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L002E3F34:
    addiu v0, s2, -0x1
    slt v0, s3, v0
    bnel v0, zero, L002E3EE0
    addiu a0, sp, 0xA8
    addiu a0, sp, 0xB8
L002E3F48:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s1, zero
    daddu a0, s0, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x2E
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, 0x4220
    addiu a0, sp, 0x100
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002E41FC
    addiu v0, zero, 0x1
L002E3F94:
    bne v0, a1, L002E41EC
    nop
    daddu a0, s0, zero
    jal sq_getinstanceup_Wrapper6
    daddu s1, zero, zero
    beql v0, zero, L002E3FC4
    daddu v0, zero, zero
    daddu a0, s0, zero
    jal func_00224C90
    addiu a1, zero, 0x2
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L002E3FC4:
    beqz v0, L002E41EC
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x4
    beqz v0, L002E4090
    daddu s5, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x18
    beql v0, zero, L002E4090
    sw v0, 0x0(s5)
    lw s2, 0x0(s1)
    sw zero, 0x4(v0)
    sw zero, 0x8(v0)
    sw zero, 0xC(v0)
    sw zero, 0x10(v0)
    sw s5, 0x0(v0)
    lw v1, 0x4(s2)
    sw v1, 0x4(v0)
    lw s1, 0x8(s2)
    lw v1, 0x8(v0)
    beq s1, v1, L002E4080
    daddu s4, v0, zero
    beql s1, zero, L002E4034
    lw s3, 0x8(v0)
    ld v1, 0x0(s1)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s1)
    lw s3, 0x8(v0)
L002E4034:
    beql s3, zero, L002E4080
    sw s1, 0x8(s4)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002E407C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002E407C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002E407C:
    sw s1, 0x8(s4)
L002E4080:
    lw v1, 0x14(s2)
    daddu v0, s4, zero
    sw v1, 0x14(s4)
    sw v0, 0x0(s5)
L002E4090:
    jal func_00119AD0
    daddu a0, s0, zero
    blezl v0, L002E40BC
    lw v1, 0xA4(sp)
    jal func_0011AB60
    addiu a0, sp, 0xA0
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0xA0
    lw v1, 0xA4(sp)
L002E40BC:
    lw v0, 0xA0(sp)
    sw v1, 0xE4(sp)
    sw v0, 0xE0(sp)
    ld a1, 0xE0(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0xE8
    jal func_001F5B10
    addiu a0, sp, 0x90
    lui a1, 0x22
    addiu a0, sp, 0x90
    addiu a1, a1, 0x4C80
    jal SqObject_RawSetIntUserPointer
    daddu a2, s5, zero
    lui a1, 0x7D
    addiu a0, sp, 0xE8
    addiu a1, a1, 0x2F0
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0x90
    lui a2, 0x7D
    addiu a0, sp, 0x80
    addiu a1, sp, 0xE8
    jal func_001F5340
    addiu a2, a2, 0x2E8
    jal SqObject_GetSize
    addiu a0, sp, 0x80
    daddu s1, v0, zero
    slti at, s1, 0x2
    bnel at, zero, L002E41A0
    addiu a0, sp, 0x80
    b L002E418C
    daddu s2, zero, zero
L002E4138:
    addiu a1, sp, 0x80
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    ldr a1, 0x74(sp)
    ldl a1, 0x7B(sp)
    jal sq_pushobject
    daddu a0, s0, zero
    daddu a0, s0, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x110
    lw a1, 0x110(sp)
    addiu a0, sp, 0x90
    jal SqObject_RawSetIntUserPointer
    daddu a2, s5, zero
    jal func_00119B70
    daddu a0, s0, zero
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L002E418C:
    addiu v0, s1, -0x1
    slt v0, s2, v0
    bnel v0, zero, L002E4138
    addiu a0, sp, 0x70
    addiu a0, sp, 0x80
L002E41A0:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s5, zero
    daddu a0, s0, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x2E
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, 0x4220
    addiu a0, sp, 0xE8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002E41FC
    addiu v0, zero, 0x1
L002E41EC:
    lui a1, 0x7D
    daddu a0, s0, zero
    jal sq_throwerror
    addiu a1, a1, 0xB0
L002E41FC:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on
/* clOneFileSp_SqCtor was func_002E3DE0 (address 0x002E3DE0); evidence: analysis/naming/names.csv */
