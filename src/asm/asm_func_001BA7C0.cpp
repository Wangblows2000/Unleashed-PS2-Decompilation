/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E590(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E880(void);
extern "C" void func_001761D0(void);
extern "C" void func_00176A80(void);
extern "C" void func_00176AD0(void);
extern "C" void func_00176D50(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_001E4C80(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_002D62C0(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_001BA7C0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s2, v0, zero
    addiu a1, zero, 0xD
    jal func_002D62C0
    addiu a0, s2, 0x3FC
    addiu a0, s2, 0x3FC
    jal func_002D62C0
    addiu a1, zero, 0xE
    lui a1, 0x7B
    addiu a0, sp, 0xB8
    addiu a1, a1, 0x7AF0
    daddu s1, zero, zero
    jal func_000DCC90
    daddu s0, zero, zero
    addiu a0, sp, 0xCC
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0xB8
    lw v1, 0xCC(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L001BA888
    addiu a0, sp, 0xB8
    lw a0, 0x18(v1)
    beql a0, zero, L001BA858
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001BA860
    lw a0, 0x0(v0)
L001BA858:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L001BA860:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x1790(v0)
    bnez v0, L001BA884
    nop
    lw v0, 0xCC(sp)
    jal func_00176A80
    addiu a0, v0, 0x18
    andi s1, v0, 0xFF
L001BA884:
    addiu a0, sp, 0xB8
L001BA888:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA8
    jal func_000DCC90
    addiu a1, a1, 0x7B00
    addiu a0, sp, 0xC8
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0xA8
    lw v1, 0xC8(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L001BA914
    addiu a0, sp, 0xA8
    lw a0, 0x18(v1)
    beql a0, zero, L001BA8E4
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001BA8EC
    lw a0, 0x0(v0)
L001BA8E4:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L001BA8EC:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x1790(v0)
    bnez v0, L001BA910
    nop
    lw v0, 0xC8(sp)
    jal func_00176A80
    addiu a0, v0, 0x18
    andi s0, v0, 0xFF
L001BA910:
    addiu a0, sp, 0xA8
L001BA914:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6C(sp)
    daddu a0, s2, zero
    jal func_0016E880
    addiu a1, sp, 0x60
    addiu a0, sp, 0x50
    jal func_0016E610
    daddu a1, s2, zero
    addiu a0, sp, 0x50
    jal func_001F9300
    addiu a1, sp, 0x60
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L001BA988
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_0016E2C0
    addiu a1, zero, 0xA0
    daddu a0, s2, zero
    jal func_001856D0
    addiu a1, zero, 0x4F
    b L001BA99C
    nop
L001BA988:
    jal func_0016E2C0
    addiu a1, zero, 0x9D
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x4F
L001BA99C:
    lui v0, 0x85
    lw a1, -0x6FD4(gp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x98
    sw v0, 0x5C(sp)
    jal func_000DCC90
    sw v0, 0x6C(sp)
    daddu a0, s2, zero
    jal func_0016E590
    addiu a1, sp, 0x98
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s2, zero
    jal func_001856D0
    addiu a1, zero, 0x53
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0xAC(t9)
    jalr ra, t9
    addiu a1, zero, 0x5
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x27
    jal func_00176D50
    daddu a0, s3, zero
    addiu v0, zero, 0x1
    beqz s1, L001BAB3C
    sb v0, 0x70(s3)
    daddu a0, s2, zero
    addiu a1, zero, 0x4F
    jal func_001856C0
    andi s0, s0, 0xFF
    andi v0, v0, 0xFF
    bnel s0, v0, L001BAB40
    daddu a0, s2, zero
    lui a1, 0x7B
    addiu a0, sp, 0x88
    jal func_000DCC90
    addiu a1, a1, 0x7B18
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0x4F
    andi s1, v0, 0xFF
    addiu a0, s3, 0x28
    jal func_001761D0
    addiu a1, sp, 0x88
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001BAA94
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s1, 0x4(v0)
    lw a0, 0x0(s0)
L001BAA94:
    beqz a0, L001BAAAC
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BAAAC:
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    sb zero, 0x70(s3)
    lw a1, -0x6FD8(gp)
    jal func_000DCC90
    addiu a0, sp, 0x78
    daddu a1, s3, zero
    addiu a0, sp, 0x70
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x78
    lw s0, 0x74(sp)
    beql s0, zero, L001BAB2C
    addiu a0, sp, 0x78
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BAB28
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BAB28
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BAB28:
    addiu a0, sp, 0x78
L001BAB2C:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001BAB4C
    ld ra, 0x40(sp)
L001BAB3C:
    daddu a0, s2, zero
L001BAB40:
    jal func_001E4C80
    nop
    ld ra, 0x40(sp)
L001BAB4C:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

