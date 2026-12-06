/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_0016DFC0(void);
extern "C" void func_0016E230(void);
extern "C" void func_001761D0(void);
extern "C" void func_00176D90(void);
extern "C" void func_00178630(void);
extern "C" void func_001856C0(void);
extern "C" void func_00191D50(void);
extern "C" void func_00191D70(void);
extern "C" void func_001DB6B0(void);
#pragma schedule off
extern "C" asm void CSonicStateDrift_Update(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s1, v0, zero
    daddu a1, s2, zero
    jal func_001DB6B0
    daddu a0, s1, zero
    bnel v0, zero, L001BB048
    ld ra, 0x30(sp)
    addiu a0, s1, 0x120
    jal func_00178630
    addiu a1, zero, 0x1
    beql v0, zero, L001BACC4
    daddu a0, s1, zero
    lui a1, 0x7B
    addiu a0, sp, 0xC8
    jal func_000DCC90
    addiu a1, a1, 0x7B18
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x4F
    andi s1, v0, 0xFF
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0xC8
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001BAC18
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s1, 0x4(v0)
    lw a0, 0x0(s0)
L001BAC18:
    beqz a0, L001BAC30
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BAC30:
    addiu a0, sp, 0xC8
    jal func_000D2760
    addiu a1, zero, -0x1
    sb zero, 0x70(s2)
    lw a1, -0x6FD8(gp)
    jal func_000DCC90
    addiu a0, sp, 0xB8
    daddu a1, s2, zero
    addiu a0, sp, 0xB0
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0xB8
    lw s0, 0xB4(sp)
    beql s0, zero, L001BACB0
    addiu a0, sp, 0xB8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BACAC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BACAC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BACAC:
    addiu a0, sp, 0xB8
L001BACB0:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001BB044
    nop
    daddu a0, s1, zero
L001BACC4:
    jal func_0016DFC0
    addiu a1, zero, 0x4000
    bnel v0, zero, L001BADE0
    addiu a0, s1, 0x120
    lui a1, 0x7B
    addiu a0, sp, 0xA0
    jal func_000DCC90
    addiu a1, a1, 0x7B18
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x4F
    andi s1, v0, 0xFF
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0xA0
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001BAD34
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s1, 0x4(v0)
    lw a0, 0x0(s0)
L001BAD34:
    beqz a0, L001BAD4C
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BAD4C:
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    sb zero, 0x70(s2)
    lw a1, -0x6FD8(gp)
    jal func_000DCC90
    addiu a0, sp, 0x90
    daddu a1, s2, zero
    addiu a0, sp, 0x88
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x90
    lw s0, 0x8C(sp)
    beql s0, zero, L001BADCC
    addiu a0, sp, 0x90
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BADC8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BADC8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BADC8:
    addiu a0, sp, 0x90
L001BADCC:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001BB044
    nop
    addiu a0, s1, 0x120
L001BADE0:
    jal func_00178630
    addiu a1, zero, 0x11
    beql v0, zero, L001BAFF4
    daddu a0, s1, zero
    lw a1, -0x6FE0(gp)
    jal func_000DCC90
    addiu a0, sp, 0x78
    mtc1 zero, $f12
    addiu a0, sp, 0xD8
    daddu a1, s2, zero
    jal func_00163F10
    addiu a2, sp, 0x78
    addiu a0, sp, 0x78
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x68
    jal func_000DCC90
    addiu a1, a1, 0x7AF0
    lw v0, 0xD8(sp)
    addiu a1, sp, 0x68
    jal func_001761D0
    addiu a0, v0, 0x28
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001BAE74
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    lbu v1, -0x6FD0(gp)
    sb v1, 0x4(v0)
    lw a0, 0x0(s0)
L001BAE74:
    beqz a0, L001BAE8C
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BAE8C:
    addiu a0, sp, 0x68
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x58
    jal func_000DCC90
    addiu a1, a1, 0x7B00
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x4F
    andi s0, v0, 0xFF
    addiu a1, sp, 0x58
    lw v0, 0xD8(sp)
    jal func_001761D0
    addiu a0, v0, 0x28
    addiu s1, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001BAEFC
    lw a0, 0x0(s1)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s0, 0x4(v0)
    lw a0, 0x0(s1)
L001BAEFC:
    beqz a0, L001BAF14
    sw v0, 0x0(s1)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BAF14:
    addiu a0, sp, 0x58
    jal func_000D2760
    addiu a1, zero, -0x1
    sb zero, 0x70(s2)
    lw a1, -0x6FDC(gp)
    jal func_000DCC90
    addiu a0, sp, 0x48
    daddu a1, s2, zero
    addiu a0, sp, 0x40
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x48
    lw s0, 0x44(sp)
    beql s0, zero, L001BAF94
    addiu a0, sp, 0x48
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BAF90
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BAF90
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BAF90:
    addiu a0, sp, 0x48
L001BAF94:
    jal func_000D2760
    addiu a1, zero, -0x1
    lw s0, 0xDC(sp)
    beqz s0, L001BB044
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L001BB044
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L001BB044
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
    b L001BB044
    nop
    daddu a0, s1, zero
L001BAFF4:
    jal func_0016E230
    nop
    addiu v1, zero, 0x9C
    beql v0, v1, L001BB020
    daddu a0, s1, zero
    jal func_0016E230
    daddu a0, s1, zero
    addiu v1, zero, 0x9F
    bnel v0, v1, L001BB03C
    daddu a0, s2, zero
    daddu a0, s1, zero
L001BB020:
    jal func_00191D50
    addiu a1, zero, 0xB
    beqz v0, L001BB038
    nop
    jal func_00191D70
    daddu a0, s1, zero
L001BB038:
    daddu a0, s2, zero
L001BB03C:
    jal func_00176D90
    nop
L001BB044:
    ld ra, 0x30(sp)
L001BB048:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on
/* CSonicStateDrift_Update was func_001BAB70 (address 0x001BAB70); evidence: analysis/naming/names.csv */
