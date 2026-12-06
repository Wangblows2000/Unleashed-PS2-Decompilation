/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E880(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170A40(void);
extern "C" void func_001733F0(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_00184210(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001873A0(void);
extern "C" void func_00189030(void);
extern "C" void func_00189070(void);
extern "C" void func_001D8920(void);
extern "C" void func_001E5890(void);
extern "C" void CSonicContext_GetForwardPathController(void);
extern "C" void func_001E6A40(void);
extern "C" void func_001E6A60(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9510(void);
extern "C" void func_001F9760(void);
extern "C" void func_0042EA30(void);
extern "C" void func_0042F0F0(void);
extern "C" void func_0042FD00(void);
#pragma schedule off
extern "C" asm void func_0042E0A0(void) {
    addiu sp, sp, -0x3B0
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s3, v0, zero
    addiu a1, zero, 0x5
    jal func_001856C0
    daddu a0, s3, zero
    bnel v0, zero, L0042E0F4
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_001856D0
    addiu a1, zero, 0x5
    daddu a0, s3, zero
L0042E0F4:
    jal func_0017F480
    nop
    mov.s $f12, $f0
    daddu a0, s3, zero
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, -0x5F08(gp)
    jal func_001873A0
    mul.s $f13, $f1, $f0
    jal func_00184210
    daddu a0, s3, zero
    mov.s $f12, $f0
    jal func_0042F0F0
    daddu a0, s4, zero
    jal func_001E6A40
    daddu a0, s3, zero
    daddu s0, v0, zero
    jal func_001D8920
    daddu a0, s3, zero
    lui v0, 0x85
    addiu a0, sp, 0x390
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x39C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x38C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x370
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x37C(sp)
    daddu a0, s3, zero
    addiu a1, sp, 0x390
    addiu a2, sp, 0x380
    addiu a3, sp, 0x370
    addiu t0, sp, 0x3AC
    jal func_001E6A60
    addiu t1, sp, 0x3A8
    lw v1, 0x10(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L0042E8F0
    addiu a0, sp, 0x250
    addiu a0, sp, 0x360
    jal func_00183250
    daddu a1, s3, zero
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x35C(sp)
    daddu a0, s3, zero
    jal func_001856C0
    addiu a1, zero, 0x2D
    beql v0, zero, L0042E1F8
    daddu a0, s3, zero
    addiu a0, sp, 0x240
    addiu a1, sp, 0x350
    jal func_000DB420
    addiu a2, sp, 0x360
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0042E210
    sw v0, 0x24C(sp)
L0042E1F8:
    jal func_0016E880
    addiu a1, sp, 0x350
    lui v0, 0x4040
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x350
L0042E210:
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    addiu s2, s0, 0xA8
    jal func_001F94C0
    sw v0, 0x34C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x33C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x320
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x32C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x31C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x300
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x30C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2DC(sp)
    addiu a0, sp, 0x2C0
    jal func_0016DE60
    daddu a1, s3, zero
    lw s1, 0x0(s2)
    lw t9, 0x0(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    daddu s5, v0, zero
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    daddu a1, s5, zero
    mov.s $f12, $f0
    daddu a0, s1, zero
    addiu a2, sp, 0x340
    addiu a3, sp, 0x320
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x310
    lbu v0, 0xCA(s4)
    beql v0, zero, L0042E338
    lwc1 $f0, 0x344(sp)
    addiu a0, sp, 0x230
    addiu a1, s4, 0xD0
    jal func_000DB420
    addiu a2, sp, 0x310
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(sp)
    lwc1 $f0, 0x344(sp)
L0042E338:
    lui v0, 0x4120
    mtc1 v0, $f12
    addiu a0, sp, 0x220
    mtc1 zero, $f13
    daddu a1, s4, zero
    swc1 $f0, 0x2C4(sp)
    daddu a2, s2, zero
    jal func_0042EA30
    addiu a3, zero, 0x2
    addiu a0, sp, 0x210
    addiu a1, sp, 0x340
    jal func_000DB420
    addiu a2, sp, 0x220
    lui v1, 0x85
    lui v0, 0x4120
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x200
    mtc1 v0, $f12
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
    daddu a1, s4, zero
    daddu a2, s2, zero
    addiu a3, zero, 0x2
    jal func_0042EA30
    mov.s $f13, $f12
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0x200
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x330
    sw v0, 0x1FC(sp)
    addiu a2, sp, 0x340
    jal func_000ED2F0
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x310
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    sw zero, 0x314(sp)
    sw v0, 0x1DC(sp)
    jal Vec3_Normalize
    sw v0, 0x1EC(sp)
    lui v0, 0x3F00
    addiu a0, sp, 0x1C0
    mtc1 v0, $f12
    addiu a1, s4, 0xD0
    jal func_001F9510
    addiu a2, sp, 0x310
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x310
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x360
    sw v0, 0x1BC(sp)
    jal func_001F9300
    sw v0, 0x1CC(sp)
    lwc1 $f1, 0x20(s0)
    c.lt.s $f0, $f1
    bc1f L0042E450
    mov.s $f20, $f0
    mov.s $f20, $f1
L0042E450:
    lw s1, 0x0(s2)
    jal func_0017F480
    daddu a0, s3, zero
    lw t9, 0x0(s1)
    mul.s $f12, $f20, $f0
    lw t9, 0x1C(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw a1, 0x0(s2)
    jal func_0042FD00
    daddu a0, s4, zero
    beql v0, zero, L0042E5D4
    lw s1, 0x0(s2)
    lw s1, 0x0(s2)
    lw t9, 0x0(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    daddu s5, v0, zero
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    daddu a1, s5, zero
    mov.s $f12, $f0
    daddu a0, s1, zero
    addiu a2, sp, 0x300
    addiu a3, sp, 0x2E0
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x2D0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x300
    jal func_001F9760
    sw v0, 0x1AC(sp)
    lui v0, 0x41F0
    daddu a0, s3, zero
    mtc1 v0, $f12
    addiu a1, sp, 0x1A0
    addiu a2, s0, 0xA8
    jal CSonicContext_GetForwardPathController
    addiu a3, sp, 0x3A4
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    bnez v1, L0042E56C
    sw v0, 0x1AC(sp)
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s3, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    sw v1, 0x2FC(sp)
    sw v1, 0x30C(sp)
    sw v1, 0x31C(sp)
    sw v1, 0x32C(sp)
    sw v1, 0x33C(sp)
    sw v1, 0x34C(sp)
    sw v1, 0x35C(sp)
    sw v1, 0x36C(sp)
    sw v1, 0x37C(sp)
    sw v1, 0x38C(sp)
    b L0042EA04
    sw v1, 0x39C(sp)
L0042E56C:
    lw v1, 0xA0(s0)
    lw v0, 0x3A4(sp)
    bne v1, v0, L0042E5D0
    nop
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s3, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    sw v1, 0x2FC(sp)
    sw v1, 0x30C(sp)
    sw v1, 0x31C(sp)
    sw v1, 0x32C(sp)
    sw v1, 0x33C(sp)
    sw v1, 0x34C(sp)
    sw v1, 0x35C(sp)
    sw v1, 0x36C(sp)
    sw v1, 0x37C(sp)
    sw v1, 0x38C(sp)
    b L0042EA04
    sw v1, 0x39C(sp)
L0042E5D0:
    lw s1, 0x0(s2)
L0042E5D4:
    lw t9, 0x0(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    daddu s5, v0, zero
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    daddu a1, s5, zero
    mov.s $f12, $f0
    daddu a0, s1, zero
    addiu a2, sp, 0x300
    addiu a3, sp, 0x2E0
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x2D0
    lui v0, 0x4120
    addiu a0, sp, 0x190
    mtc1 v0, $f12
    daddu a1, s4, zero
    mtc1 zero, $f13
    daddu a2, s2, zero
    jal func_0042EA30
    addiu a3, zero, 0x2
    addiu a0, sp, 0x180
    addiu a1, sp, 0x300
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v1, 0x85
    lui v0, 0x4120
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x170
    mtc1 v0, $f12
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    daddu a1, s4, zero
    daddu a2, s2, zero
    addiu a3, zero, 0x2
    jal func_0042EA30
    mov.s $f13, $f12
    addiu a0, sp, 0x160
    addiu a1, sp, 0x2F0
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2F0
    sw v0, 0x16C(sp)
    addiu a2, sp, 0x300
    jal func_000ED2F0
    sw v0, 0x17C(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x2D0
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    sw zero, 0x2D4(sp)
    sw v0, 0x14C(sp)
    jal Vec3_Normalize
    sw v0, 0x15C(sp)
    lui v0, 0x3F00
    addiu a0, sp, 0x130
    mtc1 v0, $f12
    addiu a1, sp, 0x310
    jal func_001F9510
    addiu a2, sp, 0x2D0
    addiu a0, sp, 0x120
    addiu a1, sp, 0x2D0
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x320
    sw v0, 0x12C(sp)
    addiu a2, sp, 0x310
    jal func_001F9310
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x2B0
    jal func_001F93C0
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    lbu v0, 0xCA(s4)
    beql v0, zero, L0042E778
    lwc1 $f0, -0x48E8(gp)
    addiu a0, sp, 0x100
    addiu a1, sp, 0x2C0
    jal func_000ED2F0
    addiu a2, sp, 0x340
    addiu a0, sp, 0x2B0
    jal func_001F9300
    addiu a1, sp, 0x100
    lui v0, 0x85
    swc1 $f0, 0xCC(s4)
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    b L0042E77C
    sb zero, 0xCA(s4)
L0042E778:
    swc1 $f0, 0xCC(s4)
L0042E77C:
    addiu a0, sp, 0x2B0
    jal func_001F9300
    addiu a1, sp, 0x350
    mov.s $f20, $f0
    jal func_0017F480
    daddu a0, s3, zero
    mul.s $f1, $f20, $f0
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x2E0
    addiu a2, sp, 0x2D0
    lwc1 $f0, 0xCC(s4)
    add.s $f0, $f0, $f1
    jal func_001F9310
    swc1 $f0, 0xCC(s4)
    addiu a0, sp, 0x2A0
    jal func_001F93C0
    addiu a1, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    lwc1 $f12, 0xCC(s4)
    jal func_0016F6D0
    addiu a1, sp, 0x2A0
    addiu a0, sp, 0x290
    addiu a1, sp, 0x300
    jal func_000ED300
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x290
    sw v0, 0xEC(sp)
    jal func_000ED2F0
    addiu a2, sp, 0x2C0
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x270
    jal func_0016F6F0
    addiu a1, sp, 0x280
    addiu a0, sp, 0x2E0
    jal func_001F9300
    addiu a1, sp, 0x360
    mov.s $f12, $f0
    addiu a0, sp, 0x260
    jal func_0016F6D0
    addiu a1, sp, 0x2E0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0x260
    daddu a0, s3, zero
    jal func_001832D0
    addiu a1, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0xD0
    sw v0, 0xDC(sp)
    jal func_000DB420
    addiu a2, sp, 0x310
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    lwc1 $f0, 0xCC(s4)
    swc1 $f0, -0x48E8(gp)
    lw a0, 0x0(s2)
    lw t9, 0x0(a0)
    lw t9, 0x28(t9)
    jalr ra, t9
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    swc1 $f0, -0x48E4(gp)
    sw v0, 0x26C(sp)
    sw v0, 0x27C(sp)
    sw v0, 0x28C(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
    sw v0, 0x2DC(sp)
    sw v0, 0x2EC(sp)
    sw v0, 0x2FC(sp)
    sw v0, 0x30C(sp)
    sw v0, 0x31C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
    sw v0, 0x35C(sp)
    b L0042E988
    sw v0, 0x36C(sp)
L0042E8F0:
    jal func_00183250
    daddu a1, s3, zero
    addiu a0, sp, 0x370
    jal func_001F9300
    addiu a1, sp, 0x250
    lwc1 $f1, 0x20(s0)
    c.lt.s $f0, $f1
    bc1f L0042E97C
    nop
    addiu a0, sp, 0x370
    jal func_001F9300
    addiu a1, sp, 0x250
    mov.s $f12, $f0
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0x370
    addiu a0, sp, 0x250
    jal func_001F92F0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    lwc1 $f12, 0x20(s0)
    jal func_0016F6D0
    addiu a1, sp, 0x370
    addiu a0, sp, 0x250
    jal func_001F92E0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x250
    jal func_001832D0
    sw v0, 0xAC(sp)
L0042E97C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x25C(sp)
L0042E988:
    lw v1, 0x0(s0)
    addiu v0, zero, 0x3
    bne v1, v0, L0042E9E8
    nop
    jal func_00182E50
    daddu a0, s3, zero
    beqz v0, L0042E9E8
    nop
    addiu a0, sp, 0x90
    jal func_0016FF70
    addiu a1, sp, 0x380
    jal func_00189030
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x80
    jal func_0016F6D0
    addiu a1, sp, 0x90
    daddu a0, s3, zero
    jal func_00189070
    addiu a1, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
L0042E9E8:
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
    jal func_001733F0
    sw v0, 0x39C(sp)
L0042EA04:
    ld ra, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x3B0
}
#pragma schedule on

