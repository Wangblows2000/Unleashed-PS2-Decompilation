/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016E5D0(void);
extern "C" void func_0016E5E0(void);
extern "C" void func_0016E760(void);
extern "C" void func_0016E830(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_001761D0(void);
extern "C" void func_00178790(void);
extern "C" void func_00178820(void);
extern "C" void func_001788D0(void);
extern "C" void func_00183250(void);
extern "C" void func_00183660(void);
extern "C" void func_001871A0(void);
extern "C" void func_00189010(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_00360F50(void);
extern "C" void func_00539590(void);
extern "C" void __dynamic_cast(void);
extern "C" void func_00688688(void);
#pragma schedule off
extern "C" asm void func_00186E10(void) {
    addiu sp, sp, -0x150
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a2, zero
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, t0, zero
    swc1 $f21, 0x4(sp)
    daddu s0, a3, zero
    swc1 $f20, 0x0(sp)
    addiu a0, sp, 0xF0
    mov.s $f21, $f12
    daddu a1, s3, zero
    jal func_00183250
    mov.s $f20, $f13
    beql s0, zero, L00186E8C
    addiu a0, sp, 0xE0
    daddu a2, s4, zero
    addiu a0, sp, 0x80
    jal func_000DB420
    addiu a1, s3, 0x130
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    b L00186F04
    sb v0, 0x464(s3)
L00186E8C:
    jal func_001F93C0
    daddu a1, s4, zero
    addiu a0, sp, 0xE0
    jal func_001F9300
    addiu a1, sp, 0xF0
    mov.s $f12, $f0
    addiu a0, sp, 0xB0
    jal func_0016F6E0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0xF0
    jal func_001F92F0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    daddu a2, s4, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xA0
    sw v0, 0xBC(sp)
    jal func_000ED300
    addiu a1, sp, 0xF0
    addiu a0, sp, 0x70
    addiu a1, s3, 0x130
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    sb v0, 0x464(s3)
    sw v1, 0xAC(sp)
    sw v1, 0xEC(sp)
L00186F04:
    jal func_00183660
    daddu a0, s3, zero
    lw a0, 0x37C(s3)
    addiu a1, zero, 0x1A
    jal func_00178790
    addiu a2, zero, 0x1
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L00186F30
    mov.s $f20, $f0
L00186F30:
    c.le.s $f20, $f21
    bc1t L00186F40
    nop
    mov.s $f21, $f20
L00186F40:
    lw a0, 0x37C(s3)
    addiu a1, zero, 0x22
    jal func_00178790
    addiu a2, zero, 0x1
    lui a1, 0x7B
    addiu a0, sp, 0x140
    jal func_000DCC90
    addiu a1, a1, 0x1950
    jal func_0016E830
    daddu a0, s3, zero
    addiu a0, v0, 0x28
    jal func_001761D0
    addiu a1, sp, 0x140
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00186FA8
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s1, 0x4(v0)
    lw a0, 0x0(s0)
L00186FA8:
    beqz a0, L00186FC0
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00186FC0:
    addiu a0, sp, 0x140
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a1, s2, zero
    jal func_000DCC90
    addiu a0, sp, 0x130
    daddu a0, s3, zero
    jal func_0016E760
    addiu a1, sp, 0x130
    lui a2, 0x7B
    lui a3, 0x7B
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, a2, -0x17D8
    addiu a3, a3, -0x2818
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x130
    jal func_000D2760
    addiu a1, zero, -0x1
    lwc1 $f12, -0x7EF8(gp)
    c.le.s $f12, $f21
    bc1tl L00187024
    mov.s $f12, $f21
L00187024:
    jal func_00360F50
    daddu a0, s0, zero
    lw a0, 0x37C(s3)
    jal func_001788D0
    addiu a1, zero, 0x2
    beql v0, zero, L001870B8
    mov.s $f12, $f20
    addiu a0, sp, 0xD0
    jal func_00189010
    daddu a1, s3, zero
    addiu a0, sp, 0x90
    jal func_00183250
    daddu a1, s3, zero
    addiu a0, sp, 0xC0
    jal func_001F93C0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xC0
    jal func_001F9300
    sw v0, 0x9C(sp)
    jal func_00688688
    mov.s $f12, $f0
    ld a1, -0x7FD0(gp)
    jal func_00539590
    daddu a0, v0, zero
    beqz v0, L001870A4
    nop
    lw a0, 0x37C(s3)
    jal func_00178820
    addiu a1, zero, 0x2
L001870A4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    mov.s $f12, $f20
L001870B8:
    jal func_001871A0
    daddu a0, s3, zero
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f21
    bc1t L00187164
    nop
    lw a0, 0x37C(s3)
    jal func_001788D0
    addiu a1, zero, 0x8
    beql v0, zero, L00187114
    lw a1, -0x73A0(gp)
    lw a1, -0x739C(gp)
    jal func_000DCC90
    addiu a0, sp, 0x100
    mtc1 zero, $f12
    daddu a0, s3, zero
    jal func_0016E5E0
    addiu a1, sp, 0x100
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x73A0(gp)
L00187114:
    jal func_000DCC90
    addiu a0, sp, 0x120
    mtc1 zero, $f12
    daddu a0, s3, zero
    jal func_0016E5E0
    addiu a1, sp, 0x120
    addiu a0, sp, 0x120
    jal func_000D2760
    addiu a1, zero, -0x1
    swc1 $f21, 0x488(s3)
    lw a1, -0x73A0(gp)
    jal func_000DCC90
    addiu a0, sp, 0x110
    daddu a0, s3, zero
    mtc1 zero, $f12
    jal func_0016E5D0
    addiu a1, sp, 0x110
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
L00187164:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xFC(sp)
    ld ra, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

