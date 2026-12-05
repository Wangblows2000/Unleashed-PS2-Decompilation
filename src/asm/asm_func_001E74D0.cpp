/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F9C90(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001F9E60(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_001FA590(void);
extern "C" void func_00517E30(void);
extern "C" void func_005182E0(void);
extern "C" void func_0067B358(void);
#pragma schedule off
extern "C" asm void func_001E74D0(void) {
    addiu sp, sp, -0x4B0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, -0x5208(gp)
    lw v1, 0x0(v1)
    beqz v1, L001E750C
    daddu s4, a0, zero
    b L001E7510
    lw s0, 0x0(v1)
L001E750C:
    daddu s0, zero, zero
L001E7510:
    beql s0, zero, L001E7D28
    ld ra, 0x60(sp)
    lw v1, 0x12B0(s4)
    beqz v1, L001E7D24
    nop
    lwc1 $f1, 0x170(s0)
    lw v1, 0xDC(s0)
    lui v0, 0x85
    addiu a0, sp, 0x4A0
    lwc1 $f0, -0x7ED4(gp)
    addiu v0, v0, -0x5D40
    cvt.s.w $f1, $f1
    addiu a1, s0, 0x14C
    mul.s $f21, $f0, $f1
    lwc1 $f20, 0xA0(v1)
    jal func_00517E30
    sw v0, 0x4AC(sp)
    lw v0, 0xDC(s0)
    addiu a0, sp, 0x460
    jal func_005182E0
    addiu a1, v0, 0x100
    jal func_001F9E60
    addiu a0, sp, 0x460
    addiu a0, sp, 0x3E0
    jal func_001F9C90
    addiu a1, sp, 0x460
    lwc1 $f12, -0x7E68(gp)
    addiu a0, sp, 0x3F0
    jal func_001F8B20
    addiu a1, sp, 0x3E0
    addiu a0, sp, 0x420
    jal func_001F8A30
    addiu a1, sp, 0x3F0
    lui v0, 0x85
    addiu a0, sp, 0x3A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x420
    sw v0, 0x3EC(sp)
    jal func_001FA500
    addiu a2, sp, 0x460
    addiu a0, sp, 0x460
    jal func_001FA490
    addiu a1, sp, 0x3A0
    lwc1 $f0, 0x4A0(sp)
    lui v0, 0x85
    lwc1 $f1, 0x4A4(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x39C(sp)
    addiu a0, sp, 0x460
    swc1 $f0, 0x390(sp)
    addiu a1, sp, 0x390
    lwc1 $f0, 0x4A8(sp)
    swc1 $f1, 0x394(sp)
    jal func_001F9D70
    swc1 $f0, 0x398(sp)
    lui v0, 0x4000
    lui v1, 0x85
    mtc1 v0, $f0
    addiu v1, v1, -0x5D40
    div.s $f12, $f21, $f0
    sw v1, 0x39C(sp)
    nop
    nop
    jal func_0067B358
    nop
    lui v0, 0x3F80
    lui v1, 0x85
    mtc1 v0, $f1
    addiu v1, v1, -0x5D40
    mul.s $f2, $f1, $f0
    sw v0, 0x418(sp)
    sw v0, 0x388(sp)
    addiu a0, sp, 0x370
    lui v0, 0x44FA
    sw v1, 0x38C(sp)
    sw v1, 0x41C(sp)
    addiu a2, sp, 0x380
    sw v1, 0x40C(sp)
    mtc1 v0, $f1
    sw v0, 0x408(sp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x404(sp)
    mul.s $f0, $f20, $f0
    mul.s $f1, $f20, $f2
    swc1 $f0, 0x400(sp)
    neg.s $f0, $f1
    swc1 $f2, 0x384(sp)
    swc1 $f0, 0x380(sp)
    lw a1, 0x12B0(s4)
    swc1 $f2, 0x414(sp)
    jal func_000DB420
    swc1 $f1, 0x410(sp)
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x350
    lwc1 $f1, 0x414(sp)
    sw v0, 0x37C(sp)
    neg.s $f0, $f0
    sw v0, 0x38C(sp)
    swc1 $f0, 0x360(sp)
    sw v0, 0x36C(sp)
    lwc1 $f0, 0x418(sp)
    addiu a2, sp, 0x360
    neg.s $f1, $f1
    swc1 $f1, 0x364(sp)
    swc1 $f0, 0x368(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x10
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x330
    lwc1 $f1, 0x414(sp)
    sw v0, 0x35C(sp)
    swc1 $f0, 0x340(sp)
    sw v0, 0x36C(sp)
    lwc1 $f0, 0x418(sp)
    sw v0, 0x34C(sp)
    swc1 $f1, 0x344(sp)
    addiu a2, sp, 0x340
    swc1 $f0, 0x348(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x20
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x310
    lwc1 $f1, 0x414(sp)
    sw v0, 0x33C(sp)
    swc1 $f0, 0x320(sp)
    sw v0, 0x34C(sp)
    lwc1 $f0, 0x418(sp)
    sw v0, 0x32C(sp)
    neg.s $f1, $f1
    addiu a2, sp, 0x320
    swc1 $f1, 0x324(sp)
    swc1 $f0, 0x328(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x30
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2F0
    lwc1 $f1, 0x404(sp)
    sw v0, 0x31C(sp)
    swc1 $f0, 0x300(sp)
    sw v0, 0x32C(sp)
    lwc1 $f0, 0x408(sp)
    sw v0, 0x30C(sp)
    swc1 $f1, 0x304(sp)
    addiu a2, sp, 0x300
    swc1 $f0, 0x308(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x40
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2D0
    lwc1 $f1, 0x404(sp)
    sw v0, 0x2FC(sp)
    swc1 $f0, 0x2E0(sp)
    sw v0, 0x30C(sp)
    lwc1 $f0, 0x408(sp)
    sw v0, 0x2EC(sp)
    neg.s $f1, $f1
    addiu a2, sp, 0x2E0
    swc1 $f1, 0x2E4(sp)
    swc1 $f0, 0x2E8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x50
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2B0
    lwc1 $f1, 0x404(sp)
    sw v0, 0x2DC(sp)
    neg.s $f0, $f0
    sw v0, 0x2EC(sp)
    swc1 $f0, 0x2C0(sp)
    sw v0, 0x2CC(sp)
    lwc1 $f0, 0x408(sp)
    addiu a2, sp, 0x2C0
    swc1 $f1, 0x2C4(sp)
    swc1 $f0, 0x2C8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x60
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x290
    lwc1 $f1, 0x404(sp)
    sw v0, 0x2BC(sp)
    neg.s $f0, $f0
    sw v0, 0x2CC(sp)
    swc1 $f0, 0x2A0(sp)
    sw v0, 0x2AC(sp)
    lwc1 $f0, 0x408(sp)
    addiu a2, sp, 0x2A0
    neg.s $f1, $f1
    swc1 $f1, 0x2A4(sp)
    swc1 $f0, 0x2A8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x70
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x270
    lwc1 $f1, 0x404(sp)
    sw v0, 0x29C(sp)
    neg.s $f0, $f0
    sw v0, 0x2AC(sp)
    swc1 $f0, 0x280(sp)
    sw v0, 0x28C(sp)
    lwc1 $f0, 0x408(sp)
    addiu a2, sp, 0x280
    swc1 $f1, 0x284(sp)
    swc1 $f0, 0x288(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x80
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x250
    lwc1 $f1, 0x414(sp)
    sw v0, 0x27C(sp)
    neg.s $f0, $f0
    sw v0, 0x28C(sp)
    swc1 $f0, 0x260(sp)
    sw v0, 0x26C(sp)
    lwc1 $f0, 0x418(sp)
    addiu a2, sp, 0x260
    swc1 $f1, 0x264(sp)
    swc1 $f0, 0x268(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x90
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x230
    lwc1 $f1, 0x404(sp)
    sw v0, 0x25C(sp)
    swc1 $f0, 0x240(sp)
    sw v0, 0x26C(sp)
    lwc1 $f0, 0x408(sp)
    sw v0, 0x24C(sp)
    swc1 $f1, 0x244(sp)
    addiu a2, sp, 0x240
    swc1 $f0, 0x248(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0xA0
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x210
    lwc1 $f1, 0x414(sp)
    sw v0, 0x23C(sp)
    swc1 $f0, 0x220(sp)
    sw v0, 0x24C(sp)
    lwc1 $f0, 0x418(sp)
    sw v0, 0x22C(sp)
    swc1 $f1, 0x224(sp)
    addiu a2, sp, 0x220
    swc1 $f0, 0x228(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0xB0
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1F0
    lwc1 $f1, 0x414(sp)
    sw v0, 0x21C(sp)
    neg.s $f0, $f0
    sw v0, 0x22C(sp)
    swc1 $f0, 0x200(sp)
    sw v0, 0x20C(sp)
    lwc1 $f0, 0x418(sp)
    addiu a2, sp, 0x200
    neg.s $f1, $f1
    swc1 $f1, 0x204(sp)
    swc1 $f0, 0x208(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0xC0
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1D0
    lwc1 $f1, 0x404(sp)
    sw v0, 0x1FC(sp)
    neg.s $f0, $f0
    sw v0, 0x20C(sp)
    swc1 $f0, 0x1E0(sp)
    sw v0, 0x1EC(sp)
    lwc1 $f0, 0x408(sp)
    addiu a2, sp, 0x1E0
    neg.s $f1, $f1
    swc1 $f1, 0x1E4(sp)
    swc1 $f0, 0x1E8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0xD0
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1B0
    lwc1 $f1, 0x414(sp)
    sw v0, 0x1DC(sp)
    swc1 $f0, 0x1C0(sp)
    sw v0, 0x1EC(sp)
    lwc1 $f0, 0x418(sp)
    sw v0, 0x1CC(sp)
    neg.s $f1, $f1
    addiu a2, sp, 0x1C0
    swc1 $f1, 0x1C4(sp)
    swc1 $f0, 0x1C8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0xE0
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x190
    lwc1 $f1, 0x404(sp)
    sw v0, 0x1BC(sp)
    swc1 $f0, 0x1A0(sp)
    sw v0, 0x1CC(sp)
    lwc1 $f0, 0x408(sp)
    sw v0, 0x1AC(sp)
    neg.s $f1, $f1
    addiu a2, sp, 0x1A0
    swc1 $f1, 0x1A4(sp)
    swc1 $f0, 0x1A8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0xF0
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x170
    lwc1 $f1, 0x414(sp)
    sw v0, 0x19C(sp)
    swc1 $f0, 0x180(sp)
    sw v0, 0x1AC(sp)
    lwc1 $f0, 0x418(sp)
    sw v0, 0x18C(sp)
    swc1 $f1, 0x184(sp)
    addiu a2, sp, 0x180
    swc1 $f0, 0x188(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x100
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x150
    lwc1 $f1, 0x414(sp)
    sw v0, 0x17C(sp)
    swc1 $f0, 0x160(sp)
    sw v0, 0x18C(sp)
    lwc1 $f0, 0x418(sp)
    sw v0, 0x16C(sp)
    neg.s $f1, $f1
    addiu a2, sp, 0x160
    swc1 $f1, 0x164(sp)
    swc1 $f0, 0x168(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x110
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x130
    lwc1 $f1, 0x404(sp)
    sw v0, 0x15C(sp)
    swc1 $f0, 0x140(sp)
    sw v0, 0x16C(sp)
    lwc1 $f0, 0x408(sp)
    sw v0, 0x14C(sp)
    swc1 $f1, 0x144(sp)
    addiu a2, sp, 0x140
    swc1 $f0, 0x148(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x120
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x110
    lwc1 $f1, 0x404(sp)
    sw v0, 0x13C(sp)
    swc1 $f0, 0x120(sp)
    sw v0, 0x14C(sp)
    lwc1 $f0, 0x408(sp)
    sw v0, 0x12C(sp)
    neg.s $f1, $f1
    addiu a2, sp, 0x120
    swc1 $f1, 0x124(sp)
    swc1 $f0, 0x128(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x130
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xF0
    lwc1 $f1, 0x404(sp)
    sw v0, 0x11C(sp)
    neg.s $f0, $f0
    sw v0, 0x12C(sp)
    swc1 $f0, 0x100(sp)
    sw v0, 0x10C(sp)
    lwc1 $f0, 0x408(sp)
    addiu a2, sp, 0x100
    swc1 $f1, 0x104(sp)
    swc1 $f0, 0x108(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x140
    lwc1 $f0, 0x400(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xD0
    lwc1 $f1, 0x404(sp)
    sw v0, 0xFC(sp)
    neg.s $f0, $f0
    sw v0, 0x10C(sp)
    swc1 $f0, 0xE0(sp)
    sw v0, 0xEC(sp)
    lwc1 $f0, 0x408(sp)
    addiu a2, sp, 0xE0
    neg.s $f1, $f1
    swc1 $f1, 0xE4(sp)
    swc1 $f0, 0xE8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x150
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xB0
    lwc1 $f1, 0x414(sp)
    sw v0, 0xDC(sp)
    neg.s $f0, $f0
    sw v0, 0xEC(sp)
    swc1 $f0, 0xC0(sp)
    sw v0, 0xCC(sp)
    lwc1 $f0, 0x418(sp)
    addiu a2, sp, 0xC0
    swc1 $f1, 0xC4(sp)
    swc1 $f0, 0xC8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x160
    lwc1 $f0, 0x410(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x90
    lwc1 $f1, 0x414(sp)
    sw v0, 0xBC(sp)
    neg.s $f0, $f0
    sw v0, 0xCC(sp)
    swc1 $f0, 0xA0(sp)
    sw v0, 0xAC(sp)
    lwc1 $f0, 0x418(sp)
    addiu a2, sp, 0xA0
    neg.s $f1, $f1
    swc1 $f1, 0xA4(sp)
    swc1 $f0, 0xA8(sp)
    lw v0, 0x12B0(s4)
    jal func_000DB420
    addiu a1, v0, 0x170
    lui v0, 0x85
    daddu s3, zero, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    daddu s2, zero, zero
L001E7CB4:
    sll s1, s3, 6
L001E7CB8:
    lw v0, 0x12B0(s4)
    sll s0, s2, 4
    addiu a0, sp, 0x80
    addiu a1, sp, 0x460
    addu v0, v0, s1
    jal func_001FA590
    addu a2, v0, s0
    lw v0, 0x12B0(s4)
    addiu a0, sp, 0x70
    addiu a2, sp, 0x80
    addu v0, v0, s1
    jal func_000DB420
    addu a1, v0, s0
    lui a0, 0x85
    addiu s2, s2, 0x1
    addiu a0, a0, -0x5D40
    slti v1, s2, 0x4
    sw a0, 0x7C(sp)
    bnez v1, L001E7CB8
    sw a0, 0x8C(sp)
    addiu s3, s3, 0x1
    slti v1, s3, 0x6
    bnel v1, zero, L001E7CB4
    daddu s2, zero, zero
    sw a0, 0x40C(sp)
    sw a0, 0x41C(sp)
    sw a0, 0x4AC(sp)
L001E7D24:
    ld ra, 0x60(sp)
L001E7D28:
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x4B0
}
#pragma schedule on

