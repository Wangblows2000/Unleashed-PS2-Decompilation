/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E6F0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183250(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_002D6230(void);
extern "C" void func_003BBFA0(void);
extern "C" void func_003BC0C0(void);
extern "C" void func_003BC5C0(void);
extern "C" void func_003BC670(void);
extern "C" void func_003BC700(void);
extern "C" void func_003BC710(void);
extern "C" void func_003BC720(void);
extern "C" void func_003BC7F0(void);
extern "C" void func_003BC8D0(void);
extern "C" void func_003BC930(void);
extern "C" void func_003BC9A0(void);
extern "C" void __dynamic_cast(void);
#pragma schedule off
extern "C" asm void func_003BB740(void) {
    addiu sp, sp, -0x260
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    daddu s7, a1, zero
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x70(a0)
    beqz v1, L003BBF70
    daddu s4, a0, zero
    jal func_002D6230
    lw a0, 0x20(s4)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, a2, -0x2000
    addiu a3, a3, 0x1BB8
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu s3, v0, zero
    jal func_003BC8D0
    addiu a0, s4, 0x74
    daddu s5, v0, zero
    jal func_003BC700
    addiu a0, s4, 0x74
    lw a0, 0x114(s3)
    daddu s2, v0, zero
    addiu a1, sp, 0x25C
    addiu a2, sp, 0x258
    jal func_00167510
    addiu a3, zero, 0x13D
    beql v0, zero, L003BB858
    lbu a0, -0x4ABC(gp)
    jal func_003BC9A0
    lw a0, 0x25C(sp)
    bltzl v0, L003BB7F8
    srl a0, v0, 1
    mtc1 v0, $f0
    b L003BB810
    cvt.s.w $f2, $f0
L003BB7F8:
    andi v1, v0, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L003BB810:
    lwc1 $f1, 0x258(sp)
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L003BB840
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L003BB858
    andi a0, a0, 0xFF
L003BB840:
    lui v1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v1
    andi a0, a0, 0xFF
L003BB858:
    andi s6, a0, 0xFF
    b L003BB918
    daddu s0, zero, zero
L003BB864:
    jal func_003BC720
    daddu a1, s2, zero
    daddu s1, v0, zero
    sll v0, s2, 1
    addu v1, v0, s2
    lw v0, 0x60(s4)
    sll v1, v1, 4
    lwc1 $f0, 0x0(s7)
    addu a1, v0, v1
    lwc1 $f1, 0x20(a1)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x20(a1)
    lbu v0, 0x1(a1)
    slt at, v0, s6
    beql at, zero, L003BB904
    subu v0, v0, s6
    jal func_003BC700
    addiu a0, s4, 0x74
    bnel s2, v0, L003BB914
    daddu s2, s1, zero
    addiu v1, s5, -0x1
    slt at, s0, v1
    beql at, zero, L003BB8F4
    addiu a0, s4, 0x74
    sll a0, s1, 1
    lw v1, 0x60(s4)
    addu a0, a0, s1
    sll a0, a0, 4
    addu v1, v1, a0
    lbu v1, 0x1(v1)
    bnez v1, L003BB910
    nop
    jal func_003BC670
    addiu a0, s4, 0x74
    b L003BB910
    nop
L003BB8F4:
    jal func_003BC670
    nop
    b L003BB910
    nop
L003BB904:
    daddu a0, s4, zero
    jal func_003BC0C0
    sb v0, 0x1(a1)
L003BB910:
    daddu s2, s1, zero
L003BB914:
    addiu s0, s0, 0x1
L003BB918:
    slt v1, s0, s5
    bnel v1, zero, L003BB864
    addiu a0, s4, 0x74
    lbu v1, 0x6C(s4)
    beql v1, zero, L003BBF74
    ld ra, 0x90(sp)
    jal func_003BC930
    addiu a0, s4, 0x74
    beql v0, zero, L003BB94C
    addiu a0, sp, 0x1C0
    jal func_003BC670
    addiu a0, s4, 0x74
    addiu a0, sp, 0x1C0
L003BB94C:
    jal func_00183250
    daddu a1, s3, zero
    jal func_001F93A0
    addiu a0, sp, 0x1C0
    lui v1, 0x3F80
    mtc1 v1, $f1
    nop
    c.le.s $f0, $f1
    bc1f L003BB978
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L003BB978:
    lui v1, 0x85
    andi a0, a0, 0xFF
    addiu v1, v1, -0x5D40
    beqz a0, L003BBF70
    sw v1, 0x1CC(sp)
    addiu a0, sp, 0x1B0
    jal func_00183250
    daddu a1, s3, zero
    addiu a0, sp, 0x220
    jal func_001F93C0
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_0016E610
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x210
    jal func_001F93C0
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x220
    sw v0, 0x1AC(sp)
    jal func_001F9310
    addiu a2, sp, 0x210
    addiu a0, sp, 0x200
    jal func_001F93C0
    addiu a1, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_0016DE60
    sw v0, 0x19C(sp)
    addiu a0, sp, 0x170
    jal func_0016E6F0
    daddu a1, s3, zero
    addiu a0, sp, 0x160
    jal func_001F93C0
    addiu a1, sp, 0x170
    lwc1 $f12, -0x624C(gp)
    addiu a0, sp, 0x150
    jal func_0016F6D0
    addiu a1, sp, 0x160
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x180
    jal func_000ED300
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu a0, s4, 0x74
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
    jal func_003BC710
    sw v0, 0x18C(sp)
    addiu a0, s4, 0x74
    jal func_003BC7F0
    daddu a1, v0, zero
    addiu v1, zero, -0x1
    beql v0, v1, L003BBAD8
    lwc1 $f12, -0x6254(gp)
    sll a0, v0, 1
    lw v1, 0x60(s4)
    addu v0, a0, v0
    addiu a2, sp, 0x1F0
    sll v0, v0, 4
    addiu a0, sp, 0x140
    addu v0, v1, v0
    jal func_000ED2F0
    addiu a1, v0, 0x10
    jal func_001F93A0
    addiu a0, sp, 0x140
    lui v1, 0x3F00
    mtc1 v1, $f1
    nop
    c.le.s $f0, $f1
    bc1f L003BBAC0
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L003BBAC0:
    lui v1, 0x85
    andi a0, a0, 0xFF
    addiu v1, v1, -0x5D40
    beqz a0, L003BBF58
    sw v1, 0x14C(sp)
    lwc1 $f12, -0x6254(gp)
L003BBAD8:
    addiu a0, sp, 0x130
    jal func_0016F6D0
    addiu a1, sp, 0x220
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0x130
    lui v1, 0x85
    lui v0, 0xA000
    addiu v1, v1, -0x5D40
    ori v0, v0, 0x5
    sw v1, 0x13C(sp)
    addiu a0, sp, 0x120
    sb zero, 0x30(s4)
    addiu a1, s4, 0x40
    sb zero, 0x31(s4)
    addiu a2, sp, 0x1E0
    jal func_000DB420
    sw v0, 0x34(s4)
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x30
    sw v0, 0x12C(sp)
    addiu a2, sp, 0x220
    addiu a3, sp, 0x200
    jal func_003BBFA0
    sw zero, 0x50(s4)
    lui v0, 0x85
    addiu a0, s4, 0x74
    addiu v0, v0, -0x5D40
    jal func_003BC710
    sw v0, 0x1EC(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x110
    sll v1, s0, 1
    lw v0, 0x60(s4)
    addu v1, v1, s0
    addiu a1, sp, 0x220
    sll v1, v1, 4
    jal func_0016FF70
    addu s2, v0, v1
    lwc1 $f12, -0x6250(gp)
    addiu a0, sp, 0x100
    jal func_0016F6D0
    addiu a1, sp, 0x110
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0x100
    lui v0, 0x85
    daddu a1, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, s4, 0x74
    sw v0, 0x10C(sp)
    jal func_003BC7F0
    sw v0, 0x11C(sp)
    slti at, v0, 0x0
    bnel at, zero, L003BBC7C
    lw a0, 0x114(s3)
    sll a0, v0, 1
    lw v1, 0x60(s4)
    addu v0, a0, v0
    addiu a2, sp, 0x1F0
    sll v0, v0, 4
    addiu a0, sp, 0xF0
    addu v0, v1, v0
    jal func_000ED2F0
    addiu a1, v0, 0x10
    jal func_001F93A0
    addiu a0, sp, 0xF0
    mov.s $f20, $f0
    lui v0, 0x85
    lwc1 $f0, -0x6250(gp)
    addiu v0, v0, -0x5D40
    c.lt.s $f20, $f0
    bc1f L003BBC78
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xE0
    jal func_0016FF70
    addiu a1, sp, 0x220
    lui v0, 0x4000
    addiu a0, sp, 0xD0
    mtc1 v0, $f0
    addiu a1, sp, 0xE0
    div.s $f12, $f20, $f0
    nop
    nop
    jal func_0016F6D0
    nop
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
L003BBC78:
    lw a0, 0x114(s3)
L003BBC7C:
    addiu a1, sp, 0x254
    addiu a2, sp, 0x250
    jal func_00167510
    addiu a3, zero, 0x139
    beql v0, zero, L003BBD10
    lbu v1, -0x4ABC(gp)
    jal func_003BC9A0
    lw a0, 0x254(sp)
    bltzl v0, L003BBCB0
    srl v1, v0, 1
    mtc1 v0, $f0
    b L003BBCC8
    cvt.s.w $f2, $f0
L003BBCB0:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L003BBCC8:
    lwc1 $f1, 0x250(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L003BBCF8
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L003BBD10
    andi v1, v1, 0xFF
L003BBCF8:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    andi v1, v1, 0xFF
L003BBD10:
    lw a0, 0x114(s3)
    andi s1, v1, 0xFF
    addiu a1, sp, 0x24C
    addiu a2, sp, 0x248
    jal func_00167510
    addiu a3, zero, 0x13A
    beql v0, zero, L003BBDAC
    lbu v1, -0x4ABC(gp)
    jal func_003BC9A0
    lw a0, 0x24C(sp)
    bltzl v0, L003BBD4C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L003BBD64
    cvt.s.w $f2, $f0
L003BBD4C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L003BBD64:
    lwc1 $f1, 0x248(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L003BBD94
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L003BBDAC
    andi v1, v1, 0xFF
L003BBD94:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    andi v1, v1, 0xFF
L003BBDAC:
    lw a0, 0x114(s3)
    andi s0, v1, 0xFF
    addiu a1, sp, 0x244
    addiu a2, sp, 0x240
    jal func_00167510
    addiu a3, zero, 0x13B
    beql v0, zero, L003BBE48
    lbu v1, -0x4ABC(gp)
    jal func_003BC9A0
    lw a0, 0x244(sp)
    bltzl v0, L003BBDE8
    srl v1, v0, 1
    mtc1 v0, $f0
    b L003BBE00
    cvt.s.w $f2, $f0
L003BBDE8:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L003BBE00:
    lwc1 $f1, 0x240(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L003BBE30
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L003BBE48
    andi v1, v1, 0xFF
L003BBE30:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    andi v1, v1, 0xFF
L003BBE48:
    lw a0, 0x114(s3)
    andi s5, v1, 0xFF
    addiu a1, sp, 0x23C
    addiu a2, sp, 0x238
    jal func_00167510
    addiu a3, zero, 0x13C
    beql v0, zero, L003BBEE4
    lbu a0, -0x4ABC(gp)
    jal func_003BC9A0
    lw a0, 0x23C(sp)
    bltzl v0, L003BBE84
    srl v1, v0, 1
    mtc1 v0, $f0
    b L003BBE9C
    cvt.s.w $f2, $f0
L003BBE84:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L003BBE9C:
    lwc1 $f1, 0x238(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L003BBECC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L003BBEE4
    andi a0, a0, 0xFF
L003BBECC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
    andi a0, a0, 0xFF
L003BBEE4:
    andi v1, s1, 0xFF
    andi v0, s0, 0xFF
    sll v1, v1, 24
    sll v0, v0, 16
    or v1, v1, v0
    sb zero, 0x0(s2)
    andi v0, s5, 0xFF
    sb a0, 0x1(s2)
    sll v0, v0, 8
    addiu a0, sp, 0xA0
    or v0, v0, v1
    addiu a1, s2, 0x10
    sw v0, 0x4(s2)
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0xAC(sp)
    addiu a2, sp, 0x220
    addiu a3, sp, 0x200
    jal func_003BBFA0
    sw zero, 0x20(s2)
    lui v0, 0x85
    addiu a0, s4, 0x74
    addiu v0, v0, -0x5D40
    jal func_003BC5C0
    sw v0, 0x1DC(sp)
L003BBF58:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1FC(sp)
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
L003BBF70:
    ld ra, 0x90(sp)
L003BBF74:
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
    addiu sp, sp, 0x260
}
#pragma schedule on

