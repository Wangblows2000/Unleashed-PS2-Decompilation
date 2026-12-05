/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00168CE0(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183560(void);
extern "C" void func_001856C0(void);
extern "C" void func_001D8930(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
#pragma schedule off
extern "C" asm void func_00241D30(void) {
    addiu sp, sp, -0x270
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    mov.s $f21, $f12
    jal func_00168CE0
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    lui a1, 0x7C
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x26C(sp)
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x2D
    bnez v0, L002421F4
    nop
    addiu a0, sp, 0x250
    jal func_0016DE60
    daddu a1, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x24C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x23C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x22C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x21C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x20C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1FC(sp)
    lui a2, 0x7C
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x210
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    daddu a1, zero, zero
    sw v0, 0x1AC(sp)
    addiu a2, sp, 0x240
    lw t9, 0x0(s3)
    addiu a3, sp, 0x230
    lw t9, 0x38(t9)
    jalr ra, t9
    addiu t0, sp, 0x220
    jal func_00168CE0
    daddu a0, s4, zero
    jal func_001D8930
    daddu a0, v0, zero
    beql v0, zero, L00241EB4
    addiu a0, sp, 0x190
    lbu v0, 0x61(s4)
    beqz v0, L00241EB0
    nop
    addiu a0, sp, 0xA0
    jal func_0016FF70
    addiu a1, sp, 0x230
    addiu a0, sp, 0x90
    addiu a1, sp, 0x230
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
L00241EB0:
    addiu a0, sp, 0x190
L00241EB4:
    addiu a1, sp, 0x240
    jal func_000ED2F0
    addiu a2, sp, 0x250
    jal func_001F93A0
    addiu a0, sp, 0x190
    lui v0, 0x85
    addiu s0, zero, 0x1
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    b L00242008
    sw v0, 0x19C(sp)
L00241EE0:
    daddu a0, s3, zero
    daddu a1, s0, zero
    addiu a2, sp, 0x210
    addiu a3, sp, 0x200
    lw t9, 0x38(t9)
    jalr ra, t9
    addiu t0, sp, 0x1F0
    jal func_00168CE0
    daddu a0, s4, zero
    jal func_001D8930
    daddu a0, v0, zero
    beql v0, zero, L00241F50
    addiu a0, sp, 0x180
    lbu v0, 0x61(s4)
    beqz v0, L00241F4C
    nop
    addiu a0, sp, 0x80
    jal func_0016FF70
    addiu a1, sp, 0x200
    addiu a0, sp, 0x70
    addiu a1, sp, 0x200
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
L00241F4C:
    addiu a0, sp, 0x180
L00241F50:
    addiu a1, sp, 0x210
    jal func_000ED2F0
    addiu a2, sp, 0x250
    jal func_001F93A0
    addiu a0, sp, 0x180
    c.le.s $f20, $f0
    bc1f L00241F74
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00241F74:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00242004
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x240
    jal func_000DB420
    addiu a2, sp, 0x210
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x230
    sw v0, 0x17C(sp)
    jal func_000DB420
    addiu a2, sp, 0x200
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x220
    sw v0, 0x16C(sp)
    jal func_000DB420
    addiu a2, sp, 0x1F0
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    sw v0, 0x15C(sp)
    jal func_000ED2F0
    addiu a2, sp, 0x250
    jal func_001F93A0
    addiu a0, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    sw v0, 0x14C(sp)
L00242004:
    addiu s0, s0, 0x1
L00242008:
    lw t9, 0x0(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    sltu v0, s0, v0
    bnel v0, zero, L00241EE0
    lw t9, 0x0(s3)
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x130
    addiu a1, sp, 0x230
    jal func_001F9310
    addiu a2, sp, 0x220
    addiu a0, sp, 0x120
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x250
    sw v0, 0x12C(sp)
    addiu a2, sp, 0x240
    jal func_000ED2F0
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x1D0
    jal func_001F9300
    addiu a1, sp, 0x1E0
    mul.s $f1, $f0, $f21
    lui v0, 0x3F80
    mov.s $f20, $f0
    abs.s $f0, $f1
    mtc1 v0, $f21
    nop
    c.lt.s $f21, $f0
    bc1fl L002420A8
    mov.s $f21, $f0
L002420A8:
    addiu a0, sp, 0x110
    jal func_0016FF70
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x110
    jal func_0016F6D0
    mov.s $f12, $f20
    abs.s $f20, $f20
    lui v0, 0x85
    c.lt.s $f20, $f21
    addiu v0, v0, -0x5D40
    bc1f L002420E4
    sw v0, 0x11C(sp)
    b L002420EC
    addiu a0, sp, 0x100
L002420E4:
    mov.s $f20, $f21
    addiu a0, sp, 0x100
L002420EC:
    jal func_001F93C0
    addiu a1, sp, 0x1C0
    mov.s $f12, $f20
    addiu a0, sp, 0xF0
    jal func_0016F6D0
    addiu a1, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1C0
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    lwc1 $f12, -0x7D40(gp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    jal func_0016F6F0
    sw v0, 0x10C(sp)
    addiu a0, sp, 0x260
    jal func_001F92E0
    addiu a1, sp, 0xD0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    jal func_00183560
    sw v0, 0xDC(sp)
    beqz s2, L002421C4
    nop
    addiu a0, sp, 0x1B0
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0xC0
    jal func_001F93C0
    addiu a1, sp, 0x230
    lwc1 $f12, -0x7D3C(gp)
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0xC0
    lwc1 $f1, 0x244(sp)
    lui v0, 0x85
    lwc1 $f0, 0xB4(sp)
    addiu v0, v0, -0x5D40
    daddu a0, s1, zero
    sw v0, 0xBC(sp)
    addiu a1, sp, 0x1B0
    sw v0, 0xCC(sp)
    add.s $f0, $f1, $f0
    jal func_0016DE50
    swc1 $f0, 0x1B4(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1BC(sp)
L002421C4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1EC(sp)
    sw v1, 0x1FC(sp)
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
    sw v1, 0x23C(sp)
    sw v1, 0x24C(sp)
    sw v1, 0x25C(sp)
L002421F4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x26C(sp)
    ld ra, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x270
}
#pragma schedule on

