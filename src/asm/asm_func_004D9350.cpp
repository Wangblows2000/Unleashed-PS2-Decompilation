/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00164070(void);
extern "C" void func_0016DDF0(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00176AD0(void);
extern "C" void func_001832D0(void);
extern "C" void func_00183660(void);
extern "C" void func_001856D0(void);
extern "C" void func_001859B0(void);
extern "C" void func_001871A0(void);
extern "C" void func_00188FA0(void);
extern "C" void func_001B4CA0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F97A0(void);
extern "C" void func_001F9C80(void);
extern "C" void func_0025BDC0(void);
extern "C" void func_00298870(void);
extern "C" void func_00298AB0(void);
extern "C" void func_00298CE0(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_004D9350(void) {
    addiu sp, sp, -0x280
    sd ra, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    daddu s3, a0, zero
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    addiu a0, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x19C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x18C(sp)
    lui a1, 0x80
    addiu a0, sp, 0x250
    jal func_000DCC90
    addiu a1, a1, 0x5400
    addiu a0, sp, 0x27C
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x250
    lw v1, 0x27C(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D9438
    addiu a0, sp, 0x250
    lw a0, 0x18(v1)
    beql a0, zero, L004D9408
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D9410
    lw a0, 0x0(v0)
L004D9408:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D9410:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D9434
    nop
    lw v0, 0x27C(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f25, $f0
L004D9434:
    addiu a0, sp, 0x250
L004D9438:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x240
    jal func_000DCC90
    addiu a1, a1, 0x5408
    addiu a0, sp, 0x278
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x240
    lw v1, 0x278(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D94C4
    addiu a0, sp, 0x240
    lw a0, 0x18(v1)
    beql a0, zero, L004D9494
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D949C
    lw a0, 0x0(v0)
L004D9494:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D949C:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D94C0
    nop
    lw v0, 0x278(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f21, $f0
L004D94C0:
    addiu a0, sp, 0x240
L004D94C4:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x230
    jal func_000DCC90
    addiu a1, a1, 0x5410
    addiu a0, sp, 0x274
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x230
    lw v1, 0x274(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D9550
    addiu a0, sp, 0x230
    lw a0, 0x18(v1)
    beql a0, zero, L004D9520
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D9528
    lw a0, 0x0(v0)
L004D9520:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D9528:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D954C
    nop
    lw v0, 0x274(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f23, $f0
L004D954C:
    addiu a0, sp, 0x230
L004D9550:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x220
    jal func_000DCC90
    addiu a1, a1, 0x5418
    addiu a0, sp, 0x270
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x220
    lw v1, 0x270(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D95DC
    addiu a0, sp, 0x220
    lw a0, 0x18(v1)
    beql a0, zero, L004D95AC
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D95B4
    lw a0, 0x0(v0)
L004D95AC:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D95B4:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D95D8
    nop
    lw v0, 0x270(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f24, $f0
L004D95D8:
    addiu a0, sp, 0x220
L004D95DC:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x210
    jal func_000DCC90
    addiu a1, a1, 0x5428
    addiu a0, sp, 0x26C
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x210
    lw v1, 0x26C(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D9668
    addiu a0, sp, 0x210
    lw a0, 0x18(v1)
    beql a0, zero, L004D9638
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D9640
    lw a0, 0x0(v0)
L004D9638:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D9640:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D9664
    nop
    lw v0, 0x26C(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f20, $f0
L004D9664:
    addiu a0, sp, 0x210
L004D9668:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x200
    jal func_000DCC90
    addiu a1, a1, 0x5438
    addiu a0, sp, 0x268
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x200
    lw v1, 0x268(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D96F4
    addiu a0, sp, 0x200
    lw a0, 0x18(v1)
    beql a0, zero, L004D96C4
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D96CC
    lw a0, 0x0(v0)
L004D96C4:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D96CC:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D96F0
    nop
    lw v0, 0x268(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f22, $f0
L004D96F0:
    addiu a0, sp, 0x200
L004D96F4:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1F0
    jal func_000DCC90
    addiu a1, a1, 0x5448
    addiu a0, sp, 0x264
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x1F0
    lw v1, 0x264(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D9780
    addiu a0, sp, 0x1F0
    lw a0, 0x18(v1)
    beql a0, zero, L004D9750
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D9758
    lw a0, 0x0(v0)
L004D9750:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D9758:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D977C
    nop
    lw v0, 0x264(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    swc1 $f0, 0xD0(s3)
L004D977C:
    addiu a0, sp, 0x1F0
L004D9780:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1E0
    jal func_000DCC90
    addiu a1, a1, 0x5460
    addiu a0, sp, 0x260
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x1E0
    lw v1, 0x260(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D980C
    addiu a0, sp, 0x1E0
    lw a0, 0x18(v1)
    beql a0, zero, L004D97DC
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D97E4
    lw a0, 0x0(v0)
L004D97DC:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D97E4:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D9808
    nop
    lw v0, 0x260(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    swc1 $f0, 0xD4(s3)
L004D9808:
    addiu a0, sp, 0x1E0
L004D980C:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1D0
    jal func_000DCC90
    addiu a1, a1, 0x5478
    addiu a0, sp, 0x25C
    addiu a1, s3, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x1D0
    lw v1, 0x25C(sp)
    addiu v0, s3, 0x3C
    beql v1, v0, L004D9898
    addiu a0, sp, 0x1D0
    lw a0, 0x18(v1)
    beql a0, zero, L004D9868
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004D9870
    lw a0, 0x0(v0)
L004D9868:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004D9870:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004D9894
    nop
    lw v0, 0x25C(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    swc1 $f0, 0xD8(s3)
L004D9894:
    addiu a0, sp, 0x1D0
L004D9898:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xC0
    sw v0, 0x17C(sp)
    addiu a2, sp, 0x170
    swc1 $f24, 0x170(sp)
    swc1 $f22, 0x174(sp)
    jal func_000DB420
    swc1 $f20, 0x178(sp)
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0xB2
    sw v0, 0x16C(sp)
    jal func_0016E2C0
    sw v0, 0x17C(sp)
    addiu a0, sp, 0x120
    jal func_0016DDF0
    daddu a1, s2, zero
    addiu a0, sp, 0x110
    jal func_001F9C80
    addiu a1, sp, 0x120
    addiu a0, sp, 0x100
    addiu a1, sp, 0x190
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    jal Vec3_Normalize
    sw v0, 0x11C(sp)
    addiu a0, sp, 0xF0
    jal func_0016FF70
    addiu a1, sp, 0x190
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x190
    jal func_000DB420
    addiu a2, sp, 0xF0
    lwc1 $f0, 0x190(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddu a0, s2, zero
    lwc1 $f1, 0x198(sp)
    sw v0, 0xEC(sp)
    add.s $f2, $f0, $f25
    sw v0, 0xFC(sp)
    addiu a1, sp, 0x190
    lwc1 $f0, 0x194(sp)
    add.s $f1, $f1, $f21
    add.s $f0, $f0, $f23
    swc1 $f2, 0x190(sp)
    swc1 $f1, 0x198(sp)
    jal func_001832D0
    swc1 $f0, 0x194(sp)
    jal func_00183660
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_001856D0
    addiu a1, zero, 0x1A
    addiu a0, sp, 0xD0
    jal func_00188FA0
    daddu a1, s2, zero
    addiu a0, sp, 0xC0
    addiu a1, s3, 0x60
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x190
    sw v0, 0xCC(sp)
    jal func_0016FF70
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x180
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    jal Vec3_Normalize
    sw v0, 0xBC(sp)
    daddu a0, s2, zero
    jal func_001859B0
    addiu a1, sp, 0x180
    lw v0, -0x5288(gp)
    lw s1, 0x6F8(v0)
    beql s1, zero, L004D9AFC
    lui v0, 0xBF80
    daddu a0, s1, zero
    jal func_00298870
    addiu a1, zero, 0x3
    addiu v1, zero, -0x1
    beq v0, v1, L004D9AF8
    sw v0, 0x70(s3)
    lw v0, -0x5208(gp)
    lw v0, 0x0(v0)
    beql v0, zero, L004D9A3C
    daddu s0, zero, zero
    lw s0, 0x0(v0)
L004D9A3C:
    beqz s0, L004D9AF8
    nop
    addiu a0, sp, 0x90
    addiu a1, s3, 0xA0
    jal func_0025BDC0
    addiu a2, s0, 0x158
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x80
    sw v0, 0x9C(sp)
    jal func_0025BDC0
    addiu a2, s0, 0x14C
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x90
    sw v0, 0x8C(sp)
    jal func_0025BDC0
    addiu a2, s0, 0x164
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x1
    sw v0, 0x7C(sp)
    lw v0, 0x170(s0)
    jal func_00298AB0
    sw v0, 0xB0(s3)
    addiu a0, sp, 0x1A0
    jal func_001F97A0
    addiu a1, s3, 0x90
    addiu a0, sp, 0x1B0
    jal func_001F97A0
    addiu a1, s3, 0xA0
    addiu a0, sp, 0x1C0
    jal func_001F97A0
    addiu a1, s3, 0x80
    lwc1 $f1, 0xB0(s3)
    lw a1, 0x70(s3)
    lwc1 $f0, -0x7CDC(gp)
    daddu a0, s1, zero
    addiu a2, sp, 0x1C0
    addiu a3, sp, 0x1B0
    cvt.s.w $f1, $f1
    addiu t0, sp, 0x1A0
    jal func_00298CE0
    mul.s $f12, $f0, $f1
L004D9AF8:
    lui v0, 0xBF80
L004D9AFC:
    mtc1 v0, $f12
    jal func_001871A0
    daddu a0, s2, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    ld ra, 0x60(sp)
    lwc1 $f25, 0x14(sp)
    lq s3, 0x50(sp)
    lwc1 $f24, 0x10(sp)
    lq s2, 0x40(sp)
    lwc1 $f23, 0xC(sp)
    lq s1, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s0, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x280
}
#pragma schedule on

