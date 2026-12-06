/* ASM FALLBACK: C attempt matched except constant 6 being CSEd into a saved register (6+ attempts) */
#include "common.h"
extern "C" void func_000D0520(void);
extern "C" void func_000D06B0(void);
extern "C" void func_000D0780(void);
extern "C" void func_000D9250(void);
extern "C" void func_000D93D0(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_002C2510(void);
extern "C" void func_0040E580(void);
extern "C" void func_004AED00(void);
extern "C" void func_004AF430(void);
extern "C" void func_004BA210(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void MGalleryTop_vfunc01(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lw t9, 0x0(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    daddu s1, zero, zero
    b @L004AEB0C
    lw s0, -0x75CC(gp)
@L004AE920:
    beql v0, zero, @L004AE94C
    daddu a0, s2, zero
    lw t9, 0x0(s2)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, s2, zero
    daddu s1, v0, zero
    lw v0, -0x75CC(gp)
    addiu v0, v0, -0x1
    b @L004AE958
    sw v0, -0x75CC(gp)
@L004AE94C:
    jal func_004AED00
    nop
    daddu s1, v0, zero
@L004AE958:
    lw a0, 0x4(s2)
    lbu v0, 0x60D(a0)
    beql v0, zero, @L004AEB00
    daddu a0, s2, zero
    lbu v0, 0x60E(a0)
    beqz v0, @L004AEAFC
    nop
    lbu v0, 0x61B(a0)
    bnez v0, @L004AEAFC
    nop
    lh v1, 0x66E(a0)
    addiu v0, zero, -0x1
    bne v1, v0, @L004AEAFC
    nop
    lbu v0, 0x622(a0)
    bnez v0, @L004AEAA0
    nop
    lw v0, -0x52B0(gp)
    bnel v0, zero, @L004AE9F4
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, @L004AE9E4
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, -0x7BC0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
@L004AE9E4:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
@L004AE9F4:
    jal func_000E19A0
    nop
    lw v0, 0x8(v0)
    andi v0, v0, 0x2
    beqz v0, @L004AEAFC
    nop
    jal func_004BA210
    lw a0, 0x4(s2)
    lw v1, 0x4(s2)
    addiu a0, zero, 0x1
    lui v0, 0x3F80
    mtc1 v0, f12
    sb a0, 0x622(v1)
    jal func_004AF430
    lw a0, 0x4(s2)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, @L004AEA88
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, @L004AEA78
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
@L004AEA78:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
@L004AEA88:
    addiu a1, zero, 0x9
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    b @L004AEAFC
    nop
@L004AEAA0:
    beql v0, zero, @L004AEAB8
    lw v1, 0x4(s2)
    lh v0, 0x686(a0)
    addiu v0, v0, -0x1
    sh v0, 0x686(a0)
    lw v1, 0x4(s2)
@L004AEAB8:
    lh v0, 0x686(v1)
    bgez v0, @L004AEAFC
    nop
    lbu v0, 0x618(v1)
    bnez v0, @L004AEAFC
    nop
    jal func_0040E580
    sb zero, 0x622(v1)
    addiu v1, zero, 0x6
    daddu a0, s2, zero
    sw v1, 0x4(v0)
    jal func_000D9250
    addiu a1, zero, 0x13
    daddu a0, s2, zero
    jal func_000D9250
    addiu a1, zero, 0x6
    addiu s1, zero, 0x2
@L004AEAFC:
    daddu a0, s2, zero
@L004AEB00:
    jal func_000D93D0
    nop
    addiu s0, s0, -0x1
@L004AEB0C:
    sltu v0, zero, s0
    xori v0, v0, 0x1
    bnel v0, zero, @L004AEB28
    lw t9, 0x0(s2)
    beql s1, zero, @L004AE920
    lw v0, -0x75CC(gp)
    lw t9, 0x0(s2)
@L004AEB28:
    lw t9, 0x18(t9)
    jalr ra, t9
    daddu a0, s2, zero
    jal func_000D0780
    nop
    jal func_000D06B0
    daddu a0, zero, zero
    beql v0, zero, @L004AEB6C
    daddu v0, s1, zero
    bnez s1, @L004AEB68
    nop
    jal func_000D0520
    addiu s1, zero, 0x3
    daddu a0, s2, zero
    jal func_000D9250
    addiu a1, zero, 0xC
@L004AEB68:
    daddu v0, s1, zero
@L004AEB6C:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
/* MGalleryTop_vfunc01 was func_004AE8F0 (address 0x004AE8F0); evidence: analysis/naming/names.csv */
