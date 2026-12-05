/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00135EF0(void);
extern "C" void func_0014C440(void);
extern "C" void func_00155790(void);
extern "C" void func_00155F60(void);
#pragma schedule off
extern "C" asm void func_0014F210(void) {
    addiu sp, sp, -0x80
    lui v0, 0x100
    sd ra, 0x50(sp)
    ori v1, v0, 0x1
    sq s4, 0x40(sp)
    lui v0, 0x800
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, t1, zero
    sw zero, 0x74(sp)
    sw v1, 0x70(sp)
    lw v1, 0x0(a3)
    sw v1, 0x68(sp)
    lwc1 $f0, 0x4(a3)
    swc1 $f0, 0x6C(sp)
    lw v1, 0x68(sp)
    and v0, v1, v0
    beqz v0, L0014F280
    daddu s0, t2, zero
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014F280:
    lw v1, 0x0(t0)
    lui v0, 0x800
    sw v1, 0x60(sp)
    lwc1 $f0, 0x4(t0)
    swc1 $f0, 0x64(sp)
    lw v1, 0x60(sp)
    and v0, v1, v0
    beql v0, zero, L0014F2B8
    daddu a0, s4, zero
    lw v1, 0x64(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    daddu a0, s4, zero
L0014F2B8:
    addiu a1, sp, 0x68
    addiu a2, sp, 0x60
    addiu a3, sp, 0x70
    daddu t0, zero, zero
    jal func_00155790
    addiu t1, zero, 0x1
    bnel v0, zero, L0014F3A4
    daddu a1, s3, zero
    daddu a0, s4, zero
    jal func_00135EF0
    addiu a1, sp, 0x60
    lw v1, 0x60(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F324
    lw v1, 0x68(sp)
    lw v1, 0x64(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F320
    sw v0, 0x4(v1)
    lw a0, 0x64(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F320:
    lw v1, 0x68(sp)
L0014F324:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F360
    lw v1, 0x70(sp)
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F35C
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F35C:
    lw v1, 0x70(sp)
L0014F360:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F5C0
    daddu v0, zero, zero
    lw v1, 0x74(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F398
    sw v0, 0x4(v1)
    lw a0, 0x74(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F398:
    daddu v0, zero, zero
    b L0014F5C0
    nop
L0014F3A4:
    daddu t0, s1, zero
    daddu a0, s4, zero
    daddu a2, s2, zero
    jal func_0014C440
    addiu a3, sp, 0x70
    bnel v0, zero, L0014F480
    daddu a0, s4, zero
    lw v1, 0x60(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F400
    lw v1, 0x68(sp)
    lw v1, 0x64(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F3FC
    sw v0, 0x4(v1)
    lw a0, 0x64(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F3FC:
    lw v1, 0x68(sp)
L0014F400:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F43C
    lw v1, 0x70(sp)
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F438
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F438:
    lw v1, 0x70(sp)
L0014F43C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F5C0
    daddu v0, zero, zero
    lw v1, 0x74(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F474
    sw v0, 0x4(v1)
    lw a0, 0x74(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F474:
    daddu v0, zero, zero
    b L0014F5C0
    nop
L0014F480:
    addiu a1, sp, 0x68
    addiu a2, sp, 0x60
    daddu a3, s2, zero
    jal func_00155F60
    addiu t0, zero, 0x1
    beql s0, zero, L0014F50C
    lw v1, 0x60(sp)
    lwc1 $f1, 0x4(s2)
    lw a0, 0x0(s2)
    lwc1 $f0, 0x74(sp)
    lui v0, 0x800
    swc1 $f1, 0x7C(sp)
    swc1 $f0, 0x4(s2)
    lw v1, 0x70(sp)
    and v0, v1, v0
    beqz v0, L0014F4D4
    sw v1, 0x0(s2)
    lw v1, 0x4(s2)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014F4D4:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L0014F508
    nop
    lw a0, 0x7C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014F508
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F508:
    lw v1, 0x60(sp)
L0014F50C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F548
    lw v1, 0x68(sp)
    lw v1, 0x64(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F544
    sw v0, 0x4(v1)
    lw a0, 0x64(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F544:
    lw v1, 0x68(sp)
L0014F548:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F584
    lw v1, 0x70(sp)
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F580
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F580:
    lw v1, 0x70(sp)
L0014F584:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F5C0
    addiu v0, zero, 0x1
    lw v1, 0x74(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F5BC
    sw v0, 0x4(v1)
    lw a0, 0x74(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F5BC:
    addiu v0, zero, 0x1
L0014F5C0:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

