/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_002FB970(void);
extern "C" void func_002FBB40(void);
extern "C" void func_002FC440(void);
extern "C" void func_00343750(void);
extern "C" void func_003449F0(void);
extern "C" void func_00344B50(void);
extern "C" void func_00349540(void);
extern "C" void func_00349C60(void);
extern "C" void func_0034A660(void);
extern "C" void func_0034B1C0(void);
extern "C" void func_0034BD30(void);
extern "C" void func_0034BEF0(void);
extern "C" void func_0034C710(void);
extern "C" void func_0034C960(void);
extern "C" void func_0034D0A0(void);
extern "C" void func_0034D0E0(void);
#pragma schedule off
extern "C" asm void func_00340820(void) {
    addiu sp, sp, -0x460
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x3C0(sp)
    sw a1, 0x3D0(sp)
    sw a2, 0x3E0(sp)
    swc1 $f12, 0x3F0(sp)
    swc1 $f13, 0x400(sp)
    swc1 $f14, 0x410(sp)
    swc1 $f15, 0x420(sp)
    sw a3, 0x430(sp)
    sw t0, 0x440(sp)
    sw t1, 0x450(sp)
    addiu v0, sp, 0x1A0
    sw v0, 0x368(sp)
    lw v0, 0x368(sp)
    sw zero, 0x0(v0)
    lw v0, 0x368(sp)
    sw zero, 0x4(v0)
    addiu v1, sp, 0x198
    sw v1, 0x364(sp)
    lw v0, 0x364(sp)
    sw zero, 0x0(v0)
    lw a0, 0x364(sp)
    sw zero, 0x4(a0)
    addiu v0, zero, 0x1
    sb v0, 0x3BF(sp)
    lw v0, 0x3C0(sp)
    lbu v1, 0x25(v0)
    bnez v1, L0034090C
    nop
    sb zero, 0x3BE(sp)
    lw v1, 0x3C0(sp)
    lbu a1, 0x24(v1)
    beqz a1, L003408FC
    nop
    lw v0, 0x3C0(sp)
    addiu a2, v0, 0x20
    daddu a0, a2, zero
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    beqz v0, L003408FC
    nop
    addiu v0, zero, 0x1
    sb v0, 0x3BE(sp)
L003408FC:
    lbu v0, 0x3BE(sp)
    bnez v0, L0034090C
    nop
    sb zero, 0x3BF(sp)
L0034090C:
    lbu v0, 0x3BF(sp)
    sb v0, 0x3BD(sp)
    lbu a0, 0x3BD(sp)
    andi a1, a0, 0xFF
    bnez a1, L00340A1C
    nop
    addiu v0, zero, -0x1
    sw v0, 0x38C(sp)
    lw v1, 0x19C(sp)
    beqz v1, L0034099C
    nop
    lw v0, 0x19C(sp)
    sw v0, 0x31C(sp)
    lw v0, 0x31C(sp)
    ld a0, 0x0(v0)
    daddiu v0, a0, -0x1
    lw a0, 0x31C(sp)
    sd v0, 0x0(a0)
    bnez v0, L0034099C
    nop
    lw a0, 0x31C(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x31C(sp)
    ld fp, 0x8(v1)
    daddiu v0, fp, -0x1
    sd v0, 0x8(v1)
    bnez v0, L0034099C
    nop
    lw a0, 0x31C(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L0034099C:
    lw v1, 0x1A4(sp)
    beqz v1, L00340A0C
    nop
    lw v1, 0x1A4(sp)
    sw v1, 0x318(sp)
    lw v0, 0x318(sp)
    ld v0, 0x0(v0)
    daddiu s7, v0, -0x1
    lw v0, 0x318(sp)
    sd s7, 0x0(v0)
    bnez s7, L00340A0C
    nop
    lw a0, 0x318(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x318(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L00340A0C
    nop
    lw a0, 0x318(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340A0C:
    lw v1, 0x38C(sp)
    daddu v0, v1, zero
    b L00341D18
    nop
L00340A1C:
    addiu v1, zero, 0x1
    sb v1, 0x3BC(sp)
    lw v0, 0x3C0(sp)
    lbu v0, 0x3D(v0)
    bnez v0, L00340A80
    nop
    sb zero, 0x3BB(sp)
    lw s6, 0x3C0(sp)
    lbu v0, 0x3C(s6)
    beqz v0, L00340A70
    nop
    lw v0, 0x3C0(sp)
    addiu a0, v0, 0x38
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    beqz v0, L00340A70
    nop
    addiu a1, zero, 0x1
    sb a1, 0x3BB(sp)
L00340A70:
    lbu v0, 0x3BB(sp)
    bnez v0, L00340A80
    nop
    sb zero, 0x3BC(sp)
L00340A80:
    lbu a3, 0x3BC(sp)
    sb a3, 0x3BA(sp)
    lbu s5, 0x3BA(sp)
    andi v1, s5, 0xFF
    bnez v1, L00340B94
    nop
    addiu v0, zero, -0x1
    sw v0, 0x388(sp)
    lw v0, 0x19C(sp)
    beqz v0, L00340B14
    nop
    lw v1, 0x19C(sp)
    sw v1, 0x314(sp)
    lw v0, 0x314(sp)
    ld v0, 0x0(v0)
    daddiu v0, v0, -0x1
    lw a1, 0x314(sp)
    sd v0, 0x0(a1)
    bnez v0, L00340B14
    nop
    lw a2, 0x314(sp)
    daddu a0, a2, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v0, 0x314(sp)
    ld a0, 0x8(v0)
    daddiu v1, a0, -0x1
    sd v1, 0x8(v0)
    bnez v1, L00340B14
    nop
    lw a0, 0x314(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340B14:
    lw v1, 0x1A4(sp)
    beqz v1, L00340B84
    nop
    lw v0, 0x1A4(sp)
    sw v0, 0x310(sp)
    lw v0, 0x310(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x310(sp)
    sd v1, 0x0(v0)
    bnez v1, L00340B84
    nop
    lw a0, 0x310(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw a0, 0x310(sp)
    ld v1, 0x8(a0)
    daddiu v0, v1, -0x1
    sd v0, 0x8(a0)
    bnez v0, L00340B84
    nop
    lw a0, 0x310(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340B84:
    lw v1, 0x388(sp)
    daddu v0, v1, zero
    b L00341D18
    nop
L00340B94:
    lw v0, 0x3C0(sp)
    lw v1, 0x30(v0)
    sw v1, 0x2D8(sp)
    lw v0, 0x2D8(sp)
    sw v0, 0x3B4(sp)
    lw v0, 0x3D0(sp)
    bgez v0, L00340CAC
    nop
    addiu s4, zero, -0x1
    sw s4, 0x384(sp)
    lw v0, 0x19C(sp)
    beqz v0, L00340C2C
    nop
    lw v1, 0x19C(sp)
    sw v1, 0x30C(sp)
    lw v0, 0x30C(sp)
    ld a0, 0x0(v0)
    daddiu a1, a0, -0x1
    lw v0, 0x30C(sp)
    sd a1, 0x0(v0)
    bnez a1, L00340C2C
    nop
    lw a0, 0x30C(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw a0, 0x30C(sp)
    ld v0, 0x8(a0)
    daddiu v0, v0, -0x1
    sd v0, 0x8(a0)
    bnez v0, L00340C2C
    nop
    lw a0, 0x30C(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340C2C:
    lw v1, 0x1A4(sp)
    beqz v1, L00340CA0
    nop
    lw v0, 0x1A4(sp)
    sw v0, 0x308(sp)
    lw v0, 0x308(sp)
    ld a0, 0x0(v0)
    daddiu a1, a0, -0x1
    lw a2, 0x308(sp)
    sd a1, 0x0(a2)
    bnez a1, L00340CA0
    nop
    lw a3, 0x308(sp)
    daddu a0, a3, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x308(sp)
    ld s3, 0x8(v1)
    daddiu v0, s3, -0x1
    sd v0, 0x8(v1)
    bnez v0, L00340CA0
    nop
    lw a0, 0x308(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340CA0:
    lw v0, 0x384(sp)
    b L00341D18
    nop
L00340CAC:
    lw v0, 0x3B4(sp)
    bnez v0, L00340DB0
    nop
    addiu v0, zero, -0x1
    sw v0, 0x380(sp)
    lw a0, 0x19C(sp)
    beqz a0, L00340D30
    nop
    lw v0, 0x19C(sp)
    sw v0, 0x304(sp)
    lw a0, 0x304(sp)
    ld v0, 0x0(a0)
    daddiu a0, v0, -0x1
    lw v1, 0x304(sp)
    sd a0, 0x0(v1)
    bnez a0, L00340D30
    nop
    lw a0, 0x304(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x304(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L00340D30
    nop
    lw a0, 0x304(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340D30:
    lw v1, 0x1A4(sp)
    beqz v1, L00340DA4
    nop
    lw v0, 0x1A4(sp)
    sw v0, 0x300(sp)
    lw v0, 0x300(sp)
    ld v0, 0x0(v0)
    daddiu v0, v0, -0x1
    lw a0, 0x300(sp)
    sd v0, 0x0(a0)
    bnez v0, L00340DA4
    nop
    lw a1, 0x300(sp)
    daddu a0, a1, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw a3, 0x300(sp)
    ld v0, 0x8(a3)
    daddiu a0, v0, -0x1
    sd a0, 0x8(a3)
    bnez a0, L00340DA4
    nop
    lw a0, 0x300(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340DA4:
    lw v0, 0x380(sp)
    b L00341D18
    nop
L00340DB0:
    lw v1, 0x3D0(sp)
    lw v0, 0x3B4(sp)
    sltu v0, v1, v0
    bnez v0, L00340EC4
    nop
    addiu v0, zero, -0x1
    sw v0, 0x37C(sp)
    lw v0, 0x19C(sp)
    beqz v0, L00340E40
    nop
    lw v0, 0x19C(sp)
    sw v0, 0x2FC(sp)
    lw v0, 0x2FC(sp)
    ld v1, 0x0(v0)
    daddiu v0, v1, -0x1
    lw v1, 0x2FC(sp)
    sd v0, 0x0(v1)
    bnez v0, L00340E40
    nop
    lw a0, 0x2FC(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x2FC(sp)
    ld v0, 0x8(v1)
    daddiu a0, v0, -0x1
    sd a0, 0x8(v1)
    bnez a0, L00340E40
    nop
    lw a1, 0x2FC(sp)
    daddu a0, a1, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340E40:
    lw a3, 0x1A4(sp)
    beqz a3, L00340EB4
    nop
    lw a3, 0x1A4(sp)
    sw a3, 0x2F8(sp)
    lw v0, 0x2F8(sp)
    ld a0, 0x0(v0)
    daddiu v0, a0, -0x1
    lw a2, 0x2F8(sp)
    sd v0, 0x0(a2)
    bnez v0, L00340EB4
    nop
    lw a1, 0x2F8(sp)
    daddu a0, a1, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw a0, 0x2F8(sp)
    ld a1, 0x8(a0)
    daddiu a2, a1, -0x1
    sd a2, 0x8(a0)
    bnez a2, L00340EB4
    nop
    lw a0, 0x2F8(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340EB4:
    lw a0, 0x37C(sp)
    daddu v0, a0, zero
    b L00341D18
    nop
L00340EC4:
    lw v1, 0x3C0(sp)
    addiu a0, v1, 0x34
    sw a0, 0x2D4(sp)
    lw v0, 0x2D4(sp)
    lw v1, 0x3D0(sp)
    sll s2, v1, 3
    lw v0, 0x0(v0)
    addu v0, v0, s2
    sw v0, 0x2D0(sp)
    lw v0, 0x2D0(sp)
    sw v0, 0x360(sp)
    lw v0, 0x360(sp)
    lw v0, 0x0(v0)
    sw v0, 0x1A0(sp)
    lw v0, 0x360(sp)
    lw v0, 0x4(v0)
    sw v0, 0x328(sp)
    lw s1, 0x328(sp)
    lw v1, 0x1A4(sp)
    beq s1, v1, L00340FB8
    nop
    lw v0, 0x328(sp)
    beqz v0, L00340F40
    nop
    lw v0, 0x328(sp)
    sw v0, 0x2F4(sp)
    lw v0, 0x2F4(sp)
    ld v0, 0x0(v0)
    daddiu v0, v0, 0x1
    lw v1, 0x2F4(sp)
    sd v0, 0x0(v1)
L00340F40:
    lw v0, 0x1A4(sp)
    beqz v0, L00340FB0
    nop
    lw v0, 0x1A4(sp)
    sw v0, 0x2F0(sp)
    lw a0, 0x2F0(sp)
    ld a1, 0x0(a0)
    daddiu v1, a1, -0x1
    lw v0, 0x2F0(sp)
    sd v1, 0x0(v0)
    bnez v1, L00340FB0
    nop
    lw a0, 0x2F0(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x2F0(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L00340FB0
    nop
    lw a0, 0x2F0(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00340FB0:
    lw v1, 0x328(sp)
    sw v1, 0x1A4(sp)
L00340FB8:
    lw v0, 0x1A0(sp)
    sw v0, 0x2CC(sp)
    lw v0, 0x2CC(sp)
    sw v0, 0x2C8(sp)
    lw v1, 0x2C8(sp)
    addiu v0, v1, 0x4
    sw v0, 0x35C(sp)
    lw v0, 0x35C(sp)
    lw v0, 0x4(v0)
    sw v0, 0x2C4(sp)
    lw v0, 0x2C4(sp)
    sw v0, 0x2C0(sp)
    lw v0, 0x2C0(sp)
    sw v0, 0x3B0(sp)
    lw v0, 0x3E0(sp)
    bgez v0, L003410FC
    nop
    addiu v0, zero, -0x1
    sw v0, 0x378(sp)
    lw v0, 0x19C(sp)
    beqz v0, L00341078
    nop
    lw v0, 0x19C(sp)
    sw v0, 0x2EC(sp)
    lw v0, 0x2EC(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x2EC(sp)
    sd v1, 0x0(v0)
    bnez v1, L00341078
    nop
    lw a0, 0x2EC(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v0, 0x2EC(sp)
    ld v1, 0x8(v0)
    daddiu v1, v1, -0x1
    sd v1, 0x8(v0)
    bnez v1, L00341078
    nop
    lw a1, 0x2EC(sp)
    daddu a0, a1, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00341078:
    lw a2, 0x1A4(sp)
    beqz a2, L003410EC
    nop
    lw v0, 0x1A4(sp)
    sw v0, 0x2E8(sp)
    lw v0, 0x2E8(sp)
    ld v0, 0x0(v0)
    daddiu v0, v0, -0x1
    lw a0, 0x2E8(sp)
    sd v0, 0x0(a0)
    bnez v0, L003410EC
    nop
    lw a1, 0x2E8(sp)
    daddu a0, a1, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x2E8(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L003410EC
    nop
    lw a0, 0x2E8(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L003410EC:
    lw a0, 0x378(sp)
    daddu v0, a0, zero
    b L00341D18
    nop
L003410FC:
    lw a0, 0x3B0(sp)
    bnez a0, L003411E0
    nop
    addiu v0, zero, -0x1
    sw v0, 0x374(sp)
    lw v1, 0x19C(sp)
    beqz v1, L00341170
    nop
    lw fp, 0x19C(sp)
    ld v0, 0x0(fp)
    daddiu a0, v0, -0x1
    sd a0, 0x0(fp)
    bnez a0, L00341170
    nop
    daddu a0, fp, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v1, 0x8(fp)
    daddiu v1, v1, -0x1
    sd v1, 0x8(fp)
    bnez v1, L00341170
    nop
    daddu a0, fp, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00341170:
    lw v0, 0x1A4(sp)
    beqz v0, L003411D0
    nop
    lw s7, 0x1A4(sp)
    ld v0, 0x0(s7)
    daddiu a0, v0, -0x1
    sd a0, 0x0(s7)
    bnez a0, L003411D0
    nop
    daddu a0, s7, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v1, 0x8(s7)
    daddiu v0, v1, -0x1
    sd v0, 0x8(s7)
    bnez v0, L003411D0
    nop
    daddu a0, s7, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L003411D0:
    lw a0, 0x374(sp)
    daddu v0, a0, zero
    b L00341D18
    nop
L003411E0:
    lw v0, 0x3E0(sp)
    lw v1, 0x3B0(sp)
    sltu v1, v0, v1
    bnez v1, L003412CC
    nop
    addiu v0, zero, -0x1
    sw v0, 0x370(sp)
    lw v0, 0x19C(sp)
    beqz v0, L00341260
    nop
    lw s6, 0x19C(sp)
    ld v0, 0x0(s6)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s6)
    bnez v0, L00341260
    nop
    daddu a0, s6, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    daddu a0, v0, zero
    ld v0, 0x8(s6)
    daddiu a1, v0, -0x1
    sd a1, 0x8(s6)
    bnez a1, L00341260
    nop
    daddu a0, s6, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00341260:
    lw a3, 0x1A4(sp)
    beqz a3, L003412C0
    nop
    lw s5, 0x1A4(sp)
    ld v1, 0x0(s5)
    daddiu v0, v1, -0x1
    sd v0, 0x0(s5)
    bnez v0, L003412C0
    nop
    daddu a0, s5, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v1, 0x8(s5)
    daddiu v0, v1, -0x1
    sd v0, 0x8(s5)
    bnez v0, L003412C0
    nop
    daddu a0, s5, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L003412C0:
    lw v0, 0x370(sp)
    b L00341D18
    nop
L003412CC:
    lw a1, 0x1A0(sp)
    sw a1, 0x2BC(sp)
    lw a2, 0x2BC(sp)
    sw a2, 0x2B8(sp)
    lw v0, 0x2B8(sp)
    addiu v0, v0, 0x4
    sw v0, 0x324(sp)
    lw a0, 0x324(sp)
    addiu v1, a0, 0x8
    sw v1, 0x2B4(sp)
    lw a0, 0x2B4(sp)
    lw v0, 0x3E0(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x2B0(sp)
    lw v0, 0x2B0(sp)
    sw v0, 0x2AC(sp)
    lw v1, 0x2AC(sp)
    sw v1, 0x358(sp)
    lw v0, 0x358(sp)
    lw a0, 0x0(v0)
    sw a0, 0x198(sp)
    lw v0, 0x358(sp)
    lw a0, 0x4(v0)
    sw a0, 0x320(sp)
    lw v1, 0x320(sp)
    lw v0, 0x19C(sp)
    beq v1, v0, L003413D4
    nop
    lw a0, 0x320(sp)
    beqz a0, L0034136C
    nop
    lw v0, 0x320(sp)
    sw v0, 0x2E4(sp)
    lw v1, 0x2E4(sp)
    ld v0, 0x0(v1)
    daddiu v1, v0, 0x1
    lw v0, 0x2E4(sp)
    sd v1, 0x0(v0)
L0034136C:
    lw v0, 0x19C(sp)
    beqz v0, L003413CC
    nop
    lw s4, 0x19C(sp)
    ld v0, 0x0(s4)
    daddiu v1, v0, -0x1
    sd v1, 0x0(s4)
    bnez v1, L003413CC
    nop
    daddu a0, s4, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld a0, 0x8(s4)
    daddiu a1, a0, -0x1
    sd a1, 0x8(s4)
    bnez a1, L003413CC
    nop
    daddu a0, s4, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L003413CC:
    lw a0, 0x320(sp)
    sw a0, 0x19C(sp)
L003413D4:
    sw zero, 0x3A8(sp)
    b L003414DC
    nop
L003413E0:
    lw v0, 0x198(sp)
    sw v0, 0x2A8(sp)
    lw a0, 0x2A8(sp)
    sw a0, 0x2A4(sp)
    lw v0, 0x2A4(sp)
    addiu v0, v0, 0x24
    sw v0, 0x354(sp)
    lw a0, 0x354(sp)
    addiu v0, a0, 0x8
    sw v0, 0x2A0(sp)
    lw v1, 0x2A0(sp)
    lw v0, 0x3A8(sp)
    sll v0, v0, 3
    lw a0, 0x0(v1)
    addu a1, a0, v0
    sw a1, 0x29C(sp)
    lw a2, 0x29C(sp)
    sw a2, 0x298(sp)
    lw a3, 0x298(sp)
    sw a3, 0x350(sp)
    lw v0, 0x350(sp)
    lw v1, 0x0(v0)
    sw v1, 0x294(sp)
    lw s3, 0x294(sp)
    sw s3, 0x290(sp)
    lw v0, 0x290(sp)
    lw a0, 0x8(v0)
    addiu v0, zero, 0x3
    bne a0, v0, L003414D0
    nop
    lw v0, 0x198(sp)
    sw v0, 0x28C(sp)
    lw v0, 0x28C(sp)
    sw v0, 0x288(sp)
    lw v0, 0x288(sp)
    addiu a0, v0, 0x24
    sw a0, 0x34C(sp)
    lw v0, 0x34C(sp)
    addiu a0, v0, 0x8
    sw a0, 0x284(sp)
    lw v0, 0x284(sp)
    lw a0, 0x3A8(sp)
    sll v1, a0, 3
    lw a0, 0x0(v0)
    addu v0, a0, v1
    sw v0, 0x280(sp)
    lw v1, 0x280(sp)
    sw v1, 0x27C(sp)
    lw v0, 0x27C(sp)
    sw v0, 0x348(sp)
    lw v0, 0x348(sp)
    lw a0, 0x0(v0)
    sw a0, 0x278(sp)
    lw v0, 0x278(sp)
    sw v0, 0x274(sp)
    lw v1, 0x274(sp)
    lw v0, 0xC(v1)
    sw v0, 0x3AC(sp)
    b L00341520
    nop
L003414D0:
    lw v0, 0x3A8(sp)
    addiu v0, v0, 0x1
    sw v0, 0x3A8(sp)
L003414DC:
    lw v0, 0x198(sp)
    sw v0, 0x270(sp)
    lw a0, 0x270(sp)
    sw a0, 0x26C(sp)
    lw a1, 0x26C(sp)
    addiu v0, a1, 0x24
    sw v0, 0x344(sp)
    lw a3, 0x344(sp)
    lw v0, 0x4(a3)
    sw v0, 0x268(sp)
    lw a0, 0x268(sp)
    sw a0, 0x264(sp)
    lw a0, 0x3A8(sp)
    lw v0, 0x264(sp)
    sltu v0, a0, v0
    bnez v0, L003413E0
    nop
L00341520:
    lw v1, 0x3D0(sp)
    sw v1, 0x160(sp)
    lw v0, 0x3E0(sp)
    sw v0, 0x164(sp)
    lw v0, 0x3C0(sp)
    lw v0, 0x9C(v0)
    sw v0, 0x168(sp)
    mtc1 zero, $f0
    nop
    swc1 $f0, 0x16C(sp)
    sw zero, 0x170(sp)
    lw v0, 0x3C0(sp)
    addiu v0, v0, 0xB0
    sw v0, 0x260(sp)
    lw v0, 0x3C0(sp)
    lw v1, 0xAC(v0)
    sll v0, v1, 2
    addu v1, v0, v1
    sll a0, v1, 2
    lw v0, 0x260(sp)
    lw v1, 0x0(v0)
    addu v0, v1, a0
    sw v0, 0x25C(sp)
    lw a0, 0x3C0(sp)
    addiu a1, a0, 0xA8
    daddu a0, a1, zero
    lw v0, 0x25C(sp)
    daddu a1, v0, zero
    addiu a3, zero, 0x1
    daddu a2, a3, zero
    addiu a3, sp, 0x160
    jal func_0034A660
    nop
    addiu a0, sp, 0x110
    jal func_0034C710
    nop
    addiu a2, sp, 0x110
    daddu a0, a2, zero
    lw a1, 0x3AC(sp)
    jal func_0034C960
    nop
    lw a0, 0x198(sp)
    sw a0, 0x258(sp)
    lw a1, 0x258(sp)
    sw a1, 0x254(sp)
    lw a2, 0x254(sp)
    sw a2, 0x340(sp)
    lw a0, 0x340(sp)
    lw v0, 0x4(a0)
    sw v0, 0x250(sp)
    lw a0, 0x250(sp)
    sw a0, 0x24C(sp)
    lw v1, 0x24C(sp)
    sw v1, 0x3A0(sp)
    lw a0, 0x430(sp)
    bgez a0, L00341614
    nop
    lw v0, 0x3A0(sp)
    sw v0, 0x3A4(sp)
    b L00341638
    nop
L00341614:
    lw v1, 0x430(sp)
    sw v1, 0x3A4(sp)
    lw s2, 0x3A0(sp)
    lw v0, 0x3A4(sp)
    slt at, s2, v0
    beqz at, L00341638
    nop
    lw v0, 0x3A0(sp)
    sw v0, 0x3A4(sp)
L00341638:
    daddu s0, zero, zero
    b L00341B60
    nop
L00341644:
    lw v0, 0x198(sp)
    sw v0, 0x248(sp)
    lw v0, 0x248(sp)
    sw v0, 0x244(sp)
    lw v0, 0x244(sp)
    sw v0, 0x33C(sp)
    lw v0, 0x33C(sp)
    addiu v0, v0, 0x8
    sw v0, 0x240(sp)
    lw s1, 0x240(sp)
    sll v1, s0, 2
    lw v0, 0x0(s1)
    addu v0, v0, v1
    sw v0, 0x23C(sp)
    lw v0, 0x23C(sp)
    sw v0, 0x238(sp)
    lw v0, 0x238(sp)
    lw v0, 0x0(v0)
    sw v0, 0x39C(sp)
    addiu v1, zero, -0x1
    sw v1, 0x398(sp)
    lw v0, 0x198(sp)
    sw v0, 0x234(sp)
    lw v0, 0x234(sp)
    sw v0, 0x230(sp)
    addiu a0, sp, 0x188
    lw a1, 0x230(sp)
    daddu a2, s0, zero
    jal func_002FB970
    nop
    sw zero, 0x394(sp)
    b L00341754
    nop
L003416C8:
    lw v1, 0x394(sp)
    sll v0, v1, 3
    lw a0, 0x190(sp)
    addu v0, a0, v0
    sw v0, 0x22C(sp)
    lw v1, 0x22C(sp)
    sw v1, 0x338(sp)
    lw v0, 0x338(sp)
    lw v0, 0x0(v0)
    sw v0, 0x228(sp)
    lw a0, 0x228(sp)
    sw a0, 0x224(sp)
    lw v0, 0x224(sp)
    lw v1, 0x8(v0)
    addiu v0, zero, 0x2
    bne v1, v0, L00341748
    nop
    lw v0, 0x394(sp)
    sll v1, v0, 3
    lw v0, 0x190(sp)
    addu v0, v0, v1
    sw v0, 0x220(sp)
    lw v0, 0x220(sp)
    sw v0, 0x334(sp)
    lw v0, 0x334(sp)
    lw v0, 0x0(v0)
    sw v0, 0x21C(sp)
    lw v0, 0x21C(sp)
    sw v0, 0x218(sp)
    lw v0, 0x218(sp)
    lw v0, 0xC(v0)
    sw v0, 0x398(sp)
L00341748:
    lw v0, 0x394(sp)
    addiu v0, v0, 0x1
    sw v0, 0x394(sp)
L00341754:
    lw v0, 0x18C(sp)
    sw v0, 0x214(sp)
    lw v1, 0x394(sp)
    lw v0, 0x214(sp)
    sltu a0, v1, v0
    bnez a0, L003416C8
    nop
    addiu v0, sp, 0xE0
    daddu a0, v0, zero
    jal func_0034D0E0
    nop
    lw v1, 0x39C(sp)
    sw v1, 0xF0(sp)
    lw v1, 0x398(sp)
    sw v1, 0xEC(sp)
    lw a1, 0x39C(sp)
    lw v0, 0x3C0(sp)
    daddu a0, v0, zero
    addiu a2, sp, 0xF4
    addiu v0, sp, 0xF8
    daddu a3, v0, zero
    jal func_00343750
    nop
    lw v0, 0x198(sp)
    sw v0, 0x210(sp)
    lw v0, 0x210(sp)
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x180
    lw a1, 0x20C(sp)
    daddu a2, s0, zero
    jal func_002FBB40
    nop
    lw v0, 0x180(sp)
    sw v0, 0x208(sp)
    lw v1, 0x208(sp)
    beqz v1, L00341A0C
    nop
    lw v0, 0x180(sp)
    sw v0, 0x204(sp)
    lw v0, 0x204(sp)
    sw v0, 0x200(sp)
    lw a0, 0x200(sp)
    lw v0, 0x0(a0)
    bne s0, v0, L00341A0C
    nop
    addiu a0, sp, 0xD0
    jal func_0034D0A0
    nop
    daddu a0, v0, zero
    lw v0, 0x180(sp)
    sw v0, 0x1FC(sp)
    lw v1, 0x1FC(sp)
    sw v1, 0x1F8(sp)
    lw fp, 0x180(sp)
    sw fp, 0x1F4(sp)
    lw v0, 0x1F4(sp)
    sw v0, 0x1F0(sp)
    lw a0, 0x1F0(sp)
    lw v0, 0x4(a0)
    lw v1, 0x1F8(sp)
    lw v1, 0x0(v1)
    subu v0, v0, v1
    addiu v0, v0, 0x1
    sw v0, 0xDC(sp)
    sw zero, 0x390(sp)
    b L0034194C
    nop
L00341860:
    addiu s7, sp, 0xA0
    daddu a0, s7, zero
    jal func_0034D0E0
    nop
    lw a0, 0x180(sp)
    sw a0, 0x1EC(sp)
    lw v0, 0x1EC(sp)
    sw v0, 0x1E8(sp)
    lw v1, 0x1E8(sp)
    addiu v0, v1, 0x8
    sw v0, 0x330(sp)
    lw v0, 0x330(sp)
    addiu a0, v0, 0x8
    sw a0, 0x1E4(sp)
    lw v0, 0x1E4(sp)
    lw v1, 0x390(sp)
    sll v1, v1, 2
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0x1E0(sp)
    lw s6, 0x1E0(sp)
    sw s6, 0x1DC(sp)
    lw v0, 0x1DC(sp)
    lw v0, 0x0(v0)
    sw v0, 0xB0(sp)
    lw a0, 0x398(sp)
    sw a0, 0xAC(sp)
    lw v0, 0x3C0(sp)
    daddu a0, v0, zero
    lw a1, 0xB0(sp)
    addiu v0, sp, 0xB4
    daddu a2, v0, zero
    addiu a3, sp, 0xB8
    jal func_00343750
    nop
    daddu s5, v0, zero
    lw v1, 0xD4(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0xD8(sp)
    addu v0, v0, v1
    sw v0, 0x1D8(sp)
    addiu v0, sp, 0xD0
    daddu a0, v0, zero
    lw a1, 0x1D8(sp)
    addiu a2, zero, 0x1
    addiu v0, sp, 0xA0
    daddu a3, v0, zero
    jal func_00349C60
    nop
    addiu a0, sp, 0xC0
    daddu a1, zero, zero
    jal func_0034BEF0
    nop
    daddu v1, v0, zero
    lw a0, 0x390(sp)
    addiu v0, a0, 0x1
    sw v0, 0x390(sp)
L0034194C:
    lw v1, 0x180(sp)
    sw v1, 0x1D4(sp)
    lw v0, 0x1D4(sp)
    sw v0, 0x1D0(sp)
    lw v0, 0x1D0(sp)
    addiu v0, v0, 0x8
    sw v0, 0x32C(sp)
    lw v1, 0x32C(sp)
    lw v0, 0x4(v1)
    sw v0, 0x1CC(sp)
    lw a0, 0x1CC(sp)
    sw a0, 0x1C8(sp)
    lw v0, 0x390(sp)
    lw a0, 0x1C8(sp)
    sltu v1, v0, a0
    bnez v1, L00341860
    nop
    addiu v0, sp, 0x100
    addiu a0, sp, 0xD0
    beq v0, a0, L003419F4
    nop
    lw v0, 0xD4(sp)
    sll v1, v0, 1
    addu v0, v1, v0
    sll v1, v0, 4
    lw v0, 0xD8(sp)
    addu v0, v0, v1
    sw v0, 0x1C4(sp)
    lw s4, 0xD8(sp)
    sw s4, 0x1C0(sp)
    addiu v0, sp, 0x2DC
    addiu v1, sp, 0x2E0
    lbu v0, 0x0(v0)
    sb v0, 0x0(v1)
    addiu a0, sp, 0x100
    lw a1, 0x1C0(sp)
    lw v0, 0x1C4(sp)
    daddu a2, v0, zero
    lb a3, 0x2E0(sp)
    jal func_00349540
    nop
    daddu a0, v0, zero
L003419F4:
    lw v0, 0xDC(sp)
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xD0
    daddu a1, zero, zero
    jal func_0034BEF0
    nop
L00341A0C:
    lw v0, 0x120(sp)
    sll a0, v0, 1
    addu v0, a0, v0
    sll v1, v0, 4
    lw v0, 0x124(sp)
    addu v0, v0, v1
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x11C
    lw a1, 0x1BC(sp)
    addiu a2, zero, 0x1
    addiu a3, sp, 0xE0
    jal func_00349C60
    nop
    lw v1, 0x184(sp)
    beqz v1, L00341AA0
    nop
    lw s3, 0x184(sp)
    ld v0, 0x0(s3)
    daddiu a0, v0, -0x1
    sd a0, 0x0(s3)
    bnez a0, L00341AA0
    nop
    daddu a0, s3, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s3)
    bnez v0, L00341AA0
    nop
    daddu a0, s3, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00341AA0:
    addiu a0, sp, 0x100
    daddu a1, zero, zero
    jal func_0034BEF0
    nop
    addiu a0, sp, 0x188
    daddu a1, zero, zero
    jal func_002FC440
    nop
    lw a0, 0x39C(sp)
    bnez a0, L00341B58
    nop
    lw v1, 0x3C0(sp)
    lw a0, 0x9C(v1)
    sw a0, 0x158(sp)
    lwc1 $f0, 0x3F0(sp)
    swc1 $f0, 0x128(sp)
    lwc1 $f0, 0x400(sp)
    swc1 $f0, 0x12C(sp)
    lwc1 $f0, 0x410(sp)
    swc1 $f0, 0x130(sp)
    lwc1 $f0, 0x420(sp)
    swc1 $f0, 0x134(sp)
    lw v0, 0x3C0(sp)
    addiu v1, v0, 0xBC
    sw v1, 0x1B8(sp)
    lw v0, 0x3C0(sp)
    lw v0, 0xB8(v0)
    sll a0, v0, 2
    addu v0, a0, v0
    sll v1, v0, 4
    lw v0, 0x1B8(sp)
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0x1B4(sp)
    lw v0, 0x3C0(sp)
    addiu a0, v0, 0xB4
    lw a1, 0x1B4(sp)
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    addiu a3, sp, 0x110
    jal func_0034B1C0
    nop
    addiu a0, sp, 0x11C
    jal func_0034BD30
    nop
    daddu a0, v0, zero
L00341B58:
    addiu v0, s0, 0x1
    daddu s0, v0, zero
L00341B60:
    lw v0, 0x3A4(sp)
    sltu v1, s0, v0
    bnez v1, L00341644
    nop
    lw v0, 0x3C0(sp)
    lw v0, 0x9C(v0)
    sw v0, 0x158(sp)
    lwc1 $f0, 0x3F0(sp)
    swc1 $f0, 0x128(sp)
    lwc1 $f0, 0x400(sp)
    swc1 $f0, 0x12C(sp)
    lwc1 $f0, 0x410(sp)
    swc1 $f0, 0x130(sp)
    lwc1 $f0, 0x420(sp)
    swc1 $f0, 0x134(sp)
    lw v0, 0x3C0(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x1B0(sp)
    lw v0, 0x3C0(sp)
    lw v0, 0xB8(v0)
    sll v1, v0, 2
    addu v0, v1, v0
    sll v1, v0, 4
    lw a0, 0x1B0(sp)
    lw v0, 0x0(a0)
    addu v1, v0, v1
    sw v1, 0x1AC(sp)
    lw v0, 0x3C0(sp)
    addiu a0, v0, 0xB4
    lw a1, 0x1AC(sp)
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    addiu a3, sp, 0x110
    jal func_0034B1C0
    nop
    daddu a3, v0, zero
    lw v0, 0x3C0(sp)
    lw a0, 0x3C0(sp)
    lw v0, 0x9C(v0)
    daddu a1, v0, zero
    lw a2, 0x440(sp)
    jal func_003449F0
    nop
    daddu a1, v0, zero
    lw v0, 0x3C0(sp)
    lw a0, 0x3C0(sp)
    lw a1, 0x9C(v0)
    lw a2, 0x450(sp)
    jal func_00344B50
    nop
    daddu a0, v0, zero
    lw v0, 0x3C0(sp)
    lw a0, 0x9C(v0)
    addiu v1, a0, 0x1
    sw v1, 0x9C(v0)
    sw a0, 0x36C(sp)
    addiu a0, sp, 0x11C
    daddu a1, zero, zero
    jal func_0034BEF0
    nop
    lw v1, 0x19C(sp)
    beqz v1, L00341CB0
    nop
    lw s2, 0x19C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s2)
    bnez v0, L00341CB0
    nop
    daddu a0, s2, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s2)
    bnez v0, L00341CB0
    nop
    daddu a0, s2, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00341CB0:
    lw v0, 0x1A4(sp)
    beqz v0, L00341D10
    nop
    lw s1, 0x1A4(sp)
    ld v1, 0x0(s1)
    daddiu v0, v1, -0x1
    sd v0, 0x0(s1)
    bnez v0, L00341D10
    nop
    daddu a0, s1, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s1)
    bnez v0, L00341D10
    nop
    daddu a0, s1, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00341D10:
    lw v1, 0x36C(sp)
    daddu v0, v1, zero
L00341D18:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x460
    jr ra
    nop
}
#pragma schedule on

