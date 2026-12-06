/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void __dla__FPv_thunk(void);
extern "C" void func_00149FA0(void);
extern "C" void func_0014A060(void);
extern "C" void func_0014A9D0(void);
#pragma schedule off
extern "C" asm void func_00148CA0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L00149A80
    daddu s0, a1, zero
    lwc1 $f1, 0x38(s1)
    lw a0, 0x34(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x8C(sp)
    swc1 $f0, 0x38(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00148CFC
    sw v1, 0x34(s1)
    lw v1, 0x38(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148CFC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148D34
    addiu a0, s1, 0x18
    lw a0, 0x8C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148D30
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148D30:
    addiu a0, s1, 0x18
L00148D34:
    jal func_00149FA0
    nop
    lw a0, 0x30(s1)
    lw t9, 0x0(a0)
    lw t9, 0x14(t9)
    jalr ra, t9
    nop
    lw a0, 0x8(s1)
    lw t9, 0x0(a0)
    lw t9, 0x14(t9)
    jalr ra, t9
    nop
    lwc1 $f1, 0x30(s1)
    lw a0, 0x2C(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x88(sp)
    swc1 $f0, 0x30(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00148D9C
    sw v1, 0x2C(s1)
    lw v1, 0x30(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148D9C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148DD4
    lwc1 $f1, 0x8(s1)
    lw a0, 0x88(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148DD0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148DD0:
    lwc1 $f1, 0x8(s1)
L00148DD4:
    lw a0, 0x4(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x84(sp)
    swc1 $f0, 0x8(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00148E08
    sw v1, 0x4(s1)
    lw v1, 0x8(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148E08:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148F24
    lw v1, 0xC(s1)
    lw a0, 0x84(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148F20
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00148F20
    nop
L00148E44:
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    lw v1, 0x0(v1)
    addiu a0, a0, -0x1
    sll a0, a0, 3
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, -0x51B0(gp)
    swc1 $f1, 0x80(sp)
    and v0, v1, v0
    beqz v0, L00148E8C
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148E8C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148EC4
    lw a0, 0xC(s1)
    lw a0, 0x80(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148EC0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148EC0:
    lw a0, 0xC(s1)
L00148EC4:
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    sw v0, 0x4(a0)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    addu a0, v0, v1
    beqz a0, L00148F20
    nop
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148F20
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00148F20
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148F20:
    lw v1, 0xC(s1)
L00148F24:
    lw v0, 0x4(v1)
    bnel v0, zero, L00148E44
    lw a0, 0x4(v1)
    lw a0, 0x44(s1)
    lw t9, 0x0(a0)
    lw t9, 0x14(t9)
    jalr ra, t9
    nop
    lwc1 $f1, 0x44(s1)
    lw a0, 0x40(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x7C(sp)
    swc1 $f0, 0x44(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00148F7C
    sw v1, 0x40(s1)
    lw v1, 0x44(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148F7C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148FB4
    lwc1 $f1, 0x4C(s1)
    lw a0, 0x7C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148FB0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148FB0:
    lwc1 $f1, 0x4C(s1)
L00148FB4:
    lw a0, 0x48(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x78(sp)
    swc1 $f0, 0x4C(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00148FE8
    sw v1, 0x48(s1)
    lw v1, 0x4C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148FE8:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00149020
    lwc1 $f1, 0x54(s1)
    lw a0, 0x78(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014901C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014901C:
    lwc1 $f1, 0x54(s1)
L00149020:
    lw a0, 0x50(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x74(sp)
    swc1 $f0, 0x54(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00149054
    sw v1, 0x50(s1)
    lw v1, 0x54(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00149054:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014908C
    lwc1 $f1, 0x5C(s1)
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00149088
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149088:
    lwc1 $f1, 0x5C(s1)
L0014908C:
    lw a0, 0x58(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x70(sp)
    swc1 $f0, 0x5C(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L001490C0
    sw v1, 0x58(s1)
    lw v1, 0x5C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001490C0:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L001490F8
    lwc1 $f1, 0x64(s1)
    lw a0, 0x70(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001490F4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001490F4:
    lwc1 $f1, 0x64(s1)
L001490F8:
    lw a0, 0x60(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x6C(sp)
    swc1 $f0, 0x64(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L0014912C
    sw v1, 0x60(s1)
    lw v1, 0x64(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014912C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00149164
    lwc1 $f1, 0x74(s1)
    lw a0, 0x6C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00149160
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149160:
    lwc1 $f1, 0x74(s1)
L00149164:
    lw a0, 0x70(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x68(sp)
    swc1 $f0, 0x74(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00149198
    sw v1, 0x70(s1)
    lw v1, 0x74(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00149198:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L001491D0
    lwc1 $f1, 0x6C(s1)
    lw a0, 0x68(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001491CC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001491CC:
    lwc1 $f1, 0x6C(s1)
L001491D0:
    lw a0, 0x68(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x64(sp)
    swc1 $f0, 0x6C(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00149204
    sw v1, 0x68(s1)
    lw v1, 0x6C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00149204:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014923C
    lwc1 $f1, 0x7C(s1)
    lw a0, 0x64(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00149238
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149238:
    lwc1 $f1, 0x7C(s1)
L0014923C:
    lw a0, 0x78(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x60(sp)
    swc1 $f0, 0x7C(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00149270
    sw v1, 0x78(s1)
    lw v1, 0x7C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00149270:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L001492A8
    lwc1 $f1, 0x84(s1)
    lw a0, 0x60(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001492A4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001492A4:
    lwc1 $f1, 0x84(s1)
L001492A8:
    lw a0, 0x80(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x5C(sp)
    swc1 $f0, 0x84(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L001492DC
    sw v1, 0x80(s1)
    lw v1, 0x84(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001492DC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00149314
    lwc1 $f1, 0x8C(s1)
    lw a0, 0x5C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00149310
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149310:
    lwc1 $f1, 0x8C(s1)
L00149314:
    lw a0, 0x88(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x58(sp)
    swc1 $f0, 0x8C(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L00149348
    sw v1, 0x88(s1)
    lw v1, 0x8C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00149348:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00149380
    lwc1 $f1, 0x94(s1)
    lw a0, 0x58(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014937C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014937C:
    lwc1 $f1, 0x94(s1)
L00149380:
    lw a0, 0x90(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x54(sp)
    swc1 $f0, 0x94(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L001493B4
    sw v1, 0x90(s1)
    lw v1, 0x94(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001493B4:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00149434
    lw s2, 0x3C(s1)
    lw a0, 0x54(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001493E8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001493E8:
    lw s2, 0x3C(s1)
    b L00149434
    nop
L001493F4:
    addiu v0, v0, 0x1
    sw v0, 0x4(s2)
    lw t9, 0x0(s2)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lw v0, 0x4(s2)
    lw s3, 0xC(s2)
    addiu v0, v0, -0x1
    bnez v0, L00149430
    sw v0, 0x4(s2)
    lw t9, 0x0(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00149430:
    daddu s2, s3, zero
L00149434:
    bnel s2, zero, L001493F4
    lw v0, 0x4(s2)
    b L00149464
    lw v0, 0x3C(s1)
L00149444:
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
    lw a0, 0x3C(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v0, 0x3C(s1)
L00149464:
    bnel v0, zero, L00149444
    lw v1, 0x4(v0)
    lw s2, 0x10(s1)
    beql s2, zero, L00149500
    lw a0, 0x10(s1)
    lw v0, 0x8(s2)
    beqz v0, L001494FC
    nop
    b L001494DC
    daddu s3, zero, zero
L0014948C:
    sll v1, s3, 3
    addu a0, v0, v1
    beql a0, zero, L001494DC
    addiu s3, s3, 0x1
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001494D8
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001494D8
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001494D8:
    addiu s3, s3, 0x1
L001494DC:
    lw v0, 0x4(s2)
    sltu v0, s3, v0
    bnel v0, zero, L0014948C
    lw v0, 0x0(s2)
    lw v0, 0x8(s2)
    lw a0, 0x0(s2)
    jal __dla__FPv_thunk
    sll a1, v0, 3
L001494FC:
    lw a0, 0x10(s1)
L00149500:
    jal __dla__FPv_thunk
    addiu a1, zero, 0xC
    lw s2, 0xC(s1)
    beql s2, zero, L0014959C
    lw a0, 0xC(s1)
    lw v0, 0x8(s2)
    beqz v0, L00149598
    nop
    b L00149578
    daddu s3, zero, zero
L00149528:
    sll v1, s3, 3
    addu a0, v0, v1
    beql a0, zero, L00149578
    addiu s3, s3, 0x1
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00149574
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00149574
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149574:
    addiu s3, s3, 0x1
L00149578:
    lw v0, 0x4(s2)
    sltu v0, s3, v0
    bnel v0, zero, L00149528
    lw v0, 0x0(s2)
    lw v0, 0x8(s2)
    lw a0, 0x0(s2)
    jal __dla__FPv_thunk
    sll a1, v0, 3
L00149598:
    lw a0, 0xC(s1)
L0014959C:
    jal __dla__FPv_thunk
    addiu a1, zero, 0xC
    lw s2, 0x0(s1)
    beql s2, zero, L00149638
    lw a0, 0x0(s1)
    lw v0, 0x8(s2)
    beqz v0, L00149634
    nop
    b L00149614
    daddu s3, zero, zero
L001495C4:
    sll v1, s3, 3
    addu a0, v0, v1
    beql a0, zero, L00149614
    addiu s3, s3, 0x1
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00149610
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00149610
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149610:
    addiu s3, s3, 0x1
L00149614:
    lw v0, 0x4(s2)
    sltu v0, s3, v0
    bnel v0, zero, L001495C4
    lw v0, 0x0(s2)
    lw v0, 0x8(s2)
    lw a0, 0x0(s2)
    jal __dla__FPv_thunk
    sll a1, v0, 3
L00149634:
    lw a0, 0x0(s1)
L00149638:
    jal __dla__FPv_thunk
    addiu a1, zero, 0xC
    lw a0, 0x14(s1)
    jal func_0014A9D0
    addiu a1, zero, -0x1
    lw a0, 0x14(s1)
    jal __dla__FPv_thunk
    addiu a1, zero, 0xC
    lw a0, 0xA4(s1)
    beql a0, zero, L00149670
    addiu v0, s1, 0x90
    jal __dla__FPv_thunk
    lw a1, 0xA8(s1)
    addiu v0, s1, 0x90
L00149670:
    beql v0, zero, L001496B8
    addiu v0, s1, 0x88
    lw v1, 0x90(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001496B4
    nop
    lw v1, 0x94(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001496B4
    sw v0, 0x4(v1)
    lw a0, 0x94(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001496B4:
    addiu v0, s1, 0x88
L001496B8:
    beql v0, zero, L00149700
    addiu v0, s1, 0x80
    lw v1, 0x88(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001496FC
    nop
    lw v1, 0x8C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001496FC
    sw v0, 0x4(v1)
    lw a0, 0x8C(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001496FC:
    addiu v0, s1, 0x80
L00149700:
    beql v0, zero, L00149748
    addiu v0, s1, 0x78
    lw v1, 0x80(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00149744
    nop
    lw v1, 0x84(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00149744
    sw v0, 0x4(v1)
    lw a0, 0x84(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149744:
    addiu v0, s1, 0x78
L00149748:
    beql v0, zero, L00149790
    addiu v0, s1, 0x70
    lw v1, 0x78(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014978C
    nop
    lw v1, 0x7C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014978C
    sw v0, 0x4(v1)
    lw a0, 0x7C(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014978C:
    addiu v0, s1, 0x70
L00149790:
    beql v0, zero, L001497D8
    addiu v0, s1, 0x68
    lw v1, 0x70(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001497D4
    nop
    lw v1, 0x74(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001497D4
    sw v0, 0x4(v1)
    lw a0, 0x74(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001497D4:
    addiu v0, s1, 0x68
L001497D8:
    beql v0, zero, L00149820
    addiu v0, s1, 0x60
    lw v1, 0x68(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014981C
    nop
    lw v1, 0x6C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014981C
    sw v0, 0x4(v1)
    lw a0, 0x6C(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014981C:
    addiu v0, s1, 0x60
L00149820:
    beql v0, zero, L00149868
    addiu v0, s1, 0x58
    lw v1, 0x60(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00149864
    nop
    lw v1, 0x64(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00149864
    sw v0, 0x4(v1)
    lw a0, 0x64(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149864:
    addiu v0, s1, 0x58
L00149868:
    beql v0, zero, L001498B0
    addiu v0, s1, 0x50
    lw v1, 0x58(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001498AC
    nop
    lw v1, 0x5C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001498AC
    sw v0, 0x4(v1)
    lw a0, 0x5C(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001498AC:
    addiu v0, s1, 0x50
L001498B0:
    beql v0, zero, L001498F8
    addiu v0, s1, 0x48
    lw v1, 0x50(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001498F4
    nop
    lw v1, 0x54(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001498F4
    sw v0, 0x4(v1)
    lw a0, 0x54(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001498F4:
    addiu v0, s1, 0x48
L001498F8:
    beql v0, zero, L00149940
    addiu v0, s1, 0x40
    lw v1, 0x48(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014993C
    nop
    lw v1, 0x4C(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014993C
    sw v0, 0x4(v1)
    lw a0, 0x4C(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014993C:
    addiu v0, s1, 0x40
L00149940:
    beql v0, zero, L00149988
    addiu v0, s1, 0x34
    lw v1, 0x40(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00149984
    nop
    lw v1, 0x44(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00149984
    sw v0, 0x4(v1)
    lw a0, 0x44(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149984:
    addiu v0, s1, 0x34
L00149988:
    beql v0, zero, L001499D0
    addiu v0, s1, 0x2C
    lw v1, 0x34(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001499CC
    nop
    lw v1, 0x38(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001499CC
    sw v0, 0x4(v1)
    lw a0, 0x38(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001499CC:
    addiu v0, s1, 0x2C
L001499D0:
    beql v0, zero, L00149A18
    addiu a0, s1, 0x18
    lw v1, 0x2C(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00149A14
    nop
    lw v1, 0x30(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00149A14
    sw v0, 0x4(v1)
    lw a0, 0x30(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149A14:
    addiu a0, s1, 0x18
L00149A18:
    jal func_0014A060
    addiu a1, zero, -0x1
    addiu v0, s1, 0x4
    beql v0, zero, L00149A6C
    dsll32 v0, s0, 16
    lw v1, 0x4(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00149A68
    nop
    lw v1, 0x8(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00149A68
    sw v0, 0x4(v1)
    lw a0, 0x8(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00149A68:
    dsll32 v0, s0, 16
L00149A6C:
    dsra32 v0, v0, 16
    blezl v0, L00149A84
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L00149A80:
    daddu v0, s1, zero
L00149A84:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

