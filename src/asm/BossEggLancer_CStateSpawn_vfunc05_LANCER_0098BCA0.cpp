/* ASM FALLBACK: C attempts (2, size limit) did not reproduce the original stack slot order */
#include "common.h"
extern "C" void func_001620C0(void);
extern "C" void func_00164070(void);
extern "C" void func_001640A0(void);
extern "C" void func_001EC4E0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_0038A810(void);
extern "C" void func_00447460(void);
extern "C" void func_00447FE0(void);
extern "C" void func_00985EE0(void);
extern "C" void func_009865E0(void);
extern "C" void func_00986DC0(void);
extern "C" void func_009876C0(void);
extern "C" void func_00987EC0(void);
extern "C" void func_0098C310(void);
extern "C" void func_0098C4D0(void);
extern "C" void func_0098CBC0(void);
extern "C" void func_0098CC40(void);
extern "C" void func_0098CE50(void);
extern "C" void func_00991C00(void);
extern "C" void func_00993B40(void);
extern "C" void func_009968C0(void);
#pragma schedule off
extern "C" asm void BossEggLancer_CStateSpawn_vfunc05_LANCER(void) {
    addiu sp, sp, -0x190
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    lw v1, 0x68(s2)
    daddu s1, v0, zero
    addiu v0, zero, 0x4
    beql v1, v0, L0098C104
    lwc1 $f3, 0x128(s2)
    addiu v0, zero, 0x3
    beql v1, v0, L0098BF94
    lwc1 $f1, 0x124(s2)
    addiu v0, zero, 0x2
    beq v1, v0, L0098BE64
    nop
    addiu v0, zero, 0x1
    beql v1, v0, L0098BDB4
    lwc1 $f1, 0x124(s2)
    beql v1, zero, L0098BD08
    lwc1 $f1, 0x124(s2)
    b L0098C150
    nop
    lwc1 $f1, 0x124(s2)
L0098BD08:
    lwc1 $f0, 0x128(s2)
    c.lt.s $f1, $f0
    bc1tl L0098C298
    lw a0, 0x5C(s2)
    lwc1 $f0, 0x78(s2)
    lui v0, 0x3F80
    addiu a0, sp, 0x100
    addiu a1, s2, 0xB0
    addiu a2, s2, 0x80
    swc1 $f0, 0xA0(s2)
    sw v0, 0xA4(s2)
    lwc1 $f0, 0x74(s2)
    swc1 $f0, 0xA8(s2)
    jal func_00985EE0
    sw zero, 0xAC(s2)
    lui v1, 0x87
    lui v0, 0x3F80
    addiu v1, v1, -0x23D8
    addiu a0, sp, 0xF0
    sw v1, 0x10C(sp)
    addiu a1, s2, 0xD0
    sw zero, 0xC0(s2)
    addiu a2, s2, 0x90
    sw v0, 0xC4(s2)
    jal func_00985EE0
    sw zero, 0xC8(s2)
    lui v0, 0x87
    lui v1, 0x3FC0
    addiu v0, v0, -0x23D8
    sw v0, 0xFC(sp)
    lwc1 $f0, -0x7A94(gp)
    sw zero, 0xE0(s2)
    addiu v0, zero, 0x1
    swc1 $f0, 0xE4(s2)
    sw zero, 0xE8(s2)
    sw zero, 0x124(s2)
    sw v1, 0x128(s2)
    sw v0, 0x60(s2)
    lw v0, 0x68(s2)
    addiu v0, v0, 0x1
    b L0098C294
    sw v0, 0x68(s2)
    lwc1 $f1, 0x124(s2)
L0098BDB4:
    lwc1 $f0, 0x128(s2)
    c.lt.s $f1, $f0
    bc1t L0098C294
    nop
    lwc1 $f0, 0x78(s2)
    lui v1, 0x4000
    lui v0, 0x42B4
    addiu a0, sp, 0xE0
    addiu a1, s2, 0xB0
    addiu a2, s2, 0x80
    swc1 $f0, 0xA0(s2)
    sw v1, 0xA4(s2)
    lwc1 $f0, 0x74(s2)
    swc1 $f0, 0xA8(s2)
    jal func_00985EE0
    sw v0, 0xAC(s2)
    lui v0, 0x87
    lui v1, 0x3F00
    addiu v0, v0, -0x23D8
    addiu a0, sp, 0xD0
    sw v0, 0xEC(sp)
    addiu a1, s2, 0xD0
    lui v0, 0x4000
    sw v1, 0xC0(s2)
    sw v0, 0xC4(s2)
    addiu a2, s2, 0x90
    jal func_00985EE0
    sw zero, 0xC8(s2)
    lui v1, 0x87
    lui v0, 0x3F80
    addiu v1, v1, -0x23D8
    sw v1, 0xDC(sp)
    lwc1 $f1, -0x7A90(gp)
    sw v0, 0xE0(s2)
    lwc1 $f0, -0x7EFC(gp)
    swc1 $f1, 0xE4(s2)
    sw zero, 0xE8(s2)
    sw zero, 0x124(s2)
    sw v0, 0x128(s2)
    swc1 $f0, 0x120(s2)
    lw v0, 0x68(s2)
    addiu v0, v0, 0x1
    b L0098C294
    sw v0, 0x68(s2)
L0098BE64:
    lui v0, 0x87
    addiu a0, sp, 0x150
    addiu v0, v0, -0x2510
    sw zero, 0x140(sp)
    sw v0, 0x14C(sp)
    lui v0, 0x87
    addiu v0, v0, -0x23D8
    jal func_001F94C0
    sw v0, 0x15C(sp)
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    lw t9, 0x1C(v0)
    daddu a0, v0, zero
    lw t9, 0xD0(t9)
    jalr ra, t9
    addiu a1, sp, 0x140
    lbu v0, 0x164(sp)
    bnez v0, L0098BF74
    nop
    lwc1 $f0, 0x78(s2)
    addiu a0, sp, 0xC0
    addiu a1, s2, 0xB0
    addiu a2, s2, 0x80
    swc1 $f0, 0xA0(s2)
    lwc1 $f0, 0x78(s2)
    swc1 $f0, 0xA4(s2)
    lwc1 $f0, 0x74(s2)
    swc1 $f0, 0xA8(s2)
    lwc1 $f0, 0x74(s2)
    jal func_00985EE0
    swc1 $f0, 0xAC(s2)
    lui v0, 0x87
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x23D8
    addiu a1, s2, 0xC0
    sw v0, 0xCC(sp)
    jal func_00985EE0
    addiu a2, s2, 0x80
    lui v0, 0x87
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x23D8
    addiu a1, s2, 0xD0
    sw v0, 0xBC(sp)
    jal func_00985EE0
    addiu a2, s2, 0x90
    lui v0, 0x87
    addiu a0, sp, 0x90
    addiu v0, v0, -0x23D8
    addiu a1, s2, 0xE0
    sw v0, 0xAC(sp)
    jal func_00985EE0
    addiu a2, s2, 0x90
    lui v1, 0x87
    lui v0, 0x4000
    addiu v1, v1, -0x23D8
    daddu a1, zero, zero
    sw v1, 0x9C(sp)
    mtc1 zero, $f12
    sw zero, 0x124(s2)
    sw v0, 0x128(s2)
    lw a0, 0x5C(s2)
    jal func_00447FE0
    daddu a2, zero, zero
    lw v0, 0x68(s2)
    addiu v0, v0, 0x1
    sw v0, 0x68(s2)
L0098BF74:
    lui v1, 0x87
    lui v0, 0x87
    addiu v1, v1, -0x23D8
    addiu v0, v0, -0x24B0
    sw v1, 0x15C(sp)
    b L0098C294
    sw v0, 0x14C(sp)
    lwc1 $f1, 0x124(s2)
L0098BF94:
    lwc1 $f0, 0x128(s2)
    c.lt.s $f1, $f0
    bc1t L0098C294
    nop
    addiu v1, zero, 0x1
    lui v0, 0x40C0
    sw v1, 0x6C(s2)
    lwc1 $f1, -0x7AA4(gp)
    sw v0, 0xA0(s2)
    lui v1, 0xC000
    sw v0, 0xA4(s2)
    lwc1 $f0, -0x7A90(gp)
    sw v1, 0xB0(s2)
    lui v0, 0x4040
    swc1 $f1, 0xB4(s2)
    addiu a0, sp, 0x80
    sw zero, 0xB8(s2)
    addiu a1, s2, 0xE0
    sw v1, 0xC0(s2)
    addiu a2, s2, 0xD0
    swc1 $f1, 0xC4(s2)
    sw v0, 0xC8(s2)
    sw zero, 0xD0(s2)
    swc1 $f0, 0xD4(s2)
    jal func_00985EE0
    sw zero, 0xD8(s2)
    lui v0, 0x87
    lui a1, 0x7C
    addiu v0, v0, -0x23D8
    addiu a0, sp, 0x70
    sw v0, 0x8C(sp)
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x7C(sp)
    lui v0, 0x3FC0
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, zero, zero
    jal func_009876C0
    addiu a2, sp, 0x70
    lui v1, 0x87
    lui v0, 0x3F80
    addiu v1, v1, -0x23D8
    addiu a0, sp, 0x60
    sw v1, 0x7C(sp)
    addiu a2, s1, 0x520
    lwc1 $f0, 0x110C(s1)
    swc1 $f0, 0xF0(s2)
    sw zero, 0xF4(s2)
    sw zero, 0x124(s2)
    sw v0, 0x128(s2)
    lw v0, -0x5028(gp)
    jal func_009865E0
    addiu a1, v0, 0xD0
    daddu a1, s1, zero
    addiu a0, sp, 0x50
    jal func_00987EC0
    addiu a2, sp, 0x60
    addiu a0, s2, 0x90
    jal func_001F92E0
    addiu a1, sp, 0x50
    lui v1, 0x87
    lui v0, 0x87
    addiu v1, v1, -0x23D8
    addiu v0, v0, -0x2540
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    sw v1, 0x5C(sp)
    daddu a2, zero, zero
    sw v1, 0x6C(sp)
    sw v0, 0x13C(sp)
    jal func_001ED790
    sw zero, 0x130(sp)
    lw t9, 0x1C(v0)
    daddu a0, v0, zero
    lw t9, 0xBC(t9)
    jalr ra, t9
    addiu a1, sp, 0x130
    lw a0, 0x5C(s2)
    lui v0, 0x4352
    mtc1 v0, $f0
    lwc1 $f1, 0x74(a0)
    jal func_00447460
    sub.s $f12, $f0, $f1
    lw v1, 0x68(s2)
    lui v0, 0x87
    addiu v0, v0, -0x24B0
    addiu v1, v1, 0x1
    sw v1, 0x68(s2)
    b L0098C294
    sw v0, 0x13C(sp)
    lwc1 $f3, 0x128(s2)
L0098C104:
    lwc1 $f2, 0x124(s2)
    c.lt.s $f2, $f3
    bc1tl L0098C130
    lwc1 $f1, 0xF0(s2)
    lwc1 $f0, 0xF4(s2)
    swc1 $f0, 0x110C(s1)
    lw v0, 0x68(s2)
    addiu v0, v0, 0x1
    b L0098C294
    sw v0, 0x68(s2)
    lwc1 $f1, 0xF0(s2)
L0098C130:
    lwc1 $f0, 0xF4(s2)
    sub.s $f0, $f0, $f1
    mul.s $f0, $f2, $f0
    div.s $f0, $f0, $f3
    nop
    add.s $f0, $f1, $f0
    b L0098C294
    swc1 $f0, 0x110C(s1)
L0098C150:
    jal func_0038A810
    nop
    beqz v0, L0098C294
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    beql v0, zero, L0098C1B4
    daddu a0, s2, zero
    lui v1, 0x87
    sw zero, 0x110(sp)
    addiu v1, v1, -0x2500
    daddu a0, v0, zero
    sw v1, 0x11C(sp)
    addiu v1, zero, 0x1
    sb v1, 0x120(sp)
    lw t9, 0x1C(v0)
    lw t9, 0x1AC(t9)
    jalr ra, t9
    addiu a1, sp, 0x110
    lui v0, 0x87
    addiu v0, v0, -0x24B0
    sw v0, 0x11C(sp)
    daddu a0, s2, zero
L0098C1B4:
    jal func_0098CBC0
    nop
    daddu a0, s1, zero
    daddu a1, zero, zero
    jal func_00986DC0
    sw zero, 0x9E4(s1)
    lui a2, 0x7C
    addiu a0, sp, 0x40
    addiu a1, s1, 0xAD0
    addiu a2, a2, 0x2DD0
    jal func_00985EE0
    sw zero, 0xAE0(s1)
    lui v0, 0x87
    addiu v0, v0, -0x23D8
    sw v0, 0x4C(sp)
    lui v0, 0x9A
    lw a1, -0x2FD0(v0)
    jal func_00993B40
    addiu a0, sp, 0x180
    mtc1 zero, $f12
    addiu a0, sp, 0x178
    addiu a1, s1, 0xA60
    jal func_001620C0
    addiu a2, sp, 0x180
    lw s0, 0x17C(sp)
    beql s0, zero, L0098C264
    addiu a0, sp, 0x180
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0098C260
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0098C260
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0098C260:
    addiu a0, sp, 0x180
L0098C264:
    jal func_009968C0
    addiu a1, zero, -0x1
    lw v1, 0x64(s2)
    bnel v1, zero, L0098C2E0
    ld ra, 0x30(sp)
    sw zero, 0x1108(s1)
    lw a0, 0x1100(s1)
    jal func_00991C00
    daddu a1, zero, zero
    sw v0, 0x1104(s1)
    b L0098C2DC
    nop
L0098C294:
    lw a0, 0x5C(s2)
L0098C298:
    jal func_00447460
    lwc1 $f12, 0x120(s2)
    jal func_0098C310
    daddu a0, s2, zero
    jal func_0098CC40
    daddu a0, s2, zero
    jal func_0098C4D0
    daddu a0, s2, zero
    jal func_0098CE50
    daddu a0, s2, zero
    jal func_001640A0
    daddu a0, s2, zero
    jal func_001EC4E0
    mov.s $f12, $f0
    lwc1 $f1, 0x124(s2)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x124(s2)
L0098C2DC:
    ld ra, 0x30(sp)
L0098C2E0:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on

