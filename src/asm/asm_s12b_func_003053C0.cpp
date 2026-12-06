/* ASM FALLBACK: 4 C attempts did not reproduce the original (object handle temporary and allocation null-check layout) */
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
extern "C" void sq_getinstanceup_Wrapper13(void);
extern "C" void sq_getinstanceup_Wrapper14(void);
extern "C" void CVectorSq_Construct2(void);
extern "C" void CVectorSq_Construct3(void);
#pragma schedule off
extern "C" asm void func_003053C0(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00119AD0
    sq s0, 0x0(sp)
    addiu v1, zero, 0x1
    bnel v0, v1, L003055A8
    addiu a1, zero, 0x2
    jal func_000D6BD0
    addiu a0, zero, 0x20
    beqz v0, L0030544C
    daddu s0, v0, zero
    mtc1 zero, $f12
    addiu s1, s0, 0x4
    daddu a0, s1, zero
    mov.s $f13, $f12
    jal CVectorSq_Construct3
    mov.s $f14, $f12
    mtc1 zero, $f12
    lui v0, 0x3F80
    mtc1 v0, $f13
    addiu a0, s1, 0x8
    jal CVectorSq_Construct3
    mov.s $f14, $f12
    mtc1 zero, $f12
    lui v0, 0x3F80
    mtc1 v0, $f14
    addiu a0, s1, 0x10
    jal CVectorSq_Construct3
    mov.s $f13, $f12
    lui v0, 0xBF80
    sw v0, 0x18(s1)
L0030544C:
    jal func_00119AD0
    daddu a0, s2, zero
    blezl v0, L00305478
    lw v1, 0xBC(sp)
    jal func_0011AB60
    addiu a0, sp, 0xB8
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0xB8
    lw v1, 0xBC(sp)
L00305478:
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
    addiu a1, a1, 0x5140
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0xE0
    addiu a1, a1, 0x27D8
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xA8
    lui a2, 0x7D
    addiu a0, sp, 0x98
    addiu a1, sp, 0xE0
    jal func_001F5340
    addiu a2, a2, 0x27D0
    jal SqObject_GetSize
    addiu a0, sp, 0x98
    daddu s1, v0, zero
    slti at, s1, 0x2
    bnel at, zero, L0030555C
    addiu a0, sp, 0x98
    b L00305548
    daddu s3, zero, zero
L003054F4:
    addiu a1, sp, 0x98
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x8C(sp)
    ldl a1, 0x93(sp)
    jal sq_pushobject
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0xF4
    lw a1, 0xF4(sp)
    addiu a0, sp, 0xA8
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s2, zero
    addiu a0, sp, 0x88
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L00305548:
    addiu v0, s1, -0x1
    slt v0, s3, v0
    bnel v0, zero, L003054F4
    addiu a0, sp, 0x88
    addiu a0, sp, 0x98
L0030555C:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x30
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, 0x57A0
    addiu a0, sp, 0xE0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L00305784
    addiu v0, zero, 0x1
L003055A8:
    bnel v0, a1, L00305784
    addiu v0, zero, -0x1
    jal sq_getinstanceup_Wrapper14
    daddu a0, s2, zero
    beql v0, zero, L003055D4
    daddu v0, zero, zero
    daddu a0, s2, zero
    jal sq_getinstanceup_Wrapper13
    addiu a1, zero, 0x2
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L003055D4:
    beqz v0, L00305780
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x20
    beqz v0, L00305624
    daddu s0, v0, zero
    lw v0, 0x0(s1)
    addiu s3, s0, 0x4
    daddu a0, s3, zero
    addiu a1, s1, 0x4
    jal CVectorSq_Construct2
    sw v0, 0x0(s0)
    addiu a0, s3, 0x8
    jal CVectorSq_Construct2
    addiu a1, s1, 0xC
    addiu a0, s3, 0x10
    jal CVectorSq_Construct2
    addiu a1, s1, 0x14
    lwc1 $f0, 0x1C(s1)
    swc1 $f0, 0x18(s3)
L00305624:
    jal func_00119AD0
    daddu a0, s2, zero
    blezl v0, L00305650
    lw v1, 0x84(sp)
    jal func_0011AB60
    addiu a0, sp, 0x80
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0x80
    lw v1, 0x84(sp)
L00305650:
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
    addiu a1, a1, 0x5140
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0xC8
    addiu a1, a1, 0x27D8
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0x70
    lui a2, 0x7D
    addiu a0, sp, 0x60
    addiu a1, sp, 0xC8
    jal func_001F5340
    addiu a2, a2, 0x27D0
    jal SqObject_GetSize
    addiu a0, sp, 0x60
    daddu s1, v0, zero
    slti at, s1, 0x2
    bnel at, zero, L00305734
    addiu a0, sp, 0x60
    b L00305720
    daddu s3, zero, zero
L003056CC:
    addiu a1, sp, 0x60
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x54(sp)
    ldl a1, 0x5B(sp)
    jal sq_pushobject
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0xF0
    lw a1, 0xF0(sp)
    addiu a0, sp, 0x70
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s2, zero
    addiu a0, sp, 0x50
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L00305720:
    addiu v0, s1, -0x1
    slt v0, s3, v0
    bnel v0, zero, L003056CC
    addiu a0, sp, 0x50
    addiu a0, sp, 0x60
L00305734:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal sq_setinstanceup
    addiu a1, zero, 0x1
    lui a2, 0x30
    daddu a0, s2, zero
    addiu a1, zero, 0x1
    jal sq_setreleasehook
    addiu a2, a2, 0x57A0
    addiu a0, sp, 0xC8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L00305784
    addiu v0, zero, 0x1
L00305780:
    addiu v0, zero, -0x1
L00305784:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

