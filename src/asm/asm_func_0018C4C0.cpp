/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00183250(void);
extern "C" void func_00189010(void);
extern "C" void func_0018F5B0(void);
extern "C" void func_001904B0(void);
extern "C" void func_00190510(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA620(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0018C4C0(void) {
    addiu sp, sp, -0x2B0
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, t0, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    sltiu v1, s3, 0x1A
    sq s0, 0x10(sp)
    daddu s2, a2, zero
    swc1 $f20, 0x0(sp)
    bnez v1, L0018C520
    daddu s1, a3, zero
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F30
    jal func_0067B560
    nop
L0018C520:
    ld v1, 0xD60(s4)
    addiu a0, zero, 0x1
    dsllv s0, a0, s3
    and v1, v1, s0
    bnel v1, zero, L0018C9D4
    ld ra, 0x70(sp)
    lui v0, 0x88
    sll v1, s3, 4
    addiu v0, v0, -0x80
    daddu a1, s5, zero
    addiu a0, sp, 0x290
    jal func_001FA620
    addu a2, v0, v1
    lw a0, 0x114(s4)
    addiu a1, sp, 0x2AC
    addiu a2, sp, 0x2A8
    jal func_00167510
    addiu a3, zero, 0x58
    beql v0, zero, L0018C580
    lwc1 $f1, -0x5124(gp)
    jal func_00167660
    lw a0, 0x2AC(sp)
    lwc1 $f1, 0x2A8(sp)
    mul.s $f1, $f1, $f0
L0018C580:
    lui v0, 0x3F00
    addiu a0, sp, 0x280
    mtc1 v0, $f0
    addiu a1, sp, 0x290
    jal func_0016F6D0
    mul.s $f12, $f0, $f1
    lwc1 $f20, 0x3D0(s4)
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L0018C5B4
    mov.s $f20, $f0
L0018C5B4:
    daddu a1, s2, zero
    addiu a0, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0x280
    addiu a0, sp, 0x1E0
    daddu a1, s1, zero
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x270
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    daddu a1, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1D0
    mov.s $f12, $f20
    sw v0, 0x1EC(sp)
    jal func_0016F6D0
    sw v0, 0x1FC(sp)
    lui v0, 0x4080
    addiu a0, sp, 0x1C0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x1D0
    addiu a0, sp, 0x260
    addiu a1, sp, 0x270
    jal func_000ED2F0
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    daddiu s2, zero, 0x1
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    jal func_001F94C0
    sw v0, 0x23C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x24C(sp)
    daddu a0, s4, zero
    addiu a1, sp, 0x230
    addiu a2, sp, 0x270
    jal func_00190510
    addiu a3, sp, 0x260
    beqz v0, L0018C8E0
    nop
    lw a1, 0x250(sp)
    jal func_001904B0
    daddu a0, s4, zero
    bnez v0, L0018C8E0
    nop
    lbu v0, 0x380(s4)
    beql v0, zero, L0018C6B8
    lw a1, 0x250(sp)
    lw a1, 0x250(sp)
    jal func_0018F5B0
    daddu a0, s4, zero
    beqz v0, L0018C6B4
    nop
    b L0018C808
    daddu s2, zero, zero
L0018C6B4:
    lw a1, 0x250(sp)
L0018C6B8:
    jal func_0018F5B0
    daddu a0, s4, zero
    beql v0, zero, L0018C6D0
    addiu a0, sp, 0x220
    b L0018C808
    daddu s2, zero, zero
L0018C6D0:
    jal func_00183250
    daddu a1, s4, zero
    addiu a0, sp, 0x210
    jal func_00189010
    daddu a1, s4, zero
    addiu a0, sp, 0x210
    jal func_001F9300
    addiu a1, sp, 0x220
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L0018C754
    addiu a0, sp, 0x190
    abs.s $f12, $f0
    addiu a0, sp, 0x1B0
    jal func_0016F6D0
    addiu a1, sp, 0x210
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x220
    jal func_000ED300
    addiu a2, sp, 0x1B0
    addiu a0, sp, 0xD0
    addiu a1, s4, 0x130
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
    sb v0, 0x464(s4)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    addiu a0, sp, 0x190
L0018C754:
    jal func_00183250
    daddu a1, s4, zero
    addiu a0, sp, 0x180
    addiu a1, sp, 0x220
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x230
    sw v0, 0x18C(sp)
    jal func_001F93C0
    sw v0, 0x19C(sp)
    addiu a0, sp, 0x200
    jal func_001F9300
    addiu a1, sp, 0x220
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L0018C7F4
    nop
    abs.s $f12, $f0
    addiu a0, sp, 0x170
    jal func_0016F6D0
    addiu a1, sp, 0x200
    addiu a0, sp, 0x160
    addiu a1, sp, 0x220
    jal func_000ED300
    addiu a2, sp, 0x170
    addiu a0, sp, 0xC0
    addiu a1, s4, 0x130
    jal func_000DB420
    addiu a2, sp, 0x160
    lui a0, 0x85
    addiu v1, zero, 0x1
    addiu a0, a0, -0x5D40
    sw a0, 0xCC(sp)
    sb v1, 0x464(s4)
    sw a0, 0x16C(sp)
    sw a0, 0x17C(sp)
L0018C7F4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
L0018C808:
    bnez s2, L0018C8E0
    nop
    addiu v0, zero, 0x1
    lw s1, 0x250(sp)
    sb v0, 0x120(sp)
    addiu a0, sp, 0x130
    lui v0, 0x85
    addiu a1, sp, 0x230
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x13C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    jal func_001F9760
    sw v0, 0x14C(sp)
    sltiu v0, s3, 0x1A
    bnez v0, L0018C878
    sw s1, 0x150(sp)
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F60
    jal func_0067B560
    nop
L0018C878:
    ld v0, 0xD60(s4)
    sll s1, s3, 6
    addu s5, s1, s4
    addiu a0, sp, 0xB0
    addiu a1, s5, 0x6F0
    addiu a2, sp, 0x130
    or v0, v0, s0
    sd v0, 0xD60(s4)
    lbu v0, 0x120(sp)
    jal func_000DB420
    sb v0, 0x6E0(s5)
    lui v0, 0x85
    addiu a1, s5, 0x700
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xA0
    sw v0, 0xBC(sp)
    jal func_000DB420
    addiu a2, sp, 0x140
    lui a1, 0x85
    lw a0, 0x150(sp)
    addiu a1, a1, -0x5D40
    daddu v1, s5, zero
    sw a1, 0xAC(sp)
    sw a0, 0x710(v1)
    sw a1, 0x14C(sp)
    sw a1, 0x13C(sp)
L0018C8E0:
    beqz s2, L0018C9B0
    nop
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    lui a1, 0x7C
    sw v1, 0xFC(sp)
    addiu a0, sp, 0x100
    sw v0, 0xF4(sp)
    addiu a1, a1, 0x2DD0
    sw v1, 0x10C(sp)
    sb zero, 0xE0(sp)
    sw zero, 0xF0(sp)
    jal func_001F9760
    sw zero, 0xF8(sp)
    sltiu v0, s3, 0x1A
    bnez v0, L0018C948
    sw zero, 0x110(sp)
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F60
    jal func_0067B560
    nop
L0018C948:
    ld v0, 0xD60(s4)
    sll s2, s3, 6
    addu s1, s2, s4
    addiu a0, sp, 0x90
    addiu a1, s1, 0x6F0
    addiu a2, sp, 0xF0
    or v0, v0, s0
    sd v0, 0xD60(s4)
    lbu v0, 0xE0(sp)
    jal func_000DB420
    sb v0, 0x6E0(s1)
    lui v0, 0x85
    addiu a1, s1, 0x700
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x80
    sw v0, 0x9C(sp)
    jal func_000DB420
    addiu a2, sp, 0x100
    lui a1, 0x85
    lw a0, 0x110(sp)
    addiu a1, a1, -0x5D40
    daddu v1, s1, zero
    sw a1, 0x8C(sp)
    sw a0, 0x710(v1)
    sw a1, 0x10C(sp)
    sw a1, 0xFC(sp)
L0018C9B0:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x24C(sp)
    sw v1, 0x23C(sp)
    sw v1, 0x26C(sp)
    sw v1, 0x27C(sp)
    sw v1, 0x28C(sp)
    sw v1, 0x29C(sp)
    ld ra, 0x70(sp)
L0018C9D4:
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x2B0
}
#pragma schedule on

