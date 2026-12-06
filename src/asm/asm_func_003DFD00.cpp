/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_00216E60(void);
extern "C" void func_00216E70(void);
extern "C" void func_00218A70(void);
extern "C" void func_00222DC0(void);
extern "C" void func_00222E30(void);
extern "C" void func_003457F0(void);
extern "C" void func_00345A40(void);
extern "C" void func_00364F90(void);
extern "C" void func_003653E0(void);
extern "C" void func_00365470(void);
extern "C" void func_003654E0(void);
extern "C" void func_003AE1A0(void);
extern "C" void func_003AE1F0(void);
extern "C" void func_003AE240(void);
extern "C" void func_003AE290(void);
extern "C" void func_003AE2E0(void);
extern "C" void func_003AE330(void);
extern "C" void func_003AEBA0(void);
extern "C" void func_003DD620(void);
extern "C" void func_003DE680(void);
extern "C" void func_003DF100(void);
extern "C" void func_003DFC70(void);
extern "C" void func_003E0910(void);
extern "C" void func_003E09E0(void);
extern "C" void func_003E0E70(void);
extern "C" void UiKeyNavi_OpenKeyConfigByLayout(void);
extern "C" void func_00467880(void);
#pragma schedule off
extern "C" asm void func_003DFD00(void) {
    addiu sp, sp, -0x220
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00364F90
    daddu s0, a0, zero
    jal func_003653E0
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L003E0850
    ld ra, 0x10(sp)
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    slti v1, v0, 0x26
    bnel v1, zero, L003E078C
    addiu a0, s0, 0x4FC
    slti at, v0, 0x2E
    beqz at, L003E0788
    nop
    lw a0, 0xA20(s0)
    addiu v1, zero, 0x32
    beql a0, v1, L003E0044
    addiu v1, v0, -0x26
    addiu v1, zero, 0x29
    beql a0, v1, L003DFFF0
    daddu a0, s0, zero
    addiu v1, zero, 0x28
    beql a0, v1, L003DFFD8
    daddu a0, s0, zero
    addiu v1, zero, 0x1F
    beql a0, v1, L003DFF84
    daddu a0, s0, zero
    addiu v1, zero, 0x1E
    beql a0, v1, L003DFF6C
    daddu a0, s0, zero
    addiu v1, zero, 0x15
    beql a0, v1, L003DFEE0
    daddu a0, s0, zero
    addiu v1, zero, 0x14
    beql a0, v1, L003DFEC8
    daddu a0, s0, zero
    addiu v1, zero, 0xB
    beql a0, v1, L003DFE74
    addiu a0, s0, 0x4D0
    addiu v1, zero, 0xA
    beql a0, v1, L003DFDD4
    addiu a0, s0, 0x4FC
    beql a0, zero, L003DFDD0
    sw v1, 0xA20(s0)
    b L003E084C
    nop
L003DFDD0:
    addiu a0, s0, 0x4FC
L003DFDD4:
    jal func_00216E60
    nop
    beql v0, zero, L003DFDF0
    lw v0, 0x514(s0)
    addiu v1, zero, 0x14
    b L003E084C
    sw v1, 0xA20(s0)
L003DFDF0:
    bnel v0, zero, L003DFE18
    addiu a0, s0, 0x4D0
    jal func_000D6BD0
    addiu a0, zero, 0x10
    beql v0, zero, L003DFE14
    sw v0, 0x514(s0)
    jal func_00222DC0
    daddu a0, v0, zero
    sw v0, 0x514(s0)
L003DFE14:
    addiu a0, s0, 0x4D0
L003DFE18:
    jal func_000FD610
    nop
    beql v0, zero, L003DFE44
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x4D0
    beqz v0, L003DFE40
    nop
    b L003DFE44
    daddiu v0, zero, 0x1
L003DFE40:
    daddu v0, zero, zero
L003DFE44:
    bnel v0, zero, L003DFE68
    lw v0, 0xA20(s0)
    addiu a0, s0, 0x4D0
    addiu a1, zero, 0x12AE
    addiu a2, zero, 0x9
    addiu a3, zero, 0x1
    jal func_000FD460
    daddu t0, zero, zero
    lw v0, 0xA20(s0)
L003DFE68:
    addiu v0, v0, 0x1
    sw v0, 0xA20(s0)
    addiu a0, s0, 0x4D0
L003DFE74:
    jal func_000FD610
    nop
    beql v0, zero, L003DFEA0
    daddu v1, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x4D0
    beqz v0, L003DFE9C
    nop
    b L003DFEA0
    daddiu v1, zero, 0x1
L003DFE9C:
    daddu v1, zero, zero
L003DFEA0:
    beqz v1, L003E084C
    nop
    daddu a0, s0, zero
    jal func_003DD620
    addiu a1, s0, 0x4D0
    jal func_000FD190
    addiu a0, s0, 0x4D0
    addiu v1, zero, 0x14
    b L003E084C
    sw v1, 0xA20(s0)
L003DFEC8:
    jal func_003AE330
    nop
    lw v0, 0xA20(s0)
    addiu v0, v0, 0x1
    sw v0, 0xA20(s0)
    daddu a0, s0, zero
L003DFEE0:
    jal func_003AE1A0
    nop
    beqz v0, L003E084C
    nop
    lw v0, 0x2DC(s0)
    bnel v0, zero, L003DFF20
    lw v0, 0x2E0(s0)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beql v0, zero, L003DFF1C
    sw v0, 0x2DC(s0)
    lw a1, 0x0(s0)
    jal func_003457F0
    daddu a0, v0, zero
    sw v0, 0x2DC(s0)
L003DFF1C:
    lw v0, 0x2E0(s0)
L003DFF20:
    bnel v0, zero, L003DFF4C
    lw a0, 0x2DC(s0)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beql v0, zero, L003DFF48
    sw v0, 0x2E0(s0)
    lw a1, 0x0(s0)
    jal func_003457F0
    daddu a0, v0, zero
    sw v0, 0x2E0(s0)
L003DFF48:
    lw a0, 0x2DC(s0)
L003DFF4C:
    jal func_00345A40
    addiu a1, s0, 0x2E4
    lw a0, 0x2E0(s0)
    jal func_00345A40
    addiu a1, s0, 0x2E4
    addiu v1, zero, 0x1E
    b L003E084C
    sw v1, 0xA20(s0)
L003DFF6C:
    jal func_003AE1F0
    nop
    lw v0, 0xA20(s0)
    addiu v0, v0, 0x1
    sw v0, 0xA20(s0)
    daddu a0, s0, zero
L003DFF84:
    jal func_003AE240
    nop
    beqz v0, L003E084C
    nop
    lw v0, 0x34C(s0)
    bnel v0, zero, L003DFFC4
    lw a0, 0x34C(s0)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beql v0, zero, L003DFFC0
    sw v0, 0x34C(s0)
    lw a1, 0x0(s0)
    jal func_003457F0
    daddu a0, v0, zero
    sw v0, 0x34C(s0)
L003DFFC0:
    lw a0, 0x34C(s0)
L003DFFC4:
    jal func_00345A40
    addiu a1, s0, 0x350
    addiu v1, zero, 0x28
    b L003E084C
    sw v1, 0xA20(s0)
L003DFFD8:
    jal func_003AE290
    nop
    lw v0, 0xA20(s0)
    addiu v0, v0, 0x1
    sw v0, 0xA20(s0)
    daddu a0, s0, zero
L003DFFF0:
    jal func_003AE2E0
    nop
    beqz v0, L003E084C
    nop
    lw v0, 0x31C(s0)
    bnel v0, zero, L003E0030
    lw a0, 0x31C(s0)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beql v0, zero, L003E002C
    sw v0, 0x31C(s0)
    lw a1, 0x0(s0)
    jal func_003457F0
    daddu a0, v0, zero
    sw v0, 0x31C(s0)
L003E002C:
    lw a0, 0x31C(s0)
L003E0030:
    jal func_00345A40
    addiu a1, s0, 0x320
    addiu v1, zero, 0x32
    b L003E084C
    sw v1, 0xA20(s0)
L003E0044:
    sltiu at, v1, 0x8
    beqz at, L003E084C
    nop
    lui a0, 0x7F
    sll v1, v1, 2
    addiu a0, a0, 0x4B60
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    daddu a0, s0, zero
    jal func_003DFC70
    daddu a1, zero, zero
    lui a2, 0x76
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x1F80
    addiu a0, zero, 0x8
L003E0088:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E0088
    addiu a1, a1, 0x8
    daddu a3, zero, zero
    b L003E00CC
    daddu a0, zero, zero
L003E00B4:
    addu v1, v0, sp
    lw v0, 0x1E0(v1)
    bnel v0, zero, L003E00CC
    addiu a0, a0, 0x1
    b L003E00D8
    lw a3, 0x1E4(v1)
L003E00CC:
    sltiu v0, a0, 0x8
    bnel v0, zero, L003E00B4
    sll v0, a0, 3
L003E00D8:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x4FC
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4928
    jal func_003DF100
    daddu a0, s0, zero
    jal func_003DE680
    daddu a0, s0, zero
    jal func_003E0910
    daddu a0, s0, zero
    jal func_003E0E70
    daddu a0, s0, zero
    jal func_003E09E0
    daddu a0, s0, zero
    jal func_00467880
    daddu a0, s0, zero
    jal func_003AEBA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x5D
    jal UiKeyNavi_OpenKeyConfigByLayout
    daddu a0, s0, zero
    b L003E084C
    nop
    daddu a0, s0, zero
    jal func_003DFC70
    addiu a1, zero, 0x2
    lui a2, 0x76
    addiu a1, sp, 0x1A0
    addiu a2, a2, 0x1F80
    addiu a0, zero, 0x8
L003E0168:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E0168
    addiu a1, a1, 0x8
    daddu a3, zero, zero
    daddu a1, zero, zero
    b L003E01B0
    addiu v1, zero, 0x2
L003E0198:
    addu a0, v0, sp
    lw v0, 0x1A0(a0)
    bnel v0, v1, L003E01B0
    addiu a1, a1, 0x1
    b L003E01BC
    lw a3, 0x1A4(a0)
L003E01B0:
    sltiu v0, a1, 0x8
    bnel v0, zero, L003E0198
    sll v0, a1, 3
L003E01BC:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x4FC
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4928
    jal func_003DF100
    daddu a0, s0, zero
    jal func_003DE680
    daddu a0, s0, zero
    jal func_003E0910
    daddu a0, s0, zero
    jal func_003E0E70
    daddu a0, s0, zero
    jal func_003E09E0
    daddu a0, s0, zero
    jal func_00467880
    daddu a0, s0, zero
    jal func_003AEBA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x5D
    jal UiKeyNavi_OpenKeyConfigByLayout
    daddu a0, s0, zero
    b L003E084C
    nop
    daddu a0, s0, zero
    jal func_003DFC70
    addiu a1, zero, 0x7
    lui a2, 0x76
    addiu a1, sp, 0x160
    addiu a2, a2, 0x1F80
    addiu a0, zero, 0x8
L003E024C:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E024C
    addiu a1, a1, 0x8
    daddu a3, zero, zero
    daddu a1, zero, zero
    b L003E0294
    addiu v1, zero, 0x7
L003E027C:
    addu a0, v0, sp
    lw v0, 0x160(a0)
    bnel v0, v1, L003E0294
    addiu a1, a1, 0x1
    b L003E02A0
    lw a3, 0x164(a0)
L003E0294:
    sltiu v0, a1, 0x8
    bnel v0, zero, L003E027C
    sll v0, a1, 3
L003E02A0:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x4FC
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4928
    jal func_003DF100
    daddu a0, s0, zero
    jal func_003DE680
    daddu a0, s0, zero
    jal func_003E0910
    daddu a0, s0, zero
    jal func_003E0E70
    daddu a0, s0, zero
    jal func_003E09E0
    daddu a0, s0, zero
    jal func_00467880
    daddu a0, s0, zero
    jal func_003AEBA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x5D
    jal UiKeyNavi_OpenKeyConfigByLayout
    daddu a0, s0, zero
    b L003E084C
    nop
    daddu a0, s0, zero
    jal func_003DFC70
    addiu a1, zero, 0x4
    lui a2, 0x76
    addiu a1, sp, 0x120
    addiu a2, a2, 0x1F80
    addiu a0, zero, 0x8
L003E0330:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E0330
    addiu a1, a1, 0x8
    daddu a3, zero, zero
    daddu a1, zero, zero
    b L003E0378
    addiu v1, zero, 0x4
L003E0360:
    addu a0, v0, sp
    lw v0, 0x120(a0)
    bnel v0, v1, L003E0378
    addiu a1, a1, 0x1
    b L003E0384
    lw a3, 0x124(a0)
L003E0378:
    sltiu v0, a1, 0x8
    bnel v0, zero, L003E0360
    sll v0, a1, 3
L003E0384:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x4FC
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4928
    jal func_003DF100
    daddu a0, s0, zero
    jal func_003DE680
    daddu a0, s0, zero
    jal func_003E0910
    daddu a0, s0, zero
    jal func_003E0E70
    daddu a0, s0, zero
    jal func_003E09E0
    daddu a0, s0, zero
    jal func_00467880
    daddu a0, s0, zero
    jal func_003AEBA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x5D
    jal UiKeyNavi_OpenKeyConfigByLayout
    daddu a0, s0, zero
    b L003E084C
    nop
    daddu a0, s0, zero
    jal func_003DFC70
    addiu a1, zero, 0x5
    lui a2, 0x76
    addiu a1, sp, 0xE0
    addiu a2, a2, 0x1F80
    addiu a0, zero, 0x8
L003E0414:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E0414
    addiu a1, a1, 0x8
    daddu a3, zero, zero
    daddu a1, zero, zero
    b L003E045C
    addiu v1, zero, 0x5
L003E0444:
    addu a0, v0, sp
    lw v0, 0xE0(a0)
    bnel v0, v1, L003E045C
    addiu a1, a1, 0x1
    b L003E0468
    lw a3, 0xE4(a0)
L003E045C:
    sltiu v0, a1, 0x8
    bnel v0, zero, L003E0444
    sll v0, a1, 3
L003E0468:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x4FC
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4928
    jal func_003DF100
    daddu a0, s0, zero
    jal func_003DE680
    daddu a0, s0, zero
    jal func_003E0910
    daddu a0, s0, zero
    jal func_003E0E70
    daddu a0, s0, zero
    jal func_003E09E0
    daddu a0, s0, zero
    jal func_00467880
    daddu a0, s0, zero
    jal func_003AEBA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x5D
    jal UiKeyNavi_OpenKeyConfigByLayout
    daddu a0, s0, zero
    b L003E084C
    nop
    daddu a0, s0, zero
    jal func_003DFC70
    addiu a1, zero, 0x3
    lui a2, 0x76
    addiu a1, sp, 0xA0
    addiu a2, a2, 0x1F80
    addiu a0, zero, 0x8
L003E04F8:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E04F8
    addiu a1, a1, 0x8
    daddu a3, zero, zero
    daddu a1, zero, zero
    b L003E0540
    addiu v1, zero, 0x3
L003E0528:
    addu a0, v0, sp
    lw v0, 0xA0(a0)
    bnel v0, v1, L003E0540
    addiu a1, a1, 0x1
    b L003E054C
    lw a3, 0xA4(a0)
L003E0540:
    sltiu v0, a1, 0x8
    bnel v0, zero, L003E0528
    sll v0, a1, 3
L003E054C:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x4FC
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4928
    jal func_003DF100
    daddu a0, s0, zero
    jal func_003DE680
    daddu a0, s0, zero
    jal func_003E0910
    daddu a0, s0, zero
    jal func_003E0E70
    daddu a0, s0, zero
    jal func_003E09E0
    daddu a0, s0, zero
    jal func_00467880
    daddu a0, s0, zero
    jal func_003AEBA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x5D
    jal UiKeyNavi_OpenKeyConfigByLayout
    daddu a0, s0, zero
    b L003E084C
    nop
    daddu a0, s0, zero
    jal func_003DFC70
    addiu a1, zero, 0x1
    lui a2, 0x76
    addiu a1, sp, 0x60
    addiu a2, a2, 0x1F80
    addiu a0, zero, 0x8
L003E05DC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E05DC
    addiu a1, a1, 0x8
    daddu a3, zero, zero
    daddu a1, zero, zero
    b L003E0624
    addiu v1, zero, 0x1
L003E060C:
    addu a0, v0, sp
    lw v0, 0x60(a0)
    bnel v0, v1, L003E0624
    addiu a1, a1, 0x1
    b L003E0630
    lw a3, 0x64(a0)
L003E0624:
    sltiu v0, a1, 0x8
    bnel v0, zero, L003E060C
    sll v0, a1, 3
L003E0630:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x4FC
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4928
    jal func_003DF100
    daddu a0, s0, zero
    jal func_003DE680
    daddu a0, s0, zero
    jal func_003E0910
    daddu a0, s0, zero
    jal func_003E0E70
    daddu a0, s0, zero
    jal func_003E09E0
    daddu a0, s0, zero
    jal func_00467880
    daddu a0, s0, zero
    jal func_003AEBA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x5D
    jal UiKeyNavi_OpenKeyConfigByLayout
    daddu a0, s0, zero
    b L003E084C
    nop
    daddu a0, s0, zero
    jal func_003DFC70
    addiu a1, zero, 0x6
    lui a2, 0x76
    addiu a1, sp, 0x20
    addiu a2, a2, 0x1F80
    addiu a0, zero, 0x8
L003E06C0:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E06C0
    addiu a1, a1, 0x8
    daddu a3, zero, zero
    daddu a1, zero, zero
    b L003E0708
    addiu v1, zero, 0x6
L003E06F0:
    addu a0, v0, sp
    lw v0, 0x20(a0)
    bnel v0, v1, L003E0708
    addiu a1, a1, 0x1
    b L003E0714
    lw a3, 0x24(a0)
L003E0708:
    sltiu v0, a1, 0x8
    bnel v0, zero, L003E06F0
    sll v0, a1, 3
L003E0714:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x4FC
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4928
    jal func_003DF100
    daddu a0, s0, zero
    jal func_003DE680
    daddu a0, s0, zero
    jal func_003E0910
    daddu a0, s0, zero
    jal func_003E0E70
    daddu a0, s0, zero
    jal func_003E09E0
    daddu a0, s0, zero
    jal func_00467880
    daddu a0, s0, zero
    jal func_003AEBA0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x5D
    jal UiKeyNavi_OpenKeyConfigByLayout
    daddu a0, s0, zero
    b L003E084C
    nop
L003E0788:
    addiu a0, s0, 0x4FC
L003E078C:
    jal func_00216E60
    nop
    beql v0, zero, L003E07A8
    lw a0, 0x514(s0)
    jal func_00216E70
    addiu a0, s0, 0x4FC
    lw a0, 0x514(s0)
L003E07A8:
    beql a0, zero, L003E07C0
    lw v1, 0x2DC(s0)
    jal func_00222E30
    addiu a1, zero, 0x1
    sw zero, 0x514(s0)
    lw v1, 0x2DC(s0)
L003E07C0:
    beql v1, zero, L003E07DC
    lw v1, 0x2E0(s0)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x2DC(s0)
    lw v1, 0x2E0(s0)
L003E07DC:
    beql v1, zero, L003E07F8
    lw v1, 0x31C(s0)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x2E0(s0)
    lw v1, 0x31C(s0)
L003E07F8:
    beql v1, zero, L003E0814
    lw v1, 0x34C(s0)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x31C(s0)
    lw v1, 0x34C(s0)
L003E0814:
    beql v1, zero, L003E0830
    addiu a0, s0, 0x2E4
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x34C(s0)
    addiu a0, s0, 0x2E4
L003E0830:
    jal func_000FD190
    nop
    jal func_000FD190
    addiu a0, s0, 0x350
    jal func_000FD190
    addiu a0, s0, 0x320
    sw zero, 0xA20(s0)
L003E084C:
    ld ra, 0x10(sp)
L003E0850:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x220
}
#pragma schedule on

