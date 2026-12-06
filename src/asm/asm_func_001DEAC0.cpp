/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_000FEA60(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void func_001660F0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00182E80(void);
extern "C" void func_001835D0(void);
extern "C" void func_001E2400(void);
extern "C" void func_001E24D0(void);
extern "C" void func_001E2560(void);
extern "C" void Message_MsgGetLightSpeedDashPriority_MakeSharedPtr(void);
extern "C" void Message_MsgGetLightSpeedDashPosition_MakeSharedPtr(void);
extern "C" void func_001E9EB0(void);
extern "C" void func_001E9EF0(void);
extern "C" void func_001EB210(void);
extern "C" void func_001EB480(void);
extern "C" void func_001EB540(void);
extern "C" void func_001EB5C0(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9500(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_00201C00(void);
extern "C" void func_002021B0(void);
extern "C" void func_00202230(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_001DEAC0(void) {
    addiu sp, sp, -0x3B0
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a3, zero
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, t0, zero
    swc1 $f20, 0x0(sp)
    daddu s0, t1, zero
    sw zero, 0x0(a1)
    addiu a0, sp, 0x1D0
    jal func_001F93C0
    daddu a1, a2, zero
    lwc1 $f13, 0x1D8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x1D0(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    sw v0, 0x1BC(sp)
    mov.s $f12, $f0
    lui v0, 0x3F80
    sw zero, 0x1B0(sp)
    sw v0, 0x1B4(sp)
    jal func_001F8B20
    sw zero, 0x1B8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_0016DE60
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0xE0
    jal func_001FA1B0
    addiu a1, sp, 0x1C0
    addiu a0, sp, 0x130
    jal func_001FA410
    addiu a1, sp, 0x120
    addiu a0, sp, 0x170
    addiu a1, sp, 0x130
    jal func_001FA500
    addiu a2, sp, 0xE0
    addiu a0, sp, 0x1E0
    jal func_001FA490
    addiu a1, sp, 0x170
    lui v0, 0x85
    daddu a2, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xA0
    sw v0, 0x12C(sp)
    jal func_001FA500
    addiu a1, sp, 0x1E0
    lw a0, 0x0(s4)
    jal func_00202230
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x348
    addiu v0, v0, -0x5D40
    jal func_00109CA0
    sw v0, 0x1DC(sp)
    lw a0, 0x0(s4)
    jal func_002021B0
    addiu a1, sp, 0x348
    addiu a0, sp, 0x2F0
    addiu a1, sp, 0x388
    jal func_001EB5C0
    addiu a2, sp, 0x384
    addiu a0, sp, 0x330
    addiu a1, sp, 0x3AC
    jal Message_MsgGetLightSpeedDashPriority_MakeSharedPtr
    sw zero, 0x3AC(sp)
    lw v1, 0x330(sp)
    lw v0, 0x334(sp)
    sw v1, 0x340(sp)
    beqz v0, L001DEC20
    sw v0, 0x344(sp)
    lw v1, 0x344(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DEC20:
    lw s1, 0x334(sp)
    beqz s1, L001DEC6C
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DEC6C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DEC6C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DEC6C:
    lui v0, 0x85
    addiu a0, sp, 0x2E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2EC(sp)
    addiu a0, sp, 0x328
    addiu a1, sp, 0x2E0
    addiu a2, sp, 0x3A8
    jal Message_MsgGetLightSpeedDashPosition_MakeSharedPtr
    addiu a3, sp, 0x3A4
    lw v1, 0x328(sp)
    lw v0, 0x32C(sp)
    sw v1, 0x338(sp)
    beqz v0, L001DECB8
    sw v0, 0x33C(sp)
    lw v1, 0x33C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DECB8:
    lw s1, 0x32C(sp)
    beql s1, zero, L001DED08
    daddu s1, zero, zero
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DED04
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DED04
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DED04:
    daddu s1, zero, zero
L001DED08:
    bnel s0, zero, L001DED20
    daddu a0, s3, zero
    jal func_001E2400
    daddu a0, s3, zero
    daddu s1, v0, zero
    daddu a0, s3, zero
L001DED20:
    jal func_001E24D0
    nop
    beql v0, zero, L001DED38
    lw s5, 0x350(sp)
    lw s1, 0x100C(s3)
    lw s5, 0x350(sp)
L001DED38:
    b L001DEEE8
    addiu s7, sp, 0x34C
L001DED40:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    beql v0, zero, L001DEEE0
    dsll32 v0, s5, 0
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s0, v0, zero
    daddu a0, s3, zero
    daddu a1, s0, zero
    jal func_001E2560
    sw zero, 0x3AC(sp)
    bnez v0, L001DEEDC
    nop
    lw v1, 0x340(sp)
    lw v0, 0x344(sp)
    sw v1, 0x320(sp)
    beqz v0, L001DED9C
    sw v0, 0x324(sp)
    lw v1, 0x324(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DED9C:
    lui a1, 0x7C
    daddu a0, s3, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x1261
    daddu a3, s0, zero
    jal func_0016E8B0
    addiu t0, sp, 0x320
    lw s4, 0x324(sp)
    beqz s4, L001DEE04
    andi s6, v0, 0xFF
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DEE04
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DEE04
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001DEE04:
    beqz s6, L001DEEDC
    nop
    lw v0, 0x3AC(sp)
    bltz v0, L001DEEDC
    nop
    beql s1, zero, L001DEEC4
    lw v0, 0x3AC(sp)
    lw v1, 0x338(sp)
    lw v0, 0x33C(sp)
    sw v1, 0x318(sp)
    beqz v0, L001DEE44
    sw v0, 0x31C(sp)
    lw v1, 0x31C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DEE44:
    lui a1, 0x7C
    daddu a0, s3, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x1264
    daddu a3, s0, zero
    jal func_0016E8B0
    addiu t0, sp, 0x318
    lw s4, 0x31C(sp)
    beqz s4, L001DEEAC
    andi s6, v0, 0xFF
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DEEAC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DEEAC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001DEEAC:
    beqz s6, L001DEEDC
    nop
    lw v0, 0x3A4(sp)
    bne s1, v0, L001DEEDC
    nop
    lw v0, 0x3AC(sp)
L001DEEC4:
    addiu a0, sp, 0x38C
    addiu a1, sp, 0x2F0
    addiu a2, sp, 0x310
    sw s0, 0x314(sp)
    jal func_001EB540
    sw v0, 0x310(sp)
L001DEEDC:
    dsll32 v0, s5, 0
L001DEEE0:
    dsra32 v0, v0, 0
    lw s5, 0x4(v0)
L001DEEE8:
    dsll32 v1, s5, 0
    dsll32 v0, s7, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L001DED40
    dsll32 v0, s5, 0
    addiu a0, sp, 0x270
    jal func_0016DE60
    daddu a1, s3, zero
    addiu a0, sp, 0x260
    jal func_001835D0
    daddu a1, s3, zero
    addiu a0, sp, 0x250
    jal func_001F93C0
    addiu a1, sp, 0x260
    lui v0, 0x3F00
    addiu a0, sp, 0x240
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x250
    addiu a0, sp, 0x2D0
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0x240
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2C0
    sw v0, 0x24C(sp)
    addiu a1, a1, 0x2DD0
    sw v0, 0x25C(sp)
    sw v0, 0x26C(sp)
    sw v0, 0x27C(sp)
    jal func_001F9760
    sw v0, 0x2CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x29C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2AC(sp)
    b L001DF350
    lw v0, 0x2F0(sp)
L001DEFA4:
    addiu a0, sp, 0x374
    jal func_001660F0
    sw v0, 0x374(sp)
    lw v0, 0x374(sp)
    addiu a0, sp, 0x36C
    addiu a1, sp, 0x2F0
    addiu a2, sp, 0x398
    lw v0, 0xC(v0)
    jal func_001E9EF0
    sw v0, 0x398(sp)
    addiu a0, sp, 0x370
    addiu a1, sp, 0x2F0
    jal func_001E9EB0
    addiu a2, sp, 0x398
    lui v0, 0xF
    lui a1, 0x7C
    ori v0, v0, 0x4240
    lw s4, 0x370(sp)
    mtc1 v0, $f0
    lw s0, 0x36C(sp)
    cvt.s.w $f20, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x280
    sw zero, 0x0(s2)
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x28C(sp)
    sw s4, 0x380(sp)
    b L001DF028
    daddu s1, zero, zero
L001DF020:
    jal func_000FEA60
    addiu s1, s1, 0x1
L001DF028:
    lw v1, 0x380(sp)
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L001DF020
    addiu a0, sp, 0x380
    slti at, s1, 0x2
    bnel at, zero, L001DF150
    lw v1, 0x338(sp)
    beq s4, s0, L001DF204
    sw s4, 0x390(sp)
    b L001DF140
    lw v0, 0x390(sp)
L001DF058:
    lw v1, 0x33C(sp)
    sw a0, 0x308(sp)
    beqz v1, L001DF078
    sw v1, 0x30C(sp)
    lw a0, 0x30C(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L001DF078:
    lw a3, 0x10(v0)
    lui a1, 0x7C
    daddu a0, s3, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x1286
    jal func_0016E8B0
    addiu t0, sp, 0x308
    lw s1, 0x30C(sp)
    beqz s1, L001DF0E0
    andi s5, v0, 0xFF
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DF0E0
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DF0E0
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DF0E0:
    beql s5, zero, L001DF134
    addiu a0, sp, 0x390
    addiu a0, sp, 0x2E0
    jal func_001F9500
    addiu a1, sp, 0x2D0
    c.lt.s $f0, $f20
    bc1f L001DF130
    nop
    mov.s $f20, $f0
    addiu a0, sp, 0x230
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0x2E0
    lui v1, 0x85
    lw v0, 0x390(sp)
    addiu v1, v1, -0x5D40
    sw v1, 0x23C(sp)
    lw v0, 0x10(v0)
    sw v0, 0x0(s2)
    lw s4, 0x390(sp)
L001DF130:
    addiu a0, sp, 0x390
L001DF134:
    jal func_000FEA60
    nop
    lw v0, 0x390(sp)
L001DF140:
    bnel v0, s0, L001DF058
    lw a0, 0x338(sp)
    b L001DF208
    lw v0, 0x0(s2)
L001DF150:
    lw v0, 0x33C(sp)
    sw v1, 0x300(sp)
    beqz v0, L001DF170
    sw v0, 0x304(sp)
    lw v1, 0x304(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DF170:
    lw a3, 0x10(s4)
    lui a1, 0x7C
    daddu a0, s3, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x1295
    jal func_0016E8B0
    addiu t0, sp, 0x300
    lw s1, 0x304(sp)
    beqz s1, L001DF1D8
    andi s0, v0, 0xFF
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DF1D8
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DF1D8
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DF1D8:
    beqz s0, L001DF204
    nop
    addiu a0, sp, 0x220
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0x2E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x22C(sp)
    lw v0, 0x10(s4)
    sw v0, 0x0(s2)
L001DF204:
    lw v0, 0x0(s2)
L001DF208:
    beqz v0, L001DF340
    nop
    lw t0, -0x4FC4(gp)
    daddu a0, s3, zero
    addiu a1, sp, 0x290
    addiu a2, sp, 0x2D0
    jal func_00182E80
    addiu a3, sp, 0x280
    bnel v0, zero, L001DF328
    dsll32 v0, s4, 0
    lw s0, 0x33C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    sw v0, 0x2AC(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2CC(sp)
    beqz s0, L001DF294
    sw v0, 0x2DC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF294
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF294
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DF294:
    lw s0, 0x344(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s0, L001DF2E8
    sw v0, 0x2EC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF2E8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF2E8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DF2E8:
    lw a1, 0x2F4(sp)
    beql a1, zero, L001DF300
    lw v0, 0x350(sp)
    jal func_001EB210
    addiu a0, sp, 0x2F0
    lw v0, 0x350(sp)
L001DF300:
    addiu v1, sp, 0x34C
    sw v1, 0x360(sp)
    addiu a0, sp, 0x368
    addiu a1, sp, 0x348
    addiu a2, sp, 0x364
    sw v0, 0x364(sp)
    jal func_00109B10
    addiu a3, sp, 0x360
    b L001DF448
    addiu v0, zero, 0x1
L001DF328:
    sw zero, 0x0(s2)
    dsra32 v0, v0, 0
    addiu a0, sp, 0x2F0
    sw v0, 0x378(sp)
    jal func_001EB480
    addiu a1, sp, 0x378
L001DF340:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    lw v0, 0x2F0(sp)
L001DF350:
    bnel v0, zero, L001DEFA4
    addiu v0, sp, 0x2F4
    lw s0, 0x33C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2CC(sp)
    beqz s0, L001DF3B8
    sw v0, 0x2DC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF3B8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF3B8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DF3B8:
    lw s0, 0x344(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s0, L001DF40C
    sw v0, 0x2EC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF40C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DF40C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DF40C:
    lw a1, 0x2F4(sp)
    beql a1, zero, L001DF424
    lw v0, 0x350(sp)
    jal func_001EB210
    addiu a0, sp, 0x2F0
    lw v0, 0x350(sp)
L001DF424:
    addiu v1, sp, 0x34C
    sw v1, 0x354(sp)
    addiu a0, sp, 0x35C
    addiu a1, sp, 0x348
    addiu a2, sp, 0x358
    sw v0, 0x358(sp)
    jal func_00109B10
    addiu a3, sp, 0x354
    daddu v0, zero, zero
L001DF448:
    ld ra, 0x90(sp)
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
    addiu sp, sp, 0x3B0
}
#pragma schedule on

