/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_001F1180(void);
extern "C" void func_001F13B0(void);
extern "C" void func_001FACF0(void);
extern "C" void hkpCdPointCollector_Construct2(void);
extern "C" void func_001FE1E0(void);
extern "C" void func_0054A410(void);
extern "C" void func_0054A4D0(void);
extern "C" void func_005F38B0(void);
extern "C" void func_005F38C0(void);
#pragma schedule off
extern "C" asm void func_001FDE30(void) {
    addiu sp, sp, -0x1A0
    lui v0, 0x86
    sd ra, 0x60(sp)
    lui v1, 0x3400
    sq s5, 0x50(sp)
    lwc1 $f0, -0x7E90(gp)
    sq s4, 0x40(sp)
    lwc1 $f1, -0x7EE4(gp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    addiu v0, v0, -0xF20
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    sw v1, 0x180(sp)
    daddu s2, a2, zero
    sw v1, 0x184(sp)
    daddu s0, t0, zero
    lwc1 $f3, 0x3C(a0)
    daddu a1, s1, zero
    lwc1 $f2, 0x40(a0)
    add.s $f2, $f3, $f2
    addiu a0, sp, 0xB0
    sw v0, 0x130(sp)
    sw v0, 0xF0(sp)
    sw zero, 0x160(sp)
    swc1 $f0, 0x134(sp)
    sw zero, 0x120(sp)
    swc1 $f0, 0xF4(sp)
    swc1 $f1, 0x180(sp)
    swc1 $f2, 0x184(sp)
    swc1 $f0, 0x15C(sp)
    swc1 $f0, 0x134(sp)
    swc1 $f0, 0x11C(sp)
    jal func_001F1180
    swc1 $f0, 0xF4(sp)
    lwc1 $f0, 0xB8(sp)
    lwc1 $f2, 0xB0(sp)
    lwc1 $f1, 0xB4(sp)
    swc1 $f0, 0x178(sp)
    lwc1 $f0, 0xBC(sp)
    swc1 $f2, 0x170(sp)
    swc1 $f1, 0x174(sp)
    beqz s0, L001FDFA4
    swc1 $f0, 0x17C(sp)
    jal func_001FACF0
    daddu a0, s4, zero
    lw a0, 0x8(v0)
    beqz a0, L001FDF08
    sw a0, 0x19C(sp)
    jal func_005F38B0
    nop
L001FDF08:
    jal func_001FACF0
    daddu a0, s4, zero
    lw s5, 0x8(v0)
    beqz s5, L001FDF30
    sw s5, 0x198(sp)
    jal func_0054A410
    addiu a0, s5, 0x98
    lw v0, 0x54(s5)
    jal func_0054A410
    addiu a0, v0, 0x8
L001FDF30:
    jal func_001FACF0
    daddu a0, s4, zero
    daddu s5, v0, zero
    addiu a0, sp, 0xA0
    jal func_001F1180
    daddu a1, s2, zero
    lw t9, 0x0(s5)
    daddu a0, s5, zero
    addiu a1, sp, 0xA0
    addiu a2, sp, 0x170
    addiu a3, sp, 0x130
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0xF0
    lw s5, 0x198(sp)
    beql s5, zero, L001FDF8C
    lw a0, 0x19C(sp)
    lw v0, 0x54(s5)
    jal func_0054A4D0
    addiu a0, v0, 0x8
    jal func_0054A4D0
    addiu a0, s5, 0x98
    lw a0, 0x19C(sp)
L001FDF8C:
    beql a0, zero, L001FDFE0
    lw v0, 0x160(sp)
    jal func_005F38C0
    nop
    b L001FDFDC
    nop
L001FDFA4:
    jal func_001FACF0
    daddu a0, s4, zero
    daddu s5, v0, zero
    addiu a0, sp, 0x90
    jal func_001F1180
    daddu a1, s2, zero
    lw t9, 0x0(s5)
    daddu a0, s5, zero
    addiu a1, sp, 0x90
    addiu a2, sp, 0x170
    addiu a3, sp, 0x130
    lw t9, 0x3C(t9)
    jalr ra, t9
    daddu t0, zero, zero
L001FDFDC:
    lw v0, 0x160(sp)
L001FDFE0:
    sltu v0, zero, v0
    beql v0, zero, L001FE08C
    lw v0, 0x120(sp)
    lwc1 $f1, 0x144(sp)
    lw v0, 0x160(sp)
    lwc1 $f0, 0x148(sp)
    lw a3, 0x164(sp)
    lwc1 $f2, 0x140(sp)
    lw v1, 0x168(sp)
    swc1 $f1, 0xC4(sp)
    sw v0, 0xE0(sp)
    swc1 $f0, 0xC8(sp)
    lw v0, 0x16C(sp)
    lwc1 $f1, 0x150(sp)
    daddu a1, s1, zero
    lwc1 $f0, 0x154(sp)
    daddu a2, s2, zero
    swc1 $f2, 0xC0(sp)
    addiu a0, sp, 0x70
    swc1 $f1, 0xD0(sp)
    sw a3, 0xE4(sp)
    swc1 $f0, 0xD4(sp)
    sw v1, 0xE8(sp)
    lwc1 $f2, 0x14C(sp)
    sw v0, 0xEC(sp)
    lwc1 $f1, 0x158(sp)
    lwc1 $f0, 0x15C(sp)
    swc1 $f2, 0xCC(sp)
    swc1 $f1, 0xD8(sp)
    jal func_000ED2F0
    swc1 $f0, 0xDC(sp)
    addiu a0, sp, 0x80
    jal func_001F1180
    addiu a1, sp, 0x70
    daddu a0, s4, zero
    addiu a1, sp, 0xC0
    addiu a2, zero, 0x1
    jal func_001FE1E0
    addiu a3, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L001FE0D0
    sw v0, 0x7C(sp)
L001FE08C:
    sltu v0, zero, v0
    bnez v0, L001FE0D0
    nop
    lui v0, 0x86
    addiu a0, sp, 0xF0
    addiu v0, v0, -0xF20
    daddu a1, zero, zero
    jal hkpCdPointCollector_Construct2
    sw v0, 0xF0(sp)
    lui v0, 0x86
    addiu a0, sp, 0x130
    addiu v0, v0, -0xF20
    daddu a1, zero, zero
    jal hkpCdPointCollector_Construct2
    sw v0, 0x130(sp)
    b L001FE1B4
    daddu v0, zero, zero
L001FE0D0:
    beql s0, zero, L001FE134
    lw v0, 0x160(sp)
    lw v0, 0x120(sp)
    sltu v0, zero, v0
    beqz v0, L001FE130
    nop
    daddu a0, s3, zero
    jal func_001F13B0
    addiu a1, sp, 0x100
    lui v0, 0x86
    sw zero, 0x24(s3)
    addiu v0, v0, -0xF20
    addiu a0, sp, 0xF0
    sw v0, 0xF0(sp)
    jal hkpCdPointCollector_Construct2
    daddu a1, zero, zero
    lui v0, 0x86
    addiu a0, sp, 0x130
    addiu v0, v0, -0xF20
    daddu a1, zero, zero
    jal hkpCdPointCollector_Construct2
    sw v0, 0x130(sp)
    b L001FE1B4
    addiu v0, zero, 0x1
L001FE130:
    lw v0, 0x160(sp)
L001FE134:
    sltu v0, zero, v0
    beql v0, zero, L001FE184
    lui v0, 0x86
    daddu a0, s3, zero
    jal func_001F13B0
    addiu a1, sp, 0xC0
    lui v0, 0x86
    addiu a0, sp, 0xF0
    addiu v0, v0, -0xF20
    daddu a1, zero, zero
    jal hkpCdPointCollector_Construct2
    sw v0, 0xF0(sp)
    lui v0, 0x86
    addiu a0, sp, 0x130
    addiu v0, v0, -0xF20
    daddu a1, zero, zero
    jal hkpCdPointCollector_Construct2
    sw v0, 0x130(sp)
    b L001FE1B4
    addiu v0, zero, 0x1
L001FE184:
    addiu a0, sp, 0xF0
    addiu v0, v0, -0xF20
    daddu a1, zero, zero
    jal hkpCdPointCollector_Construct2
    sw v0, 0xF0(sp)
    lui v0, 0x86
    addiu a0, sp, 0x130
    addiu v0, v0, -0xF20
    daddu a1, zero, zero
    jal hkpCdPointCollector_Construct2
    sw v0, 0x130(sp)
    daddu v0, zero, zero
L001FE1B4:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1A0
}
#pragma schedule on

