/* ASM FALLBACK: 3 C attempts did not reproduce the original (instruction scheduling of the local initialiser copy) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00107E40(void) {
    addiu sp, sp, -0x100
    lui v1, 0x76
    lw a1, -0x5F90(v1)
    lui a2, 0x76
    lw t2, -0x5F74(a2)
    lui a3, 0x76
    lw a3, -0x5F68(a3)
    lui v1, 0x76
    sw a1, 0x0(sp)
    lwc1 $f2, -0x5F8C(v1)
    lui a1, 0x76
    lw t1, -0x5F70(a1)
    lui a2, 0x76
    lw a2, -0x5F64(a2)
    lui v1, 0x76
    sw t2, 0x1C(sp)
    lwc1 $f0, -0x5F88(v1)
    lui a1, 0x76
    lw a1, -0x5F60(a1)
    lui t2, 0x76
    sw t1, 0x20(sp)
    swc1 $f2, 0x4(sp)
    lui v1, 0x76
    addiu t2, t2, -0x5F50
    lwc1 $f1, -0x5F84(v1)
    addiu t1, sp, 0x40
    swc1 $f0, 0x8(sp)
    sw a3, 0x28(sp)
    sw a2, 0x2C(sp)
    lui v1, 0x76
    sw a1, 0x30(sp)
    lwc1 $f0, -0x5F80(v1)
    swc1 $f1, 0xC(sp)
    lui v1, 0x76
    lwc1 $f1, -0x5F7C(v1)
    swc1 $f0, 0x10(sp)
    lui v1, 0x76
    lwc1 $f0, -0x5F78(v1)
    swc1 $f1, 0x14(sp)
    lui v1, 0x76
    lw t0, -0x5F6C(v1)
    swc1 $f0, 0x18(sp)
    lui v1, 0x76
    sw t0, 0x24(sp)
    lw v1, -0x5F5C(v1)
    addiu t0, zero, 0x4
    sw v1, 0x34(sp)
L00107EFC:
    lw a1, 0x0(t2)
    addiu t0, t0, -0x1
    lw v1, 0x4(t2)
    sw a1, 0x0(t1)
    sw v1, 0x4(t1)
    addiu t2, t2, 0x8
    bgtz t0, L00107EFC
    addiu t1, t1, 0x8
    lui v1, 0x76
    lui t0, 0x76
    lw v1, -0x5F30(v1)
    addiu t0, t0, -0x5F20
    addiu a3, sp, 0x70
    addiu a2, zero, 0x4
    sw v1, 0x60(sp)
L00107F38:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L00107F38
    addiu a3, a3, 0x8
    lui t0, 0x76
    addiu a3, sp, 0x90
    addiu t0, t0, -0x5F00
    addiu a2, zero, 0x3
L00107F68:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L00107F68
    addiu a3, a3, 0x8
    lui t0, 0x76
    addiu a3, sp, 0xA8
    addiu t0, t0, -0x5EE8
    addiu a2, zero, 0x3
L00107F98:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L00107F98
    addiu a3, a3, 0x8
    lui v1, 0x76
    lui a1, 0x76
    lwc1 $f0, -0x5ECC(v1)
    lw a2, -0x5ED0(a1)
    addiu t0, sp, 0x40
    lui v1, 0x76
    sw a2, 0xC0(sp)
    lwc1 $f2, -0x5EC8(v1)
    lui a1, 0x76
    swc1 $f0, 0xC4(sp)
    lui a2, 0x76
    lwc1 $f1, -0x5EC4(a1)
    lw t2, -0x5EA8(a2)
    lui v1, 0x76
    lwc1 $f0, -0x5EC0(v1)
    swc1 $f2, 0xC8(sp)
    lui a1, 0x76
    swc1 $f1, 0xCC(sp)
    addiu a2, zero, 0x4
    lui v1, 0x76
    lwc1 $f1, -0x5EBC(v1)
    swc1 $f0, 0xD0(sp)
    lui v1, 0x76
    lwc1 $f0, -0x5EB8(v1)
    swc1 $f1, 0xD4(sp)
    lui v1, 0x76
    lwc1 $f1, -0x5EB4(v1)
    swc1 $f0, 0xD8(sp)
    lwc1 $f0, -0x5EB0(a1)
    lui v1, 0x76
    lw a3, -0x5EAC(v1)
    swc1 $f1, 0xDC(sp)
    lui a1, 0x76
    lw t1, -0x5EA4(a1)
    swc1 $f0, 0xE0(sp)
    lui v1, 0x76
    sw a3, 0xE4(sp)
    lwc1 $f0, 0x4(sp)
    addiu a3, a0, 0x90
    lw a1, -0x5EA0(v1)
    lwc1 $f1, 0x8(sp)
    sw t1, 0xEC(sp)
    lwc1 $f2, 0x10(sp)
    lw t1, 0x1C(sp)
    lw v1, 0x0(sp)
    sw a1, 0xF0(sp)
    lw a1, 0x20(sp)
    sw v1, 0x50(a0)
    swc1 $f0, 0x54(a0)
    lw v1, 0x24(sp)
    lwc1 $f0, 0xC(sp)
    sw t2, 0xE8(sp)
    swc1 $f1, 0x58(a0)
    lwc1 $f1, 0x14(sp)
    swc1 $f0, 0x5C(a0)
    swc1 $f2, 0x60(a0)
    lwc1 $f0, 0x18(sp)
    swc1 $f1, 0x64(a0)
    swc1 $f0, 0x68(a0)
    sw t1, 0x6C(a0)
    sw a1, 0x70(a0)
    sw v1, 0x74(a0)
    lw t1, 0x28(sp)
    lw a1, 0x2C(sp)
    lw v1, 0x30(sp)
    sw t1, 0x78(a0)
    sw a1, 0x7C(a0)
    sw v1, 0x80(a0)
    lw v1, 0x34(sp)
    sw v1, 0x84(a0)
L001080D0:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L001080D0
    addiu a3, a3, 0x8
    lw v1, 0x60(sp)
    addiu t0, sp, 0x70
    addiu a3, a0, 0xC0
    addiu a2, zero, 0x4
    sw v1, 0xB0(a0)
L00108104:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L00108104
    addiu a3, a3, 0x8
    addiu t0, sp, 0x90
    addiu a3, a0, 0xE0
    addiu a2, zero, 0x3
L00108130:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L00108130
    addiu a3, a3, 0x8
    addiu t0, sp, 0xA8
    addiu a3, a0, 0xF8
    addiu a2, zero, 0x3
L0010815C:
    lw a1, 0x0(t0)
    addiu a2, a2, -0x1
    lw v1, 0x4(t0)
    sw a1, 0x0(a3)
    sw v1, 0x4(a3)
    addiu t0, t0, 0x8
    bgtz a2, L0010815C
    addiu a3, a3, 0x8
    lw v1, 0xC0(sp)
    lwc1 $f1, 0xC4(sp)
    lwc1 $f0, 0xC8(sp)
    lw a2, 0xE4(sp)
    lwc1 $f2, 0xCC(sp)
    lw a1, 0xE8(sp)
    sw v1, 0x110(a0)
    swc1 $f1, 0x114(a0)
    lw v1, 0xEC(sp)
    swc1 $f0, 0x118(a0)
    lwc1 $f1, 0xD0(sp)
    swc1 $f2, 0x11C(a0)
    lwc1 $f0, 0xD4(sp)
    swc1 $f1, 0x120(a0)
    lwc1 $f2, 0xD8(sp)
    swc1 $f0, 0x124(a0)
    lwc1 $f1, 0xDC(sp)
    swc1 $f2, 0x128(a0)
    lwc1 $f0, 0xE0(sp)
    swc1 $f1, 0x12C(a0)
    swc1 $f0, 0x130(a0)
    sw a2, 0x134(a0)
    sw a1, 0x138(a0)
    sw v1, 0x13C(a0)
    lw v1, 0xF0(sp)
    sw v1, 0x140(a0)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

