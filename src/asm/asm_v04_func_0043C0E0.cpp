/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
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
#pragma schedule off
extern "C" asm void func_0043C0E0(void) {
    addiu sp, sp, -0x130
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
    sw a0, 0x120(sp)
    lw a0, 0x120(sp)
    jal func_00119AD0
    nop
    sw v0, 0x110(sp)
    lw v0, 0x120(sp)
    sw v0, 0x114(sp)
    lw s7, 0x110(sp)
    addiu v0, zero, 0x1
    bne s7, v0, L0043C3A4
    nop
    addiu a0, zero, 0x20
    jal func_000D6BD0
    nop
    daddu s3, v0, zero
    beqz v0, L0043C1B4
    nop
    daddu s0, s3, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1C(s0)
    addiu a0, s0, 0x10
    jal func_001F94C0
    nop
    sw zero, 0x0(s0)
    sw zero, 0x4(s0)
    lui v0, 0x81
    lw v0, 0x5CA0(v0)
    sw v0, 0x8(s0)
    addiu v0, zero, 0x1
    sb v0, 0xC(s0)
    addiu a0, sp, 0xA0
    addiu a1, s0, 0x10
    lui a2, 0x7C
    addiu a2, a2, 0x2DD0
    jal func_000DB420
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    daddu fp, s0, zero
    daddu s3, fp, zero
L0043C1B4:
    daddu s4, s3, zero
    lw a0, 0x120(sp)
    jal func_00119AD0
    nop
    sw v0, 0x108(sp)
    lw v0, 0x120(sp)
    sw v0, 0x10C(sp)
    lw v0, 0x108(sp)
    blez v0, L0043C1FC
    nop
    addiu a0, sp, 0xE0
    jal func_0011AB60
    nop
    lw a0, 0x10C(sp)
    addiu a1, zero, 0x1
    addiu a2, sp, 0xE0
    jal func_0011A930
    nop
L0043C1FC:
    addiu v0, sp, 0xE0
    addiu v1, sp, 0xE8
    ld v0, 0x0(v0)
    sd v0, 0x0(v1)
    addiu s6, sp, 0xE8
    daddu s5, s6, zero
    addiu v0, sp, 0x100
    lwc1 $f1, 0x0(s5)
    lwc1 $f0, 0x4(s5)
    swc1 $f1, 0x0(v0)
    swc1 $f0, 0x4(v0)
    addiu a0, sp, 0xF0
    ld a1, 0x100(sp)
    jal SquirrelObject_ConstructFromHandle
    nop
    addiu a0, sp, 0xD0
    jal func_001F5B10
    nop
    lui a1, 0x44
    addiu a1, a1, -0x4820
    addiu a0, sp, 0xD0
    daddu a2, s4, zero
    jal SqObject_RawSetIntUserPointer
    nop
    addiu a0, sp, 0xF0
    lui a1, 0x80
    addiu a1, a1, -0x5C30
    addiu a2, sp, 0xD0
    jal SqObject_RawSetStringObject
    nop
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xF0
    lui a2, 0x80
    addiu a2, a2, -0x5C38
    jal func_001F5340
    nop
    addiu a0, sp, 0xC0
    jal SqObject_GetSize
    nop
    daddu s2, v0, zero
    slti at, s2, 0x2
    bnez at, L0043C334
    nop
    addiu s2, s2, -0x1
    daddu s1, zero, zero
    b L0043C328
    nop
L0043C2B8:
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xC0
    daddu a2, s1, zero
    jal SquirrelObject_GetValueInt
    nop
    lw a0, 0x120(sp)
    ldr a1, 0xB4(sp)
    ldl a1, 0xBB(sp)
    jal sq_pushobject
    nop
    lw a0, 0x120(sp)
    addiu a1, zero, -0x1
    addiu a2, sp, 0x118
    jal sq_gettypetag
    nop
    lw a1, 0x118(sp)
    addiu a0, sp, 0xD0
    daddu a2, s4, zero
    jal SqObject_RawSetIntUserPointer
    nop
    lw a0, 0x120(sp)
    jal func_00119B70
    nop
    addiu a0, sp, 0xB0
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    nop
    addiu s1, s1, 0x1
L0043C328:
    slt v0, s1, s2
    bnez v0, L0043C2B8
    nop
L0043C334:
    addiu a0, sp, 0xC0
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    nop
    addiu a0, sp, 0xD0
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    nop
    lw a0, 0x120(sp)
    addiu a1, zero, 0x1
    daddu a2, s4, zero
    jal sq_setinstanceup
    nop
    lw a0, 0x120(sp)
    addiu a1, zero, 0x1
    lui a2, 0x44
    addiu a2, a2, -0x3C20
    jal sq_setreleasehook
    nop
    addiu v0, zero, 0x1
    sw v0, 0x11C(sp)
    addiu a0, sp, 0xF0
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    nop
    lw v0, 0x11C(sp)
    b L0043C3A8
    nop
L0043C3A4:
    addiu v0, zero, -0x1
L0043C3A8:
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
    addiu sp, sp, 0x130
    jr ra
    nop
}
#pragma schedule on

