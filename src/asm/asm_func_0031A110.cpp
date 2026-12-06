/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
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
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void sq_getinstanceup_Wrapper(void);
extern "C" void sq_getinstanceup_Wrapper2(void);
extern "C" void func_0030A700(void);
#pragma schedule off
extern "C" asm void func_0031A110(void) {
    addiu sp, sp, -0x170
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00119AD0
    swc1 $f20, 0x0(sp)
    addiu v1, zero, 0x1
    bnel v0, v1, L0031A2E8
    addiu a2, zero, 0x2
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beqz v0, L0031A18C
    daddu s0, v0, zero
    lui v0, 0x85
    addiu a0, zero, 0x10
    addiu v0, v0, 0x3F48
    jal func_000D6BD0
    sw v0, 0x0(s0)
    beqz v0, L0031A188
    daddu s1, v0, zero
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xC(s1)
L0031A188:
    sw s1, 0x4(s0)
L0031A18C:
    jal func_00119AD0
    daddu a0, s2, zero
    blezl v0, L0031A1B8
    lw v1, 0x104(sp)
    jal func_0011AB60
    addiu a0, sp, 0x100
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0x100
    lw v1, 0x104(sp)
L0031A1B8:
    lw v0, 0x100(sp)
    sw v1, 0x13C(sp)
    sw v0, 0x138(sp)
    ld a1, 0x138(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x140
    jal func_001F5B10
    addiu a0, sp, 0xF0
    lui a1, 0x22
    addiu a0, sp, 0xF0
    addiu a1, a1, -0x70
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0x140
    addiu a1, a1, 0x3550
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xF0
    lui a2, 0x7D
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x140
    jal func_001F5340
    addiu a2, a2, 0x3548
    jal SqObject_GetSize
    addiu a0, sp, 0xE0
    daddu s1, v0, zero
    slti at, s1, 0x2
    bnel at, zero, L0031A29C
    addiu a0, sp, 0xE0
    b L0031A288
    daddu s3, zero, zero
L0031A234:
    addiu a1, sp, 0xE0
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0xD4(sp)
    ldl a1, 0xDB(sp)
    jal sq_pushobject
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x158
    lw a1, 0x158(sp)
    addiu a0, sp, 0xF0
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s2, zero
    addiu a0, sp, 0xD0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L0031A288:
    addiu v0, s1, -0x1
    slt v0, s3, v0
    bnel v0, zero, L0031A234
    addiu a0, sp, 0xD0
    addiu a0, sp, 0xE0
L0031A29C:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x32
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, -0x5910
    addiu a0, sp, 0x140
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L0031A6C4
    addiu v0, zero, 0x1
L0031A2E8:
    bnel v0, a2, L0031A4C4
    addiu v1, zero, 0x4
    daddu a1, a2, zero
    jal sq_getinstanceup_Wrapper
    daddu a0, s2, zero
    beql v0, zero, L0031A318
    daddu v0, zero, zero
    daddu a0, s2, zero
    jal sq_getinstanceup_Wrapper2
    addiu a1, zero, 0x2
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L0031A318:
    beql v0, zero, L0031A6C4
    addiu v0, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beqz v0, L0031A368
    daddu s0, v0, zero
    lui v0, 0x85
    addiu a0, zero, 0x10
    addiu v0, v0, 0x3F48
    jal func_000D6BD0
    sw v0, 0x0(s0)
    beqz v0, L0031A364
    daddu s3, v0, zero
    lw a1, 0x4(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddu a0, s3, zero
    jal func_001F9760
    sw v0, 0xC(s3)
L0031A364:
    sw s3, 0x4(s0)
L0031A368:
    jal func_00119AD0
    daddu a0, s2, zero
    blezl v0, L0031A394
    lw v1, 0xCC(sp)
    jal func_0011AB60
    addiu a0, sp, 0xC8
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0xC8
    lw v1, 0xCC(sp)
L0031A394:
    lw v0, 0xC8(sp)
    sw v1, 0x124(sp)
    sw v0, 0x120(sp)
    ld a1, 0x120(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x128
    jal func_001F5B10
    addiu a0, sp, 0xB8
    lui a1, 0x22
    addiu a0, sp, 0xB8
    addiu a1, a1, -0x70
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0x128
    addiu a1, a1, 0x3550
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xB8
    lui a2, 0x7D
    addiu a0, sp, 0xA8
    addiu a1, sp, 0x128
    jal func_001F5340
    addiu a2, a2, 0x3548
    jal SqObject_GetSize
    addiu a0, sp, 0xA8
    daddu s1, v0, zero
    slti at, s1, 0x2
    bnel at, zero, L0031A478
    addiu a0, sp, 0xA8
    b L0031A464
    daddu s3, zero, zero
L0031A410:
    addiu a1, sp, 0xA8
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x9C(sp)
    ldl a1, 0xA3(sp)
    jal sq_pushobject
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x154
    lw a1, 0x154(sp)
    addiu a0, sp, 0xB8
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s2, zero
    addiu a0, sp, 0x98
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L0031A464:
    addiu v0, s1, -0x1
    slt v0, s3, v0
    bnel v0, zero, L0031A410
    addiu a0, sp, 0x98
    addiu a0, sp, 0xA8
L0031A478:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x32
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, -0x5910
    addiu a0, sp, 0x128
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L0031A6C4
    addiu v0, zero, 0x1
L0031A4C4:
    bne v0, v1, L0031A6C0
    nop
    addiu a0, sp, 0x16C
    jal func_0030A700
    daddu a1, s2, zero
    beqz v0, L0031A6C0
    nop
    addiu a0, sp, 0x168
    daddu a1, s2, zero
    jal func_0030A700
    addiu a2, zero, 0x3
    beqz v0, L0031A6C0
    nop
    addiu a0, sp, 0x164
    daddu a1, s2, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L0031A6C0
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beqz v0, L0031A564
    daddu s0, v0, zero
    lwc1 $f20, 0x164(sp)
    lui v0, 0x85
    lwc1 $f21, 0x168(sp)
    addiu v0, v0, 0x3F48
    lwc1 $f22, 0x16C(sp)
    addiu a0, zero, 0x10
    jal func_000D6BD0
    sw v0, 0x0(s0)
    beql v0, zero, L0031A564
    sw v0, 0x4(s0)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xC(v0)
    swc1 $f22, 0x0(v0)
    swc1 $f21, 0x4(v0)
    swc1 $f20, 0x8(v0)
    sw v0, 0x4(s0)
L0031A564:
    jal func_00119AD0
    daddu a0, s2, zero
    blezl v0, L0031A590
    lw v1, 0x94(sp)
    jal func_0011AB60
    addiu a0, sp, 0x90
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0x90
    lw v1, 0x94(sp)
L0031A590:
    lw v0, 0x90(sp)
    sw v1, 0x10C(sp)
    sw v0, 0x108(sp)
    ld a1, 0x108(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x110
    jal func_001F5B10
    addiu a0, sp, 0x80
    lui a1, 0x22
    addiu a0, sp, 0x80
    addiu a1, a1, -0x70
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0x110
    addiu a1, a1, 0x3550
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0x80
    lui a2, 0x7D
    addiu a0, sp, 0x70
    addiu a1, sp, 0x110
    jal func_001F5340
    addiu a2, a2, 0x3548
    jal SqObject_GetSize
    addiu a0, sp, 0x70
    daddu s1, v0, zero
    slti at, s1, 0x2
    bnel at, zero, L0031A674
    addiu a0, sp, 0x70
    b L0031A660
    daddu s3, zero, zero
L0031A60C:
    addiu a1, sp, 0x70
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x64(sp)
    ldl a1, 0x6B(sp)
    jal sq_pushobject
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x150
    lw a1, 0x150(sp)
    addiu a0, sp, 0x80
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s2, zero
    addiu a0, sp, 0x60
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L0031A660:
    addiu v0, s1, -0x1
    slt v0, s3, v0
    bnel v0, zero, L0031A60C
    addiu a0, sp, 0x60
    addiu a0, sp, 0x70
L0031A674:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x80
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x32
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, -0x5910
    addiu a0, sp, 0x110
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L0031A6C4
    addiu v0, zero, 0x1
L0031A6C0:
    addiu v0, zero, -0x1
L0031A6C4:
    ld ra, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

