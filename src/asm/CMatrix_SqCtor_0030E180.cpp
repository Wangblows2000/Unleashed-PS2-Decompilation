/* ASM FALLBACK: no C attempt: ldl/ldr unaligned by-value struct loads */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void sq_gettypetag(void);
extern "C" void sq_setinstanceup(void);
extern "C" void func_00119AD0(void);
extern "C" void func_00119B70(void);
extern "C" void func_0011A930(void);
extern "C" void sq_pushobject(void);
extern "C" void func_0011AB60(void);
extern "C" void sq_setreleasehook(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_ConstructFromHandle(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SqObject_RawSetStringObject(void);
extern "C" void SqObject_RawSetIntUserPointer(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5B10(void);
extern "C" void func_001FA490(void);
extern "C" void sq_getinstanceup_Wrapper17(void);
extern "C" void sq_getinstanceup_Wrapper18(void);
#pragma schedule off
extern "C" asm void CMatrix_SqCtor(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00119AD0
    sq s0, 0x0(sp)
    addiu v1, zero, 0x1
    bnel v0, v1, L0030E32C
    addiu a1, zero, 0x2
    jal func_000D6BD0
    addiu a0, zero, 0x4
    daddu s0, v0, zero
    beql s0, zero, L0030E1D0
    daddu a0, s1, zero
    jal func_000D6BD0
    addiu a0, zero, 0x40
    sw v0, 0x0(s0)
    daddu a0, s1, zero
L0030E1D0:
    jal func_00119AD0
    nop
    blezl v0, L0030E1FC
    lw v1, 0xBC(sp)
    jal func_0011AB60
    addiu a0, sp, 0xB8
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0xB8
    lw v1, 0xBC(sp)
L0030E1FC:
    lw v0, 0xB8(sp)
    sw v1, 0xDC(sp)
    sw v0, 0xD8(sp)
    ld a1, 0xD8(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0xE0
    jal func_001F5B10
    addiu a0, sp, 0xA8
    lui a1, 0x30
    addiu a0, sp, 0xA8
    addiu a1, a1, 0x73C0
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0xE0
    addiu a1, a1, 0x2FD0
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xA8
    lui a2, 0x7D
    addiu a0, sp, 0x98
    addiu a1, sp, 0xE0
    jal func_001F5340
    addiu a2, a2, 0x2FC8
    jal SqObject_GetSize
    addiu a0, sp, 0x98
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnel at, zero, L0030E2E0
    addiu a0, sp, 0x98
    b L0030E2CC
    daddu s3, zero, zero
L0030E278:
    addiu a1, sp, 0x98
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x8C(sp)
    ldl a1, 0x93(sp)
    jal sq_pushobject
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0xF4
    lw a1, 0xF4(sp)
    addiu a0, sp, 0xA8
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s1, zero
    addiu a0, sp, 0x88
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L0030E2CC:
    addiu v0, s2, -0x1
    slt v0, s3, v0
    bnel v0, zero, L0030E278
    addiu a0, sp, 0x88
    addiu a0, sp, 0x98
L0030E2E0:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s1, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x31
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, -0x1AF0
    addiu a0, sp, 0xE0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L0030E4F0
    addiu v0, zero, 0x1
L0030E32C:
    bnel v0, a1, L0030E4F0
    addiu v0, zero, -0x1
    jal sq_getinstanceup_Wrapper18
    daddu a0, s1, zero
    beql v0, zero, L0030E358
    daddu v0, zero, zero
    daddu a0, s1, zero
    jal sq_getinstanceup_Wrapper17
    addiu a1, zero, 0x2
    daddu s2, v0, zero
    daddiu v0, zero, 0x1
L0030E358:
    beqz v0, L0030E4EC
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x4
    daddu s0, v0, zero
    beql s0, zero, L0030E390
    daddu a0, s1, zero
    jal func_000D6BD0
    addiu a0, zero, 0x40
    sw v0, 0x0(s0)
    lw a1, 0x0(s2)
    jal func_001FA490
    daddu a0, v0, zero
    daddu a0, s1, zero
L0030E390:
    jal func_00119AD0
    nop
    blezl v0, L0030E3BC
    lw v1, 0x84(sp)
    jal func_0011AB60
    addiu a0, sp, 0x80
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0x80
    lw v1, 0x84(sp)
L0030E3BC:
    lw v0, 0x80(sp)
    sw v1, 0xC4(sp)
    sw v0, 0xC0(sp)
    ld a1, 0xC0(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0xC8
    jal func_001F5B10
    addiu a0, sp, 0x70
    lui a1, 0x30
    addiu a0, sp, 0x70
    addiu a1, a1, 0x73C0
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0xC8
    addiu a1, a1, 0x2FD0
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0x70
    lui a2, 0x7D
    addiu a0, sp, 0x60
    addiu a1, sp, 0xC8
    jal func_001F5340
    addiu a2, a2, 0x2FC8
    jal SqObject_GetSize
    addiu a0, sp, 0x60
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnel at, zero, L0030E4A0
    addiu a0, sp, 0x60
    b L0030E48C
    daddu s3, zero, zero
L0030E438:
    addiu a1, sp, 0x60
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x54(sp)
    ldl a1, 0x5B(sp)
    jal sq_pushobject
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0xF0
    lw a1, 0xF0(sp)
    addiu a0, sp, 0x70
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s1, zero
    addiu a0, sp, 0x50
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L0030E48C:
    addiu v0, s2, -0x1
    slt v0, s3, v0
    bnel v0, zero, L0030E438
    addiu a0, sp, 0x50
    addiu a0, sp, 0x60
L0030E4A0:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s1, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x31
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, -0x1AF0
    addiu a0, sp, 0xC8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L0030E4F0
    addiu v0, zero, 0x1
L0030E4EC:
    addiu v0, zero, -0x1
L0030E4F0:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on
/* CMatrix_SqCtor was func_0030E180 (address 0x0030E180); evidence: analysis/naming/names.csv */
