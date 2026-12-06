/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00164070(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_001DA790(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9CF0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AF860(void);
extern "C" void func_002AFA30(void);
extern "C" void func_002AFD00(void);
extern "C" void func_002F9510(void);
extern "C" void func_0037D5C0(void);
extern "C" void func_0037E400(void);
extern "C" void func_0037F060(void);
extern "C" void func_0037F170(void);
extern "C" void func_00380570(void);
extern "C" void func_00517E30(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void EnmBraveHeart_CStateSpawn_vfunc05(void) {
    addiu sp, sp, -0x260
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    lw a0, 0x5C(s1)
    bnez a0, L0038410C
    daddu s0, v0, zero
    lw t9, 0x1C(s0)
    lw t9, 0x68(t9)
    jalr ra, t9
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x220
    addiu a0, sp, 0x170
    jal func_001F9D00
    addiu a1, sp, 0x220
    addiu a0, sp, 0x160
    jal func_001F9CF0
    addiu a1, sp, 0x220
    lwc1 $f12, -0x7900(gp)
    addiu a0, sp, 0x150
    jal func_0016F6D0
    addiu a1, sp, 0x160
    addiu a0, sp, 0x140
    addiu a1, sp, 0x170
    jal func_000ED300
    addiu a2, sp, 0x150
    addiu a0, sp, 0x220
    jal func_001F9D70
    addiu a1, sp, 0x140
    lw v0, -0x4D3C(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    bnez v0, L0038405C
    sw v1, 0x17C(sp)
    lb v0, -0x5284(gp)
    bnez v0, L00384050
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xCD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00384050:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L0038405C:
    lw a0, -0x4D3C(gp)
    addiu a1, zero, 0x29
    addiu a2, sp, 0x220
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    addiu v1, zero, -0x1
    bne v0, v1, L003840F0
    sw v0, 0x60(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003840D8
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L003840C8
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xCD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003840C8:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L003840D8:
    addiu a1, zero, 0x46
    addiu a2, sp, 0x220
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    sw v0, 0x60(s1)
L003840F0:
    daddu a0, s0, zero
    addiu a1, zero, 0x1CAE
    jal func_00380570
    daddu a2, zero, zero
    addiu v1, zero, 0x1
    b L003845F4
    sw v1, 0x5C(s1)
L0038410C:
    addiu a1, zero, 0x1
    bnel a0, a1, L00384160
    addiu v1, zero, 0x64
    jal func_0037F170
    daddu a0, s0, zero
    beql v0, zero, L003845F8
    ld ra, 0x20(sp)
    lwc1 $f12, -0x7B08(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x7
    addiu a2, zero, 0x1
    daddu a3, zero, zero
    jal func_0037F060
    sw zero, 0xA14(s0)
    jal func_0037D5C0
    daddu a0, s0, zero
    addiu a0, zero, 0x1
    addiu v1, zero, 0x3E8
    sw a0, 0xA3C(s0)
    b L003845F4
    sw v1, 0x5C(s1)
L00384160:
    bnel a0, v1, L00384378
    addiu v1, zero, 0xC8
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DC(sp)
    lw v0, -0x5208(gp)
    lw v0, 0x0(v0)
    beql v0, zero, L00384190
    daddu v0, zero, zero
    lw v0, 0x0(v0)
L00384190:
    addiu a1, v0, 0x14C
    addiu a0, sp, 0x1C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00517E30
    sw v0, 0x1CC(sp)
    jal func_001FA0A0
    addiu a0, sp, 0x1E0
    addiu a0, sp, 0x1E0
    jal func_001F9D70
    addiu a1, s0, 0x520
    addiu a0, sp, 0x130
    jal func_001F9D00
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x120
    jal func_001F9CF0
    addiu a1, sp, 0x1E0
    lui v0, 0x3F80
    addiu a0, sp, 0x110
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x120
    addiu a0, sp, 0x100
    addiu a1, sp, 0x130
    jal func_000ED300
    addiu a2, sp, 0x110
    addiu a0, sp, 0x1E0
    jal func_001F9D70
    addiu a1, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1E0
    sw v0, 0x10C(sp)
    addiu a2, sp, 0xF0
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0xFC(sp)
    sw zero, 0xF0(sp)
    sw zero, 0xF4(sp)
    jal func_001DA790
    sw zero, 0xF8(sp)
    addiu a0, sp, 0xD0
    addiu a1, s1, 0x70
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    sw v0, 0xDC(sp)
    addiu a2, s1, 0x70
    sw v0, 0xEC(sp)
    jal func_000ED2F0
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xB0
    addiu a1, s1, 0x80
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a0, s1, 0x80
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    jal Vec3_Normalize
    sw v0, 0xCC(sp)
    lwc1 $f12, 0x94(s1)
    addiu a0, sp, 0x60
    jal func_0016F6E0
    addiu a1, s1, 0x80
    addiu a0, sp, 0x50
    addiu a1, s1, 0x70
    jal func_000ED300
    addiu a2, sp, 0x60
    addiu a0, sp, 0x70
    jal func_001FA410
    addiu a1, sp, 0x50
    addiu a0, sp, 0x1E0
    jal func_001FA490
    addiu a1, sp, 0x70
    lw v0, -0x4D3C(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    bnez v0, L00384330
    sw v1, 0x6C(sp)
    lb v0, -0x5284(gp)
    bnez v0, L00384324
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xCD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00384324:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L00384330:
    lw a0, -0x4D3C(gp)
    addiu a1, zero, 0x34
    addiu a2, sp, 0x1E0
    daddu a3, zero, zero
    jal func_002AF780
    daddu t0, zero, zero
    daddu a0, s0, zero
    sw v0, 0x60(s1)
    addiu a1, zero, 0x1CAE
    jal func_00380570
    daddu a2, zero, zero
    addiu a0, zero, 0xC8
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw a0, 0x5C(s1)
    sw v1, 0x1CC(sp)
    b L003845F4
    sw v1, 0x1DC(sp)
L00384378:
    bnel a0, v1, L00384538
    addiu v1, zero, 0x1F4
    sw a1, 0xA28(s0)
    lwc1 $f0, -0x7B08(gp)
    sw a1, 0xA3C(s0)
    addiu a0, sp, 0x40
    lwc1 $f1, 0x94(s1)
    addiu a1, s1, 0x80
    sub.s $f12, $f1, $f0
    jal func_0016F6E0
    swc1 $f12, 0x94(s1)
    addiu a0, sp, 0x30
    addiu a1, s1, 0x70
    jal func_000ED300
    addiu a2, sp, 0x40
    addiu a0, sp, 0x180
    jal func_001FA410
    addiu a1, sp, 0x30
    lw v0, -0x4D3C(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x3C(sp)
    bnez v0, L00384420
    sw v1, 0x4C(sp)
    lb v0, -0x5284(gp)
    bnez v0, L00384414
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xCD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00384414:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L00384420:
    lw a0, -0x4D3C(gp)
    lw a1, 0x60(s1)
    jal func_002AFA30
    addiu a2, sp, 0x180
    lwc1 $f1, 0x94(s1)
    lui v1, 0xBF80
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L003845F4
    nop
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003844A4
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00384494
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xCD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00384494:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L003844A4:
    jal func_002AF860
    lw a1, 0x60(s1)
    beqz v0, L003845F4
    nop
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0038450C
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L003844FC
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xCD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003844FC:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0038450C:
    jal func_002AFD00
    lw a1, 0x60(s1)
    lw v0, 0x4(v0)
    addiu v1, zero, 0x1
    daddu a0, s0, zero
    sb v1, 0x23(v0)
    jal func_0037D5C0
    sw v1, 0xA3C(s0)
    addiu v1, zero, 0x3E8
    b L003845F4
    sw v1, 0x5C(s1)
L00384538:
    bnel a0, v1, L00384560
    addiu v1, zero, 0x3E8
    jal func_0037D5C0
    daddu a0, s0, zero
    addiu a0, zero, 0x1
    addiu v1, zero, 0x3E8
    sw a0, 0xA28(s0)
    sw a0, 0xA3C(s0)
    b L003845F4
    sw v1, 0x5C(s1)
L00384560:
    bnel a0, v1, L003845DC
    addiu v1, zero, 0x7D0
    lw v1, 0xA40(s0)
    bnel v1, zero, L003845C0
    lw a0, 0x9F0(s0)
    lw a0, 0x9E4(s0)
    bnel a0, a1, L00384598
    addiu v1, zero, 0x2
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_0037E400
    addiu a1, a1, -0x2568
    b L003845F4
    nop
L00384598:
    bnel a0, v1, L003845B8
    addiu v1, zero, 0x7D0
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_0037E400
    addiu a1, a1, -0x2560
    b L003845F4
    nop
L003845B8:
    b L003845F4
    sw v1, 0x5C(s1)
L003845C0:
    beql a0, zero, L003845D4
    addiu v1, zero, 0x7D0
    jal func_002F9510
    daddu a1, s0, zero
    addiu v1, zero, 0x7D0
L003845D4:
    b L003845F4
    sw v1, 0x5C(s1)
L003845DC:
    bne a0, v1, L003845F4
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_0037E400
    addiu a1, a1, -0x2558
L003845F4:
    ld ra, 0x20(sp)
L003845F8:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x260
}
#pragma schedule on
/* EnmBraveHeart_CStateSpawn_vfunc05 was func_00383F70 (address 0x00383F70); evidence: analysis/naming/names.csv */
