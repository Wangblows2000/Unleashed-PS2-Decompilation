/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001ED970(void);
extern "C" void func_002C1A00(void);
extern "C" void func_002C2510(void);
extern "C" void func_003A0740(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0038D440(void) {
    addiu sp, sp, -0x20
    addiu v0, zero, 0x1
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x0(a1)
    beq v1, v0, L0038D46C
    addiu s0, zero, -0x1
    beql v1, zero, L0038D4BC
    addiu v0, zero, -0x1
    b L0038D4B8
    nop
L0038D46C:
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003A0740
    daddu a0, v0, zero
    addiu s0, zero, 0x3
    beql v0, s0, L0038D4B8
    addiu s0, zero, 0x2
    addiu v1, zero, 0x2
    beq v0, v1, L0038D4B8
    nop
    addiu v1, zero, 0x1
    beql v0, v1, L0038D4B8
    addiu s0, zero, 0x4
    b L0038D4B8
    addiu s0, zero, 0x5
    addiu s0, zero, 0x4
    b L0038D4B8
    nop
    addiu s0, zero, 0x2
L0038D4B8:
    addiu v0, zero, -0x1
L0038D4BC:
    beql s0, v0, L0038D590
    ld ra, 0x10(sp)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0038D51C
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038D50C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038D50C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0038D51C:
    lw v0, 0x8(v1)
    beqz v0, L0038D58C
    nop
    bnel v1, zero, L0038D57C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038D56C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038D56C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038D57C:
    daddu a2, s0, zero
    lw a0, 0x8(v0)
    jal func_002C1A00
    addiu a1, zero, 0x2
L0038D58C:
    ld ra, 0x10(sp)
L0038D590:
    addiu v0, zero, 0x1
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

