/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001ECAC0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA090(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void PlayerEvil_SendShakeCameraByIndex(void);
extern "C" void func_00251280(void);
extern "C" void func_00251620(void);
extern "C" void func_00253990(void);
extern "C" void Message_MsgGetDamageSuccessInfo_MakeSharedPtr(void);
extern "C" void func_002A6730(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C4FC0(void);
extern "C" void func_002C5C30(void);
extern "C" void func_002F3860(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00250120(void) {
    addiu sp, sp, -0x110
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lw v0, 0x26B0(a0)
    beqz v0, L00250534
    daddu s0, a1, zero
    lw a1, 0xA54(s1)
    lui v0, 0x4000
    mtc1 v0, $f20
    addiu v1, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    sb v1, 0x393(s1)
    addiu v0, v0, -0x5D40
    xori v1, a1, 0x18
    sw v0, 0xAC(sp)
    jal func_001F94C0
    sltiu s2, v1, 0x1
    sw zero, 0x10C(sp)
    daddu a0, s1, zero
    lw a1, 0x0(s0)
    addiu a2, sp, 0xA0
    jal func_00251620
    addiu a3, sp, 0x10C
    bnel v0, zero, L002501B4
    lw v1, 0x10C(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b L00250548
    sw v1, 0xAC(sp)
    lw v1, 0x10C(sp)
L002501B4:
    addiu v0, zero, 0xA
    bnel v1, v0, L002501D8
    addiu a0, sp, 0x108
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    b L00250548
    sw v1, 0xAC(sp)
    addiu a0, sp, 0x108
L002501D8:
    jal func_002F3860
    nop
    addiu a0, sp, 0x100
    jal Message_MsgGetDamageSuccessInfo_MakeSharedPtr
    addiu a1, sp, 0x108
    lw v1, 0x100(sp)
    lw v0, 0x104(sp)
    sw v1, 0xF8(sp)
    beqz v0, L00250210
    sw v0, 0xFC(sp)
    lw v1, 0xFC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00250210:
    lw a3, 0x0(s0)
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, -0x7C10
    addiu a2, zero, 0x1DA4
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xF8
    lw s3, 0xFC(sp)
    beql s3, zero, L0025027C
    lw s3, 0x104(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00250278
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00250278
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00250278:
    lw s3, 0x104(sp)
L0025027C:
    beql s3, zero, L002502C8
    lw a1, 0x108(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002502C4
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002502C4
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002502C4:
    lw a1, 0x108(sp)
L002502C8:
    addiu a0, zero, 0xF
    jal func_002A6730
    addiu s3, zero, 0x3
    beql v0, zero, L002502F0
    lbu v0, 0x2661(s1)
    lui v0, 0x3F80
    mtc1 v0, $f20
    b L00250304
    addiu s3, zero, 0x91
    lbu v0, 0x2661(s1)
L002502F0:
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    bnel v0, zero, L00250308
    addiu a0, sp, 0x60
    addiu s3, zero, 0x13F
L00250304:
    addiu a0, sp, 0x60
L00250308:
    jal func_001FA410
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xB0
    jal func_001FA490
    addiu a1, sp, 0x60
    addiu a0, sp, 0xB0
    mov.s $f12, $f20
    mov.s $f13, $f20
    jal func_001FA090
    mov.s $f14, $f20
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00250388
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00250378
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00250378:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00250388:
    daddu a1, s3, zero
    addiu a2, sp, 0xB0
    daddu a3, s1, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    lw v1, 0x24(s0)
    addiu v0, zero, 0x2
    beq v1, v0, L002504B4
    nop
    lui v0, 0x6
    lbu v1, 0x14(s0)
    ori a0, v0, 0x1CA9
    addiu v0, zero, 0x1
    bnel v1, v0, L002503D4
    lw v0, 0x2650(s1)
    lui v0, 0xB
    b L00250410
    ori a0, v0, 0x1CA9
    lw v0, 0x2650(s1)
L002503D4:
    beql v0, zero, L00250414
    daddu a1, zero, zero
    lh v1, 0x12(v0)
    addiu v0, zero, 0x4
    beql v1, v0, L00250400
    lui v0, 0x8
    beqz v1, L00250410
    nop
    b L0025040C
    lui v0, 0x7
    lui v0, 0x8
L00250400:
    b L00250410
    ori a0, v0, 0x1CA9
    lui v0, 0x7
L0025040C:
    ori a0, v0, 0x1CA9
L00250410:
    daddu a1, zero, zero
L00250414:
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00250478
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00250468
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xFD0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00250468:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00250478:
    beqz v1, L002504B4
    nop
    lbu v0, 0x0(v1)
    beqz v0, L002504B4
    nop
    lw a0, 0x4(v1)
    beqz a0, L002504B4
    nop
    lui v0, 0x18
    addiu a2, zero, 0x64
    ori a1, v0, 0x6A9
    daddu a3, zero, zero
    addiu t0, zero, 0x1
    jal func_002C4FC0
    daddu t1, zero, zero
L002504B4:
    bnez s2, L00250528
    nop
    lb v1, 0x265F(s1)
    beql v1, zero, L00250504
    lwc1 $f12, 0x1398(s1)
    lw a0, 0x560(s1)
    lw v0, 0x44(a0)
    blez v0, L00250500
    nop
    slt at, v1, v0
    beqz at, L00250500
    nop
    lw v0, 0x40(a0)
    sll v1, v1, 3
    addu v0, v0, v1
    lwc1 $f12, 0x0(v0)
    lwc1 $f13, 0x4(v0)
    jal func_001ECAC0
    lw a0, -0x5028(gp)
L00250500:
    lwc1 $f12, 0x1398(s1)
L00250504:
    jal func_00253990
    addiu a0, s1, 0x2818
    addiu v0, zero, 0x1
    sb v0, 0x38A(s1)
    lb a1, 0x265E(s1)
    beqz a1, L00250528
    nop
    jal PlayerEvil_SendShakeCameraByIndex
    daddu a0, s1, zero
L00250528:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
L00250534:
    sw zero, 0x26B0(s1)
    lwc1 $f12, 0x1360(s1)
    jal func_00251280
    daddu a0, s1, zero
    addiu v0, zero, 0x1
L00250548:
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

