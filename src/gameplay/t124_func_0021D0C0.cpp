/* ASM FALLBACK: C attempts; FP register allocation not reproduced */
#include "common.h"
extern "C" void func_001191F0(void);
extern "C" void func_00119AD0(void);
extern "C" void sq_throwerror(void);
extern "C" void func_0027FEC0(void);
extern "C" void func_0027FED0(void);
extern "C" void func_002841E0(void);
extern "C" void func_0067B168(void);
#pragma schedule off
extern "C" asm void CAnim2dObject_SqDraw(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 f23, 0xC(sp)
    daddu a0, s1, zero
    swc1 f22, 0x8(sp)
    swc1 f21, 0x4(sp)
    jal func_00119AD0
    swc1 f20, 0x0(sp)
    daddu s0, v0, zero
    addiu v0, zero, 0x1
    bnel s0, v0, L0021D160
    addiu v0, zero, 0x2
    jal func_0067B168
    nop
    lw v0, 0x0(s2)
    beqz v0, L0021D158
    mov.s f20, f0
    jal func_0027FED0
    nop
    jal func_0067B168
    mov.s f21, f0
    c.eq.s f20, f0
    bc1tl L0021D140
    lw a0, 0x0(s2)
    jal func_0027FEC0
    mov.s f12, f20
    lw a0, 0x0(s2)
L0021D140:
    lui v0, 0x80
    mtc1 v0, f12
    jal func_002841E0
    lwc1 f13, -0x7F0C(gp)
    jal func_0027FEC0
    mov.s f12, f21
L0021D158:
    b L0021D33C
    daddu v0, zero, zero
L0021D160:
    bnel s0, v0, L0021D1E0
    addiu v0, zero, 0x3
    jal func_0067B168
    nop
    slti v0, s0, 0x2
    sw zero, 0x6C(sp)
    bnez v0, L0021D190
    mov.s f20, f0
    daddu a0, s1, zero
    addiu a1, zero, 0x2
    jal func_001191F0
    addiu a2, sp, 0x6C
L0021D190:
    lw v0, 0x0(s2)
    beqz v0, L0021D1D8
    lwc1 f21, 0x6C(sp)
    jal func_0027FED0
    nop
    jal func_0067B168
    mov.s f22, f0
    c.eq.s f20, f0
    bc1tl L0021D1C4
    lw a0, 0x0(s2)
    jal func_0027FEC0
    mov.s f12, f20
    lw a0, 0x0(s2)
L0021D1C4:
    lwc1 f13, -0x7F0C(gp)
    jal func_002841E0
    mov.s f12, f21
    jal func_0027FEC0
    mov.s f12, f22
L0021D1D8:
    b L0021D33C
    daddu v0, zero, zero
L0021D1E0:
    bnel s0, v0, L0021D280
    addiu a1, zero, 0x4
    jal func_0067B168
    nop
    slti v0, s0, 0x3
    sw zero, 0x68(sp)
    bnez v0, L0021D210
    mov.s f20, f0
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x68
L0021D210:
    lwc1 f22, 0x68(sp)
    slti v0, s0, 0x2
    bnez v0, L0021D230
    sw zero, 0x64(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x2
    jal func_001191F0
    addiu a2, sp, 0x64
L0021D230:
    lw v0, 0x0(s2)
    beqz v0, L0021D278
    lwc1 f21, 0x64(sp)
    jal func_0027FED0
    nop
    jal func_0067B168
    mov.s f23, f0
    c.eq.s f20, f0
    bc1tl L0021D264
    lw a0, 0x0(s2)
    jal func_0027FEC0
    mov.s f12, f20
    lw a0, 0x0(s2)
L0021D264:
    mov.s f12, f21
    jal func_002841E0
    mov.s f13, f22
    jal func_0027FEC0
    mov.s f12, f23
L0021D278:
    b L0021D33C
    daddu v0, zero, zero
L0021D280:
    bnel s0, a1, L0021D330
    lui a1, 0x7C
    slti v0, s0, 0x4
    bnez v0, L0021D2A0
    sw zero, 0x60(sp)
    daddu a0, s1, zero
    jal func_001191F0
    addiu a2, sp, 0x60
L0021D2A0:
    lwc1 f22, 0x60(sp)
    slti v0, s0, 0x3
    bnez v0, L0021D2C0
    sw zero, 0x5C(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x5C
L0021D2C0:
    lwc1 f21, 0x5C(sp)
    slti v0, s0, 0x2
    bnez v0, L0021D2E0
    sw zero, 0x58(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x2
    jal func_001191F0
    addiu a2, sp, 0x58
L0021D2E0:
    lw v0, 0x0(s2)
    beqz v0, L0021D328
    lwc1 f20, 0x58(sp)
    jal func_0027FED0
    nop
    jal func_0067B168
    mov.s f23, f0
    c.eq.s f22, f0
    bc1tl L0021D314
    lw a0, 0x0(s2)
    jal func_0027FEC0
    mov.s f12, f22
    lw a0, 0x0(s2)
L0021D314:
    mov.s f12, f20
    jal func_002841E0
    mov.s f13, f21
    jal func_0027FEC0
    mov.s f12, f23
L0021D328:
    b L0021D33C
    daddu v0, zero, zero
L0021D330:
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, 0x55B0
L0021D33C:
    ld ra, 0x40(sp)
    lwc1 f23, 0xC(sp)
    lq s2, 0x30(sp)
    lwc1 f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
/* CAnim2dObject_SqDraw was func_0021D0C0 (address 0x0021D0C0); evidence: analysis/naming/names.csv */
