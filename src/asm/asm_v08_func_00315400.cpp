/* ASM FALLBACK: ldl/ldr unaligned 8-byte copies and many string temporaries; C cannot reproduce */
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
extern "C" void sq_getinstanceup_Wrapper7(void);
extern "C" void sq_getinstanceup_Wrapper8(void);
extern "C" void func_0030A700(void);
#pragma schedule off
extern "C" asm void CQuaternionSq_SqCtor(void) {
    addiu sp, sp, -0x170
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00119AD0
    swc1 $f20, 0x0(sp)
    addiu v1, zero, 0x1
    bnel v0, v1, L003155BC
    addiu a2, zero, 0x2
    jal func_000D6BD0
    addiu a0, zero, 0x4
    daddu s0, v0, zero
    beql s0, zero, L00315460
    daddu a0, s1, zero
    jal func_000D6BD0
    addiu a0, zero, 0x10
    sw v0, 0x0(s0)
    daddu a0, s1, zero
L00315460:
    jal func_00119AD0
    nop
    blezl v0, L0031548C
    lw v1, 0x104(sp)
    jal func_0011AB60
    addiu a0, sp, 0x100
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0x100
    lw v1, 0x104(sp)
L0031548C:
    lw v0, 0x100(sp)
    sw v1, 0x13C(sp)
    sw v0, 0x138(sp)
    ld a1, 0x138(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x140
    jal func_001F5B10
    addiu a0, sp, 0xF0
    lui a1, 0x2A
    addiu a0, sp, 0xF0
    addiu a1, a1, 0x2710
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0x140
    addiu a1, a1, 0x3328
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xF0
    lui a2, 0x7D
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x140
    jal func_001F5340
    addiu a2, a2, 0x3320
    jal SqObject_GetSize
    addiu a0, sp, 0xE0
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnel at, zero, L00315570
    addiu a0, sp, 0xE0
    b L0031555C
    daddu s3, zero, zero
L00315508:
    addiu a1, sp, 0xE0
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0xD4(sp)
    ldl a1, 0xDB(sp)
    jal sq_pushobject
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x154
    lw a1, 0x154(sp)
    addiu a0, sp, 0xF0
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s1, zero
    addiu a0, sp, 0xD0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L0031555C:
    addiu v0, s2, -0x1
    slt v0, s3, v0
    bnel v0, zero, L00315508
    addiu a0, sp, 0xD0
    addiu a0, sp, 0xE0
L00315570:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF0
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
    addiu a2, a2, 0x59E0
    addiu a0, sp, 0x140
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L003159B4
    addiu v0, zero, 0x1
L003155BC:
    bnel v0, a2, L00315798
    addiu v1, zero, 0x5
    daddu a1, a2, zero
    jal sq_getinstanceup_Wrapper7
    daddu a0, s1, zero
    beql v0, zero, L003155EC
    daddu v0, zero, zero
    daddu a0, s1, zero
    jal sq_getinstanceup_Wrapper8
    addiu a1, zero, 0x2
    daddu s2, v0, zero
    daddiu v0, zero, 0x1
L003155EC:
    beqz v0, L003159A4
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x4
    daddu s0, v0, zero
    beql s0, zero, L0031563C
    daddu a0, s1, zero
    jal func_000D6BD0
    addiu a0, zero, 0x10
    sw v0, 0x0(s0)
    lw v1, 0x0(s2)
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(v1)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(v1)
    swc1 $f0, 0x8(v0)
    lwc1 $f0, 0xC(v1)
    swc1 $f0, 0xC(v0)
    daddu a0, s1, zero
L0031563C:
    jal func_00119AD0
    nop
    blezl v0, L00315668
    lw v1, 0xCC(sp)
    jal func_0011AB60
    addiu a0, sp, 0xC8
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0xC8
    lw v1, 0xCC(sp)
L00315668:
    lw v0, 0xC8(sp)
    sw v1, 0x124(sp)
    sw v0, 0x120(sp)
    ld a1, 0x120(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x128
    jal func_001F5B10
    addiu a0, sp, 0xB8
    lui a1, 0x2A
    addiu a0, sp, 0xB8
    addiu a1, a1, 0x2710
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0x128
    addiu a1, a1, 0x3328
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0xB8
    lui a2, 0x7D
    addiu a0, sp, 0xA8
    addiu a1, sp, 0x128
    jal func_001F5340
    addiu a2, a2, 0x3320
    jal SqObject_GetSize
    addiu a0, sp, 0xA8
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnel at, zero, L0031574C
    addiu a0, sp, 0xA8
    b L00315738
    daddu s3, zero, zero
L003156E4:
    addiu a1, sp, 0xA8
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x9C(sp)
    ldl a1, 0xA3(sp)
    jal sq_pushobject
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x150
    lw a1, 0x150(sp)
    addiu a0, sp, 0xB8
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s1, zero
    addiu a0, sp, 0x98
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L00315738:
    addiu v0, s2, -0x1
    slt v0, s3, v0
    bnel v0, zero, L003156E4
    addiu a0, sp, 0x98
    addiu a0, sp, 0xA8
L0031574C:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB8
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
    addiu a2, a2, 0x59E0
    addiu a0, sp, 0x128
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L003159B4
    addiu v0, zero, 0x1
L00315798:
    bne v0, v1, L003159A4
    nop
    addiu a0, sp, 0x16C
    jal func_0030A700
    daddu a1, s1, zero
    beqz v0, L003159A4
    nop
    addiu a0, sp, 0x168
    daddu a1, s1, zero
    jal func_0030A700
    addiu a2, zero, 0x3
    beqz v0, L003159A4
    nop
    addiu a0, sp, 0x164
    daddu a1, s1, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L003159A4
    nop
    addiu a0, sp, 0x160
    daddu a1, s1, zero
    jal func_0030A700
    addiu a2, zero, 0x5
    beqz v0, L003159A4
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x4
    daddu s0, v0, zero
    beql s0, zero, L00315848
    daddu a0, s1, zero
    lwc1 $f20, 0x160(sp)
    lwc1 $f21, 0x164(sp)
    lwc1 $f22, 0x168(sp)
    lwc1 $f23, 0x16C(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x10
    beql v0, zero, L00315844
    sw v0, 0x0(s0)
    swc1 $f23, 0x0(v0)
    swc1 $f22, 0x4(v0)
    swc1 $f21, 0x8(v0)
    swc1 $f20, 0xC(v0)
    sw v0, 0x0(s0)
L00315844:
    daddu a0, s1, zero
L00315848:
    jal func_00119AD0
    nop
    blezl v0, L00315874
    lw v1, 0x94(sp)
    jal func_0011AB60
    addiu a0, sp, 0x90
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    jal func_0011A930
    addiu a2, sp, 0x90
    lw v1, 0x94(sp)
L00315874:
    lw v0, 0x90(sp)
    sw v1, 0x10C(sp)
    sw v0, 0x108(sp)
    ld a1, 0x108(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x110
    jal func_001F5B10
    addiu a0, sp, 0x80
    lui a1, 0x2A
    addiu a0, sp, 0x80
    addiu a1, a1, 0x2710
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    lui a1, 0x7D
    addiu a0, sp, 0x110
    addiu a1, a1, 0x3328
    jal SqObject_RawSetStringObject
    addiu a2, sp, 0x80
    lui a2, 0x7D
    addiu a0, sp, 0x70
    addiu a1, sp, 0x110
    jal func_001F5340
    addiu a2, a2, 0x3320
    jal SqObject_GetSize
    addiu a0, sp, 0x70
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnel at, zero, L00315958
    addiu a0, sp, 0x70
    b L00315944
    daddu s3, zero, zero
L003158F0:
    addiu a1, sp, 0x70
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    ldr a1, 0x64(sp)
    ldl a1, 0x6B(sp)
    jal sq_pushobject
    daddu a0, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, -0x1
    jal sq_gettypetag
    addiu a2, sp, 0x14C
    lw a1, 0x14C(sp)
    addiu a0, sp, 0x80
    jal SqObject_RawSetIntUserPointer
    daddu a2, s0, zero
    jal func_00119B70
    daddu a0, s1, zero
    addiu a0, sp, 0x60
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L00315944:
    addiu v0, s2, -0x1
    slt v0, s3, v0
    bnel v0, zero, L003158F0
    addiu a0, sp, 0x60
    addiu a0, sp, 0x70
L00315958:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x80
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
    addiu a2, a2, 0x59E0
    addiu a0, sp, 0x110
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L003159B4
    addiu v0, zero, 0x1
L003159A4:
    lui a1, 0x7D
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, 0x3180
L003159B4:
    ld ra, 0x50(sp)
    lwc1 $f23, 0xC(sp)
    lq s3, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on
/* CQuaternionSq_SqCtor was func_00315400 (address 0x00315400); evidence: analysis/naming/names.csv */
