/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_005165D0(void);
extern "C" void func_00518230(void);
extern "C" void func_005182E0(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00518850(void);
extern "C" void func_00518910(void);
extern "C" void func_00518AB0(void);
extern "C" void func_0051CD00(void);
extern "C" void func_0051CD20(void);
extern "C" void func_0051CD90(void);
extern "C" void func_0051D6D0(void);
extern "C" void func_00520C60(void);
extern "C" void func_00529650(void);
#pragma schedule off
extern "C" asm void func_0051E0E0(void) {
    addiu sp, sp, -0x200
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sll v0, s4, 3
    sq s1, 0x20(sp)
    addu a0, v0, s4
    sq s0, 0x10(sp)
    sll a1, a0, 4
    swc1 $f21, 0x4(sp)
    sll a0, s4, 1
    swc1 $f20, 0x0(sp)
    addu a0, a0, s4
    lw v1, -0x42F4(gp)
    sll a0, a0, 4
    lw v0, -0x42F0(gp)
    addu s6, v1, a1
    lh s3, 0x8(s6)
    addu s7, v0, a0
    lw a0, -0x42EC(gp)
    sll a2, s3, 3
    sll a1, s3, 1
    addu a2, a2, s3
    addu a1, a1, s3
    sll a2, a2, 4
    sll a1, a1, 4
    addu s1, v1, a2
    addu fp, v0, a1
    lh s2, 0x8(s1)
    sll a2, s2, 3
    sll a1, s2, 1
    addu a2, a2, s2
    addu a1, a1, s2
    sll a2, a2, 4
    sll a1, a1, 4
    addu s0, v1, a2
    jal func_0051CD00
    addu s5, v0, a1
    daddu a1, v0, zero
    jal func_005182E0
    addiu a0, sp, 0x1C0
    addiu a0, sp, 0x180
    jal func_00520C60
    addiu a1, s7, 0x10
    lui v0, 0x3F80
    addiu a0, sp, 0x180
    mtc1 v0, $f13
    daddu a1, a0, zero
    lwc1 $f12, 0x20(s7)
    jal func_00518850
    mov.s $f14, $f13
    addiu a0, sp, 0x100
    jal func_00520C60
    addiu a1, fp, 0x10
    lui v0, 0x3F80
    addiu a0, sp, 0x100
    mtc1 v0, $f13
    daddu a1, a0, zero
    lwc1 $f12, 0x20(fp)
    jal func_00518850
    mov.s $f14, $f13
    lwc1 $f21, 0x84(s6)
    addiu a0, sp, 0xC0
    lwc1 $f20, 0x84(s1)
    jal func_00520C60
    addiu a1, s5, 0x10
    lwc1 $f12, 0x20(s5)
    addiu a0, sp, 0xC0
    lwc1 $f13, 0x24(s5)
    lwc1 $f14, 0x28(s5)
    jal func_00518850
    daddu a1, a0, zero
    lw a1, -0x4310(gp)
    daddu a2, s5, zero
    jal func_00518230
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xC0
    jal func_00518910
    addiu a1, sp, 0xB0
    lw v1, 0x0(s1)
    lui v0, 0x2
    and v0, v1, v0
    beql v0, zero, L0051E24C
    daddu t1, zero, zero
    addiu t1, zero, 0x1
L0051E24C:
    addiu a1, sp, 0x180
    addiu a3, sp, 0x100
    mov.s $f12, $f21
    addiu a0, sp, 0x1C0
    mov.s $f13, $f20
    addiu a2, sp, 0x140
    jal func_00529650
    addiu t0, sp, 0xC0
    lw v1, 0x0(s0)
    andi v1, v1, 0x1000
    beql v1, zero, L0051E28C
    lh a0, 0x4(s6)
    lw a1, -0x4310(gp)
    jal func_00518AB0
    addiu a0, sp, 0xC0
    lh a0, 0x4(s6)
L0051E28C:
    addiu v1, zero, -0x1
    beql a0, v1, L0051E2B4
    lh a0, 0x4(s1)
    lw v0, -0x4300(gp)
    sll v1, a0, 6
    addiu a1, sp, 0x1C0
    addiu a2, s6, 0x30
    jal Matrix4_Multiply
    addu a0, v0, v1
    lh a0, 0x4(s1)
L0051E2B4:
    addiu v1, zero, -0x1
    beql a0, v1, L0051E2DC
    lh a0, 0x4(s0)
    lw v0, -0x4300(gp)
    sll v1, a0, 6
    addiu a1, sp, 0x140
    addiu a2, s1, 0x30
    jal Matrix4_Multiply
    addu a0, v0, v1
    lh a0, 0x4(s0)
L0051E2DC:
    addiu v1, zero, -0x1
    beql a0, v1, L0051E304
    lw a0, -0x42FC(gp)
    lw v0, -0x4300(gp)
    sll v1, a0, 6
    addiu a1, sp, 0xC0
    addiu a2, s0, 0x30
    jal Matrix4_Multiply
    addu a0, v0, v1
    lw a0, -0x42FC(gp)
L0051E304:
    beql a0, zero, L0051E360
    lh a0, 0x8(s0)
    lw a1, -0x42F4(gp)
    lwc1 $f12, -0x56F0(gp)
    lw t0, -0x42F8(gp)
    daddu a2, s4, zero
    jal func_005165D0
    addiu a3, sp, 0x1C0
    lw a0, -0x42FC(gp)
    lwc1 $f12, -0x56F0(gp)
    lw a1, -0x42F4(gp)
    daddu a2, s3, zero
    lw t0, -0x42F8(gp)
    jal func_005165D0
    addiu a3, sp, 0x140
    lw a0, -0x42FC(gp)
    lwc1 $f12, -0x56F0(gp)
    lw a1, -0x42F4(gp)
    daddu a2, s2, zero
    lw t0, -0x42F8(gp)
    jal func_005165D0
    addiu a3, sp, 0xC0
    lh a0, 0x8(s0)
L0051E360:
    addiu v1, zero, -0x1
    beql a0, v1, L0051E38C
    lh a0, 0xA(s0)
    lw a0, -0x42EC(gp)
    jal func_0051CD20
    addiu a1, sp, 0xC0
    jal func_0051D6D0
    lh a0, 0x8(s0)
    jal func_0051CD90
    lw a0, -0x42EC(gp)
    lh a0, 0xA(s0)
L0051E38C:
    addiu v1, zero, -0x1
    beql a0, v1, L0051E3B8
    lh a0, 0xA(s1)
    lw a0, -0x42EC(gp)
    jal func_0051CD20
    addiu a1, sp, 0x140
    jal func_0051D6D0
    lh a0, 0xA(s0)
    jal func_0051CD90
    lw a0, -0x42EC(gp)
    lh a0, 0xA(s1)
L0051E3B8:
    addiu v1, zero, -0x1
    beql a0, v1, L0051E3E4
    lh a0, 0xA(s6)
    lw a0, -0x42EC(gp)
    jal func_0051CD20
    addiu a1, sp, 0x1C0
    jal func_0051D6D0
    lh a0, 0xA(s1)
    jal func_0051CD90
    lw a0, -0x42EC(gp)
    lh a0, 0xA(s6)
L0051E3E4:
    addiu v1, zero, -0x1
    beql a0, v1, L0051E3FC
    ld ra, 0xA0(sp)
    jal func_0051D6D0
    nop
    ld ra, 0xA0(sp)
L0051E3FC:
    lwc1 $f21, 0x4(sp)
    lq fp, 0x90(sp)
    lwc1 $f20, 0x0(sp)
    lq s7, 0x80(sp)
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

