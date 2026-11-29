/* ASM FALLBACK: float constant 10000.0f materialised by lui/ori, compiler emits addiu+cvt */
#include "common.h"
#pragma schedule off
extern "C" void func_00536BF0(void);
extern "C" void func_00536CA0(void);
extern "C" void func_00536CD0(void);
extern "C" asm void func_00536B80(void) {
    addiu sp, sp, -0x10
    lui v0, 0x3F80
    mtc1 v0, $f14
    sd ra, 0x0(sp)
    mtc1 zero, $f12
    mov.s $f15, $f14
    jal func_00536CA0
    mov.s $f13, $f12
    lui v0, 0x461C
    lui v1, 0x3F80
    ori v0, v0, 0x4000
    mtc1 v0, $f13
    lui v0, 0x437F
    mtc1 v1, $f12
    mtc1 v0, $f15
    mtc1 zero, $f14
    jal func_00536BF0
    nop 
    jal func_00536CD0
    addiu a0, zero, 0x1
    lui a0, 0x300E
    lui v1, 0x8A
    ori a0, a0, 0xC000
    sw a0, 0x4324(v1)
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
