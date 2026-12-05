/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_00248520(void);
extern "C" void func_002485E0(void);
extern "C" void func_00248890(void);
extern "C" void func_00249710(void);
extern "C" void func_00249730(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C3F0(void);
extern "C" void func_00253AA0(void);
extern "C" void func_00253AC0(void);
extern "C" void func_00253D50(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002600C0(void);
extern "C" void func_00260100(void);
extern "C" void func_002676B0(void);
extern "C" void func_0026BEA0(void);
extern "C" void func_002744B0(void);
extern "C" void func_002744D0(void);
extern "C" void func_00274500(void);
extern "C" void func_002745C0(void);
extern "C" void func_002BECE0(void);
extern "C" void func_002BEE10(void);
extern "C" void func_002BEE80(void);
extern "C" void func_002BF260(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_003EB6D0(void);
extern "C" void func_004E3970(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0026BF90(void) {
    addiu sp, sp, -0x190
    lui v0, 0x85
    sd ra, 0xA0(sp)
    addiu v0, v0, -0x5D40
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    addiu a0, sp, 0x180
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    jal func_001F94C0
    sw v0, 0x18C(sp)
    addiu s2, zero, 0x1
    addiu a0, s3, 0x19E0
    daddu s1, zero, zero
    daddu s6, s2, zero
    daddu s7, s2, zero
    daddu s5, s2, zero
    jal func_002BECE0
    daddu fp, zero, zero
    addiu a0, sp, 0x140
    addiu a1, s4, 0x160
    jal func_000DB420
    addiu a2, s3, 0x1B30
    lui a0, 0x85
    addiu a0, a0, -0x5D40
    sw a0, 0x14C(sp)
    lw v1, 0x8(s4)
    bnel v1, zero, L0026C068
    daddu v0, s2, zero
    daddu a0, s3, zero
    addiu a1, zero, 0x3E
    jal func_0024BF30
    daddu a2, zero, zero
    lw v0, 0x8(s4)
    daddu s1, s2, zero
    addiu a0, zero, 0x6
    addiu v0, v0, 0x1
    sw v0, 0x8(s4)
    sb s1, 0x37F(s3)
    sw zero, 0x14(s4)
    sw zero, 0x18(s4)
    sw zero, 0x24(s4)
    jal func_004E3970
    sw zero, 0x1C(s4)
    b L0026C68C
    daddu a0, s3, zero
L0026C068:
    bnel v1, v0, L0026C1C8
    addiu v0, zero, 0x2
    jal func_002744B0
    daddu a0, s4, zero
    beql v0, zero, L0026C0C0
    daddu a0, s4, zero
    addiu a0, s3, 0x19E0
    jal func_002BEE10
    daddu a1, s2, zero
    bnez v0, L0026C0BC
    nop
    daddu a0, s3, zero
    addiu a1, zero, 0x43
    jal func_0024BF30
    daddu a2, s2, zero
    sw zero, 0x18(s4)
    lui v0, 0x3F80
    sw v0, 0x24(s4)
    addiu v0, zero, 0x2
    b L0026C1A0
    sw v0, 0x8(s4)
L0026C0BC:
    daddu a0, s4, zero
L0026C0C0:
    jal func_002744D0
    nop
    beql v0, zero, L0026C100
    lbu v0, 0x3D(s4)
    daddu a0, s3, zero
    addiu a1, zero, 0x3E
    jal func_0024BF30
    addiu a2, zero, 0x1
    addiu v0, zero, 0x3
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    lui v0, 0x10
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026C1A0
    sw v0, 0x1C(s4)
L0026C100:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026C140
    lbu v0, 0x3E(s4)
    daddu a0, s3, zero
    addiu a1, zero, 0x42
    jal func_0024BF30
    addiu a2, zero, 0x1
    addiu v0, zero, 0x4
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    lui v0, 0x53
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026C1A4
    addiu a0, sp, 0x130
L0026C140:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026C180
    daddu a0, s4, zero
    daddu a0, s3, zero
    addiu a1, zero, 0x41
    jal func_0024BF30
    addiu a2, zero, 0x1
    addiu v0, zero, 0x5
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    lui v0, 0x53
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026C1A0
    nop
L0026C180:
    jal func_00274500
    nop
    beqz v0, L0026C1A0
    nop
    daddu a0, s3, zero
    addiu a1, zero, 0x3E
    jal func_0024BF30
    daddu a2, zero, zero
L0026C1A0:
    addiu a0, sp, 0x130
L0026C1A4:
    addiu a1, s4, 0x160
    jal func_000DB420
    addiu a2, s3, 0x1B30
    lui v0, 0x85
    addiu s1, zero, 0x1
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    b L0026C688
    sw zero, 0x14(s4)
L0026C1C8:
    bnel v1, v0, L0026C298
    addiu v0, zero, 0x3
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L0026C204
    addiu a0, sp, 0x120
    lui v0, 0x4000
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    jal func_0024C3F0
    daddu a0, s3, zero
    sw zero, 0x18(s4)
    sw zero, 0x24(s4)
    addiu a0, sp, 0x120
L0026C204:
    jal func_00248890
    daddu a1, s3, zero
    addiu a0, sp, 0x110
    addiu a1, sp, 0x180
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x184(sp)
    sw v0, 0x11C(sp)
    mtc1 zero, $f13
    jal func_00249710
    sw v0, 0x12C(sp)
    daddu a2, v0, zero
    addiu a0, sp, 0x100
    jal func_000DB420
    addiu a1, s4, 0x160
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    jal func_002744B0
    sw v0, 0x10C(sp)
    bnel v0, zero, L0026C274
    addiu a0, s3, 0x19E0
    addiu v0, zero, 0x1
    b L0026C28C
    sw v0, 0x8(s4)
L0026C274:
    jal func_002BEE10
    addiu a1, zero, 0x1
    beql v0, zero, L0026C688
    addiu s1, zero, 0x1
    addiu v0, zero, 0x1
    sw v0, 0x8(s4)
L0026C28C:
    addiu s1, zero, 0x1
    b L0026C688
    nop
L0026C298:
    bnel v1, v0, L0026C40C
    addiu v0, v1, -0x4
    lwc1 $f1, 0x12F4(s3)
    lui v0, 0x4270
    mtc1 v0, $f2
    daddu a0, s3, zero
    lwc1 $f0, 0x3DC(s3)
    div.s $f1, $f1, $f2
    mtc1 zero, $f13
    nop
    nop
    jal func_00249710
    mul.s $f12, $f1, $f0
    daddu a2, v0, zero
    addiu a0, sp, 0xF0
    jal func_000DB420
    addiu a1, s4, 0x160
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    daddu s0, zero, zero
    jal func_002744D0
    sw v0, 0xFC(sp)
    bnel v0, zero, L0026C308
    addiu a0, s3, 0x19E0
    daddu s0, s2, zero
    b L0026C360
    sw s0, 0x8(s4)
L0026C308:
    jal func_002BEE10
    daddu a1, zero, zero
    beql v0, zero, L0026C364
    addiu s1, zero, 0x1
    daddu a0, s4, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s3, zero
    daddu a0, s3, zero
    daddu a1, s2, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lui v0, 0x4000
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    sb zero, 0x37F(s3)
    lwc1 $f12, 0x1304(s3)
    jal func_002745C0
    daddu a0, s4, zero
    daddu s5, zero, zero
    daddu s0, s2, zero
L0026C360:
    addiu s1, zero, 0x1
L0026C364:
    beqz s0, L0026C688
    nop
    lw s0, 0x1C(s4)
    beqz s0, L0026C688
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0026C3D0
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0026C3C0
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x1080
    daddu v0, s1, zero
    sb v0, -0x5344(gp)
L0026C3C0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0026C3D0:
    beql v1, zero, L0026C688
    sw zero, 0x1C(s4)
    lbu v0, 0x0(v1)
    beqz v0, L0026C400
    nop
    lw a0, 0x4(v1)
    beqz a0, L0026C400
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0026C400:
    sw zero, 0x1C(s4)
    b L0026C688
    nop
L0026C40C:
    sltiu at, v0, 0x2
    beql at, zero, L0026C4EC
    addiu v0, zero, 0x6
    addiu a0, s3, 0x1E00
    addiu a1, zero, 0x5
    jal func_00253AC0
    addiu a2, s3, 0x1B10
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L0026C468
    lw v1, 0x8(s4)
    daddu v0, s2, zero
    daddu a0, s3, zero
    jal func_00249730
    sw v0, 0x8(s4)
    daddu a2, v0, zero
    addiu a0, sp, 0xE0
    jal func_000DB420
    addiu a1, s4, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0026C688
    sw v0, 0xEC(sp)
L0026C468:
    addiu v0, zero, 0x4
    bnel v1, v0, L0026C478
    addiu s0, zero, -0x4000
    addiu s0, zero, 0x4000
L0026C478:
    jal func_00260100
    addiu a0, s3, 0x860
    mov.s $f20, $f0
    jal func_002600C0
    addiu a0, s3, 0x860
    nop
    nop
    div.s $f20, $f0, $f20
    daddu a1, s0, zero
    addiu a0, s3, 0x19E0
    mtc1 zero, $f12
    jal func_002BF260
    mov.s $f13, $f20
    daddu a2, v0, zero
    addiu a0, sp, 0xD0
    jal func_000DB420
    addiu a1, s4, 0x160
    lui v0, 0x85
    addiu a0, s3, 0x19E0
    addiu v0, v0, -0x5D40
    jal func_002BEE80
    sw v0, 0xDC(sp)
    lwc1 $f0, -0x7C60(gp)
    addiu v0, v0, -0x4000
    c.le.s $f20, $f0
    bc1t L0026C688
    sw v0, 0x3CC(s3)
    b L0026C688
    addiu fp, zero, 0x1
L0026C4EC:
    bne v1, v0, L0026C688
    nop
    sw a0, 0x17C(sp)
    addiu a1, s3, 0x1B40
    addiu a0, sp, 0x170
    daddu s2, zero, zero
    jal func_001F9760
    daddu s6, zero, zero
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, -0x7C5C(gp)
    c.le.s $f0, $f1
    bc1tl L0026C664
    addiu a0, s3, 0x1E00
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_002485E0
    daddu a2, zero, zero
    jal func_00253AA0
    addiu a0, s3, 0x1E00
    daddu a0, s4, zero
    addiu a1, zero, 0x3
    jal func_002676B0
    daddu a2, s3, zero
    lwc1 $f1, 0x170(sp)
    lui v0, 0xB
    lwc1 $f0, 0x1300(s3)
    ori a1, v0, 0x6A9
    lui v1, 0x4000
    daddu a0, s3, zero
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x140(s4)
    lwc1 $f1, 0x178(sp)
    lwc1 $f0, 0x1300(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x148(s4)
    lwc1 $f0, 0x12FC(s3)
    swc1 $f0, 0x144(s4)
    lwc1 $f0, 0x1300(s3)
    swc1 $f0, 0x60(s4)
    sb zero, 0x37F(s3)
    lhu v0, 0x438(s3)
    andi v0, v0, 0xFFF5
    sh v0, 0x438(s3)
    lhu v0, 0x43A(s3)
    ori v0, v0, 0x2
    sh v0, 0x43A(s3)
    jal func_0024ADA0
    sw v1, 0x68(s4)
    lw s0, 0x1C(s4)
    beqz s0, L0026C648
    daddu s7, zero, zero
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0026C614
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0026C604
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x1080
    daddu v0, s5, zero
    sb v0, -0x5344(gp)
L0026C604:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0026C614:
    beql v1, zero, L0026C648
    sw zero, 0x1C(s4)
    lbu v0, 0x0(v1)
    beqz v0, L0026C644
    nop
    lw a0, 0x4(v1)
    beqz a0, L0026C644
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0026C644:
    sw zero, 0x1C(s4)
L0026C648:
    lui v0, 0x3F80
    daddu a0, s3, zero
    mtc1 v0, $f12
    jal func_00248520
    addiu a1, sp, 0x170
    b L0026C67C
    daddu s5, zero, zero
L0026C664:
    addiu a1, zero, 0x25
    jal func_00253AC0
    addiu a2, s3, 0x1B10
    addiu a0, s3, 0x1E00
    jal func_00253D50
    addiu a1, s3, 0x1B40
L0026C67C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
L0026C688:
    daddu a0, s3, zero
L0026C68C:
    jal func_001EF220
    nop
    daddu a1, v0, zero
    addiu a0, sp, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x16C(sp)
    addiu a0, sp, 0xC0
    addiu a1, s4, 0x160
    jal func_000ED2F0
    addiu a2, sp, 0x160
    lwc1 $f12, -0x75BC(gp)
    addiu a0, sp, 0x150
    jal func_0016F6F0
    addiu a1, sp, 0xC0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz s6, L0026C6EC
    sw v1, 0xCC(sp)
    lwc1 $f0, 0x150(sp)
    swc1 $f0, 0x140(s4)
    lwc1 $f0, 0x158(sp)
    swc1 $f0, 0x148(s4)
L0026C6EC:
    beqz s7, L0026C6FC
    nop
    lwc1 $f0, 0x154(sp)
    swc1 $f0, 0x144(s4)
L0026C6FC:
    beqz s1, L0026C710
    nop
    addiu a0, s3, 0x2820
    jal func_003EB6D0
    addiu a1, zero, 0x3
L0026C710:
    beqz s5, L0026C734
    nop
    lwc1 $f1, 0x1B14(s3)
    daddu a0, s4, zero
    lwc1 $f0, -0x7EA0(gp)
    daddu a1, s3, zero
    addiu a2, s4, 0x160
    jal func_0026BEA0
    sub.s $f12, $f1, $f0
L0026C734:
    beqz s2, L0026C848
    nop
    lbu v1, 0x34(s4)
    andi v1, v1, 0x2
    sltu v1, zero, v1
    beqz v1, L0026C848
    nop
    addiu v0, zero, 0x6
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    addiu a1, zero, 0x3F
    jal func_0024BF30
    daddu a2, zero, zero
    beql fp, zero, L0026C798
    addiu a0, s3, 0x1E00
    jal func_00249730
    daddu a0, s3, zero
    daddu a2, v0, zero
    addiu a0, sp, 0xB0
    jal func_000DB420
    addiu a1, s4, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    addiu a0, s3, 0x1E00
L0026C798:
    addiu a1, zero, 0x25
    jal func_00253AC0
    addiu a2, s3, 0x1B10
    addiu a0, s3, 0x1E00
    jal func_00253D50
    addiu a1, s3, 0x1B40
    lw s0, 0x1C(s4)
    beqz s0, L0026C848
    nop
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0026C814
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0026C804
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x1080
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0026C804:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0026C814:
    beql a0, zero, L0026C848
    sw zero, 0x1C(s4)
    lbu v1, 0x0(a0)
    beqz v1, L0026C844
    nop
    lw a0, 0x4(a0)
    beqz a0, L0026C844
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0026C844:
    sw zero, 0x1C(s4)
L0026C848:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x18C(sp)
    ld ra, 0xA0(sp)
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on

