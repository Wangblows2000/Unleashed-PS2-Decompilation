/* ASM FALLBACK: C attempt: stack slot order of matrix locals and new-expression temporaries not reproducible */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000FDA10(void);
extern "C" void func_001F7C90(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9E60(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_001FA0D0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void CObjHangPath_Construct(void);
extern "C" void func_002345D0(void);
extern "C" void func_00257340(void);
extern "C" void func_00257390(void);
extern "C" void func_002577C0(void);
extern "C" void func_003C3330(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00520C60(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void GimEvilGroundBox_CreateHangPaths(void) {
    addiu sp, sp, -0x310
    addiu a1, zero, 0x7
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu a0, zero, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    jal func_001F7C90
    swc1 f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_00257340
    addiu a0, sp, 0x2B0
    lui a1, 0x7C
    addiu a0, sp, 0x270
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    daddu a0, s0, zero
    lw s0, -0x5028(gp)
    jal func_000FDA10
    addiu a1, zero, 0x4
    daddu a1, s0, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x2B0
    addiu a3, sp, 0x270
    jal func_002577C0
    daddu t0, zero, zero
    daddu a0, s4, zero
    jal func_003C3330
    addiu s7, sp, 0x2CC
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xEC(sp)
    addiu a0, sp, 0x130
    jal func_00520C60
    addiu a1, s4, 0x184
    addiu a0, sp, 0x170
    jal func_001FA490
    addiu a1, s4, 0x1F0
    daddu s3, zero, zero
    sll v0, s3, 2
@L003C3150:
    addu s0, s4, v0
    lwc1 f1, 0x19C(s0)
    mtc1 zero, f0
    nop
    c.le.s f1, f0
    bc1t @L003C32D0
    addiu s6, s0, 0x19C
    lui a1, 0x7F
    addiu a2, s3, 0x1
    addiu a0, sp, 0x1F0
    jal func_00681230
    addiu a1, a1, 0x22C8
    jal func_001FA0A0
    addiu a0, sp, 0x170
    sltiu at, s3, 0x2
    beql at, zero, @L003C31B0
    lwc1 f14, 0x1AC(s0)
    lwc1 f12, 0x1AC(s0)
    addiu a0, sp, 0x170
    mtc1 zero, f13
    jal func_001FA0D0
    mov.s f14, f13
    b @L003C31C4
    lwc1 f20, 0x1BC(s4)
@L003C31B0:
    addiu a0, sp, 0x170
    mtc1 zero, f12
    jal func_001FA0D0
    mov.s f13, f12
    lwc1 f20, 0x1C4(s4)
@L003C31C4:
    addiu a0, sp, 0x1B0
    addiu a1, s4, 0x1F0
    jal Matrix4_Multiply
    addiu a2, sp, 0x170
    addiu a0, zero, 0x1D0
    daddu s2, zero, zero
    jal func_000D6BD0
    daddu s5, zero, zero
    daddu s1, v0, zero
    beql s1, zero, @L003C323C
    sw s1, 0x1D8(s0)
    addiu a0, sp, 0x300
    jal func_000DCC90
    addiu a1, sp, 0x1F0
    lui a1, 0x7F
    addiu a0, sp, 0x2F0
    addiu a1, a1, 0x22D8
    jal func_000DCC90
    addiu s2, zero, 0x1
    lwc1 f12, 0x0(s6)
    lw t0, -0x4F5C(gp)
    daddu a0, s1, zero
    daddu a1, s7, zero
    addiu a2, sp, 0x2F0
    addiu a3, sp, 0x300
    addiu t1, sp, 0x1B0
    jal CObjHangPath_Construct
    daddu s5, s2, zero
    daddu s1, v0, zero
    sw s1, 0x1D8(s0)
@L003C323C:
    beqz s5, @L003C3250
    addiu s1, s0, 0x1D8
    addiu a0, sp, 0x2F0
    jal func_000D2760
    addiu a1, zero, -0x1
@L003C3250:
    beql s2, zero, @L003C3268
    lw v0, 0x0(s1)
    addiu a0, sp, 0x300
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x0(s1)
@L003C3268:
    beql v0, zero, @L003C32D4
    addiu s3, s3, 0x1
    swc1 f20, 0x1C4(v0)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x130
    addiu a2, sp, 0x170
    jal func_001FA500
    addiu s0, s0, 0x1D8
    addiu a0, sp, 0xF0
    jal func_001FA490
    addiu a1, sp, 0xA0
    jal func_001F9E60
    addiu a0, sp, 0xF0
    lw a0, 0x0(s0)
    jal func_002345D0
    addiu a1, sp, 0xF0
    lw a0, 0x0(s0)
    daddu a2, s7, zero
    lw a1, -0x5028(gp)
    addiu a3, sp, 0x1B0
    daddu t0, zero, zero
    daddu t1, zero, zero
    lw t9, 0x1C(a0)
    lw t9, 0x68(t9)
    jalr ra, t9
    addiu t2, zero, 0x1
@L003C32D0:
    addiu s3, s3, 0x1
@L003C32D4:
    slti v0, s3, 0x4
    bnel v0, zero, @L003C3150
    sll v0, s3, 2
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    addiu a1, zero, -0x1
    jal func_00257390
    sw v0, 0xEC(sp)
    ld ra, 0x90(sp)
    lwc1 f20, 0x0(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x310
}
/* GimEvilGroundBox_CreateHangPaths was func_003C3090 (address 0x003C3090); evidence: analysis/naming/names.csv */
