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
extern "C" void sq_getinstanceup_Wrapper12(void);
extern "C" void func_002E74E0(void);
extern "C" void func_002E75A0(void);
#pragma schedule off
extern "C" asm void func_002E5E80(void) {
    addiu sp, sp, -0x130
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00119AD0
    sq s0, 0x0(sp)
    addiu v1, zero, 0x1
    bnel v0, v1, L002E6044
    addiu v1, zero, 0x2
    jal func_000D6BD0
    addiu a0, zero, 0x4
    beqz v0, L002E5EE8
    daddu s0, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    daddu s2, v0, zero
    beql s2, zero, L002E5EE8
    sw s2, 0x0(s0)
    addiu a0, s2, 0x4
    addiu a1, sp, 0x118
    addiu a2, sp, 0x114
    jal func_002E75A0
    sw s0, 0x0(s2)
    sw s2, 0x0(s0)
L002E5EE8:
    jal func_00119AD0
    daddu a0, s1, zero
    blezl v0, L002E5F14
    lw v1, 0xC4(sp)
    jal func_0011AB60
    addiu a0, sp, 0xC0
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0xC0
    lw v1, 0xC4(sp)
L002E5F14:
    lw v0, 0xC0(sp)
    sw v1, 0xEC(sp)
    sw v0, 0xE8(sp)
    ld a1, 0xE8(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0xF0
    jal func_001F5B10
    addiu a0, sp, 0xB0
    lui a1, 0x2D
    addiu a0, sp, 0xB0
    addiu a1, a1, -0x4830
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0xF0
    addiu a1, a1, 0x2A0
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xB0
    lui a2, 0x7D
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xF0
    jal func_001F5340
    addiu a2, a2, 0x298
    jal SqObject_GetSize
    addiu a0, sp, 0xA0
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnel at, zero, L002E5FF8
    addiu a0, sp, 0xA0
    b L002E5FE4
    daddu s3, zero, zero
L002E5F90:
    addiu a1, sp, 0xA0
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x94(sp)
    ldl a1, 0x9B(sp)
    jal sq_pushobject
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x128
    lw a1, 0x128(sp)
    addiu a0, sp, 0xB0
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s1, zero
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L002E5FE4:
    addiu v0, s2, -0x1
    slt v0, s3, v0
    bnel v0, zero, L002E5F90
    addiu a0, sp, 0x90
    addiu a0, sp, 0xA0
L002E5FF8:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s1, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x2E
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, 0x6290
    addiu a0, sp, 0xF0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002E6274
    addiu v0, zero, 0x1
L002E6044:
    bnel v0, v1, L002E6268
    lui a1, 0x7D
    slti v0, v0, 0x2
    bnel v0, zero, L002E6074
    lw v1, 0xE4(sp)
    jal func_0011AB60
    addiu a0, sp, 0xE0
    daddu a0, s1, zero
    addiu a1, zero, 0x2
    jal func_0011A930
    addiu a2, sp, 0xE0
    lw v1, 0xE4(sp)
L002E6074:
    lw v0, 0xE0(sp)
    sw v1, 0x104(sp)
    sw v0, 0x100(sp)
    ld a1, 0x100(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x108
    jal func_000D6BD0
    addiu a0, zero, 0x4
    beqz v0, L002E6100
    daddu s0, v0, zero
    ldr a1, 0x10C(sp)
    ldl a1, 0x113(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lw a0, -0x5000(gp)
    jal sq_getinstanceup_Wrapper12
    addiu a1, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    daddu s3, v0, zero
    beql s3, zero, L002E6100
    sw s3, 0x0(s0)
    lw s2, 0x0(s2)
    addiu a0, s3, 0x4
    addiu a1, sp, 0x124
    jal func_002E75A0
    addiu a2, sp, 0x120
    addiu a1, s2, 0x4
    addiu a0, s3, 0x4
    jal func_002E74E0
    sw s0, 0x0(s3)
    sw s3, 0x0(s0)
L002E6100:
    jal func_00119AD0
    daddu a0, s1, zero
    blezl v0, L002E612C
    lw v1, 0x8C(sp)
    jal func_0011AB60
    addiu a0, sp, 0x88
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0x88
    lw v1, 0x8C(sp)
L002E612C:
    lw v0, 0x88(sp)
    sw v1, 0xCC(sp)
    sw v0, 0xC8(sp)
    ld a1, 0xC8(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0xD0
    jal func_001F5B10
    addiu a0, sp, 0x78
    lui a1, 0x2D
    addiu a0, sp, 0x78
    addiu a1, a1, -0x4830
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0xD0
    addiu a1, a1, 0x2A0
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0x78
    lui a2, 0x7D
    addiu a0, sp, 0x68
    addiu a1, sp, 0xD0
    jal func_001F5340
    addiu a2, a2, 0x298
    jal SqObject_GetSize
    addiu a0, sp, 0x68
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnel at, zero, L002E6210
    addiu a0, sp, 0x68
    b L002E61FC
    daddu s3, zero, zero
L002E61A8:
    addiu a1, sp, 0x68
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x5C(sp)
    ldl a1, 0x63(sp)
    jal sq_pushobject
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x11C
    lw a1, 0x11C(sp)
    addiu a0, sp, 0x78
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s1, zero
    addiu a0, sp, 0x58
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L002E61FC:
    addiu v0, s2, -0x1
    slt v0, s3, v0
    bnel v0, zero, L002E61A8
    addiu a0, sp, 0x58
    addiu a0, sp, 0x68
L002E6210:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x78
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s1, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x2E
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, 0x6290
    addiu a0, sp, 0xD0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x108
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002E6274
    addiu v0, zero, 0x1
L002E6268:
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, 0x170
L002E6274:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on

