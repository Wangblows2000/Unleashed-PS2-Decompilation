/* ASM FALLBACK: C attempts reach 117/170; FP register choice in the final clamp (div.s/min/max) not reproduced */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E370(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00176AD0(void);
extern "C" void func_00183320(void);
extern "C" void func_00183720(void);
extern "C" void func_001856D0(void);
extern "C" void func_00185AB0(void);
extern "C" void func_0018F280(void);
extern "C" void func_001B4CA0(void);
extern "C" void func_001DC470(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_001B48E0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s0, a0, zero
    jal func_00164070
    swc1 f20, 0x0(sp)
    daddu s1, v0, zero
    lui v0, 0xBF80
    mtc1 v0, f12
    jal func_00185AB0
    daddu a0, s1, zero
    jal func_001DC470
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001856D0
    addiu a1, zero, 0x18
    lw a0, 0x114(s1)
    addiu a1, sp, 0xA0
    addiu a2, sp, 0x9C
    jal func_00167510
    addiu a3, zero, 0xCF
    beql v0, zero, L001B4950
    lwc1 f0, -0x50BC(gp)
    jal func_00167660
    lw a0, 0xA0(sp)
    lwc1 f1, 0x9C(sp)
    mul.s f0, f1, f0
L001B4950:
    lui a1, 0x7B
    addiu a0, sp, 0x90
    swc1 f0, 0x68(s0)
    jal func_000DCC90
    addiu a1, a1, 0x6FE8
    addiu a0, sp, 0xBC
    addiu a1, s0, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x90
    lw v1, 0xBC(sp)
    addiu v0, s0, 0x3C
    beql v1, v0, L001B49D8
    addiu a0, sp, 0x90
    lw a0, 0x18(v1)
    beql a0, zero, L001B49A8
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001B49B0
    lw a0, 0x0(v0)
L001B49A8:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L001B49B0:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L001B49D4
    nop
    lw v0, 0xBC(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    swc1 f0, 0x68(s0)
L001B49D4:
    addiu a0, sp, 0x90
L001B49D8:
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s1, zero
    jal func_0018F280
    addiu a1, zero, 0x1
    daddu s0, v0, zero
    addiu a0, sp, 0x70
    jal func_00183720
    daddu a1, s1, zero
    daddu a0, s0, zero
    addiu a1, sp, 0xB8
    addiu a2, sp, 0xB4
    jal func_00167510
    addiu a3, zero, 0x6C
    beql v0, zero, L001B4A28
    lwc1 f20, -0x50BC(gp)
    jal func_00167660
    lw a0, 0xB8(sp)
    lwc1 f1, 0xB4(sp)
    mul.s f20, f1, f0
L001B4A28:
    jal func_001F93A0
    addiu a0, sp, 0x70
    c.le.s f0, f20
    bc1f L001B4A40
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L001B4A40:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L001B4ACC
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x60
    jal func_00183720
    daddu a1, s1, zero
    addiu a0, sp, 0x50
    jal func_001F93C0
    addiu a1, sp, 0x60
    daddu a0, s0, zero
    addiu a1, sp, 0xB0
    addiu a2, sp, 0xAC
    jal func_00167510
    addiu a3, zero, 0x6C
    beql v0, zero, L001B4A98
    lwc1 f12, -0x50BC(gp)
    jal func_00167660
    lw a0, 0xB0(sp)
    lwc1 f1, 0xAC(sp)
    mul.s f12, f1, f0
L001B4A98:
    addiu a0, sp, 0x80
    jal func_0016F6D0
    addiu a1, sp, 0x50
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x80
    sw v0, 0x5C(sp)
    jal func_00183320
    sw v0, 0x6C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
L001B4ACC:
    daddu a0, s1, zero
    jal func_0016E2C0
    addiu a1, zero, 0x72
    addiu a0, sp, 0x40
    jal func_00183720
    daddu a1, s1, zero
    daddu a0, s0, zero
    addiu a1, sp, 0xA8
    addiu a2, sp, 0xA4
    jal func_00167510
    addiu a3, zero, 0x6C
    beql v0, zero, L001B4B10
    lwc1 f20, -0x50BC(gp)
    jal func_00167660
    lw a0, 0xA8(sp)
    lwc1 f1, 0xA4(sp)
    mul.s f20, f1, f0
L001B4B10:
    jal func_001F93A0
    addiu a0, sp, 0x40
    nop
    nop
    div.s f1, f0, f20
    lui v0, 0x3F80
    mtc1 v0, f0
    nop
    c.lt.s f0, f1
    bc1fl L001B4B3C
    mov.s f0, f1
L001B4B3C:
    lwc1 f12, -0x7DBC(gp)
    c.le.s f12, f0
    bc1tl L001B4B4C
    mov.s f12, f0
L001B4B4C:
    jal func_0016E370
    daddu a0, s1, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    lw t9, 0x0(s1)
    lw t9, 0xC8(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld ra, 0x30(sp)
    lwc1 f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xC0
}
