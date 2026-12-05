/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001EC4E0(void);
extern "C" void func_001ECA70(void);
extern "C" void func_001ED810(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_00364F90(void);
extern "C" void func_0036B960(void);
extern "C" void func_0037A510(void);
extern "C" void func_0037A5A0(void);
extern "C" void func_0037A7B0(void);
extern "C" void func_0037A990(void);
extern "C" void func_0037AD40(void);
extern "C" void func_0037AD50(void);
extern "C" void func_0037AD60(void);
extern "C" void func_0037ADE0(void);
extern "C" void func_0037AE30(void);
extern "C" void func_0037B030(void);
extern "C" void func_0037B160(void);
extern "C" void func_0037B6E0(void);
extern "C" void func_0038A810(void);
extern "C" void func_0042D1F0(void);
extern "C" void func_0042D560(void);
#pragma schedule off
extern "C" asm void func_003794F0(void) {
    addiu sp, sp, -0x480
    daddu a1, zero, zero
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    lw v1, -0x4B9C(gp)
    addiu v1, v1, 0x1
    sw v1, -0x4B9C(gp)
    lw v1, 0x64(a0)
    bnez v1, L0037A308
    mov.s $f20, $f12
    lw v0, 0x50(s0)
    lw v1, 0x58(s0)
    sltiu at, v0, 0x8
    beqz at, L0037A2E8
    or s1, a1, v1
    lui v1, 0x7F
    sll v0, v0, 2
    addiu v1, v1, -0x3330
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    jal func_0037B030
    nop
    beql s1, zero, L0037975C
    daddu a0, s0, zero
    lhu v0, -0x4C40(gp)
    bnez v0, L00379758
    nop
    jal func_0037AD40
    daddu a0, s0, zero
    daddu s2, v0, zero
    jal func_0037AD50
    daddu a0, s0, zero
    beqz s2, L0037A2E8
    daddu s1, v0, zero
    beql s1, zero, L0037A2EC
    mov.s $f12, $f20
    lui v0, 0x85
    sw zero, 0x460(sp)
    addiu v0, v0, -0x10C8
    daddu a0, s2, zero
    sw v0, 0x46C(sp)
    addiu v0, s0, 0x80
    sw v0, 0x470(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x104(t9)
    jalr ra, t9
    addiu a1, sp, 0x460
    lui v0, 0x85
    sw zero, 0x440(sp)
    addiu v0, v0, -0xF98
    daddu a0, s2, zero
    sw v0, 0x44C(sp)
    addiu v0, s0, 0x90
    sw v0, 0x450(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x110(t9)
    jalr ra, t9
    addiu a1, sp, 0x440
    lui v0, 0x85
    sw zero, 0x420(sp)
    addiu v0, v0, 0x5150
    sw zero, 0x430(sp)
    sw v0, 0x42C(sp)
    daddu a0, s2, zero
    lw t9, 0x1C(s2)
    lw t9, 0x1C8(t9)
    jalr ra, t9
    addiu a1, sp, 0x420
    addiu v0, zero, 0x1
    lui v1, 0x85
    sw v0, 0x50(s0)
    addiu v1, v1, -0x59B0
    lui v0, 0x85
    sw zero, 0x54(s0)
    sw zero, 0x58(s0)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x410
    addiu a1, s0, 0x80
    sw v1, 0x40C(sp)
    sw v0, 0x41C(sp)
    jal func_001F9760
    sw zero, 0x400(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0x400
    lui v0, 0x85
    sw zero, 0x3E0(sp)
    addiu v0, v0, -0x59E0
    daddu a0, s1, zero
    sw v0, 0x3EC(sp)
    lwc1 $f0, 0x90(s0)
    swc1 $f0, 0x3F0(sp)
    lwc1 $f0, 0x94(s0)
    swc1 $f0, 0x3F4(sp)
    lwc1 $f0, 0x98(s0)
    swc1 $f0, 0x3F8(sp)
    lwc1 $f0, 0x9C(s0)
    swc1 $f0, 0x3FC(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0x3E0
    jal func_0038A810
    nop
    beql v0, zero, L003796D0
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu a1, zero, 0x1
    jal func_001ECA70
    addiu a2, zero, 0x6
    b L00379720
    lui v1, 0x4228
L003796D0:
    sw zero, 0x3C0(sp)
    addiu v0, v0, 0x1CC8
    daddu a0, s2, zero
    sw v0, 0x3CC(sp)
    lui v0, 0x7F
    lw v0, -0x3340(v0)
    sw v0, 0x3D0(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x260(t9)
    jalr ra, t9
    addiu a1, sp, 0x3C0
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0x260(t9)
    jalr ra, t9
    addiu a1, sp, 0x3C0
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v0, 0x3CC(sp)
    lui v1, 0x4228
L00379720:
    addiu v0, zero, 0x1
    sw v1, 0x6C(s0)
    sw v0, 0x74(s0)
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x59D0
    addiu v0, v0, -0x5D40
    sw v1, 0x3EC(sp)
    sw v0, 0x41C(sp)
    sw v1, 0x40C(sp)
    sw v1, 0x42C(sp)
    sw v1, 0x44C(sp)
    b L0037A2E8
    sw v1, 0x46C(sp)
L00379758:
    daddu a0, s0, zero
L0037975C:
    jal func_0037A5A0
    nop
    b L0037A2E8
    nop
    lwc1 $f0, 0x6C(s0)
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L003797A0
    lw v0, -0x5288(gp)
    sub.s $f0, $f0, $f20
    c.le.s $f0, $f1
    bc1f L0037979C
    swc1 $f0, 0x6C(s0)
    lui v0, 0x42C0
    sw v0, 0x70(s0)
L0037979C:
    lw v0, -0x5288(gp)
L003797A0:
    addiu v1, zero, 0x1
    sb v1, 0x6C(v0)
    lw v0, 0x54(s0)
    beqz v0, L0037A2E8
    nop
    jal func_0037B160
    daddu a0, s0, zero
    beqz v0, L0037A2E8
    nop
    lw a0, -0x5028(gp)
    jal func_001ED810
    daddu a1, zero, zero
    jal func_0037AD50
    daddu a0, s0, zero
    daddu s2, v0, zero
    beqz s2, L0037A2E8
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ECA70
    addiu a2, zero, 0x6
    jal func_0037AD40
    daddu a0, s0, zero
    lui a0, 0x85
    addiu v1, s0, 0x80
    addiu a0, a0, -0x10C8
    sw zero, 0x3A0(sp)
    sw a0, 0x3AC(sp)
    daddu s1, v0, zero
    sw v1, 0x3B0(sp)
    daddu a0, s1, zero
    lw t9, 0x1C(v0)
    lw t9, 0x104(t9)
    jalr ra, t9
    addiu a1, sp, 0x3A0
    lui v0, 0x85
    sw zero, 0x380(sp)
    addiu v0, v0, -0xF98
    daddu a0, s1, zero
    sw v0, 0x38C(sp)
    addiu v0, s0, 0x90
    sw v0, 0x390(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x110(t9)
    jalr ra, t9
    addiu a1, sp, 0x380
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x5140
    addiu v0, v0, -0x5D40
    sw v1, 0x36C(sp)
    addiu a0, sp, 0x370
    sw v0, 0x37C(sp)
    addiu s1, sp, 0x360
    jal func_001F94C0
    sw zero, 0x360(sp)
    addiu a1, s1, 0x10
    addiu a0, sp, 0x60
    jal func_000DB420
    addiu a2, s0, 0x80
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x1CC(t9)
    jalr ra, t9
    daddu a1, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x59B0
    addiu a1, s0, 0x80
    sw v0, 0x34C(sp)
    lui v0, 0x85
    sw zero, 0x340(sp)
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x35C(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0x340
    lui v0, 0x85
    sw zero, 0x320(sp)
    addiu v0, v0, -0x59E0
    daddu a0, s2, zero
    sw v0, 0x32C(sp)
    lwc1 $f0, 0x90(s0)
    swc1 $f0, 0x330(sp)
    lwc1 $f0, 0x94(s0)
    swc1 $f0, 0x334(sp)
    lwc1 $f0, 0x98(s0)
    swc1 $f0, 0x338(sp)
    lwc1 $f0, 0x9C(s0)
    swc1 $f0, 0x33C(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0x320
    lui v0, 0x85
    sw zero, 0x300(sp)
    addiu v0, v0, 0x5130
    sw zero, 0x310(sp)
    sw v0, 0x30C(sp)
    daddu a0, s2, zero
    sw zero, 0x314(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x220(t9)
    jalr ra, t9
    addiu a1, sp, 0x300
    lwc1 $f0, -0x7DFC(gp)
    daddu a0, s0, zero
    jal func_0037ADE0
    swc1 $f0, 0xA4(s0)
    addiu v0, zero, 0x2
    lui v1, 0x85
    sw v0, 0x50(s0)
    addiu v1, v1, -0x59D0
    lui v0, 0x85
    sw v1, 0x30C(sp)
    addiu v0, v0, -0x5D40
    sw v1, 0x32C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x37C(sp)
    sw v1, 0x34C(sp)
    sw v1, 0x36C(sp)
    sw v1, 0x38C(sp)
    b L0037A2E8
    sw v1, 0x3AC(sp)
    jal func_0037AD50
    nop
    lwc1 $f0, 0xA4(s0)
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1t L003799EC
    daddu s1, v0, zero
    sub.s $f0, $f0, $f20
    c.le.s $f0, $f1
    bc1f L003799EC
    swc1 $f0, 0xA4(s0)
    lui v0, 0x3
    daddu a0, s0, zero
    jal func_0037AD60
    ori a1, v0, 0x5A9
    sw zero, 0xA4(s0)
L003799EC:
    beqz s1, L0037A2E8
    nop
    lui v0, 0x85
    sw zero, 0x2E0(sp)
    addiu v0, v0, 0x5120
    daddu a0, s1, zero
    sw v0, 0x2EC(sp)
    addiu v0, sp, 0x47F
    sw v0, 0x2F0(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x224(t9)
    jalr ra, t9
    addiu a1, sp, 0x2E0
    lw v0, 0x2F0(sp)
    lbu v0, 0x0(v0)
    beqz v0, L00379AA8
    nop
    jal func_0038A810
    sw zero, 0xA4(s0)
    beql v0, zero, L00379A68
    lui v0, 0x85
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ECA70
    addiu a2, zero, 0x6
    addiu v0, zero, 0x4
    sw v0, 0x50(s0)
    sw zero, 0x58(s0)
    lw v0, -0x5288(gp)
    b L00379AA8
    sb zero, 0x6C(v0)
L00379A68:
    sw zero, 0x2C0(sp)
    addiu v0, v0, 0x5130
    sw zero, 0x2D4(sp)
    sw v0, 0x2CC(sp)
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    sw v0, 0x2D0(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x220(t9)
    jalr ra, t9
    addiu a1, sp, 0x2C0
    addiu v1, zero, 0x3
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v1, 0x50(s0)
    sw v0, 0x2CC(sp)
L00379AA8:
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    b L0037A2E8
    sw v0, 0x2EC(sp)
    jal func_0037AD50
    nop
    daddu s2, v0, zero
    jal func_0037AD40
    daddu a0, s0, zero
    beqz s2, L0037A2E8
    daddu s1, v0, zero
    lui v0, 0x85
    sw zero, 0x2A0(sp)
    addiu v0, v0, 0x5120
    daddu a0, s2, zero
    sw v0, 0x2AC(sp)
    addiu v0, sp, 0x47E
    sw v0, 0x2B0(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x224(t9)
    jalr ra, t9
    addiu a1, sp, 0x2A0
    lw v0, 0x2B0(sp)
    lbu v0, 0x0(v0)
    beqz v0, L00379B7C
    nop
    jal func_0038A810
    nop
    beqz v0, L00379B7C
    nop
    lui v0, 0x85
    sw zero, 0x280(sp)
    addiu v0, v0, 0x1CC8
    sw zero, 0x290(sp)
    sw v0, 0x28C(sp)
    daddu a0, s1, zero
    lw t9, 0x1C(s1)
    lw t9, 0x260(t9)
    jalr ra, t9
    addiu a1, sp, 0x280
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0x260(t9)
    jalr ra, t9
    addiu a1, sp, 0x280
    addiu v1, zero, 0x4
    lui v0, 0x85
    sw v1, 0x50(s0)
    addiu v0, v0, -0x59D0
    sw zero, 0x58(s0)
    lw v1, -0x5288(gp)
    sb zero, 0x6C(v1)
    sw v0, 0x28C(sp)
L00379B7C:
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    b L0037A2E8
    sw v0, 0x2AC(sp)
    jal func_001EC4E0
    nop
    mov.s $f12, $f0
    jal func_0037AE30
    daddu a0, s0, zero
    or s1, s1, v0
    daddu a0, s0, zero
    jal func_0037A7B0
    mov.s $f12, $f20
    beqz s1, L0037A2E8
    nop
    jal func_0037B160
    daddu a0, s0, zero
    beqz v0, L0037A2E8
    nop
    jal func_0037AD50
    daddu a0, s0, zero
    daddu s2, v0, zero
    jal func_0037AD40
    daddu a0, s0, zero
    beqz s2, L00379E0C
    daddu s1, v0, zero
    beql s1, zero, L00379E10
    addiu v0, zero, 0x1
    lhu v0, -0x4C40(gp)
    bnez v0, L00379E0C
    nop
    lui v0, 0x85
    sw zero, 0x260(sp)
    addiu v0, v0, -0x10C8
    daddu a0, s2, zero
    sw v0, 0x26C(sp)
    addiu v0, s0, 0x80
    sw v0, 0x270(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x104(t9)
    jalr ra, t9
    addiu a1, sp, 0x260
    lui v0, 0x85
    sw zero, 0x240(sp)
    addiu v0, v0, -0xF98
    daddu a0, s2, zero
    sw v0, 0x24C(sp)
    addiu v0, s0, 0x90
    sw v0, 0x250(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x110(t9)
    jalr ra, t9
    addiu a1, sp, 0x240
    addiu v0, zero, 0x5
    lui v1, 0x85
    sw v0, 0x50(s0)
    addiu v1, v1, -0x59B0
    lui v0, 0x85
    sw zero, 0x54(s0)
    sw zero, 0x58(s0)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x230
    addiu a1, s0, 0x80
    sw v1, 0x22C(sp)
    sw v0, 0x23C(sp)
    jal func_001F9760
    sw zero, 0x220(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0x220
    lui v0, 0x85
    sw zero, 0x200(sp)
    addiu v0, v0, -0x59E0
    daddu a0, s1, zero
    sw v0, 0x20C(sp)
    lwc1 $f0, 0x90(s0)
    swc1 $f0, 0x210(sp)
    lwc1 $f0, 0x94(s0)
    swc1 $f0, 0x214(sp)
    lwc1 $f0, 0x98(s0)
    swc1 $f0, 0x218(sp)
    lwc1 $f0, 0x9C(s0)
    swc1 $f0, 0x21C(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0x200
    lui v0, 0x85
    sw zero, 0x1F0(sp)
    addiu v0, v0, 0x5110
    daddu a0, s2, zero
    sw v0, 0x1FC(sp)
    lw t9, 0x1C(s2)
    lw t9, 0xBC(t9)
    jalr ra, t9
    addiu a1, sp, 0x1F0
    jal func_0038A810
    nop
    beqz v0, L00379D24
    nop
    lw a0, -0x5028(gp)
    addiu a1, zero, 0x1
    jal func_001ECA70
    addiu a2, zero, 0x6
L00379D24:
    lui v0, 0x85
    sw zero, 0x1D0(sp)
    addiu v0, v0, 0x1CC8
    daddu a0, s2, zero
    sw v0, 0x1DC(sp)
    lui v0, 0x7F
    lw v0, -0x3338(v0)
    sw v0, 0x1E0(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x260(t9)
    jalr ra, t9
    addiu a1, sp, 0x1D0
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0x260(t9)
    jalr ra, t9
    addiu a1, sp, 0x1D0
    lui v0, 0x85
    sw zero, 0x1B0(sp)
    addiu v0, v0, 0x5130
    sw zero, 0x1C4(sp)
    sw v0, 0x1BC(sp)
    daddu a0, s2, zero
    addiu v0, zero, 0x1
    sw v0, 0x1C0(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x220(t9)
    jalr ra, t9
    addiu a1, sp, 0x1B0
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0x220
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0x200
    lui v0, 0x4228
    lui v1, 0x42C0
    sw v0, 0x6C(s0)
    sw v1, 0x70(s0)
    addiu v0, zero, 0x5
    sw v0, 0x74(s0)
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x59D0
    addiu v0, v0, -0x5D40
    sw v1, 0x1BC(sp)
    sw v0, 0x23C(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1FC(sp)
    sw v1, 0x20C(sp)
    sw v1, 0x22C(sp)
    sw v1, 0x24C(sp)
    b L0037A2E8
    sw v1, 0x26C(sp)
L00379E0C:
    addiu v0, zero, 0x1
L00379E10:
    b L0037A2E8
    sw v0, 0x58(s0)
    lwc1 $f1, 0x6C(s0)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1tl L00379FDC
    lw v0, 0x54(s0)
    sub.s $f0, $f1, $f20
    addiu a1, zero, 0x1
    daddu a2, a1, zero
    daddu a3, a1, zero
    jal func_0037A510
    swc1 $f0, 0x6C(s0)
    lw v0, -0x5288(gp)
    addiu v1, zero, 0x1
    daddu a0, s0, zero
    jal func_0037AD50
    sb v1, 0x6C(v0)
    daddu s2, v0, zero
    beqz s2, L0037A2E8
    nop
    lui v0, 0x85
    sw zero, 0x190(sp)
    addiu v0, v0, -0x10C8
    daddu a0, s2, zero
    sw v0, 0x19C(sp)
    addiu v0, s0, 0x80
    sw v0, 0x1A0(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x104(t9)
    jalr ra, t9
    addiu a1, sp, 0x190
    lui v0, 0x85
    sw zero, 0x170(sp)
    addiu v0, v0, -0xF98
    daddu a0, s2, zero
    sw v0, 0x17C(sp)
    addiu v0, s0, 0x90
    sw v0, 0x180(sp)
    lw t9, 0x1C(s2)
    lw t9, 0x110(t9)
    jalr ra, t9
    addiu a1, sp, 0x170
    jal func_0037AD40
    daddu a0, s0, zero
    daddu s1, v0, zero
    beql s1, zero, L00379F74
    lwc1 $f1, 0x6C(s0)
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x59B0
    addiu a1, s0, 0x80
    sw v0, 0x15C(sp)
    lui v0, 0x85
    sw zero, 0x150(sp)
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x16C(sp)
    lui v0, 0x85
    sw zero, 0x130(sp)
    addiu v0, v0, -0x59E0
    daddu a0, s1, zero
    sw v0, 0x13C(sp)
    lwc1 $f0, 0x90(s0)
    swc1 $f0, 0x140(sp)
    lwc1 $f0, 0x94(s0)
    swc1 $f0, 0x144(sp)
    lwc1 $f0, 0x98(s0)
    swc1 $f0, 0x148(sp)
    lwc1 $f0, 0x9C(s0)
    swc1 $f0, 0x14C(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0x150
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0x130
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x59D0
    addiu v0, v0, -0x5D40
    sw v0, 0x16C(sp)
    sw v1, 0x13C(sp)
    sw v1, 0x15C(sp)
    lwc1 $f1, 0x6C(s0)
L00379F74:
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L00379FC8
    nop
    lw a0, -0x5028(gp)
    jal func_001ED810
    addiu a1, zero, 0x1
    lui v0, 0x85
    sw zero, 0x110(sp)
    addiu v0, v0, 0x5150
    sw zero, 0x120(sp)
    sw v0, 0x11C(sp)
    daddu a0, s2, zero
    lw t9, 0x1C(s2)
    lw t9, 0x1C8(t9)
    jalr ra, t9
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v0, 0x11C(sp)
L00379FC8:
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v0, 0x17C(sp)
    b L0037A2E8
    sw v0, 0x19C(sp)
L00379FDC:
    beqz v0, L0037A2E8
    nop
    addiu a1, zero, 0x1
    daddu a2, a1, zero
    jal func_0037A510
    daddu a3, a1, zero
    jal func_0037AD40
    daddu a0, s0, zero
    daddu s1, v0, zero
    beqz s1, L0037A2E8
    nop
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x59B0
    addiu a1, s0, 0x80
    sw v0, 0xFC(sp)
    lui v0, 0x85
    sw zero, 0xF0(sp)
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x10C(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0xF0
    lui v0, 0x85
    sw zero, 0xD0(sp)
    addiu v0, v0, -0x59E0
    daddu a0, s1, zero
    sw v0, 0xDC(sp)
    lwc1 $f0, 0x90(s0)
    swc1 $f0, 0xE0(sp)
    lwc1 $f0, 0x94(s0)
    swc1 $f0, 0xE4(sp)
    lwc1 $f0, 0x98(s0)
    swc1 $f0, 0xE8(sp)
    lwc1 $f0, 0x9C(s0)
    swc1 $f0, 0xEC(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0xD0
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x5140
    addiu v0, v0, -0x5D40
    sw v1, 0xBC(sp)
    addiu a0, sp, 0xC0
    sw v0, 0xCC(sp)
    addiu s2, sp, 0xB0
    jal func_001F94C0
    sw zero, 0xB0(sp)
    addiu a1, s2, 0x10
    addiu a0, sp, 0x50
    jal func_000DB420
    addiu a2, s0, 0x80
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x1CC(t9)
    jalr ra, t9
    daddu a1, s2, zero
    lw a0, -0x5028(gp)
    jal func_001ED810
    addiu a1, zero, 0x1
    jal func_0037ADE0
    daddu a0, s0, zero
    addiu v0, zero, 0x6
    lui v1, 0x85
    sw v0, 0x50(s0)
    addiu v1, v1, -0x5D40
    lui v0, 0x85
    sw v1, 0xCC(sp)
    addiu v0, v0, -0x59D0
    sw v1, 0x10C(sp)
    sw v0, 0xBC(sp)
    sw v0, 0xDC(sp)
    b L0037A2E8
    sw v0, 0xFC(sp)
    lwc1 $f1, 0x70(s0)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L0037A2E8
    nop
    jal func_0037AD50
    nop
    daddu s2, v0, zero
    jal func_0037AD40
    daddu a0, s0, zero
    daddu s1, v0, zero
    beqz s1, L0037A224
    nop
    beqz s2, L0037A224
    nop
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    daddu a1, zero, zero
    jal func_0037A510
    daddu a3, a2, zero
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x59B0
    addiu a1, s0, 0x80
    sw v0, 0x9C(sp)
    lui v0, 0x85
    sw zero, 0x90(sp)
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0xAC(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0x90
    lui v0, 0x85
    sw zero, 0x70(sp)
    addiu v0, v0, -0x59E0
    daddu a0, s1, zero
    sw v0, 0x7C(sp)
    lwc1 $f0, 0x90(s0)
    swc1 $f0, 0x80(sp)
    lwc1 $f0, 0x94(s0)
    swc1 $f0, 0x84(sp)
    lwc1 $f0, 0x98(s0)
    swc1 $f0, 0x88(sp)
    lwc1 $f0, 0x9C(s0)
    swc1 $f0, 0x8C(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0x70
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ECA70
    addiu a2, zero, 0x6
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x59D0
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v1, 0x7C(sp)
    sw v1, 0x9C(sp)
L0037A224:
    lui v0, 0x88
    addiu v1, zero, 0x35
    lw v0, -0x850(v0)
    bnel v0, v1, L0037A26C
    sw zero, 0x50(s0)
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036B960
    addiu a1, zero, 0x11
    bnez v0, L0037A268
    nop
    addiu v1, zero, 0x7
    lui v0, 0x41F0
    sw v1, 0x50(s0)
    b L0037A2E8
    sw v0, 0xA0(s0)
L0037A268:
    sw zero, 0x50(s0)
L0037A26C:
    lw v0, -0x5288(gp)
    b L0037A2E8
    sb zero, 0x6C(v0)
    lwc1 $f1, 0xA0(s0)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f20
    c.le.s $f1, $f0
    bc1f L0037A2E8
    swc1 $f1, 0xA0(s0)
    sw zero, 0x50(s0)
    lui v0, 0x88
    sw zero, 0x58(s0)
    addiu v1, zero, 0x35
    lw v0, -0x850(v0)
    bnel v0, v1, L0037A2E4
    lw v0, -0x5288(gp)
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036B960
    addiu a1, zero, 0x11
    bnez v0, L0037A2E0
    nop
    jal func_0042D1F0
    nop
    daddu a0, v0, zero
    jal func_0042D560
    addiu a1, zero, 0x11
L0037A2E0:
    lw v0, -0x5288(gp)
L0037A2E4:
    sb zero, 0x6C(v0)
L0037A2E8:
    mov.s $f12, $f20
L0037A2EC:
    jal func_0037A990
    daddu a0, s0, zero
    lw v1, 0x60(s0)
    bnel v1, zero, L0037A30C
    ld ra, 0x40(sp)
    jal func_0037B6E0
    daddu a0, s0, zero
L0037A308:
    ld ra, 0x40(sp)
L0037A30C:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x480
}
#pragma schedule on

