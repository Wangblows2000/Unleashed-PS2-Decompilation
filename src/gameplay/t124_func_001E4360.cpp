/* ASM FALLBACK: 6 C attempts; stack slot order of two locals not reproduced */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E560(void);
extern "C" void func_0016E760(void);
extern "C" void func_0016E830(void);
extern "C" void func_0016E880(void);
extern "C" void func_0016EB80(void);
extern "C" void func_001761D0(void);
extern "C" void func_00184920(void);
extern "C" void func_001856D0(void);
extern "C" void func_00188FA0(void);
extern "C" void func_00189070(void);
extern "C" void func_0018E9E0(void);
extern "C" void func_001E47D0(void);
extern "C" void func_001E4840(void);
extern "C" void func_001E8470(void);
extern "C" void func_001F94C0(void);
#pragma schedule off
extern "C" asm void func_001E4360(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    jal func_001E47D0
    sq s0, 0x0(sp)
    bnel v0, zero, L001E45EC
    daddu v0, zero, zero
    lui a1, 0x7C
    addiu a0, sp, 0xB8
    jal func_000DCC90
    addiu a1, a1, -0x2190
    jal func_0016E830
    daddu a0, s2, zero
    addiu a0, v0, 0x28
    jal func_001761D0
    addiu a1, sp, 0xB8
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001E43E4
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    lbu v1, -0x6DBC(gp)
    sb v1, 0x4(v0)
    lw a0, 0x0(s0)
L001E43E4:
    beqz a0, L001E43FC
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001E43FC:
    addiu a0, sp, 0xB8
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x6F0C(gp)
    jal func_000DCC90
    addiu a0, sp, 0xA8
    daddu a0, s2, zero
    jal func_0016E760
    addiu a1, sp, 0xA8
    addiu a0, sp, 0xA8
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s2, zero
    jal func_0018E9E0
    addiu a1, zero, 0x3
    daddu a0, s2, zero
    jal func_001856D0
    addiu a1, zero, 0x43
    daddu a0, s2, zero
    jal func_001856D0
    addiu a1, zero, 0x36
    lw a1, -0x6E60(gp)
    jal func_000DCC90
    addiu a0, sp, 0x98
    daddu a0, s2, zero
    jal func_0016E560
    addiu a1, sp, 0x98
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_00184920
    daddu a0, s2, zero
    beql v0, zero, L001E44C0
    daddu a0, s2, zero
    jal func_001E8470
    daddu a0, s2, zero
    beql v0, zero, L001E44AC
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, s2, 0x1010
    jal func_0016EB80
    addiu a2, zero, 0x1
    b L001E44F8
    lw t9, 0x0(s2)
L001E44AC:
    addiu a1, s2, 0x1018
    jal func_0016EB80
    addiu a2, zero, 0x1
    b L001E44F4
    nop
L001E44C0:
    jal func_001E8470
    nop
    beql v0, zero, L001E44E8
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, s2, 0x1020
    jal func_0016EB80
    addiu a2, zero, 0x1
    b L001E44F4
    nop
L001E44E8:
    addiu a1, s2, 0x1028
    jal func_0016EB80
    addiu a2, zero, 0x1
L001E44F4:
    lw t9, 0x0(s2)
L001E44F8:
    lw t9, 0xC8(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lw a1, -0x6E84(gp)
    jal func_000DCC90
    addiu a0, sp, 0x88
    daddu a0, s2, zero
    jal func_0016E760
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x50
    jal func_00188FA0
    daddu a1, s2, zero
    addiu a0, sp, 0x40
    addiu a1, s2, 0x1090
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v0, 0x85
    addiu a1, sp, 0xC8
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0xC4
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
    lw a0, 0x114(s2)
    jal func_00167510
    addiu a3, zero, 0x72
    beql v0, zero, L001E4580
    lwc1 f0, -0x5048(gp)
    jal func_00167660
    lw a0, 0xC8(sp)
    lwc1 f1, 0xC4(sp)
    mul.s f0, f1, f0
L001E4580:
    lui v0, 0x85
    daddu a0, s2, zero
    neg.s f0, f0
    addiu v0, v0, -0x5D40
    swc1 f0, 0x74(sp)
    sw v0, 0x7C(sp)
    addiu a1, sp, 0x70
    sw zero, 0x70(sp)
    jal func_00189070
    sw zero, 0x78(sp)
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw s1, 0x1080(s2)
    jal func_001F94C0
    sw v0, 0x6C(sp)
    daddu a0, s2, zero
    jal func_0016E880
    addiu a1, sp, 0x60
    daddu a0, s2, zero
    jal func_001E4840
    addiu a1, sp, 0x60
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x6C(sp)
L001E45EC:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
