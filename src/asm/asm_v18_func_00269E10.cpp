/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001EF220(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA620(void);
extern "C" void func_00248520(void);
extern "C" void func_002485E0(void);
extern "C" void func_00248890(void);
extern "C" void func_002496F0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C300(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002676B0(void);
extern "C" void func_0026A500(void);
extern "C" void func_0026A520(void);
extern "C" void func_002726C0(void);
extern "C" void func_002BD3C0(void);
extern "C" void func_003EB6D0(void);
extern "C" void func_004E3970(void);
extern "C" void func_005182E0(void);
extern "C" void func_00539590(void);
extern "C" void func_005395E0(void);
extern "C" void func_00688688(void);
#pragma schedule off
extern "C" asm void func_00269E10(void) {
    addiu sp, sp, -0x200
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x8(a0)
    bnez v1, L00269F10
    daddu s2, zero, zero
    daddu a0, s3, zero
    addiu a1, zero, 0x12
    jal func_0024BF30
    daddu a2, zero, zero
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    sb a1, 0x37F(s3)
    daddu a2, zero, zero
    sb zero, 0x37C(s3)
    lw v0, 0x8(s4)
    addiu v0, v0, 0x1
    sw v0, 0x8(s4)
    jal func_002485E0
    sw zero, 0x18(s4)
    jal func_004E3970
    addiu a0, zero, 0x5
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x1620
    jal func_001F9760
    sw v0, 0x1FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x1630
    jal func_001F9760
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0xF0
    daddu a1, s4, zero
    addiu a2, sp, 0x1F0
    addiu a3, sp, 0x1E0
    jal func_002726C0
    daddu t0, zero, zero
    addiu a0, sp, 0xE0
    addiu a1, s4, 0x160
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu a0, s4, 0x720
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    jal func_0026A500
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1EC(sp)
    b L0026A02C
    sw v0, 0x1FC(sp)
L00269F10:
    addiu v0, zero, 0x1
    beql v1, v0, L0026A030
    daddu a0, s3, zero
    addiu v0, v1, -0x2
    sltiu at, v0, 0x2
    beql at, zero, L00269FEC
    addiu v0, zero, 0x4
    lwc1 $f12, 0x1444(s3)
    jal func_0025FE00
    addiu a0, s3, 0x860
    addiu a0, sp, 0x1D0
    jal func_00248890
    daddu a1, s3, zero
    lwc1 $f12, 0x1D0(sp)
    jal func_002496F0
    daddu a0, s3, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x1C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x1CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x1630
    jal func_001F9760
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0xD0
    daddu a1, s4, zero
    addiu a2, sp, 0x1C0
    addiu a3, sp, 0x1B0
    jal func_002726C0
    daddu t0, zero, zero
    addiu a0, sp, 0xC0
    addiu a1, s4, 0x160
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    jal func_0024C300
    sw v0, 0xDC(sp)
    beqz v0, L00269FD0
    nop
    addiu v0, zero, 0x1
    sw v0, 0x8(s4)
L00269FD0:
    lui v0, 0x85
    addiu s2, zero, 0x1
    addiu v0, v0, -0x5D40
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
    b L0026A02C
    sw v0, 0x1DC(sp)
L00269FEC:
    bne v1, v0, L0026A02C
    nop
    sw zero, 0x140(s4)
    addiu a1, zero, 0x3
    sw zero, 0x144(s4)
    daddu a2, s3, zero
    sw zero, 0x148(s4)
    sb zero, 0x37F(s3)
    jal func_002676B0
    sw zero, 0x60(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_002BD3C0
    addiu a0, s3, 0x14D0
    b L0026A4CC
    ld ra, 0x80(sp)
L0026A02C:
    daddu a0, s3, zero
L0026A030:
    jal func_001EF220
    nop
    daddu a1, v0, zero
    addiu a0, sp, 0x1A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0xB0
    addiu a1, s4, 0x160
    jal func_000ED2F0
    addiu a2, sp, 0x1A0
    lwc1 $f12, 0x3E0(s3)
    addiu a0, sp, 0xA0
    jal func_0016F6F0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x90
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
    lw v1, 0x8(s4)
    bne v1, v0, L0026A414
    daddu s1, zero, zero
    lbu v1, 0x35(s4)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    bnel v1, zero, L0026A0C4
    lw v1, 0x2C(s4)
    addiu v0, zero, 0x4
    b L0026A46C
    sw v0, 0x8(s4)
L0026A0C4:
    beql v1, zero, L0026A3EC
    lbu v0, 0x34(s4)
    lbu v1, 0x3B(s4)
    lbu a1, 0x3C(s4)
    lbu a0, 0x3D(s4)
    andi a2, v1, 0x1
    lbu v1, 0x3E(s4)
    andi a1, a1, 0x1
    andi a0, a0, 0x1
    sltu a2, zero, a2
    sltu a1, zero, a1
    sltu a0, zero, a0
    or a1, a2, a1
    andi v1, v1, 0x1
    or a0, a0, a1
    sltu v1, zero, v1
    or v1, v1, a0
    beqz v1, L0026A46C
    nop
    daddu s1, v0, zero
    daddu s0, zero, zero
    lw v0, 0x72C(s4)
    daddu s5, zero, zero
    bnez v0, L0026A1C8
    daddu s6, zero, zero
    lw a0, -0x52C4(gp)
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    nop
    daddu a1, v0, zero
    jal func_005182E0
    addiu a0, sp, 0x160
    lui v0, 0xBF80
    addiu a0, sp, 0x150
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, s3, 0x1630
    addiu a0, sp, 0x140
    addiu a1, sp, 0x160
    jal func_001FA620
    addiu a2, sp, 0x150
    lwc1 $f1, 0x148(sp)
    lwc1 $f0, -0x7C90(gp)
    c.lt.s $f1, $f0
    bc1tl L0026A194
    lui v0, 0x3F80
    lwc1 $f0, -0x7C98(gp)
    c.le.s $f1, $f0
    bc1tl L0026A1A4
    addiu a0, sp, 0x140
    lui v0, 0x3F80
L0026A194:
    sw zero, 0x140(sp)
    sw v0, 0x144(sp)
    b L0026A1AC
    sw zero, 0x148(sp)
L0026A1A4:
    jal Vec3_Normalize
    sw zero, 0x148(sp)
L0026A1AC:
    addiu a0, s4, 0x720
    jal func_0026A520
    addiu a1, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
L0026A1C8:
    lwc1 $f0, 0x724(s4)
    lui v0, 0x85
    lwc1 $f1, 0x720(s4)
    addiu v0, v0, -0x5D40
    lui a1, 0x7C
    addiu a0, sp, 0x120
    neg.s $f0, $f0
    addiu a1, a1, 0x2DD0
    swc1 $f1, 0x134(sp)
    sw v0, 0x13C(sp)
    swc1 $f0, 0x130(sp)
    sw v0, 0x12C(sp)
    jal func_001F9760
    sw zero, 0x138(sp)
    lbu v0, 0x3B(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026A220
    lbu v0, 0x3C(s4)
    lui v0, 0x3F80
    b L0026A238
    sw v0, 0x124(sp)
L0026A220:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026A23C
    lbu v0, 0x3D(s4)
    lui v0, 0xBF80
    sw v0, 0x124(sp)
L0026A238:
    lbu v0, 0x3D(s4)
L0026A23C:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026A258
    lbu v0, 0x3E(s4)
    lui v0, 0x3F80
    b L0026A270
    sw v0, 0x120(sp)
L0026A258:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026A274
    addiu a0, sp, 0x120
    lui v0, 0xBF80
    sw v0, 0x120(sp)
L0026A270:
    addiu a0, sp, 0x120
L0026A274:
    jal Vec3_Normalize
    nop
    lbu v0, 0x3B(s4)
    lbu a0, 0x3C(s4)
    lbu v1, 0x3D(s4)
    andi a1, v0, 0x1
    lbu v0, 0x3E(s4)
    andi a0, a0, 0x1
    andi v1, v1, 0x1
    sltu a1, zero, a1
    sltu a0, zero, a0
    sltu v1, zero, v1
    or a0, a1, a0
    andi v0, v0, 0x1
    or v1, v1, a0
    sltu v0, zero, v0
    or v0, v0, v1
    beqz v0, L0026A3D8
    nop
    lwc1 $f2, 0x728(s4)
    lui v0, 0x85
    lwc1 $f1, 0x724(s4)
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x720(s4)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x120
    sw v0, 0x11C(sp)
    swc1 $f0, 0x110(sp)
    swc1 $f1, 0x114(sp)
    jal func_001F96E0
    swc1 $f2, 0x118(sp)
    mov.s $f20, $f0
    jal func_00688688
    mov.s $f12, $f20
    ld a1, -0x7FA8(gp)
    jal func_005395E0
    daddu a0, v0, zero
    beql v0, zero, L0026A318
    mov.s $f12, $f20
    b L0026A358
    addiu s0, zero, 0x1
L0026A318:
    jal func_00688688
    nop
    ld a1, -0x7FA0(gp)
    jal func_00539590
    daddu a0, v0, zero
    bnez v0, L0026A358
    nop
    addiu a0, sp, 0x130
    jal func_001F96E0
    addiu a1, sp, 0x120
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L0026A358
    addiu s6, zero, 0x1
    addiu s5, zero, 0x1
L0026A358:
    beqz s5, L0026A380
    nop
    addiu v0, zero, 0x2
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    addiu a1, zero, 0x14
    jal func_0024BF30
    addiu a2, zero, 0x1
    b L0026A3CC
    nop
L0026A380:
    beqz s6, L0026A3A8
    nop
    addiu v0, zero, 0x3
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    addiu a1, zero, 0x13
    jal func_0024BF30
    addiu a2, zero, 0x1
    b L0026A3CC
    nop
L0026A3A8:
    beqz s0, L0026A3CC
    nop
    lbu v0, 0x1671(s3)
    beqz v0, L0026A3CC
    nop
    daddu a0, s4, zero
    addiu a1, zero, 0x9
    jal func_002676B0
    daddu a2, s3, zero
L0026A3CC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
L0026A3D8:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    b L0026A46C
    sw v0, 0x13C(sp)
L0026A3EC:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beqz v0, L0026A46C
    nop
    daddu a0, s4, zero
    addiu a1, zero, 0x8
    jal func_002676B0
    daddu a2, s3, zero
    b L0026A46C
    nop
L0026A414:
    addiu v1, v1, -0x2
    sltiu at, v1, 0x2
    beqz at, L0026A46C
    nop
    lbu v1, 0x3B(s4)
    lbu a1, 0x3C(s4)
    lbu a0, 0x3D(s4)
    andi a2, v1, 0x1
    lbu v1, 0x3E(s4)
    andi a1, a1, 0x1
    andi a0, a0, 0x1
    sltu a2, zero, a2
    sltu a1, zero, a1
    sltu a0, zero, a0
    or a1, a2, a1
    andi v1, v1, 0x1
    or a0, a0, a1
    sltu v1, zero, v1
    or v1, v1, a0
    beqz v1, L0026A46C
    nop
    daddu s1, v0, zero
L0026A46C:
    bnel s1, zero, L0026A480
    addiu v0, zero, 0x1
    jal func_0026A500
    addiu a0, s4, 0x720
    addiu v0, zero, 0x1
L0026A480:
    bnel s2, v0, L0026A4B4
    addiu a0, s3, 0x2820
    addiu a0, sp, 0x100
    jal func_0016FF70
    addiu a1, s3, 0x1630
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s3, zero
    jal func_00248520
    addiu a1, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    addiu a0, s3, 0x2820
L0026A4B4:
    jal func_003EB6D0
    addiu a1, zero, 0x2
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1AC(sp)
    ld ra, 0x80(sp)
L0026A4CC:
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x200
}
#pragma schedule on

