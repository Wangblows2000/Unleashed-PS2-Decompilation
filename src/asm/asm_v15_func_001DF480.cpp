/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00182E80(void);
extern "C" void func_00183250(void);
extern "C" void func_001835D0(void);
extern "C" void func_001856C0(void);
extern "C" void Message_MsgChangeAdsorbRing_MakeSharedPtr(void);
extern "C" void Message_MsgGetLightSpeedDashPosition_MakeSharedPtr(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA500(void);
extern "C" void func_00201C00(void);
extern "C" void func_002021B0(void);
extern "C" void func_00202230(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_001DF480(void) {
    addiu sp, sp, -0x2F0
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    addiu a0, sp, 0x1B0
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a2, zero
    swc1 $f22, 0x8(sp)
    daddu s0, a3, zero
    swc1 $f21, 0x4(sp)
    daddu a1, s4, zero
    jal func_00183250
    swc1 $f20, 0x0(sp)
    jal func_001F93A0
    addiu a0, sp, 0x1B0
    lui v0, 0x85
    addiu a1, sp, 0x2DC
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x2D8
    sw v0, 0x1BC(sp)
    mov.s $f22, $f0
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a3, zero, 0x100
    beql v0, zero, L001DF50C
    lwc1 $f0, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2DC(sp)
    lwc1 $f1, 0x2D8(sp)
    mul.s $f0, $f1, $f0
L001DF50C:
    c.lt.s $f22, $f0
    bc1fl L001DF520
    daddu a0, s4, zero
    b L001DFAE4
    daddu v0, zero, zero
L001DF520:
    jal func_001856C0
    addiu a1, zero, 0x14
    bnel v0, zero, L001DF538
    lw a0, 0x114(s4)
    b L001DFAE4
    daddu v0, zero, zero
L001DF538:
    addiu a1, sp, 0x2D4
    addiu a2, sp, 0x2D0
    jal func_00167510
    addiu a3, zero, 0x100
    beql v0, zero, L001DF560
    lwc1 $f21, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2D4(sp)
    lwc1 $f1, 0x2D0(sp)
    mul.s $f21, $f1, $f0
L001DF560:
    lw a0, 0x114(s4)
    addiu a1, sp, 0x2CC
    addiu a2, sp, 0x2C8
    jal func_00167510
    addiu a3, zero, 0x101
    beql v0, zero, L001DF58C
    lwc1 $f20, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2CC(sp)
    lwc1 $f1, 0x2C8(sp)
    mul.s $f20, $f1, $f0
L001DF58C:
    lw a0, 0x114(s4)
    addiu a1, sp, 0x2C4
    addiu a2, sp, 0x2C0
    jal func_00167510
    addiu a3, zero, 0x100
    beql v0, zero, L001DF5B8
    lwc1 $f0, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2C4(sp)
    lwc1 $f1, 0x2C0(sp)
    mul.s $f0, $f1, $f0
L001DF5B8:
    sub.s $f1, $f22, $f21
    lui v0, 0x3F80
    sub.s $f0, $f20, $f0
    div.s $f0, $f1, $f0
    nop
    mtc1 v0, $f21
    nop
    c.lt.s $f21, $f0
    bc1fl L001DF5E0
    mov.s $f21, $f0
L001DF5E0:
    lw a0, 0x114(s4)
    addiu a1, sp, 0x2BC
    addiu a2, sp, 0x2B8
    jal func_00167510
    addiu a3, zero, 0x103
    beql v0, zero, L001DF60C
    lwc1 $f20, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2BC(sp)
    lwc1 $f1, 0x2B8(sp)
    mul.s $f20, $f1, $f0
L001DF60C:
    lw a0, 0x114(s4)
    addiu a1, sp, 0x2B4
    addiu a2, sp, 0x2B0
    jal func_00167510
    addiu a3, zero, 0x102
    beql v0, zero, L001DF638
    lwc1 $f2, -0x5048(gp)
    jal func_00167660
    lw a0, 0x2B4(sp)
    lwc1 $f1, 0x2B0(sp)
    mul.s $f2, $f1, $f0
L001DF638:
    sub.s $f1, $f20, $f2
    daddu a1, s2, zero
    addiu a0, sp, 0x260
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    madd.s $f0, $f21, $f1
    jal func_001F93C0
    mul.s $f20, $f0, $f0
    lwc1 $f13, 0x268(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x260(sp)
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0x1AC(sp)
    mov.s $f12, $f0
    lui v0, 0x3F80
    sw zero, 0x1A0(sp)
    sw v0, 0x1A4(sp)
    jal func_001F8B20
    sw zero, 0x1A8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    jal func_0016DE60
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x110
    jal func_001FA1B0
    addiu a1, sp, 0x250
    addiu a0, sp, 0x160
    jal func_001FA410
    addiu a1, sp, 0x150
    addiu a0, sp, 0x210
    addiu a1, sp, 0x160
    jal func_001FA500
    addiu a2, sp, 0x110
    lui v0, 0x85
    daddu a2, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xD0
    sw v0, 0x15C(sp)
    jal func_001FA500
    addiu a1, sp, 0x210
    lw a0, 0x0(s1)
    jal func_00202230
    addiu a1, sp, 0xD0
    jal func_00109CA0
    addiu a0, sp, 0x298
    lw a0, 0x0(s1)
    jal func_002021B0
    addiu a1, sp, 0x298
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu s5, sp, 0x29C
    jal func_001F94C0
    sw v0, 0x1EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1FC(sp)
    addiu a0, sp, 0xC0
    jal func_0016DE60
    daddu a1, s4, zero
    addiu a0, sp, 0xB0
    jal func_001835D0
    daddu a1, s4, zero
    addiu a0, sp, 0xA0
    jal func_001F93C0
    addiu a1, sp, 0xB0
    lui v0, 0x3F00
    addiu a0, sp, 0x90
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0xC0
    jal func_000ED300
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    jal func_001F94C0
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x288
    addiu a1, sp, 0x1C0
    addiu a2, sp, 0x2E8
    jal Message_MsgGetLightSpeedDashPosition_MakeSharedPtr
    addiu a3, sp, 0x2E4
    lw v1, 0x288(sp)
    lw v0, 0x28C(sp)
    sw v1, 0x290(sp)
    beqz v0, L001DF7E0
    sw v0, 0x294(sp)
    lw v1, 0x294(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DF7E0:
    lw s0, 0x28C(sp)
    beql s0, zero, L001DFA34
    lw s0, 0x2A0(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF82C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF82C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DF82C:
    lw s0, 0x2A0(sp)
    b L001DFA34
    nop
L001DF838:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    beql v0, zero, L001DFA2C
    dsll32 v0, s0, 0
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s3, v0, zero
    lw v1, 0x290(sp)
    lw v0, 0x294(sp)
    sw v1, 0x280(sp)
    beqz v0, L001DF87C
    sw v0, 0x284(sp)
    lw v1, 0x284(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DF87C:
    lui a1, 0x7C
    daddu a0, s4, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x12E9
    daddu a3, s3, zero
    jal func_0016E8B0
    addiu t0, sp, 0x280
    lw s2, 0x284(sp)
    beqz s2, L001DF8E4
    andi s1, v0, 0xFF
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001DF8E4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001DF8E4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001DF8E4:
    beqz s1, L001DFA28
    nop
    lw t0, -0x4FC4(gp)
    daddu a0, s4, zero
    addiu a1, sp, 0x1E0
    addiu a2, sp, 0x1D0
    jal func_00182E80
    addiu a3, sp, 0x1C0
    bnez v0, L001DFA28
    nop
    addiu a0, sp, 0x80
    addiu a1, sp, 0x1D0
    jal func_000ED2F0
    addiu a2, sp, 0x1C0
    jal func_001F93B0
    addiu a0, sp, 0x80
    c.lt.s $f20, $f0
    bc1f L001DF934
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L001DF934:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L001DFA28
    sw v0, 0x8C(sp)
    jal Message_MsgChangeAdsorbRing_MakeSharedPtr
    addiu a0, sp, 0x278
    lw v1, 0x278(sp)
    lw v0, 0x27C(sp)
    sw v1, 0x270(sp)
    beqz v0, L001DF974
    sw v0, 0x274(sp)
    lw v1, 0x274(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DF974:
    lui a1, 0x7C
    daddu a3, s3, zero
    daddu a0, s4, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x12F2
    jal func_0016E8B0
    addiu t0, sp, 0x270
    lw s1, 0x274(sp)
    beql s1, zero, L001DF9E0
    lw s1, 0x27C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DF9DC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DF9DC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DF9DC:
    lw s1, 0x27C(sp)
L001DF9E0:
    beqz s1, L001DFA28
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DFA28
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DFA28
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DFA28:
    dsll32 v0, s0, 0
L001DFA2C:
    dsra32 v0, v0, 0
    lw s0, 0x4(v0)
L001DFA34:
    dsll32 v1, s0, 0
    dsll32 v0, s5, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L001DF838
    dsll32 v0, s0, 0
    lw s0, 0x294(sp)
    beql s0, zero, L001DFA9C
    addiu v0, sp, 0x29C
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DFA98
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DFA98
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DFA98:
    addiu v0, sp, 0x29C
L001DFA9C:
    lui v1, 0x85
    sw v0, 0x2A4(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x2A0(sp)
    addiu a0, sp, 0x2AC
    sw v1, 0x1CC(sp)
    addiu a1, sp, 0x298
    sw v1, 0x1DC(sp)
    addiu a2, sp, 0x2A8
    sw v1, 0x1FC(sp)
    addiu a3, sp, 0x2A4
    sw v1, 0x1EC(sp)
    jal func_00109B10
    sw v0, 0x2A8(sp)
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x26C(sp)
L001DFAE4:
    ld ra, 0x70(sp)
    lwc1 $f22, 0x8(sp)
    lq s5, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x2F0
}
#pragma schedule on

