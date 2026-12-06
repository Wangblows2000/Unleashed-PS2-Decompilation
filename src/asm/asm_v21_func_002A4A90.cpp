/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_getinteger_Wrapper4(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
#pragma schedule off
extern "C" asm void func_002A4A90(void) {
    addiu sp, sp, -0x1E0
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, t3, zero
    sq s4, 0x40(sp)
    daddu s5, t2, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    sq s0, 0x0(sp)
    daddu s1, t0, zero
    daddu s0, t1, zero
    daddu a0, s4, zero
    jal func_001F5230
    daddu a1, s3, zero
    beql v0, zero, L002A4DE0
    lw v0, 0x1E0(sp)
    addiu a0, sp, 0x1D0
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s3, zero
    jal SqObject_GetSize
    addiu a0, sp, 0x1D0
    slt s7, s2, v0
    addiu a0, sp, 0x1D0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beqz s7, L002A4DDC
    nop
    addiu a0, sp, 0x1C0
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s3, zero
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1C0
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x1B0
    jal func_001F5230
    daddu a1, s1, zero
    daddu s7, v0, zero
    addiu a0, sp, 0x1B0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1C0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beqz s7, L002A4DDC
    nop
    addiu a0, sp, 0x1A0
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s3, zero
    addiu a0, sp, 0x190
    addiu a1, sp, 0x1A0
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x180
    addiu a1, sp, 0x190
    jal func_001F5340
    daddu a2, s1, zero
    jal SqObject_GetSize
    addiu a0, sp, 0x180
    slt s7, s0, v0
    addiu a0, sp, 0x180
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x190
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1A0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beqz s7, L002A4DDC
    nop
    addiu a0, sp, 0x170
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s3, zero
    addiu a0, sp, 0x160
    addiu a1, sp, 0x170
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x150
    addiu a1, sp, 0x160
    jal func_001F5340
    daddu a2, s1, zero
    addiu a0, sp, 0x140
    addiu a1, sp, 0x150
    jal SquirrelObject_GetValueInt
    daddu a2, s0, zero
    addiu a0, sp, 0x140
    jal func_001F5230
    daddu a1, s5, zero
    daddu s7, v0, zero
    addiu a0, sp, 0x140
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x150
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x160
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x170
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beqz s7, L002A4DDC
    nop
    addiu a0, sp, 0x130
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s3, zero
    addiu a0, sp, 0x120
    addiu a1, sp, 0x130
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x110
    addiu a1, sp, 0x120
    jal func_001F5340
    daddu a2, s1, zero
    addiu a0, sp, 0x100
    addiu a1, sp, 0x110
    jal SquirrelObject_GetValueInt
    daddu a2, s0, zero
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x100
    jal func_001F5340
    daddu a2, s5, zero
    jal SqObject_GetSize
    addiu a0, sp, 0xF0
    slt s7, s6, v0
    addiu a0, sp, 0xF0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x100
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x120
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x130
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beqz s7, L002A4DDC
    nop
    daddu a1, s4, zero
    daddu a2, s3, zero
    jal func_001F5340
    addiu a0, sp, 0xE0
    daddu a2, s2, zero
    addiu a0, sp, 0xD0
    jal SquirrelObject_GetValueInt
    addiu a1, sp, 0xE0
    daddu a2, s1, zero
    addiu a0, sp, 0xC0
    jal func_001F5340
    addiu a1, sp, 0xD0
    daddu a2, s0, zero
    addiu a0, sp, 0xB0
    jal SquirrelObject_GetValueInt
    addiu a1, sp, 0xC0
    daddu a2, s5, zero
    addiu a0, sp, 0xA0
    jal func_001F5340
    addiu a1, sp, 0xB0
    daddu a2, s6, zero
    addiu a0, sp, 0x90
    jal SquirrelObject_GetValueInt
    addiu a1, sp, 0xA0
    ldr a1, 0x94(sp)
    ldl a1, 0x9B(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s0, v0, zero
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xE0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002A4DE0
    daddu v0, s0, zero
L002A4DDC:
    lw v0, 0x1E0(sp)
L002A4DE0:
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1E0
}
#pragma schedule on

