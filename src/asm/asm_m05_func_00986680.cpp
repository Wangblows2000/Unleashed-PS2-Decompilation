/* ASM FALLBACK: C not attempted to completion: 4832-byte function beyond per-size attempt budget */
#include "common.h"
extern "C" void func_001F7E20(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9C80(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_00278F40(void);
extern "C" void func_00298B00(void);
extern "C" void func_00680488(void);
extern "C" void func_00984220(void);
extern "C" void func_00985B10(void);
extern "C" void func_00987960(void);
extern "C" void func_00987970(void);
extern "C" void func_00987980(void);
extern "C" void func_0098D780(void);
#pragma schedule off
extern "C" asm void func_00986680(void) {
    addiu sp, sp, -0xAD0
    lui v0, 0x87
    sd ra, 0x20(sp)
    addiu v0, v0, -0x3538
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    addiu a0, sp, 0xA80
    jal func_001F94C0
    sw v0, 0xA8C(sp)
    lui v0, 0x87
    addiu a0, sp, 0xA70
    addiu v0, v0, -0x3538
    jal func_001F94C0
    sw v0, 0xA7C(sp)
    lui v0, 0x87
    addiu a0, sp, 0xA60
    addiu v0, v0, -0x3538
    jal func_001F94C0
    sw v0, 0xA6C(sp)
    lui v0, 0x87
    addiu a0, sp, 0xA50
    addiu v0, v0, -0x3538
    jal func_001F94C0
    sw v0, 0xA5C(sp)
    lui v0, 0x87
    addiu a0, sp, 0xA40
    addiu v0, v0, -0x3538
    jal func_001F94C0
    sw v0, 0xA4C(sp)
    lui v0, 0x87
    addiu a0, sp, 0x6E0
    addiu v0, v0, -0x3538
    addiu a1, sp, 0xA70
    sw v0, 0x6FC(sp)
    addiu a2, sp, 0x6F0
    lui v0, 0x3F80
    sw zero, 0x6F0(sp)
    sw v0, 0x6F4(sp)
    jal func_00984220
    sw zero, 0x6F8(sp)
    lui a0, 0x87
    addiu a0, a0, -0x3538
    sw a0, 0x6EC(sp)
    sw a0, 0x6FC(sp)
    lw v0, 0xAE8(s0)
    sltiu at, v0, 0x9
    beql at, zero, L00987760
    lw v1, 0xAE8(s0)
    lui v1, 0x9A
    sll v0, v0, 2
    addiu v1, v1, 0x3A40
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    addiu a0, sp, 0xA00
    jal func_001FA490
    addiu a1, s0, 0x4D0
    lwc1 $f12, 0xB34(s0)
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0xA00
    lui v0, 0x87
    addiu a0, sp, 0x6C0
    addiu v0, v0, -0x3538
    addiu a1, sp, 0xA00
    sw v0, 0x6DC(sp)
    lui v0, 0x4108
    sw zero, 0x6D0(sp)
    sw v0, 0x6D4(sp)
    lui v0, 0x4020
    jal func_001F9C80
    sw v0, 0x6D8(sp)
    lwc1 $f1, 0xB3C(s0)
    lui v0, 0x4100
    mtc1 v0, $f0
    addiu a0, sp, 0x6B0
    addiu a1, sp, 0x6C0
    jal func_00987970
    add.s $f12, $f0, $f1
    addiu a0, sp, 0x6A0
    addiu a1, sp, 0x6D0
    jal func_00987960
    addiu a2, sp, 0x6B0
    addiu a0, sp, 0x690
    addiu a1, sp, 0xA80
    jal func_00984220
    addiu a2, sp, 0x6A0
    lui v0, 0x3FC0
    lui v1, 0x87
    mtc1 v0, $f3
    addiu v1, v1, -0x3538
    lui v0, 0x4000
    sw v1, 0x69C(sp)
    mtc1 v0, $f0
    sw v1, 0x6AC(sp)
    lui v0, 0x40A0
    sw v1, 0x6BC(sp)
    mtc1 zero, $f2
    sw v1, 0x6CC(sp)
    sw v1, 0x6DC(sp)
    mtc1 v0, $f1
    lwc1 $f4, 0xB3C(s0)
    lui v0, 0x4108
    adda.s $f2, $f0
    addiu a0, sp, 0x670
    mtc1 v0, $f0
    addiu a1, sp, 0xA60
    msub.s $f3, $f3, $f4
    lui v0, 0x40B0
    adda.s $f2, $f0
    sw v1, 0x68C(sp)
    madd.s $f0, $f1, $f4
    sw v0, 0x688(sp)
    swc1 $f3, 0x680(sp)
    addiu a2, sp, 0x680
    jal func_00984220
    swc1 $f0, 0x684(sp)
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x67C(sp)
    jal func_001F7E20
    sw v0, 0x68C(sp)
    lwc1 $f2, 0xB34(s0)
    lui v0, 0x3E00
    mtc1 zero, $f1
    mtc1 v0, $f3
    nop
    adda.s $f1, $f2
    msub.s $f0, $f3, $f0
    jal func_001F7E20
    swc1 $f0, 0xB34(s0)
    lui v0, 0x43F0
    mtc1 v0, $f1
    nop
    div.s $f1, $f0, $f1
    lwc1 $f0, 0xB3C(s0)
    add.s $f0, $f0, $f1
    b L0098775C
    swc1 $f0, 0xB3C(s0)
    addiu a0, sp, 0x9C0
    jal func_001FA490
    addiu a1, s0, 0x4D0
    lwc1 $f12, 0xB30(s0)
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x9C0
    lui v0, 0x41F0
    mtc1 v0, $f12
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x9C0
    lui v0, 0x87
    addiu a0, sp, 0x650
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x9C0
    sw v0, 0x66C(sp)
    lui v0, 0x4140
    sw zero, 0x660(sp)
    sw v0, 0x664(sp)
    lui v0, 0x4060
    jal func_001F9C80
    sw v0, 0x668(sp)
    lui v0, 0x4150
    addiu a0, sp, 0x640
    mtc1 v0, $f12
    jal func_00987970
    addiu a1, sp, 0x650
    addiu a0, sp, 0x630
    addiu a1, sp, 0x660
    jal func_00987960
    addiu a2, sp, 0x640
    addiu a0, sp, 0x620
    addiu a1, sp, 0xA80
    jal func_00984220
    addiu a2, sp, 0x630
    lui v0, 0x4158
    lui v1, 0x87
    sw v0, 0x614(sp)
    addiu v1, v1, -0x3538
    lui v0, 0x4060
    sw v1, 0x62C(sp)
    sw v0, 0x618(sp)
    addiu a0, sp, 0x600
    sw v1, 0x63C(sp)
    addiu a1, sp, 0xA60
    sw v1, 0x64C(sp)
    addiu a2, sp, 0x610
    sw v1, 0x65C(sp)
    sw v1, 0x66C(sp)
    sw v1, 0x61C(sp)
    jal func_00984220
    sw zero, 0x610(sp)
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x60C(sp)
    jal func_001F7E20
    sw v0, 0x61C(sp)
    lwc1 $f2, 0xB30(s0)
    lwc1 $f3, -0x7A94(gp)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f0, $f3, $f0
    b L0098775C
    swc1 $f0, 0xB30(s0)
    addiu a0, sp, 0x940
    jal func_001FA490
    addiu a1, s0, 0x4D0
    lui v0, 0x9A
    daddu a0, s0, zero
    lw a1, 0x3720(v0)
    jal func_00987980
    addiu a2, sp, 0x980
    addiu a0, sp, 0x940
    jal func_001F9EC0
    addiu a1, zero, 0xE38
    lwc1 $f12, 0xB30(s0)
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x940
    addiu a0, sp, 0x5F0
    jal func_001F9D00
    addiu a1, sp, 0x980
    lui v0, 0x87
    addiu a0, sp, 0x5D0
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x5F0
    sw v0, 0x5EC(sp)
    addiu a2, sp, 0x5E0
    lui v0, 0xBFC0
    sw zero, 0x5E0(sp)
    sw v0, 0x5E4(sp)
    jal func_00987960
    sw zero, 0x5E8(sp)
    addiu a0, sp, 0x5C0
    jal func_001F9C80
    addiu a1, sp, 0x940
    lui v0, 0x4120
    addiu a0, sp, 0x5B0
    mtc1 v0, $f12
    jal func_00987970
    addiu a1, sp, 0x5C0
    addiu a0, sp, 0x5A0
    addiu a1, sp, 0x5D0
    jal func_00987960
    addiu a2, sp, 0x5B0
    addiu a0, sp, 0x590
    addiu a1, sp, 0xA80
    jal func_00984220
    addiu a2, sp, 0x5A0
    lui v0, 0x87
    addiu a0, sp, 0x580
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x980
    sw v0, 0x59C(sp)
    sw v0, 0x5AC(sp)
    sw v0, 0x5BC(sp)
    sw v0, 0x5CC(sp)
    sw v0, 0x5DC(sp)
    sw v0, 0x5EC(sp)
    jal func_001F9D00
    sw v0, 0x5FC(sp)
    lui v0, 0x87
    addiu a0, sp, 0x560
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x580
    sw v0, 0x57C(sp)
    addiu a2, sp, 0x570
    lui v0, 0xBF80
    sw zero, 0x570(sp)
    sw v0, 0x574(sp)
    jal func_00987960
    sw zero, 0x578(sp)
    addiu a0, sp, 0x550
    addiu a1, sp, 0xA60
    jal func_00984220
    addiu a2, sp, 0x560
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x55C(sp)
    sw v0, 0x56C(sp)
    sw v0, 0x57C(sp)
    jal func_001F7E20
    sw v0, 0x58C(sp)
    lwc1 $f2, 0xB30(s0)
    lwc1 $f3, -0x79E4(gp)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    msub.s $f0, $f3, $f0
    b L0098775C
    swc1 $f0, 0xB30(s0)
    addiu a0, sp, 0x540
    addiu a1, s0, 0xCA0
    jal func_00985B10
    addiu a2, s0, 0x9E0
    addiu a0, sp, 0x530
    addiu a1, sp, 0xA50
    jal func_00984220
    addiu a2, sp, 0x540
    lui v0, 0x87
    addiu a0, sp, 0x930
    addiu v0, v0, -0x3538
    addiu a1, sp, 0xA50
    sw v0, 0x53C(sp)
    sw v0, 0x54C(sp)
    jal func_001F9760
    sw v0, 0x93C(sp)
    addiu a0, sp, 0x520
    addiu a1, sp, 0xA50
    jal func_001F93C0
    sw zero, 0x934(sp)
    addiu a0, sp, 0x510
    addiu a1, sp, 0xA50
    jal func_00984220
    addiu a2, sp, 0x520
    lui v0, 0x87
    addiu a0, sp, 0x930
    addiu v0, v0, -0x3538
    sw v0, 0x51C(sp)
    jal func_001F93A0
    sw v0, 0x52C(sp)
    lui v0, 0x4180
    lui v1, 0x4170
    mtc1 v0, $f1
    addiu a0, sp, 0xA50
    sub.s $f1, $f0, $f1
    lui v0, 0x40A0
    mtc1 v1, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    jal func_001F94D0
    add.s $f12, $f0, $f1
    lwc1 $f2, 0xCA4(s0)
    lui v0, 0x3FC0
    mtc1 v0, $f1
    addiu a0, sp, 0x4F0
    lui v0, 0x87
    addiu a1, sp, 0xA80
    add.s $f2, $f1, $f2
    addiu v0, v0, -0x3538
    addiu a2, sp, 0x500
    lwc1 $f4, 0xCA8(s0)
    lwc1 $f1, 0xCA0(s0)
    lwc1 $f3, 0xA58(sp)
    lwc1 $f0, 0xA50(sp)
    sw v0, 0x50C(sp)
    swc1 $f2, 0x504(sp)
    add.s $f3, $f4, $f3
    add.s $f0, $f1, $f0
    swc1 $f3, 0x508(sp)
    jal func_00984220
    swc1 $f0, 0x500(sp)
    lui v0, 0x87
    addiu a0, sp, 0x930
    addiu v0, v0, -0x3538
    sw v0, 0x4FC(sp)
    jal func_001F93A0
    sw v0, 0x50C(sp)
    lui v0, 0x41C0
    lui a3, 0x40C0
    mtc1 v0, $f1
    lui v1, 0x3F80
    sub.s $f1, $f1, $f0
    lui v0, 0x87
    addiu v0, v0, -0x3538
    addiu a0, sp, 0x4D0
    sw v0, 0x4EC(sp)
    addiu a1, s0, 0x9E0
    addiu a2, sp, 0x4E0
    sw zero, 0x4E0(sp)
    mtc1 a3, $f0
    sw zero, 0x4E8(sp)
    div.s $f1, $f1, $f0
    mtc1 v1, $f0
    nop
    sub.s $f0, $f1, $f0
    jal func_00987960
    swc1 $f0, 0x4E4(sp)
    addiu a0, sp, 0x4C0
    addiu a1, sp, 0xA60
    jal func_00984220
    addiu a2, sp, 0x4D0
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x4CC(sp)
    sw v0, 0x4DC(sp)
    sw v0, 0x4EC(sp)
    b L0098775C
    sw v0, 0x93C(sp)
    lui v0, 0x9A
    daddu a0, s0, zero
    lw a1, 0x3720(v0)
    jal func_00987980
    addiu a2, sp, 0xA90
    addiu a0, sp, 0x4B0
    addiu a1, s0, 0xCA0
    jal func_00985B10
    addiu a2, s0, 0x9E0
    addiu a0, sp, 0x4A0
    addiu a1, sp, 0xA50
    jal func_00984220
    addiu a2, sp, 0x4B0
    lui v0, 0x87
    addiu a0, sp, 0x490
    addiu v0, v0, -0x3538
    addiu a1, sp, 0xA50
    sw v0, 0x4AC(sp)
    sw v0, 0x4BC(sp)
    jal func_001F93C0
    sw zero, 0xA54(sp)
    addiu a0, sp, 0x480
    addiu a1, sp, 0xA50
    jal func_00984220
    addiu a2, sp, 0x490
    lui v0, 0x87
    addiu a0, sp, 0x470
    addiu v0, v0, -0x3538
    addiu a1, sp, 0xA90
    sw v0, 0x48C(sp)
    jal func_001F9D00
    sw v0, 0x49C(sp)
    addiu a0, sp, 0x460
    addiu a1, sp, 0x470
    jal func_00985B10
    addiu a2, s0, 0xCA0
    addiu a0, sp, 0x450
    addiu a1, sp, 0xA40
    jal func_00984220
    addiu a2, sp, 0x460
    lui v0, 0x87
    addiu a0, sp, 0xA40
    addiu v0, v0, -0x3538
    lwc1 $f12, -0x7A44(gp)
    sw v0, 0x45C(sp)
    sw v0, 0x46C(sp)
    jal func_001F94D0
    sw v0, 0x47C(sp)
    lui v0, 0x40C0
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0xA50
    lwc1 $f2, 0xCA4(s0)
    lui v0, 0x3FC0
    mtc1 v0, $f1
    addiu a0, sp, 0x430
    lui v0, 0x87
    addiu a1, sp, 0xA80
    add.s $f2, $f1, $f2
    addiu v0, v0, -0x3538
    addiu a2, sp, 0x440
    lwc1 $f4, 0xCA8(s0)
    lwc1 $f1, 0xCA0(s0)
    lwc1 $f3, 0xA58(sp)
    lwc1 $f0, 0xA50(sp)
    sw v0, 0x44C(sp)
    swc1 $f2, 0x444(sp)
    add.s $f3, $f4, $f3
    add.s $f0, $f1, $f0
    swc1 $f3, 0x448(sp)
    jal func_00984220
    swc1 $f0, 0x440(sp)
    lui v0, 0x87
    addiu a0, sp, 0x420
    addiu v0, v0, -0x3538
    addiu a1, s0, 0xCA0
    sw v0, 0x43C(sp)
    addiu a2, sp, 0xA40
    jal func_00987960
    sw v0, 0x44C(sp)
    addiu a0, sp, 0x410
    addiu a1, sp, 0xA60
    jal func_00984220
    addiu a2, sp, 0x420
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x41C(sp)
    b L0098775C
    sw v0, 0x42C(sp)
    addiu a0, sp, 0x400
    addiu a1, s0, 0xCA0
    jal func_00985B10
    addiu a2, s0, 0x9E0
    addiu a0, sp, 0x3F0
    addiu a1, sp, 0xA50
    jal func_00984220
    addiu a2, sp, 0x400
    lui v0, 0x87
    addiu a0, sp, 0x920
    addiu v0, v0, -0x3538
    addiu a1, sp, 0xA50
    sw v0, 0x3FC(sp)
    sw v0, 0x40C(sp)
    jal func_001F9760
    sw v0, 0x92C(sp)
    addiu a0, sp, 0x3E0
    addiu a1, sp, 0xA50
    jal func_001F93C0
    sw zero, 0x924(sp)
    addiu a0, sp, 0x3D0
    addiu a1, sp, 0xA50
    jal func_00984220
    addiu a2, sp, 0x3E0
    lui v0, 0x87
    addiu a0, sp, 0x920
    addiu v0, v0, -0x3538
    sw v0, 0x3DC(sp)
    jal func_001F93A0
    sw v0, 0x3EC(sp)
    lui v0, 0x4180
    lui v1, 0x4120
    mtc1 v0, $f1
    addiu a0, sp, 0xA50
    sub.s $f1, $f0, $f1
    lui v0, 0x4080
    mtc1 v1, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    jal func_001F94D0
    add.s $f12, $f0, $f1
    lwc1 $f2, 0xCA4(s0)
    lui v0, 0x3F00
    mtc1 v0, $f1
    addiu a0, sp, 0x3B0
    lui v0, 0x87
    addiu a1, sp, 0xA80
    add.s $f2, $f1, $f2
    addiu v0, v0, -0x3538
    addiu a2, sp, 0x3C0
    lwc1 $f4, 0xCA8(s0)
    lwc1 $f1, 0xCA0(s0)
    lwc1 $f3, 0xA58(sp)
    lwc1 $f0, 0xA50(sp)
    sw v0, 0x3CC(sp)
    swc1 $f2, 0x3C4(sp)
    add.s $f3, $f4, $f3
    add.s $f0, $f1, $f0
    swc1 $f3, 0x3C8(sp)
    jal func_00984220
    swc1 $f0, 0x3C0(sp)
    lui v0, 0x87
    addiu a0, sp, 0x920
    addiu v0, v0, -0x3538
    sw v0, 0x3BC(sp)
    jal func_001F93A0
    sw v0, 0x3CC(sp)
    lui v0, 0x41C0
    lui a3, 0x4080
    mtc1 v0, $f1
    lui v1, 0x4040
    sub.s $f1, $f1, $f0
    lui v0, 0x87
    addiu v0, v0, -0x3538
    addiu a0, sp, 0x390
    sw v0, 0x3AC(sp)
    addiu a1, s0, 0x9E0
    addiu a2, sp, 0x3A0
    sw zero, 0x3A0(sp)
    mtc1 a3, $f0
    sw zero, 0x3A8(sp)
    div.s $f1, $f1, $f0
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    jal func_00987960
    swc1 $f0, 0x3A4(sp)
    addiu a0, sp, 0x380
    addiu a1, sp, 0xA60
    jal func_00984220
    addiu a2, sp, 0x390
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x38C(sp)
    sw v0, 0x39C(sp)
    sw v0, 0x3AC(sp)
    b L0098775C
    sw v0, 0x92C(sp)
    addiu a0, sp, 0x8A0
    jal func_001FA490
    addiu a1, s0, 0x4D0
    lui v0, 0x9A
    daddu a0, s0, zero
    lw a1, 0x3720(v0)
    jal func_00987980
    addiu a2, sp, 0x8E0
    lwc1 $f12, 0xB34(s0)
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x8A0
    addiu a0, sp, 0x370
    jal func_001F9D00
    addiu a1, sp, 0x8E0
    lui v0, 0x87
    addiu a0, sp, 0x350
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x370
    sw v0, 0x36C(sp)
    addiu a2, sp, 0x360
    lui v0, 0x4120
    sw zero, 0x360(sp)
    sw v0, 0x364(sp)
    jal func_00987960
    sw zero, 0x368(sp)
    addiu a0, sp, 0x340
    jal func_001F9C80
    addiu a1, sp, 0x8A0
    lui v0, 0x4170
    addiu a0, sp, 0x330
    mtc1 v0, $f12
    jal func_00987970
    addiu a1, sp, 0x340
    addiu a0, sp, 0x320
    addiu a1, sp, 0x350
    jal func_00987960
    addiu a2, sp, 0x330
    addiu a0, sp, 0x310
    addiu a1, sp, 0xA80
    jal func_00984220
    addiu a2, sp, 0x320
    lui v0, 0x87
    addiu a0, sp, 0x300
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x8E0
    sw v0, 0x31C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    jal func_001F9D00
    sw v0, 0x37C(sp)
    addiu a0, sp, 0x2F0
    addiu a1, sp, 0xA60
    jal func_00984220
    addiu a2, sp, 0x300
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x2FC(sp)
    sw v0, 0x30C(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    lwc1 $f2, 0xB34(s0)
    lui v0, 0x4170
    mtc1 zero, $f1
    mtc1 v0, $f3
    nop
    adda.s $f1, $f2
    madd.s $f0, $f3, $f0
    b L0098775C
    swc1 $f0, 0xB34(s0)
    lw v1, 0xA54(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L00987340
    addiu a0, sp, 0x7A0
    addiu a0, sp, 0x820
    jal func_001FA490
    addiu a1, s0, 0x4D0
    lw v1, 0xA50(s0)
    addiu v0, zero, 0x2
    beql v1, v0, L00987240
    lui v0, 0x9A
    addiu v0, zero, 0x1
    beql v1, v0, L0098716C
    lui v0, 0x9A
    b L00987314
    addiu a0, sp, 0x200
L0098716C:
    daddu a0, s0, zero
    lw a1, 0x37A8(v0)
    jal func_00987980
    addiu a2, sp, 0x860
    lwc1 $f12, 0xB34(s0)
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x820
    addiu a0, sp, 0x2E0
    jal func_001F9D00
    addiu a1, sp, 0x860
    lui v0, 0x87
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x2E0
    sw v0, 0x2DC(sp)
    addiu a2, sp, 0x2D0
    lui v0, 0x4170
    sw zero, 0x2D0(sp)
    sw v0, 0x2D4(sp)
    jal func_00987960
    sw zero, 0x2D8(sp)
    addiu a0, sp, 0x2B0
    jal func_001F9C80
    addiu a1, sp, 0x820
    lui v0, 0x4170
    addiu a0, sp, 0x2A0
    mtc1 v0, $f12
    jal func_00987970
    addiu a1, sp, 0x2B0
    addiu a0, sp, 0x290
    addiu a1, sp, 0x2C0
    jal func_00987960
    addiu a2, sp, 0x2A0
    addiu a0, sp, 0x280
    addiu a1, sp, 0xA80
    jal func_00984220
    addiu a2, sp, 0x290
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x28C(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
    sw v0, 0x2DC(sp)
    b L00987310
    sw v0, 0x2EC(sp)
L00987240:
    daddu a0, s0, zero
    lw a1, 0x37C0(v0)
    jal func_00987980
    addiu a2, sp, 0x860
    lwc1 $f12, 0xB34(s0)
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x820
    addiu a0, sp, 0x270
    jal func_001F9D00
    addiu a1, sp, 0x860
    lui v0, 0x87
    addiu a0, sp, 0x250
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x270
    sw v0, 0x26C(sp)
    addiu a2, sp, 0x260
    lui v0, 0x40A0
    sw zero, 0x260(sp)
    sw v0, 0x264(sp)
    jal func_00987960
    sw zero, 0x268(sp)
    addiu a0, sp, 0x240
    jal func_001F9C80
    addiu a1, sp, 0x820
    lui v0, 0xC170
    addiu a0, sp, 0x230
    mtc1 v0, $f12
    jal func_00987970
    addiu a1, sp, 0x240
    addiu a0, sp, 0x220
    addiu a1, sp, 0x250
    jal func_00987960
    addiu a2, sp, 0x230
    addiu a0, sp, 0x210
    addiu a1, sp, 0xA80
    jal func_00984220
    addiu a2, sp, 0x220
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x21C(sp)
    sw v0, 0x22C(sp)
    sw v0, 0x23C(sp)
    sw v0, 0x24C(sp)
    sw v0, 0x25C(sp)
    sw v0, 0x26C(sp)
    sw v0, 0x27C(sp)
L00987310:
    addiu a0, sp, 0x200
L00987314:
    jal func_001F9D00
    addiu a1, sp, 0x860
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0xA60
    jal func_00984220
    addiu a2, sp, 0x200
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x1FC(sp)
    b L0098744C
    sw v0, 0x20C(sp)
L00987340:
    jal func_001FA490
    addiu a1, s0, 0x4D0
    lui v0, 0x9A
    daddu a0, s0, zero
    lw a1, 0x3720(v0)
    jal func_00987980
    addiu a2, sp, 0x7E0
    lwc1 $f12, 0xB34(s0)
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x7A0
    addiu a0, sp, 0x1E0
    jal func_001F9D00
    addiu a1, sp, 0x7E0
    lui v0, 0x87
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x1E0
    sw v0, 0x1DC(sp)
    addiu a2, sp, 0x1D0
    lui v0, 0x40A0
    sw zero, 0x1D0(sp)
    sw v0, 0x1D4(sp)
    jal func_00987960
    sw zero, 0x1D8(sp)
    addiu a0, sp, 0x1B0
    jal func_001F9C80
    addiu a1, sp, 0x7A0
    lui v0, 0x4120
    addiu a0, sp, 0x1A0
    mtc1 v0, $f12
    jal func_00987970
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x190
    addiu a1, sp, 0x1C0
    jal func_00987960
    addiu a2, sp, 0x1A0
    addiu a0, sp, 0x180
    addiu a1, sp, 0xA80
    jal func_00984220
    addiu a2, sp, 0x190
    lui v0, 0x87
    addiu a0, sp, 0x170
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x7E0
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    jal func_001F9D00
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x160
    addiu a1, sp, 0xA60
    jal func_00984220
    addiu a2, sp, 0x170
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x16C(sp)
    b L0098775C
    sw v0, 0x17C(sp)
L0098744C:
    lw t9, 0x1C(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    lwc1 $f2, 0xB34(s0)
    lui v0, 0x41A0
    mtc1 zero, $f1
    mtc1 v0, $f3
    nop
    adda.s $f1, $f2
    madd.s $f0, $f3, $f0
    b L0098775C
    swc1 $f0, 0xB34(s0)
    sw a0, 0x79C(sp)
    sw zero, 0x790(sp)
    sw zero, 0x794(sp)
    jal func_001F7E20
    sw zero, 0x798(sp)
    lwc1 $f2, 0xB48(s0)
    lui v0, 0x43B9
    mtc1 v0, $f1
    nop
    add.s $f20, $f2, $f0
    c.le.s $f20, $f1
    bc1t L009875B8
    swc1 $f20, 0xB48(s0)
    lui v0, 0x43F5
    mtc1 v0, $f0
    nop
    c.lt.s $f20, $f0
    bc1fl L009875BC
    lwc1 $f1, 0xB48(s0)
    jal func_00680488
    nop
    addiu a0, zero, 0xA
    lui v1, 0x40A0
    div v0, a0
    mtc1 v1, $f1
    lui v0, 0x4120
    mtc1 v0, $f0
    mfhi v0
    mtc1 v0, $f2
    nop
    cvt.s.w $f2, $f2
    sub.s $f1, $f2, $f1
    div.s $f0, $f1, $f0
    nop
    nop
    jal func_00680488
    swc1 $f0, 0x790(sp)
    addiu a0, zero, 0xA
    lui v1, 0x40A0
    div v0, a0
    mtc1 v1, $f1
    lui v0, 0x4120
    mtc1 v0, $f0
    mfhi v0
    mtc1 v0, $f2
    nop
    cvt.s.w $f2, $f2
    sub.s $f1, $f2, $f1
    div.s $f0, $f1, $f0
    nop
    nop
    jal func_00680488
    swc1 $f0, 0x794(sp)
    addiu a0, zero, 0xA
    lui v1, 0x40A0
    div v0, a0
    mtc1 v1, $f3
    lui v1, 0x43F5
    mtc1 v1, $f0
    nop
    sub.s $f1, $f0, $f20
    lui v0, 0x4120
    addiu a0, sp, 0x790
    mtc1 v0, $f2
    lui v0, 0x42F0
    mtc1 v0, $f0
    nop
    div.s $f12, $f1, $f0
    mfhi v0
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    sub.s $f0, $f0, $f3
    div.s $f0, $f0, $f2
    nop
    nop
    jal func_001F94D0
    swc1 $f0, 0x798(sp)
L009875B8:
    lwc1 $f1, 0xB48(s0)
L009875BC:
    lui v0, 0x43B9
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00987604
    addiu a0, sp, 0x710
    lw v0, 0x10C8(s0)
    bnez v0, L00987600
    nop
    lui v0, 0xA
    daddu a0, s0, zero
    ori a1, v0, 0x1FAE
    daddu a2, zero, zero
    jal func_0098D780
    addiu a3, zero, -0x1
    addiu v0, zero, 0x1
    sw v0, 0x10C8(s0)
L00987600:
    addiu a0, sp, 0x710
L00987604:
    jal func_001FA490
    addiu a1, s0, 0x4D0
    lui v0, 0x9A
    daddu a0, s0, zero
    lw a1, 0x3720(v0)
    jal func_00987980
    addiu a2, sp, 0x750
    lwc1 $f12, 0xB34(s0)
    jal func_00278F40
    daddu a0, s0, zero
    lwc1 $f1, -0x79E8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x710
    addiu a0, sp, 0x150
    jal func_001F9D00
    addiu a1, sp, 0x750
    lui v0, 0x87
    addiu a0, sp, 0x130
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x150
    sw v0, 0x14C(sp)
    addiu a2, sp, 0x140
    lui v0, 0x40A0
    sw zero, 0x140(sp)
    sw v0, 0x144(sp)
    jal func_00987960
    sw zero, 0x148(sp)
    addiu a0, sp, 0x120
    jal func_001F9C80
    addiu a1, sp, 0x710
    lui v0, 0x4120
    addiu a0, sp, 0x110
    mtc1 v0, $f12
    jal func_00987970
    addiu a1, sp, 0x120
    addiu a0, sp, 0x100
    addiu a1, sp, 0x130
    jal func_00987960
    addiu a2, sp, 0x110
    addiu a0, sp, 0xF0
    addiu a1, sp, 0xA80
    jal func_00984220
    addiu a2, sp, 0x100
    lui v0, 0x87
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x750
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    jal func_001F9D00
    sw v0, 0x15C(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xA60
    jal func_00984220
    addiu a2, sp, 0xE0
    lui v0, 0x87
    addiu a0, sp, 0xA80
    addiu v0, v0, -0x3538
    addiu a1, sp, 0x790
    sw v0, 0xDC(sp)
    jal func_001F92E0
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xA60
    jal func_001F92E0
    addiu a1, sp, 0x790
    lw t9, 0x1C(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    lwc1 $f2, 0xB34(s0)
    lui v1, 0x4170
    mtc1 zero, $f1
    lui v0, 0x87
    mtc1 v1, $f3
    addiu v0, v0, -0x3538
    adda.s $f1, $f2
    madd.s $f0, $f3, $f0
    swc1 $f0, 0xB34(s0)
    sw v0, 0x79C(sp)
L0098775C:
    lw v1, 0xAE8(s0)
L00987760:
    lw v0, 0xAEC(s0)
    beql v1, v0, L00987784
    lw v0, 0xB4C(s0)
    addiu v0, zero, 0x1
    sw v0, 0xB4C(s0)
    sw zero, 0xB44(s0)
    lw v0, 0xAE8(s0)
    sw v0, 0xAEC(s0)
    lw v0, 0xB4C(s0)
L00987784:
    beql v0, zero, L009878E0
    addiu a0, sp, 0x40
    lwc1 $f1, 0xB40(s0)
    lwc1 $f0, 0xB44(s0)
    c.lt.s $f0, $f1
    bc1fl L009878A0
    sw zero, 0xB4C(s0)
    nop
    nop
    div.s $f1, $f0, $f1
    lui v0, 0x4000
    addiu a0, sp, 0x700
    addiu a1, sp, 0xA80
    addiu a2, s0, 0xB00
    mtc1 v0, $f0
    nop
    div.s $f20, $f1, $f0
    nop
    nop
    jal func_00985B10
    nop
    addiu a0, sp, 0x700
    jal func_001F94D0
    mov.s $f12, $f20
    addiu a0, sp, 0xC0
    addiu a1, s0, 0xB00
    jal func_00987960
    addiu a2, sp, 0x700
    addiu a0, sp, 0xB0
    addiu a1, s0, 0xB00
    jal func_00984220
    addiu a2, sp, 0xC0
    lui v0, 0x87
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x3538
    addiu a1, sp, 0xA60
    sw v0, 0xBC(sp)
    addiu a2, s0, 0xAF0
    jal func_00985B10
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0x700
    jal func_00984220
    addiu a2, sp, 0xA0
    lui v0, 0x87
    addiu a0, sp, 0x700
    addiu v0, v0, -0x3538
    mov.s $f12, $f20
    sw v0, 0x9C(sp)
    jal func_001F94D0
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x80
    addiu a1, s0, 0xAF0
    jal func_00987960
    addiu a2, sp, 0x700
    addiu a0, sp, 0x70
    addiu a1, s0, 0xAF0
    jal func_00984220
    addiu a2, sp, 0x80
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x7C(sp)
    jal func_001F7E20
    sw v0, 0x8C(sp)
    lwc1 $f1, 0xB44(s0)
    lui v0, 0x87
    addiu v0, v0, -0x3538
    add.s $f0, $f1, $f0
    swc1 $f0, 0xB44(s0)
    b L00987914
    sw v0, 0x70C(sp)
L009878A0:
    addiu a0, sp, 0x60
    addiu a1, s0, 0xB00
    addiu a2, sp, 0xA80
    jal func_00984220
    sw zero, 0xB44(s0)
    lui v0, 0x87
    addiu a0, sp, 0x50
    addiu v0, v0, -0x3538
    addiu a1, s0, 0xAF0
    sw v0, 0x6C(sp)
    jal func_00984220
    addiu a2, sp, 0xA60
    lui v0, 0x87
    addiu v0, v0, -0x3538
    b L00987914
    sw v0, 0x5C(sp)
L009878E0:
    addiu a1, s0, 0xB00
    jal func_00984220
    addiu a2, sp, 0xA80
    lui v0, 0x87
    addiu a0, sp, 0x30
    addiu v0, v0, -0x3538
    addiu a1, s0, 0xAF0
    sw v0, 0x4C(sp)
    jal func_00984220
    addiu a2, sp, 0xA60
    lui v0, 0x87
    addiu v0, v0, -0x3538
    sw v0, 0x3C(sp)
L00987914:
    lw a0, 0xAE0(s0)
    lui v0, 0xBF80
    mtc1 v0, $f12
    addiu a1, s0, 0xB00
    addiu a3, s0, 0xAF0
    jal func_00298B00
    addiu a2, sp, 0xA70
    lui v1, 0x87
    addiu v1, v1, -0x3538
    sw v1, 0xA4C(sp)
    sw v1, 0xA5C(sp)
    sw v1, 0xA6C(sp)
    sw v1, 0xA7C(sp)
    sw v1, 0xA8C(sp)
    ld ra, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xAD0
}
#pragma schedule on

