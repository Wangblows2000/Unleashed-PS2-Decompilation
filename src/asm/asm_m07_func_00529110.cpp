/* ASM FALLBACK: library code with pipeline nops not emitted by mwccps2 3.0.1 -O4,s game settings */
#include "common.h"
extern "C" void func_005182E0(void);
extern "C" void func_00518590(void);
extern "C" void func_00518850(void);
extern "C" void func_005188A0(void);
extern "C" void func_00518AB0(void);
extern "C" void func_0051A470(void);
extern "C" void func_0051DB40(void);
extern "C" void func_0051DC90(void);
#pragma schedule off
extern "C" asm void func_00529110(void) {
    addiu sp, sp, -0xC0
    daddu v1, a3, zero
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a2, zero
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    beqz v1, L0052915C
    sw a3, 0xB0(sp)
    b L00529164
    daddu s6, a3, zero
L0052915C:
    lui s6, 0x81
    addiu s6, s6, 0x6B60
L00529164:
    lw v1, 0x28(s4)
    blez v1, L00529390
    daddu s3, zero, zero
    daddu s7, zero, zero
    daddu s1, s5, zero
    daddu s0, fp, zero
L0052917C:
    lw a0, 0x30(s4)
    lui v1, 0x1
    ori v1, v1, 0xE000
    addu s2, a0, s7
    lw a0, 0x0(s2)
    and v1, a0, v1
    bnez v1, L005292B8
    nop
    lh v1, 0x6(s2)
    addiu v0, zero, -0x1
    bne v1, v0, L005291D8
    nop
    lw v0, 0xB0(sp)
    beqz v0, L005291C8
    nop
    daddu a1, s6, zero
    b L005291E0
    sw s6, 0xA0(sp)
    nop
L005291C8:
    lui a1, 0x81
    addiu a1, a1, 0x6B60
    b L005291E0
    sw a1, 0xA0(sp)
L005291D8:
    sll v0, v1, 6
    addu a1, s5, v0
L005291E0:
    lwc1 $f12, 0x0(s0)
    lwc1 $f13, 0x4(s0)
    lwc1 $f14, 0x8(s0)
    jal func_005188A0
    daddu a0, s1, zero
    lw v1, 0x0(s2)
    andi v0, v1, 0x1000
    beqz v0, L00529218
    nop
    lw a1, 0xA0(sp)
    jal func_00518AB0
    daddu a0, s1, zero
    b L00529288
    nop
L00529218:
    lui v0, 0x1C
    and v0, v1, v0
    beqz v0, L00529288
    nop
    lui v0, 0x4
    and v0, v1, v0
    beqz v0, L00529248
    nop
    daddu a0, s1, zero
    jal func_0051A470
    daddu a1, zero, zero
    nop
L00529248:
    lw v1, 0x0(s2)
    lui v0, 0x8
    and v0, v1, v0
    beqz v0, L00529268
    nop
    daddu a0, s1, zero
    jal func_0051A470
    addiu a1, zero, 0x1
L00529268:
    lw v1, 0x0(s2)
    lui v0, 0x10
    and v0, v1, v0
    beqz v0, L00529288
    nop
    daddu a0, s1, zero
    jal func_0051A470
    addiu a1, zero, 0x2
L00529288:
    daddu a0, s1, zero
    daddu a1, s1, zero
    jal func_00518590
    addiu a2, s0, 0x10
    lwc1 $f12, 0x20(s0)
    daddu a0, s1, zero
    lwc1 $f13, 0x24(s0)
    lwc1 $f14, 0x28(s0)
    jal func_00518850
    daddu a1, s1, zero
    b L00529370
    nop
L005292B8:
    andi v1, a0, 0x8000
    beqz v1, L00529328
    nop
    lh v0, 0x6(s2)
    daddu a0, s1, zero
    sll v0, v0, 6
    jal func_005182E0
    addu a1, s5, v0
    lh a2, 0x8(s2)
    daddu a0, s1, zero
    lw v0, 0x30(s4)
    daddu a3, s4, zero
    daddu t0, fp, zero
    daddu t1, s6, zero
    sll v1, a2, 3
    sll a1, a2, 6
    addu v1, v1, a2
    addu a1, s5, a1
    sll v1, v1, 4
    daddu t2, s3, zero
    addu v0, v0, v1
    lh v0, 0x8(v0)
    sll v0, v0, 6
    jal func_0051DC90
    addu a2, s5, v0
    b L00529370
    nop
    nop
L00529328:
    andi v1, a0, 0x4000
    beqz v1, L00529370
    nop
    lh v0, 0x6(s2)
    daddu a0, s1, zero
    sll v0, v0, 6
    jal func_005182E0
    addu a1, s5, v0
    lh v0, 0x8(s2)
    daddu a0, s1, zero
    daddu a2, s4, zero
    daddu a3, fp, zero
    daddu t0, s6, zero
    daddu t1, s3, zero
    sll v0, v0, 6
    jal func_0051DB40
    addu a1, s5, v0
    nop
L00529370:
    lw v1, 0x28(s4)
    addiu s3, s3, 0x1
    addiu s7, s7, 0x90
    addiu s1, s1, 0x40
    slt v1, s3, v1
    bnez v1, L0052917C
    addiu s0, s0, 0x30
    nop
L00529390:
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
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

