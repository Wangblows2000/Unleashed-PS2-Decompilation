/* ASM FALLBACK: inlined std container iteration and shared_ptr copies not reproduced in C */
#include "common.h"
extern "C" void func_000ED300(void);
extern "C" void func_000FEA60(void);
extern "C" void func_0010BB70(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016DF10(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_00194480(void);
extern "C" void func_00194770(void);
extern "C" void func_001DC880(void);
extern "C" void func_001E8750(void);
extern "C" void func_001E9DD0(void);
extern "C" void func_001EA4E0(void);
extern "C" void func_001EA750(void);
extern "C" void func_001EA810(void);
extern "C" void func_00201C00(void);
extern "C" void func_002021C0(void);
extern "C" void func_00202200(void);
#pragma schedule off
extern "C" asm void func_001D7EC0(void) {
    addiu sp, sp, -0x100
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    sw zero, 0x0(a1)
    lw s0, 0xDC0(a0)
    daddu a1, s3, zero
    jal func_0016DF10
    addiu a0, sp, 0x90
    daddu a0, s0, zero
    jal func_00202200
    addiu a1, sp, 0x90
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xF0
    jal func_001EA810
    addiu a2, sp, 0xEC
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xE8
    jal func_00194770
    addiu a2, sp, 0xE4
    addiu a0, sp, 0x80
    jal func_0016DE60
    daddu a1, s3, zero
    addiu a0, sp, 0x70
    jal func_0016DE60
    daddu a1, s3, zero
    daddu a2, s1, zero
    addiu a0, sp, 0x60
    jal func_000ED300
    addiu a1, sp, 0x70
    lw a0, 0xDC0(s3)
    addiu a1, sp, 0xC0
    addiu a2, sp, 0x80
    addiu a3, sp, 0x60
    jal func_002021C0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu s4, sp, 0xC4
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    lw v0, 0xC8(sp)
    b L001D8170
    sw v0, 0xF8(sp)
L001D7F8C:
    jal func_00201C00
    lw a0, 0x30(v1)
    beql v0, zero, L001D8168
    addiu a0, sp, 0xF8
    jal func_0010BB70
    daddu a0, v0, zero
    sw v0, 0xF4(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0xD0
    jal func_001E9DD0
    addiu a2, sp, 0xF4
    lw v1, 0xE0(sp)
    addiu v0, sp, 0xD4
    bne v1, v0, L001D8164
    nop
    jal func_001E8750
    addiu a0, sp, 0xB8
    lw v1, 0xB8(sp)
    lw v0, 0xBC(sp)
    sw v1, 0xB0(sp)
    beqz v0, L001D7FF4
    sw v0, 0xB4(sp)
    lw v1, 0xB4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001D7FF4:
    lw a3, 0xF4(sp)
    lui a1, 0x7C
    daddu a0, s3, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x697
    jal func_0016E8B0
    addiu t0, sp, 0xB0
    lw s1, 0xB4(sp)
    beqz s1, L001D805C
    andi s0, v0, 0xFF
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001D805C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001D805C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001D805C:
    beql s0, zero, L001D810C
    addiu a0, sp, 0xA8
    lw v0, 0xB8(sp)
    daddu a0, s3, zero
    lw a2, 0x18(v0)
    jal func_001DC880
    addiu a1, v0, 0x10
    bnez v0, L001D8108
    nop
    lw v0, 0xF4(sp)
    sw v0, 0x0(s2)
    lw s0, 0xBC(sp)
    beql s0, zero, L001D80D8
    lw a1, 0xC4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D80D4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D80D4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001D80D4:
    lw a1, 0xC4(sp)
L001D80D8:
    beql a1, zero, L001D80EC
    lw a1, 0xD4(sp)
    jal func_00194480
    addiu a0, sp, 0xC0
    lw a1, 0xD4(sp)
L001D80EC:
    beql a1, zero, L001D81B0
    addiu v0, zero, 0x1
    jal func_001EA4E0
    addiu a0, sp, 0xD0
    addiu v0, zero, 0x1
    b L001D81B0
    nop
L001D8108:
    addiu a0, sp, 0xA8
L001D810C:
    addiu a1, sp, 0xD0
    jal func_001EA750
    addiu a2, sp, 0xF4
    lw s0, 0xBC(sp)
    beqz s0, L001D8164
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D8164
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D8164
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001D8164:
    addiu a0, sp, 0xF8
L001D8168:
    jal func_000FEA60
    nop
L001D8170:
    lw v1, 0xF8(sp)
    dsll32 v0, s4, 0
    dsra32 v0, v0, 0
    bne v1, v0, L001D7F8C
    nop
    lw a1, 0xC4(sp)
    beql a1, zero, L001D819C
    lw a1, 0xD4(sp)
    jal func_00194480
    addiu a0, sp, 0xC0
    lw a1, 0xD4(sp)
L001D819C:
    beql a1, zero, L001D81B0
    daddu v0, zero, zero
    jal func_001EA4E0
    addiu a0, sp, 0xD0
    daddu v0, zero, zero
L001D81B0:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

