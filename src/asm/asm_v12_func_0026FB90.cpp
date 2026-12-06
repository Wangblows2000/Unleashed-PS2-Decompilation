/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000ED300(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_00248520(void);
extern "C" void func_00248680(void);
extern "C" void func_00248B00(void);
extern "C" void func_002495B0(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024B580(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C0F0(void);
extern "C" void func_0024C260(void);
extern "C" void func_0024C2B0(void);
extern "C" void func_0024C2C0(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C370(void);
extern "C" void func_0024C3F0(void);
extern "C" void func_0024C580(void);
extern "C" void func_00251280(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002600C0(void);
extern "C" void func_00260100(void);
extern "C" void func_002676B0(void);
extern "C" void func_002749B0(void);
extern "C" void func_00274A50(void);
extern "C" void func_00274AF0(void);
extern "C" void func_00274B00(void);
extern "C" void func_00274B80(void);
extern "C" void func_00274CE0(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C5C30(void);
extern "C" void func_002F1700(void);
extern "C" void func_002F7220(void);
extern "C" void SendMsgCanCatching(void);
extern "C" void func_0031E060(void);
extern "C" void func_0031E1D0(void);
extern "C" void func_0031EBE0(void);
extern "C" void func_0031EED0(void);
extern "C" void func_0031F090(void);
extern "C" void func_004E3970(void);
extern "C" void func_00539F80(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_0026FB90(void) {
    addiu sp, sp, -0x200
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu a0, s2, zero
    swc1 $f20, 0x0(sp)
    jal func_00248B00
    addiu s1, zero, 0x1
    daddu s4, v0, zero
    lw v0, 0x8(s3)
    bnel v0, zero, L0026FD38
    lw v0, 0x18(s3)
    sb zero, 0x381(s2)
    daddu a0, zero, zero
    sb zero, 0x37F(s2)
    daddu a1, zero, zero
    sb zero, 0x37E(s2)
    daddu a2, zero, zero
    sb zero, 0x380(s2)
    daddu a3, zero, zero
    jal func_002C5C30
    sw zero, 0x2658(s2)
    daddu v0, s1, zero
    daddu a0, s2, zero
    sb v0, 0x382(s2)
    addiu a1, zero, 0x5D
    addiu a2, zero, 0x5C
    addiu a3, zero, -0x1
    jal func_0024C0F0
    daddu t0, zero, zero
    lwc1 $f12, 0x1450(s2)
    jal func_0025FE00
    addiu a0, s2, 0x860
    lwc1 $f3, -0x6BBC(gp)
    lui v0, 0x3F80
    lwc1 $f2, 0x538(s3)
    lwc1 $f1, -0x6BC0(gp)
    mtc1 v0, $f0
    sub.s $f2, $f2, $f3
    sub.s $f1, $f1, $f3
    div.s $f1, $f2, $f1
    nop
    nop
    c.le.s $f1, $f0
    bc1tl L0026FC64
    lui v0, 0x3F80
    mov.s $f1, $f0
    lui v0, 0x3F80
L0026FC64:
    daddu a0, s2, zero
    mtc1 v0, $f0
    addiu a1, zero, 0x5D
    sub.s $f0, $f0, $f1
    addiu a2, sp, 0x1F0
    addiu a3, zero, 0x2
    sw zero, 0x1F8(sp)
    swc1 $f1, 0x1F4(sp)
    jal func_0024C2B0
    swc1 $f0, 0x1F0(sp)
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x1D
    addiu v0, zero, 0x1
    daddu a0, s2, zero
    sw v0, 0x5F4(s2)
    sw zero, 0x5F0(s2)
    sw zero, 0x5F8(s2)
    sw zero, 0x18(s3)
    sw v0, 0x8(s3)
    lw v0, 0x2648(s2)
    addiu v0, v0, 0x1
    jal func_0024B580
    sw v0, 0x2648(s2)
    daddu a0, s2, zero
    jal func_00248680
    addiu a1, zero, 0x3
    jal func_002F1700
    lw a0, 0x424(s2)
    jal func_002749B0
    addiu a0, s3, 0x1C0
    jal func_001EF220
    daddu a0, s2, zero
    daddu a1, v0, zero
    jal func_00274AF0
    addiu a0, s3, 0x1C0
    lw v0, 0x3CC(s2)
    addiu a0, s3, 0x1C0
    addiu v0, v0, 0x7FFF
    jal func_00274B00
    addiu a1, v0, 0x1
    lw a1, 0x1E4(s3)
    jal func_001FA2C0
    addiu a0, sp, 0x190
    addiu a0, sp, 0x190
    jal func_001F9D70
    addiu a1, s3, 0x1D0
    addiu a0, s3, 0x1C0
    addiu a1, sp, 0x190
    daddu a2, s2, zero
    jal func_00274B80
    daddu a3, zero, zero
    lw v0, 0x18(s3)
L0026FD38:
    bnel v0, zero, L0026FDF8
    lw s0, 0x534(s3)
    andi v0, v0, 0x4
    bnel v0, zero, L0026FDA4
    lw v0, 0x18(s3)
    lb v0, 0x2F10(s2)
    slti v0, v0, 0x4
    bnez v0, L0026FDA0
    nop
    lw v1, 0x0(s4)
    andi v0, v1, 0x20
    beqz v0, L0026FD7C
    daddu a0, zero, zero
    andi v0, v1, 0x7
    beqz v0, L0026FD7C
    nop
    addiu a0, zero, 0x1
L0026FD7C:
    beqz a0, L0026FDA0
    nop
    lw v1, 0x420(s2)
    addiu v0, zero, 0x2
    beq v1, v0, L0026FDA0
    nop
    lw v0, 0x18(s3)
    ori v0, v0, 0xC
    sw v0, 0x18(s3)
L0026FDA0:
    lw v0, 0x18(s3)
L0026FDA4:
    andi v0, v0, 0x2
    bnez v0, L0026FDF4
    nop
    lw v1, 0x0(s4)
    andi v0, v1, 0x20
    beqz v0, L0026FDD0
    daddu a0, zero, zero
    andi v0, v1, 0x8
    beql v0, zero, L0026FDD4
    addiu v1, zero, 0x1
    addiu a0, zero, 0x1
L0026FDD0:
    addiu v1, zero, 0x1
L0026FDD4:
    beql a0, v1, L0026FDEC
    lw v0, 0x18(s3)
    lbu v0, 0x55(s3)
    bne v0, v1, L0026FDF4
    nop
    lw v0, 0x18(s3)
L0026FDEC:
    ori v0, v0, 0x2
    sw v0, 0x18(s3)
L0026FDF4:
    lw s0, 0x534(s3)
L0026FDF8:
    jal func_0031F090
    addiu a0, s3, 0x3E0
    beql v0, zero, L0026FE28
    daddu a0, s3, zero
    lbu v1, 0x35(s3)
    bnel v1, zero, L0026FECC
    lw a0, 0x8(s3)
    lw v1, 0x8(s3)
    slti at, v1, 0x3
    beqz at, L0026FEC8
    nop
    daddu a0, s3, zero
L0026FE28:
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s2, zero
    jal func_002F1700
    lw a0, 0x424(s2)
    lwc1 $f12, -0x7C9C(gp)
    jal func_0024C2C0
    daddu a0, s2, zero
    daddu a0, s2, zero
    daddu a1, zero, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lw v0, 0x520(s3)
    beql v0, zero, L0026FE84
    addiu a0, s3, 0x1C0
    addiu a3, zero, 0x1
    addiu a0, s3, 0x3E0
    daddu a1, s2, zero
    daddu a2, zero, zero
    jal func_0031E1D0
    daddu t0, a3, zero
    sw zero, 0x5F8(s2)
    addiu a0, s3, 0x1C0
L0026FE84:
    jal func_00274A50
    nop
    daddu s1, zero, zero
    sll v0, s1, 3
L0026FE94:
    daddu a1, zero, zero
    addu v0, v0, s1
    daddu a2, s0, zero
    sll v0, v0, 4
    addu v0, s2, v0
    jal func_002F7220
    addiu a0, v0, 0x1E60
    addiu s1, s1, 0x1
    slti v1, s1, 0xC
    bnel v1, zero, L0026FE94
    sll v0, s1, 3
    b L00270C98
    ld ra, 0x60(sp)
L0026FEC8:
    lw a0, 0x8(s3)
L0026FECC:
    addiu t0, zero, 0x1
    bnel a0, t0, L00270184
    addiu v1, zero, 0x2
    jal func_001EF220
    daddu a0, s2, zero
    daddu a3, v0, zero
    addiu a0, sp, 0x180
    addiu a1, s3, 0x3E0
    jal func_0031E060
    daddu a2, s2, zero
    lwc1 $f12, -0x7C24(gp)
    daddu a0, s2, zero
    jal func_00248520
    addiu a1, sp, 0x180
    lw v0, 0x5F8(s2)
    beql v0, zero, L0026FF6C
    daddu a0, s2, zero
    beqz s2, L0026FF1C
    daddu a1, s2, zero
    addiu a1, s2, 0x20
L0026FF1C:
    jal SendMsgCanCatching
    addiu a0, s3, 0x3E0
    beql v0, zero, L0026FF64
    addiu v0, zero, 0x3
    addiu a2, zero, 0x1
    addiu a0, s3, 0x3E0
    daddu a1, s2, zero
    addiu a3, zero, 0x4
    jal func_0031E1D0
    daddu t0, a2, zero
    lw v0, 0x520(s3)
    bnez v0, L0026FF68
    nop
    addiu v0, zero, 0x1
    sw v0, 0x420(s2)
    lw v0, 0x534(s3)
    b L0026FF68
    sw v0, 0x414(s2)
L0026FF64:
    sw v0, 0x420(s2)
L0026FF68:
    daddu a0, s2, zero
L0026FF6C:
    jal func_0024C300
    nop
    bnel v0, zero, L0026FF8C
    lw a0, 0x420(s2)
    lw v1, 0x5F8(s2)
    beqz v1, L00270170
    nop
    lw a0, 0x420(s2)
L0026FF8C:
    addiu v1, zero, 0x3
    bne a0, v1, L0026FFA0
    daddu s0, zero, zero
    b L00270000
    addiu s0, zero, 0x1
L0026FFA0:
    beqz s2, L0026FFAC
    daddu a1, s2, zero
    addiu a1, s2, 0x20
L0026FFAC:
    jal SendMsgCanCatching
    addiu a0, s3, 0x3E0
    beql v0, zero, L0026FFF8
    addiu v1, zero, 0x3
    addiu a2, zero, 0x1
    addiu a0, s3, 0x3E0
    daddu a1, s2, zero
    addiu a3, zero, 0x4
    jal func_0031E1D0
    daddu t0, a2, zero
    lw v1, 0x520(s3)
    bnez v1, L00270000
    nop
    addiu v1, zero, 0x3
    addiu s0, zero, 0x1
    sw v1, 0x420(s2)
    lw v1, 0x534(s3)
    b L00270000
    sw v1, 0x414(s2)
L0026FFF8:
    addiu s0, zero, 0x1
    sw v1, 0x420(s2)
L00270000:
    beql s0, zero, L00270114
    addiu v1, zero, 0x2
    addiu v0, zero, 0xC
    addiu a0, s3, 0x3E0
    sw v0, 0x8(s3)
    jal func_0031EBE0
    daddu a1, s2, zero
    lui a2, 0x7D
    daddu a0, s2, zero
    addiu a1, sp, 0x140
    jal func_0024C580
    addiu a2, a2, -0x57B8
    lui a2, 0x7D
    daddu a0, s2, zero
    addiu a1, sp, 0x100
    jal func_0024C580
    addiu a2, a2, -0x57B0
    addiu a0, sp, 0xA0
    jal func_001F9D00
    addiu a1, sp, 0x140
    addiu a0, sp, 0x90
    jal func_001F9D00
    addiu a1, sp, 0x100
    addiu a0, sp, 0x80
    addiu a1, sp, 0xA0
    jal func_000ED300
    addiu a2, sp, 0x90
    lui v0, 0x3F00
    addiu a0, sp, 0x70
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x80
    addiu a0, sp, 0x140
    jal func_001F9D70
    addiu a1, sp, 0x70
    lw v0, -0x4D3C(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
    sw v1, 0x9C(sp)
    bnez v0, L002700F4
    sw v1, 0xAC(sp)
    lb v0, -0x5284(gp)
    bnez v0, L002700E8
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
    addiu a2, a2, 0x1230
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L002700E8:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L002700F4:
    lw a0, -0x4D3C(gp)
    addiu a1, zero, 0x147
    addiu a2, sp, 0x140
    daddu a3, s2, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    b L0027016C
    lwc1 $f0, 0x1450(s2)
L00270114:
    sw v1, 0x8(s3)
    lw v1, 0x5F8(s2)
    bnel v1, zero, L00270144
    lw a0, 0x420(s2)
    addiu a2, zero, 0x1
    addiu a0, s3, 0x3E0
    sw a2, 0x5F8(s2)
    daddu a1, s2, zero
    addiu a3, zero, 0x4
    jal func_0031E1D0
    daddu t0, a2, zero
    lw a0, 0x420(s2)
L00270144:
    addiu v1, zero, 0x2
    bne a0, v1, L00270168
    nop
    lui v0, 0x3E
    daddu a1, zero, zero
    ori a0, v0, 0x6A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
L00270168:
    lwc1 $f0, 0x1450(s2)
L0027016C:
    swc1 $f0, 0x400(s2)
L00270170:
    lui v1, 0x85
    sw zero, 0x18(s3)
    addiu v1, v1, -0x5D40
    b L00270C4C
    sw v1, 0x18C(sp)
L00270184:
    bnel a0, v1, L00270228
    addiu a3, zero, 0x3
    jal func_00260100
    addiu a0, s2, 0x860
    mov.s $f20, $f0
    jal func_002600C0
    addiu a0, s2, 0x860
    nop
    nop
    div.s $f1, $f0, $f20
    lwc1 $f0, -0x7C60(gp)
    c.le.s $f1, $f0
    bc1f L002701C0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002701C0:
    beql v0, zero, L002701D4
    andi s0, v0, 0xFF
    lw v0, 0x18(s3)
    sltu v0, zero, v0
    andi s0, v0, 0xFF
L002701D4:
    jal func_0024C300
    daddu a0, s2, zero
    bnel v0, zero, L002701F4
    addiu v0, zero, 0x3
    addiu v1, zero, 0x1
    bnel s0, v1, L00270C50
    lw a2, 0x5FC(s2)
    addiu v0, zero, 0x3
L002701F4:
    bnez s0, L0027020C
    sw v0, 0x8(s3)
    daddu a0, s2, zero
    addiu a1, zero, 0x58
    jal func_0024BF30
    daddu a2, zero, zero
L0027020C:
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x1F
    addiu v1, zero, 0x3
    sw v1, 0x5F4(s2)
    b L00270C4C
    sb zero, 0x382(s2)
L00270228:
    bnel a0, a3, L0027047C
    addiu v1, zero, 0x4
    lw v0, 0x2C(s3)
    bnel v0, t0, L00270314
    daddu a0, s2, zero
    lbu v0, 0x37C(s2)
    beql v0, zero, L00270250
    lwc1 $f1, -0x7EFC(gp)
    b L00270258
    lwc1 $f20, 0x12AC(s2)
L00270250:
    lwc1 $f0, 0x12AC(s2)
    mul.s $f20, $f1, $f0
L00270258:
    lw a1, 0x8C(s3)
    jal func_001FA2C0
    addiu a0, sp, 0xC0
    lui a2, 0x88
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xC0
    jal func_001DA790
    addiu a2, a2, 0xF30
    lwc1 $f0, 0xB0(sp)
    daddu a0, s2, zero
    addiu a1, zero, 0x57
    daddu a2, zero, zero
    daddu s1, zero, zero
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x140(s3)
    lwc1 $f0, 0xB8(sp)
    mul.s $f0, $f0, $f20
    jal func_0024BF30
    swc1 $f0, 0x148(s3)
    beql v0, zero, L002702C8
    addiu v0, zero, 0x3
    lwc1 $f12, 0x1454(s2)
    jal func_0025FE00
    addiu a0, s2, 0x860
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x21
    addiu v0, zero, 0x3
L002702C8:
    daddu a0, s2, zero
    jal func_001EF220
    sw v0, 0x5F4(s2)
    daddu a1, v0, zero
    jal func_00274AF0
    addiu a0, s3, 0x1C0
    lw v0, 0x3CC(s2)
    addiu a0, s3, 0x1C0
    addiu v0, v0, 0x7FFF
    jal func_00274B00
    addiu a1, v0, 0x1
    addiu a0, s3, 0x1C0
    daddu a1, s2, zero
    jal func_00274CE0
    daddu a2, zero, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0027033C
    sw v1, 0xBC(sp)
L00270314:
    addiu a1, zero, 0x58
    jal func_0024BF30
    daddu a2, zero, zero
    beql v0, zero, L00270340
    lw a0, 0x18(s3)
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x1F
    addiu v1, zero, 0x3
    sw v1, 0x5F4(s2)
L0027033C:
    lw a0, 0x18(s3)
L00270340:
    andi v1, a0, 0xC
    beql v1, zero, L002703F4
    andi v1, a0, 0x2
    lbu v0, 0x2720(s2)
L00270350:
    beql v0, zero, L002703A8
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, 0x55
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f12, 0x145C(s2)
    jal func_0025FE00
    addiu a0, s2, 0x860
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x23
    addiu v1, zero, 0x5
    addiu v0, zero, 0x9
    sw v1, 0x5F4(s2)
    sw v0, 0x8(s3)
    sw zero, 0x14(s3)
    sw zero, 0x18(s3)
    jal func_002F1700
    lw a0, 0x424(s2)
    b L00270C4C
    nop
L002703A8:
    addiu a1, zero, 0x4C
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f0, 0x1458(s2)
    lui v0, 0x3FC0
    mtc1 v0, $f1
    addiu a0, s2, 0x860
    jal func_0025FE00
    mul.s $f12, $f1, $f0
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x26
    addiu a0, zero, 0x7
    addiu v1, zero, 0x5
    sw a0, 0x5F4(s2)
    sw v1, 0x8(s3)
    sw zero, 0x14(s3)
    b L00270C4C
    sw zero, 0x18(s3)
L002703F4:
    beql v1, zero, L00270438
    lw v1, 0x0(s4)
    daddu a0, s2, zero
    addiu a1, zero, 0x56
    jal func_0024BF30
    daddu a2, zero, zero
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x22
    addiu v0, zero, 0x4
    sw v0, 0x5F4(s2)
    sw v0, 0x8(s3)
    sw zero, 0x18(s3)
    jal func_002F1700
    lw a0, 0x424(s2)
    b L00270C4C
    nop
L00270438:
    andi v1, v1, 0x20
    bnez v1, L00270C4C
    nop
    daddu a0, s2, zero
    addiu a1, zero, 0x5E
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f12, 0x1464(s2)
    jal func_0025FE00
    addiu a0, s2, 0x860
    sw zero, 0x5F4(s2)
    addiu v0, zero, 0x8
    sw v0, 0x8(s3)
    jal func_002F1700
    lw a0, 0x424(s2)
    b L00270C4C
    nop
L0027047C:
    bnel a0, v1, L00270524
    addiu v1, zero, 0x5
    lw v0, 0x5F8(s2)
    bnez v0, L002704AC
    daddu s0, zero, zero
    addiu a0, s3, 0x3E0
    daddu a1, s2, zero
    daddu a2, zero, zero
    jal func_0031E1D0
    daddu a3, zero, zero
    b L002704BC
    addiu s0, zero, 0x1
L002704AC:
    lw v0, 0x18(s3)
    andi v0, v0, 0xC
    bnel v0, zero, L00270350
    lbu v0, 0x2720(s2)
L002704BC:
    jal func_0024C300
    daddu a0, s2, zero
    bnel v0, zero, L002704DC
    daddu a0, s3, zero
    addiu v1, zero, 0x1
    bne s0, v1, L00270C4C
    nop
    daddu a0, s3, zero
L002704DC:
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s2, zero
    addiu a0, s3, 0x3E0
    daddu a1, s2, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    jal func_0031E1D0
    addiu t0, zero, 0x1
    addiu a0, zero, 0xA
    jal func_004E3970
    sw zero, 0x5F8(s2)
    jal func_00274A50
    addiu a0, s3, 0x1C0
    jal func_002F1700
    lw a0, 0x424(s2)
    b L00270C4C
    nop
L00270524:
    bnel a0, v1, L00270580
    addiu v1, zero, 0x6
    jal func_0024C300
    daddu a0, s2, zero
    beqz v0, L00270C4C
    nop
    daddu a0, s2, zero
    addiu a1, zero, 0x4D
    jal func_0024BF30
    daddu a2, zero, zero
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x27
    addiu v0, zero, 0x8
    sw v0, 0x5F4(s2)
    jal func_002F1700
    lw a0, 0x424(s2)
    addiu a0, zero, 0x6
    addiu v1, zero, 0x1
    sw a0, 0x8(s3)
    sw zero, 0x14(s3)
    b L00270C4C
    sb v1, 0x395(s2)
L00270580:
    bnel a0, v1, L002706A0
    addiu v1, zero, 0x7
    jal func_0024C300
    daddu a0, s2, zero
    beqz v0, L00270C4C
    nop
    lw v0, 0x14(s3)
    daddu a0, s2, zero
    addiu v0, v0, 0x1
    jal func_0024C3F0
    sw v0, 0x14(s3)
    lw v0, 0x0(s4)
    andi v0, v0, 0x20
    beql v0, zero, L00270654
    daddu a0, s2, zero
    lw v0, 0x14(s3)
    slti at, v0, 0x3
    beql at, zero, L0027060C
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, 0x4E
    jal func_0024BF30
    addiu a2, zero, 0x1
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x28
    addiu a0, zero, 0x9
    addiu v1, zero, 0x6
    sw a0, 0x5F4(s2)
    sw v1, 0x8(s3)
    sw zero, 0x18(s3)
    lw v1, 0x2648(s2)
    addiu v1, v1, 0x1
    b L00270C4C
    sw v1, 0x2648(s2)
L0027060C:
    addiu a1, zero, 0x50
    jal func_0024BF30
    addiu a2, zero, 0x1
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x2A
    addiu v1, zero, 0xA
    addiu v0, zero, 0x7
    sw v1, 0x5F4(s2)
    addiu a0, zero, 0xD
    sw v0, 0x8(s3)
    sw zero, 0x18(s3)
    lw v0, 0x2648(s2)
    addiu v0, v0, 0x1
    jal func_004E3970
    sw v0, 0x2648(s2)
    b L00270C4C
    nop
L00270654:
    addiu a1, zero, 0x4F
    jal func_0024BF30
    addiu a2, zero, 0x1
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x29
    addiu v1, zero, 0x9
    addiu v0, zero, 0x8
    sw v1, 0x5F4(s2)
    addiu a0, s3, 0x3E0
    sw v0, 0x8(s3)
    daddu a1, s2, zero
    sw zero, 0x18(s3)
    daddu a2, zero, zero
    lw t0, 0x420(s2)
    jal func_0031E1D0
    addiu a3, zero, 0x1
    b L00270C4C
    nop
L002706A0:
    bnel a0, v1, L00270758
    addiu v1, zero, 0x8
    lw v0, 0x5F8(s2)
    bnel v0, zero, L002706E8
    daddu a0, s2, zero
    lw v0, 0x520(s3)
    beql v0, zero, L002706D0
    addiu a0, s3, 0x3E0
    lwc1 $f12, 0x1360(s2)
    jal func_00251280
    daddu a0, s2, zero
    addiu a0, s3, 0x3E0
L002706D0:
    daddu a1, s2, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x2
    jal func_0031E1D0
    addiu t0, zero, 0x1
    daddu a0, s2, zero
L002706E8:
    jal func_0024C300
    nop
    beqz v0, L00270C4C
    nop
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s2, zero
    daddu a0, s2, zero
    addiu a1, zero, 0xC
    jal func_0024BF30
    daddu a2, zero, zero
    sw zero, 0x144(s3)
    jal func_002F1700
    lw a0, 0x424(s2)
    addiu a0, s3, 0x3E0
    daddu a1, s2, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x2
    jal func_0031E1D0
    addiu t0, zero, 0x1
    jal func_002F1700
    lw a0, 0x424(s2)
    addiu a0, s3, 0x1C0
    jal func_00274A50
    sw zero, 0x5F8(s2)
    b L00270C4C
    nop
L00270758:
    bnel a0, v1, L002707F8
    addiu v1, zero, 0x9
    addiu a0, s2, 0x860
    jal func_002600C0
    daddu s0, zero, zero
    lui v0, 0x3F00
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1tl L0027078C
    daddu a0, s2, zero
    addiu s0, zero, 0x1
    daddu a0, s2, zero
L0027078C:
    jal func_0024C300
    nop
    beql v0, zero, L002707A4
    addiu a3, zero, 0x1
    addiu s0, zero, 0x1
    addiu a3, zero, 0x1
L002707A4:
    bne s0, a3, L00270C4C
    nop
    lw v0, 0x520(s3)
    beql v0, zero, L002707D4
    daddu a0, s3, zero
    addiu a0, s3, 0x3E0
    daddu a1, s2, zero
    daddu a2, zero, zero
    jal func_0031E1D0
    daddu t0, a3, zero
    sw zero, 0x5F8(s2)
    daddu a0, s3, zero
L002707D4:
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s2, zero
    jal func_002F1700
    lw a0, 0x424(s2)
    jal func_00274A50
    addiu a0, s3, 0x1C0
    b L00270C4C
    nop
L002707F8:
    bnel a0, v1, L002708B8
    addiu v1, zero, 0xA
    lwc1 $f12, 0x3E0(s2)
    jal func_0024C370
    daddu a0, s2, zero
    beqz v0, L00270C4C
    nop
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f2, -0x1DD0(v0)
    daddu a0, s2, zero
    lwc1 $f1, -0x1DCC(v1)
    addiu a1, zero, 0x54
    addiu a2, zero, 0x53
    addiu a3, zero, -0x1
    lui v0, 0x76
    daddu t0, zero, zero
    lwc1 $f0, -0x1DC8(v0)
    swc1 $f2, 0x1E0(sp)
    swc1 $f1, 0x1E4(sp)
    jal func_0024C0F0
    swc1 $f0, 0x1E8(sp)
    daddu a0, s2, zero
    addiu a1, zero, 0x54
    addiu a2, sp, 0x1E0
    jal func_0024C2B0
    addiu a3, zero, 0x2
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x24
    addiu v1, zero, 0x6
    addiu v0, zero, 0xA
    sw v1, 0x5F4(s2)
    sw v0, 0x8(s3)
    sw zero, 0x14(s3)
    sw zero, 0x18(s3)
    sw zero, 0x24(s3)
    jal func_002F1700
    lw a0, 0x424(s2)
    lw v1, 0x2648(s2)
    lui v0, 0x1F
    ori a1, v0, 0x6A9
    daddu a0, s2, zero
    addiu v0, v1, 0x1
    jal func_0024ADA0
    sw v0, 0x2648(s2)
    b L00270C4C
    sw v0, 0x28(s3)
L002708B8:
    bnel a0, v1, L00270ABC
    addiu v1, zero, 0xB
    jal func_002600C0
    addiu a0, s2, 0x860
    lui v1, 0x3F00
    lui v0, 0x3F80
    mtc1 v1, $f1
    nop
    div.s $f2, $f0, $f1
    nop
    mtc1 v0, $f0
    nop
    c.le.s $f2, $f0
    bc1tl L002708FC
    lwc1 $f1, 0x14(s3)
    mov.s $f2, $f0
    lwc1 $f1, 0x14(s3)
L002708FC:
    daddu a0, s2, zero
    lwc1 $f0, -0x7C14(gp)
    cvt.s.w $f1, $f1
    mula.s $f0, $f2
    madd.s $f0, $f0, $f1
    jal func_0024C300
    swc1 $f0, 0x24(s3)
    beql v0, zero, L00270934
    lwc1 $f1, 0x24(s3)
    lwc1 $f1, 0x24(s3)
    lwc1 $f0, -0x7C14(gp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x24(s3)
    lwc1 $f1, 0x24(s3)
L00270934:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00270954
    lwc1 $f1, 0x24(s3)
    swc1 $f0, 0x24(s3)
    lwc1 $f1, 0x24(s3)
L00270954:
    lui v0, 0x3F80
    mtc1 v0, $f0
    daddu a0, s2, zero
    addiu a1, zero, 0x54
    addiu a2, sp, 0x1D0
    sub.s $f0, $f0, $f1
    addiu a3, zero, 0x2
    sw zero, 0x1D8(sp)
    swc1 $f1, 0x1D4(sp)
    jal func_0024C2B0
    swc1 $f0, 0x1D0(sp)
    lui v0, 0x3FC0
    addiu a0, s2, 0x860
    mtc1 v0, $f2
    lui v0, 0x3F80
    lwc1 $f3, 0x24(s3)
    mtc1 v0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f20, $f2, $f3
    jal func_0025FE00
    mov.s $f12, $f20
    daddu a0, s2, zero
    jal func_0024C300
    daddu s0, zero, zero
    beql v0, zero, L00270A3C
    lbu v1, 0x34(s3)
    lw v0, 0x14(s3)
    daddu a0, s2, zero
    addiu v0, v0, 0x1
    jal func_0024C3F0
    sw v0, 0x14(s3)
    lw v1, 0x18(s3)
    andi v1, v1, 0xC
    beql v1, zero, L00270A48
    addiu s0, zero, 0x1
    lw v1, 0x14(s3)
    slti at, v1, 0x4
    beqz at, L00270A30
    nop
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x24
    addiu v1, zero, 0x6
    addiu v0, zero, 0xA
    sw v1, 0x5F4(s2)
    sw v0, 0x8(s3)
    sw zero, 0x18(s3)
    jal func_002F1700
    lw a0, 0x424(s2)
    lw v1, 0x2648(s2)
    addiu v1, v1, 0x1
    b L00270A48
    sw v1, 0x2648(s2)
L00270A30:
    addiu s0, zero, 0x1
    b L00270A48
    nop
L00270A3C:
    beqz v1, L00270A48
    nop
    addiu s0, zero, 0x1
L00270A48:
    beqz s0, L00270C4C
    nop
    addiu v0, zero, 0xB
    daddu a0, s2, zero
    sw v0, 0x8(s3)
    addiu a1, zero, 0x52
    addiu a2, zero, 0x51
    addiu a3, zero, -0x1
    jal func_0024C0F0
    daddu t0, zero, zero
    daddu a0, s2, zero
    addiu a1, zero, 0x52
    addiu a2, sp, 0x1D0
    jal func_0024C2B0
    addiu a3, zero, 0x2
    mov.s $f12, $f20
    jal func_0025FE00
    addiu a0, s2, 0x860
    daddu a0, s2, zero
    jal func_0024C260
    addiu a1, zero, 0x25
    addiu v0, zero, 0x6
    sw v0, 0x5F4(s2)
    jal func_002F1700
    lw a0, 0x424(s2)
    jal func_004E3970
    addiu a0, zero, 0xE
    b L00270C4C
    nop
L00270ABC:
    bnel a0, v1, L00270BCC
    addiu v1, zero, 0xC
    lw v0, 0x5F8(s2)
    bnel v0, zero, L00270B80
    daddu a0, s2, zero
    addiu a0, s3, 0x3E0
    daddu a1, s2, zero
    jal func_0031E1D0
    daddu a2, zero, zero
    lw s0, 0x28(s3)
    bltz s0, L00270B7C
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00270B44
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00270B34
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
    addiu a2, a2, 0x1080
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00270B34:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00270B44:
    beql v1, zero, L00270B78
    addiu v0, zero, -0x1
    lbu v0, 0x0(v1)
    beqz v0, L00270B74
    nop
    lw a0, 0x4(v1)
    beqz a0, L00270B74
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00270B74:
    addiu v0, zero, -0x1
L00270B78:
    sw v0, 0x28(s3)
L00270B7C:
    daddu a0, s2, zero
L00270B80:
    jal func_0024C300
    nop
    bnel v0, zero, L00270BAC
    daddu a0, s3, zero
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_002495B0
    daddu a0, s2, zero
    beqz v0, L00270C4C
    nop
    daddu a0, s3, zero
L00270BAC:
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s2, zero
    addiu a0, s3, 0x1C0
    jal func_00274A50
    sw zero, 0x5F8(s2)
    b L00270C4C
    nop
L00270BCC:
    bne a0, v1, L00270C4C
    nop
    addiu a0, s2, 0x860
    jal func_002600C0
    sb zero, 0x382(s2)
    lwc1 $f1, 0x1390(s2)
    c.lt.s $f0, $f1
    bc1t L00270C4C
    nop
    jal func_00680488
    nop
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x3F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L00270C2C
    addiu a1, zero, 0x5F
    addiu a1, zero, 0x60
L00270C2C:
    daddu a0, s2, zero
    jal func_0024BF30
    daddu a2, zero, zero
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s2, zero
    sw zero, 0x5F8(s2)
L00270C4C:
    lw a2, 0x5FC(s2)
L00270C50:
    blez a2, L00270C68
    nop
    addiu a0, s3, 0x3E0
    jal func_0031EED0
    daddu a1, s2, zero
    sw zero, 0x5FC(s2)
L00270C68:
    beqz s1, L00270C94
    nop
    lwc1 $f0, 0x140(s3)
    lui v1, 0x3F00
    mtc1 v1, $f1
    nop
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x140(s3)
    lwc1 $f0, 0x148(s3)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x148(s3)
L00270C94:
    ld ra, 0x60(sp)
L00270C98:
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x200
}
#pragma schedule on

