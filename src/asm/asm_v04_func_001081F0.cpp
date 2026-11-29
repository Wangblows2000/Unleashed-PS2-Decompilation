/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_001081F0(void) {
    addiu sp, sp, -0xF0
    lui v1, 0x76
    lw a2, -0x6080(v1)
    lui v1, 0x76
    sw a2, 0x0(sp)
    lw a1, -0x607C(v1)
    lui a2, 0x76
    lw a3, -0x606C(a2)
    lui v1, 0x76
    sw a1, 0x4(sp)
    lwc1 $f1, -0x6078(v1)
    lui a1, 0x76
    lw a2, -0x6068(a1)
    lui v1, 0x76
    lwc1 $f0, -0x6074(v1)
    lui a1, 0x76
    swc1 $f1, 0x8(sp)
    lui v1, 0x76
    lw t0, -0x6070(v1)
    swc1 $f0, 0xC(sp)
    sw a3, 0x14(sp)
    lw a3, -0x605C(a1)
    lui v1, 0x76
    sw t0, 0x10(sp)
    lwc1 $f1, -0x6064(v1)
    sw a2, 0x18(sp)
    lui a1, 0x76
    lui t0, 0x76
    lw a1, -0x604C(a1)
    addiu t0, t0, -0x6030
    lui v1, 0x76
    lwc1 $f0, -0x6060(v1)
    swc1 $f1, 0x1C(sp)
    lui v1, 0x76
    lwc1 $f1, -0x6058(v1)
    swc1 $f0, 0x20(sp)
    sw a3, 0x24(sp)
    lui v1, 0x76
    addiu a3, sp, 0x50
    lwc1 $f0, -0x6054(v1)
    swc1 $f1, 0x28(sp)
    lui v1, 0x76
    lw a2, -0x6050(v1)
    swc1 $f0, 0x2C(sp)
    sw a1, 0x34(sp)
    lui v1, 0x76
    sw a2, 0x30(sp)
    lwc1 $f3, -0x6048(v1)
    addiu a2, zero, 0x8
    lui v1, 0x76
    lwc1 $f2, -0x6044(v1)
    swc1 $f3, 0x38(sp)
    lui v1, 0x76
    lwc1 $f1, -0x6040(v1)
    swc1 $f2, 0x3C(sp)
    lui v1, 0x76
    lwc1 $f0, -0x603C(v1)
    swc1 $f1, 0x40(sp)
    swc1 $f0, 0x44(sp)
L001082DC:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L001082DC
    addiu a3, a3, 0x8
    lui t0, 0x76
    addiu a3, sp, 0x90
    addiu t0, t0, -0x5FF0
    addiu a2, zero, 0x4
L0010830C:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L0010830C
    addiu a3, a3, 0x8
    lui a1, 0x76
    lui v1, 0x76
    lwc1 $f1, -0x5FD0(a1)
    lui t0, 0x76
    lwc1 $f0, -0x5FCC(v1)
    addiu t0, t0, -0x5FC0
    addiu a3, sp, 0xC0
    addiu a2, zero, 0x4
    swc1 $f1, 0xB0(sp)
    swc1 $f0, 0xB4(sp)
L00108354:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L00108354
    addiu a3, a3, 0x8
    lui a1, 0x76
    lui v1, 0x76
    lwc1 $f0, -0x5FA0(a1)
    addiu t0, sp, 0x50
    lwc1 $f2, -0x5F9C(v1)
    addiu a3, a0, 0xA0
    addiu a2, zero, 0x8
    lui a1, 0x76
    swc1 $f0, 0xE0(sp)
    lui v1, 0x76
    lwc1 $f1, -0x5F98(a1)
    swc1 $f2, 0xE4(sp)
    lwc1 $f0, -0x5F94(v1)
    swc1 $f1, 0xE8(sp)
    swc1 $f0, 0xEC(sp)
    lw a1, 0x0(sp)
    lwc1 $f0, 0x8(sp)
    lw v1, 0x4(sp)
    lwc1 $f1, 0x1C(sp)
    lw t1, 0x10(sp)
    lwc1 $f2, 0x3C(sp)
    sw a1, 0x50(a0)
    sw v1, 0x54(a0)
    swc1 $f0, 0x58(a0)
    lw a1, 0x14(sp)
    lwc1 $f0, 0xC(sp)
    lw v1, 0x18(sp)
    swc1 $f0, 0x5C(a0)
    sw t1, 0x60(a0)
    lwc1 $f0, 0x20(sp)
    sw a1, 0x64(a0)
    sw v1, 0x68(a0)
    swc1 $f1, 0x6C(a0)
    lw v1, 0x24(sp)
    swc1 $f0, 0x70(a0)
    lw a1, 0x30(sp)
    lwc1 $f1, 0x28(sp)
    sw v1, 0x74(a0)
    lwc1 $f0, 0x2C(sp)
    lw v1, 0x34(sp)
    swc1 $f1, 0x78(a0)
    swc1 $f0, 0x7C(a0)
    sw a1, 0x80(a0)
    lwc1 $f0, 0x38(sp)
    sw v1, 0x84(a0)
    lwc1 $f1, 0x40(sp)
    swc1 $f0, 0x88(a0)
    swc1 $f2, 0x8C(a0)
    lwc1 $f0, 0x44(sp)
    swc1 $f1, 0x90(a0)
    swc1 $f0, 0x94(a0)
L00108440:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L00108440
    addiu a3, a3, 0x8
    addiu t0, sp, 0x90
    addiu a3, a0, 0xE0
    addiu a2, zero, 0x4
L0010846C:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L0010846C
    addiu a3, a3, 0x8
    lwc1 $f1, 0xB0(sp)
    addiu t0, sp, 0xC0
    lwc1 $f0, 0xB4(sp)
    addiu a3, a0, 0x110
    addiu a2, zero, 0x4
    swc1 $f1, 0x100(a0)
    swc1 $f0, 0x104(a0)
L001084A8:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L001084A8
    addiu a3, a3, 0x8
    lwc1 $f0, 0xE0(sp)
    lwc1 $f2, 0xE4(sp)
    lwc1 $f1, 0xE8(sp)
    swc1 $f0, 0x130(a0)
    lwc1 $f0, 0xEC(sp)
    swc1 $f2, 0x134(a0)
    swc1 $f1, 0x138(a0)
    swc1 $f0, 0x13C(a0)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

