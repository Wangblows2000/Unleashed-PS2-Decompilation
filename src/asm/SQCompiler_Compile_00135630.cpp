/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118C60(void);
extern "C" void func_00118DB0(void);
extern "C" void func_00118E10(void);
extern "C" void func_00126930(void);
extern "C" void func_00126AE0(void);
extern "C" void func_0012B1A0(void);
extern "C" void func_0012D6C0(void);
extern "C" void SQCompiler_OptionalSemicolon(void);
extern "C" void func_001359B0(void);
extern "C" void func_00135A00(void);
extern "C" void func_001366E0(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00138000(void);
extern "C" void func_00138130(void);
extern "C" void func_001386C0(void);
extern "C" void func_001387D0(void);
extern "C" void func_00139240(void);
extern "C" void func_00139CA0(void);
extern "C" void func_00139CC0(void);
extern "C" void func_00139D40(void);
extern "C" void __dla__FPv_thunk(void);
extern "C" void func_0013EB80(void);
extern "C" void func_00680CC0(void);
#pragma schedule off
extern "C" asm void SQCompiler_Compile(void) {
    addiu sp, sp, -0x310
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, t2, zero
    sq s5, 0x50(sp)
    daddu s6, t1, zero
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    sq s0, 0x0(sp)
    daddu s1, t0, zero
    addiu a0, sp, 0x188
    jal func_00118E10
    addiu s0, sp, 0x180
    jal func_00139CA0
    addiu a0, sp, 0x190
    jal func_00135A00
    addiu a0, s0, 0x64
    sw s5, 0x150(s0)
    lui t0, 0x13
    lw a1, 0x80(s5)
    daddu a2, s4, zero
    daddu a3, s3, zero
    addiu a0, s0, 0x10
    addiu t0, t0, 0x59F0
    jal func_00139D40
    daddu t1, s0, zero
    lw a0, 0x80(s5)
    daddu a1, s2, zero
    jal func_0013EB80
    addiu a2, zero, -0x1
    daddu a1, v0, zero
    jal func_001359B0
    addiu a0, sp, 0x308
    addiu a0, s0, 0x8
    jal func_00118C60
    addiu a1, sp, 0x308
    addiu a0, sp, 0x308
    jal func_001162C0
    addiu a1, zero, -0x1
    sb s7, 0x58(s0)
    lui a3, 0x13
    sb s6, 0x59(s0)
    addiu v0, zero, 0x1
    sw zero, 0x70(s0)
    addiu a0, sp, 0x90
    sw v0, 0x1DC(sp)
    daddu a2, zero, zero
    lw v0, 0x2D0(sp)
    addiu a3, a3, 0x59F0
    sw zero, 0x1E0(sp)
    lw a1, 0x80(v0)
    jal func_001366E0
    daddu t0, s0, zero
    lw v0, 0x2D0(sp)
    lui a1, 0x7B
    addiu a1, a1, -0x4B98
    lw a0, 0x80(v0)
    jal func_0013EB80
    addiu a2, zero, -0x1
    daddu a1, v0, zero
    jal func_001359B0
    addiu a0, sp, 0x300
    addiu a0, sp, 0x118
    jal func_00118C60
    addiu a1, sp, 0x300
    addiu a0, sp, 0x300
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a1, sp, 0x90
    lui a2, 0x7B
    addiu a0, sp, 0x2F8
    sw a1, 0x184(sp)
    addiu a2, a2, -0x4BA0
    jal func_001386C0
    addiu a3, zero, -0x1
    lw a0, 0x184(sp)
    jal func_00138000
    addiu a1, sp, 0x2F8
    lw v0, 0x184(sp)
    addiu a1, sp, 0x188
    jal func_00118C60
    addiu a0, v0, 0x90
    jal func_00137200
    lw a0, 0x184(sp)
    daddu s0, v0, zero
    jal func_00680CC0
    addiu a0, sp, 0x200
    bnel v0, zero, L00135868
    lbu v0, 0x1D9(sp)
    jal func_00126AE0
    addiu a0, sp, 0x180
    b L001357E4
    lw v0, 0x180(sp)
L001357C0:
    jal func_0012B1A0
    addiu a0, sp, 0x180
    lw v1, 0x198(sp)
    addiu v0, zero, 0x7D
    beq v1, v0, L001357E0
    nop
    jal SQCompiler_OptionalSemicolon
    addiu a0, sp, 0x180
L001357E0:
    lw v0, 0x180(sp)
L001357E4:
    bgtz v0, L001357C0
    nop
    daddu a1, s0, zero
    jal func_0012D6C0
    addiu a0, sp, 0x180
    lw a0, 0x184(sp)
    lw a1, 0x19C(sp)
    lbu a2, 0x1D8(sp)
    jal func_00138130
    addiu a3, zero, 0x1
    lw a0, 0x184(sp)
    addiu a1, zero, 0x13
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x184(sp)
    jal func_00137210
    daddu a1, zero, zero
    jal func_001387D0
    lw a0, 0x184(sp)
    daddu a1, v0, zero
    jal func_00118DB0
    addiu a0, sp, 0x2F0
    daddu a0, s1, zero
    jal func_00118C60
    addiu a1, sp, 0x2F0
    addiu a0, sp, 0x2F0
    jal func_001162C0
    addiu a1, zero, -0x1
    b L00135908
    addiu a0, sp, 0x90
L00135868:
    beql v0, zero, L001358BC
    lw v0, 0x2D0(sp)
    lw a0, 0x2D0(sp)
    lw v0, 0x80(a0)
    lw t1, 0x98(v0)
    beqz t1, L001358B8
    nop
    lw v1, 0x188(sp)
    lui v0, 0x800
    ori v0, v0, 0x10
    bnel v1, v0, L001358A4
    lui a2, 0x7B
    lw v0, 0x18C(sp)
    b L001358A8
    addiu a2, v0, 0x1C
L001358A4:
    addiu a2, a2, -0x4BA8
L001358A8:
    lw a3, 0x19C(sp)
    lw t0, 0x1A4(sp)
    jalr ra, t1
    lw a1, 0x1F0(sp)
L001358B8:
    lw v0, 0x2D0(sp)
L001358BC:
    lw a1, 0x1F0(sp)
    lw a0, 0x80(v0)
    jal func_0013EB80
    addiu a2, zero, -0x1
    daddu a1, v0, zero
    jal func_001359B0
    addiu a0, sp, 0x2E8
    lw v0, 0x2D0(sp)
    addiu a1, sp, 0x2E8
    jal func_00118C60
    addiu a0, v0, 0x40
    addiu a0, sp, 0x2E8
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    jal func_00139240
    addiu a1, zero, -0x1
    b L00135914
    daddu s0, zero, zero
L00135908:
    jal func_00139240
    addiu a1, zero, -0x1
    daddiu s0, zero, 0x1
L00135914:
    lw v0, 0x1EC(sp)
    beql v0, zero, L00135930
    addiu a0, sp, 0x190
    lw a0, 0x1E4(sp)
    jal __dla__FPv_thunk
    sll a1, v0, 3
    addiu a0, sp, 0x190
L00135930:
    jal func_00139CC0
    addiu a1, zero, -0x1
    lw v1, 0x188(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00135978
    daddu v0, s0, zero
    lw v1, 0x18C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00135974
    sw v0, 0x4(v1)
    lw a0, 0x18C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00135974:
    daddu v0, s0, zero
L00135978:
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x310
}
#pragma schedule on
/* SQCompiler_Compile was func_00135630 (address 0x00135630); evidence: analysis/naming/names.csv */
