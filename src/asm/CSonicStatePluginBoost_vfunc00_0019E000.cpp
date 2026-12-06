/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_00168CE0(void);
extern "C" void func_00168D40(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016E960(void);
extern "C" void func_0016EA00(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001832D0(void);
extern "C" void func_00183560(void);
extern "C" void func_00183720(void);
extern "C" void func_00184130(void);
extern "C" void func_00184210(void);
extern "C" void func_00184230(void);
extern "C" void func_00184920(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_001859B0(void);
extern "C" void func_00185C70(void);
extern "C" void func_00188DC0(void);
extern "C" void func_00189010(void);
extern "C" void func_0018A7E0(void);
extern "C" void func_0019ED40(void);
extern "C" void Message_MsgBeginBoost_MakeSharedPtr(void);
extern "C" void func_0019F300(void);
extern "C" void func_001D9C10(void);
extern "C" void func_001DFCC0(void);
extern "C" void func_001DFDB0(void);
extern "C" void func_001E0D30(void);
extern "C" void func_001E0DB0(void);
extern "C" void func_001F8E60(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_002D62C0(void);
extern "C" void func_002F1830(void);
#pragma schedule off
extern "C" asm void CSonicStatePluginBoost_vfunc00(void) {
    addiu sp, sp, -0x230
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00168CE0
    swc1 $f20, 0x0(sp)
    lw a0, 0x114(v0)
    daddu s1, v0, zero
    addiu a1, sp, 0x220
    addiu a2, sp, 0x21C
    jal func_00167510
    addiu a3, zero, 0x10B
    beql v0, zero, L0019E054
    lwc1 $f12, -0x50E0(gp)
    jal func_00167660
    lw a0, 0x220(sp)
    lwc1 $f1, 0x21C(sp)
    mul.s $f12, $f1, $f0
L0019E054:
    jal func_0018A7E0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001856D0
    addiu a1, zero, 0x14
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x15
    lw a1, -0x4DA0(gp)
    jal func_00188DC0
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    lw t9, 0xC8(t9)
    jalr ra, t9
    daddu a0, s1, zero
    jal func_00184210
    daddu a0, s1, zero
    mov.s $f20, $f0
    addiu a0, sp, 0x1E0
    jal func_001E0DB0
    daddu a1, s1, zero
    daddu a0, s1, zero
    addiu a1, zero, 0x33
    jal func_001856C0
    daddu s0, zero, zero
    bnel v0, zero, L0019E0D8
    daddiu s0, zero, 0x1
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x34
    beqz v0, L0019E0D8
    nop
    daddiu s0, zero, 0x1
L0019E0D8:
    bnel s0, zero, L0019E3D4
    daddu a0, s1, zero
    jal func_00184230
    daddu a0, s1, zero
    c.lt.s $f0, $f20
    bc1fl L0019E128
    daddu a0, s1, zero
    jal func_001DFDB0
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x180
    jal func_0016F6D0
    addiu a1, sp, 0x1E0
    daddu a0, s1, zero
    jal func_00183560
    addiu a1, sp, 0x180
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    daddu a0, s1, zero
L0019E128:
    jal func_001E0D30
    nop
    beql v0, zero, L0019E2B0
    addiu a0, sp, 0xF0
    addiu a0, sp, 0x1D0
    jal func_001F93C0
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x170
    jal func_00183720
    daddu a1, s1, zero
    addiu a0, sp, 0x170
    jal func_001F9300
    addiu a1, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    mov.s $f20, $f0
    jal func_00183720
    sw v0, 0x17C(sp)
    mov.s $f12, $f20
    addiu a0, sp, 0x150
    jal func_0016F6E0
    addiu a1, sp, 0x1D0
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x160
    jal func_000ED2F0
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x15C(sp)
    jal func_00183720
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x140
    jal func_001F9300
    addiu a1, sp, 0x1D0
    mov.s $f20, $f0
    jal func_001DFCC0
    daddu a0, s1, zero
    c.le.s $f0, $f20
    bc1tl L0019E1D8
    mov.s $f0, $f20
L0019E1D8:
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    mov.s $f12, $f0
    jal func_0016F6E0
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x1C0
    jal func_000ED300
    addiu a2, sp, 0x130
    daddu a0, s1, zero
    jal func_001832D0
    addiu a1, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x12C(sp)
    jal func_00189010
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x1B0
    jal func_0016FF70
    addiu a1, sp, 0x110
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a1, sp, 0x1B0
    sw v1, 0x11C(sp)
    addiu a0, sp, 0x1A0
    sw v1, 0x10C(sp)
    daddu a2, a1, zero
    sw v0, 0x108(sp)
    addiu a3, sp, 0x100
    sw zero, 0x100(sp)
    jal func_001F8E60
    sw zero, 0x104(sp)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    jal func_00184130
    sw v0, 0x10C(sp)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    jal func_001859B0
    sw v0, 0x1BC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    b L0019E3D0
    sw v0, 0x1DC(sp)
L0019E2B0:
    jal func_00183720
    daddu a1, s1, zero
    addiu a0, sp, 0xE0
    jal func_0016E680
    daddu a1, s1, zero
    addiu a0, sp, 0xF0
    jal func_001F9300
    addiu a1, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    mov.s $f20, $f0
    sw v0, 0xEC(sp)
    jal func_00183720
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xC0
    jal func_0016E680
    daddu a1, s1, zero
    mov.s $f12, $f20
    addiu a0, sp, 0xB0
    jal func_0016F6E0
    addiu a1, sp, 0xC0
    addiu a0, sp, 0x190
    addiu a1, sp, 0xD0
    jal func_000ED2F0
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    jal func_00183720
    sw v0, 0xDC(sp)
    addiu a0, sp, 0x90
    jal func_0016E680
    daddu a1, s1, zero
    addiu a0, sp, 0xA0
    jal func_001F9300
    addiu a1, sp, 0x90
    mov.s $f20, $f0
    jal func_001DFCC0
    daddu a0, s1, zero
    c.le.s $f0, $f20
    bc1t L0019E370
    nop
    mov.s $f20, $f0
L0019E370:
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x9C(sp)
    jal func_0016E680
    sw v0, 0xAC(sp)
    mov.s $f12, $f20
    addiu a0, sp, 0x70
    jal func_0016F6E0
    addiu a1, sp, 0x80
    addiu a0, sp, 0x60
    addiu a1, sp, 0x190
    jal func_000ED300
    addiu a2, sp, 0x70
    daddu a0, s1, zero
    jal func_001832D0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x19C(sp)
L0019E3D0:
    daddu a0, s1, zero
L0019E3D4:
    jal func_001D9C10
    nop
    sb zero, 0x14(s2)
    daddu a0, s1, zero
    sw zero, 0x18(s2)
    lw t9, 0x0(s1)
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x3
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x4
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x26
    jal func_00168D40
    daddu a0, s2, zero
    lw v0, 0x4(v0)
    addiu a0, sp, 0x208
    jal Message_MsgBeginBoost_MakeSharedPtr
    sw v0, -0x50E4(gp)
    lw v1, 0x208(sp)
    lw v0, 0x20C(sp)
    sw v1, 0x200(sp)
    beqz v0, L0019E45C
    sw v0, 0x204(sp)
    lw v1, 0x204(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0019E45C:
    jal func_0016EA00
    daddu a0, s1, zero
    lui a1, 0x7B
    daddu a3, v0, zero
    daddu a0, s1, zero
    addiu a1, a1, 0x3B70
    mtc1 zero, $f12
    addiu a2, zero, 0x78
    jal func_0016E960
    addiu t0, sp, 0x200
    lw s3, 0x204(sp)
    beql s3, zero, L0019E4D4
    lw s3, 0x20C(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0019E4D0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0019E4D0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0019E4D0:
    lw s3, 0x20C(sp)
L0019E4D4:
    beql s3, zero, L0019E520
    daddu a0, s1, zero
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0019E51C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0019E51C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0019E51C:
    daddu a0, s1, zero
L0019E520:
    jal func_00184920
    nop
    beql v0, zero, L0019E640
    addiu a0, s1, 0x3FC
    lwc1 $f0, -0x7DA4(gp)
    addiu v0, zero, 0x4
    sw v0, 0x224(sp)
    addiu a0, sp, 0x1F8
    addiu a1, sp, 0x22C
    addiu a2, sp, 0x228
    swc1 $f0, 0x22C(sp)
    addiu a3, sp, 0x224
    jal func_0019F300
    swc1 $f0, 0x228(sp)
    lw v1, 0x1F8(sp)
    lw v0, 0x1FC(sp)
    sw v1, 0x1F0(sp)
    beqz v0, L0019E57C
    sw v0, 0x1F4(sp)
    lw v1, 0x1F4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0019E57C:
    jal func_0016EA00
    daddu a0, s1, zero
    lui a1, 0x7B
    daddu a3, v0, zero
    daddu a0, s1, zero
    addiu a1, a1, 0x3B70
    mtc1 zero, $f12
    addiu a2, zero, 0x7D
    jal func_0016E960
    addiu t0, sp, 0x1F0
    lw s3, 0x1F4(sp)
    beql s3, zero, L0019E5F4
    lw s3, 0x1FC(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0019E5F0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0019E5F0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0019E5F0:
    lw s3, 0x1FC(sp)
L0019E5F4:
    beqz s3, L0019E63C
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0019E63C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0019E63C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0019E63C:
    addiu a0, s1, 0x3FC
L0019E640:
    jal func_002D62C0
    daddu a1, zero, zero
    addiu a0, s1, 0x410
    jal func_002F1830
    daddu a1, zero, zero
    lw a0, 0x114(s1)
    addiu a1, sp, 0x218
    addiu a2, sp, 0x214
    jal func_00167510
    addiu a3, zero, 0x11A
    beql v0, zero, L0019E680
    lwc1 $f0, -0x50E0(gp)
    jal func_00167660
    lw a0, 0x218(sp)
    lwc1 $f1, 0x214(sp)
    mul.s $f0, $f1, $f0
L0019E680:
    swc1 $f0, 0x20(s2)
    addiu v0, zero, 0x1
    sb v0, 0x24(s2)
    daddu a0, s2, zero
    jal func_0019ED40
    sb zero, 0x25(s2)
    bnez s0, L0019E6AC
    nop
    lwc1 $f12, -0x7DA4(gp)
    jal func_00185C70
    daddu a0, s1, zero
L0019E6AC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1EC(sp)
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x230
}
#pragma schedule on
/* CSonicStatePluginBoost_vfunc00 was func_0019E000 (address 0x0019E000); evidence: analysis/naming/names.csv */
