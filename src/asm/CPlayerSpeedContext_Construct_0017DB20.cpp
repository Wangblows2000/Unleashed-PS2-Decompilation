/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000E9D30(void);
extern "C" void CPlayerContext_Construct(void);
extern "C" void func_001785C0(void);
extern "C" void func_00193F60(void);
extern "C" void func_00194460(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA490(void);
extern "C" void CMatrixNodeNormal_Construct(void);
extern "C" void func_002D59D0(void);
extern "C" void func_002F17C0(void);
extern "C" void func_00303F30(void);
extern "C" void __construct_array(void);
#pragma schedule off
extern "C" asm void CPlayerSpeedContext_Construct(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal CPlayerContext_Construct
    daddu s0, a3, zero
    daddu a1, s2, zero
    jal func_001785C0
    addiu a0, s1, 0x120
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x3B00
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    sw v1, 0x0(s1)
    sw v0, 0x13C(s1)
    addiu a0, s1, 0x140
    sw zero, 0x130(s1)
    addiu a1, a1, 0x2DD0
    sw zero, 0x134(s1)
    sw zero, 0x138(s1)
    jal func_001F9760
    sw v0, 0x14C(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x150
    sw v0, 0x15C(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui v0, 0x85
    addiu a0, s1, 0x160
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x16C(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x190
    sw v0, 0x17C(s1)
    addiu a1, a1, 0x2DD0
    sw zero, 0x170(s1)
    sw zero, 0x174(s1)
    sw zero, 0x178(s1)
    sw v0, 0x18C(s1)
    sw zero, 0x180(s1)
    sw zero, 0x184(s1)
    sw zero, 0x188(s1)
    jal func_001F9760
    sw v0, 0x19C(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x1A0
    sw v0, 0x1AC(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui a1, 0x7C
    addiu a0, s1, 0x1B0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lui a1, 0x7C
    addiu a0, s1, 0x1F0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, s1, 0x2A0
    sw v1, 0x23C(s1)
    sw zero, 0x230(s1)
    sw zero, 0x234(s1)
    sw zero, 0x238(s1)
    sb zero, 0x240(s1)
    sw v1, 0x25C(s1)
    sw zero, 0x250(s1)
    sw v0, 0x254(s1)
    sw zero, 0x258(s1)
    sw v1, 0x26C(s1)
    sw zero, 0x260(s1)
    sw zero, 0x264(s1)
    sw zero, 0x268(s1)
    sb zero, 0x284(s1)
    sw v1, 0x29C(s1)
    sw zero, 0x290(s1)
    sw v0, 0x294(s1)
    sw zero, 0x298(s1)
    jal func_001F94C0
    sw v1, 0x2AC(s1)
    lui v0, 0x85
    addiu a0, s1, 0x2B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(s1)
    lui v0, 0x85
    addiu a0, s1, 0x2D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2DC(s1)
    lui v0, 0x85
    addiu a0, s1, 0x2E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2EC(s1)
    lui v0, 0x85
    addiu a0, s1, 0x2F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2FC(s1)
    lui v0, 0x85
    addiu a0, s1, 0x310
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x31C(s1)
    lui v1, 0x42C8
    lui t2, 0x85
    sw v1, 0x320(s1)
    lui v0, 0x7C
    lwc1 $f0, 0x2DC0(v0)
    lui a1, 0x7C
    lui a0, 0x7C
    lui t1, 0x7C
    lui t0, 0x7C
    lui a3, 0x7C
    swc1 $f0, 0x330(s1)
    lui a2, 0x7C
    lwc1 $f0, 0x2DC4(a0)
    lui v1, 0x7C
    lui v0, 0x7C
    addiu t2, t2, -0x5D40
    addiu a1, a1, 0x2DD0
    swc1 $f0, 0x334(s1)
    addiu a0, s1, 0x350
    lwc1 $f0, 0x2DC8(t1)
    swc1 $f0, 0x338(s1)
    lwc1 $f0, 0x2DCC(t0)
    swc1 $f0, 0x33C(s1)
    lwc1 $f0, 0x2DC0(a3)
    swc1 $f0, 0x340(s1)
    lwc1 $f0, 0x2DC4(a2)
    swc1 $f0, 0x344(s1)
    lwc1 $f0, 0x2DC8(v1)
    swc1 $f0, 0x348(s1)
    lwc1 $f0, 0x2DCC(v0)
    swc1 $f0, 0x34C(s1)
    jal func_001F9760
    sw t2, 0x35C(s1)
    sw zero, 0x360(s1)
    lui a1, 0x85
    sw zero, 0x364(s1)
    lui a2, 0xC4FA
    sw zero, 0x368(s1)
    addiu a1, a1, -0x5D40
    sw zero, 0x36C(s1)
    lui v1, 0xBF80
    sw zero, 0x370(s1)
    lui v0, 0x42C8
    sw zero, 0x374(s1)
    addiu a0, s1, 0x3E0
    lw a3, -0x6C60(gp)
    sw a3, 0x378(s1)
    sw zero, 0x37C(s1)
    sb zero, 0x380(s1)
    sw zero, 0x384(s1)
    sw a2, 0x38C(s1)
    sw zero, 0x390(s1)
    sw a1, 0x3AC(s1)
    sw zero, 0x3A0(s1)
    sw v1, 0x3A4(s1)
    sw zero, 0x3A8(s1)
    sw v0, 0x3B0(s1)
    sw zero, 0x3B4(s1)
    sw zero, 0x3B8(s1)
    sw zero, 0x3BC(s1)
    sw zero, 0x3C0(s1)
    sw zero, 0x3C4(s1)
    sw zero, 0x3C8(s1)
    sb zero, 0x3CC(s1)
    sw zero, 0x3D4(s1)
    jal func_001F94C0
    sw a1, 0x3EC(s1)
    sb zero, 0x3F0(s1)
    lui v0, 0x3F80
    sw zero, 0x3F4(s1)
    addiu a0, s1, 0x3FC
    jal func_002D59D0
    sw v0, 0x3F8(s1)
    jal func_002F17C0
    addiu a0, s1, 0x410
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x420
    sw v0, 0x42C(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    sw zero, 0x430(s1)
    lui v0, 0x85
    sb zero, 0x434(s1)
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    sw zero, 0x438(s1)
    addiu a0, s1, 0x440
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x44C(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x450
    sw v0, 0x45C(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    sw zero, 0x460(s1)
    addiu a0, s1, 0x468
    sb zero, 0x464(s1)
    addiu a1, sp, 0x6C
    addiu a2, sp, 0x68
    jal func_00194460
    sb zero, 0x465(s1)
    sw zero, 0x478(s1)
    addiu a0, zero, 0xB0
    sw zero, 0x47C(s1)
    sw zero, 0x480(s1)
    sw zero, 0x484(s1)
    sw zero, 0x488(s1)
    sw zero, 0x48C(s1)
    sw zero, 0x490(s1)
    sw zero, 0x494(s1)
    sw zero, 0x498(s1)
    sw zero, 0x49C(s1)
    sw zero, 0x4A0(s1)
    sw zero, 0x4A4(s1)
    sw zero, 0x4A8(s1)
    sw zero, 0x4AC(s1)
    sw zero, 0x4B0(s1)
    sw zero, 0x4B4(s1)
    sw zero, 0x4B8(s1)
    sw zero, 0x4BC(s1)
    sw zero, 0x4C0(s1)
    sw zero, 0x4C4(s1)
    sw zero, 0x4C8(s1)
    sw zero, 0x4CC(s1)
    sw zero, 0x4D0(s1)
    sw zero, 0x4D4(s1)
    sw zero, 0x4D8(s1)
    sw zero, 0x4DC(s1)
    sw zero, 0x4E0(s1)
    sw zero, 0x4E4(s1)
    sw zero, 0x4E8(s1)
    sw zero, 0x4EC(s1)
    sw zero, 0x4F0(s1)
    jal func_000D6BD0
    sw zero, 0x4F8(s1)
    daddu s3, v0, zero
    beql s3, zero, L0017DF44
    sw s3, 0x4FC(s1)
    jal CMatrixNodeNormal_Construct
    daddu a0, s3, zero
    daddu s3, v0, zero
    sw s3, 0x4FC(s1)
L0017DF44:
    addiu a0, zero, 0x20
    addiu s2, s1, 0x4FC
    jal func_000D6BD0
    sw zero, 0x500(s1)
    beql v0, zero, L0017DF88
    sw v0, 0x4(s2)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3A20
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s3, 0x18(v0)
    sw v0, 0x4(s2)
L0017DF88:
    bnel v0, zero, L0017DFD0
    addiu a0, s2, 0x4
    beqz s3, L0017DFAC
    nop
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0017DFAC:
    lui v0, 0x85
    addiu a0, sp, 0x64
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x64(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x64(sp)
    addiu a0, s2, 0x4
L0017DFD0:
    daddu a1, s3, zero
    jal func_000E9D30
    daddu a2, s3, zero
    jal func_000D6BD0
    addiu a0, zero, 0xB0
    daddu s3, v0, zero
    beql s3, zero, L0017E000
    sw s3, 0x504(s1)
    jal CMatrixNodeNormal_Construct
    daddu a0, s3, zero
    daddu s3, v0, zero
    sw s3, 0x504(s1)
L0017E000:
    addiu a0, zero, 0x20
    addiu s2, s1, 0x504
    jal func_000D6BD0
    sw zero, 0x508(s1)
    beql v0, zero, L0017E044
    sw v0, 0x4(s2)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3A20
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s3, 0x18(v0)
    sw v0, 0x4(s2)
L0017E044:
    bnel v0, zero, L0017E08C
    addiu a0, s2, 0x4
    beqz s3, L0017E068
    nop
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0017E068:
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x60(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x60(sp)
    addiu a0, s2, 0x4
L0017E08C:
    daddu a1, s3, zero
    jal func_000E9D30
    daddu a2, s3, zero
    sw zero, 0x50C(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    sb zero, 0x510(s1)
    addiu a0, s1, 0x520
    sw v0, 0x52C(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    sw s0, 0x530(s1)
    lui v0, 0x85
    sw zero, 0x534(s1)
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    sb zero, 0x538(s1)
    addiu a0, s1, 0x540
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x54C(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x550
    sw v0, 0x55C(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x560
    sw v0, 0x56C(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    jal func_00303F30
    addiu a0, s1, 0x570
    lui v0, 0x85
    addiu a0, s1, 0x5D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5DC(s1)
    lui v0, 0x85
    addiu a0, s1, 0x5E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5EC(s1)
    lui v1, 0xBF80
    lui v0, 0x85
    sw v1, 0x5F0(s1)
    lui a1, 0x7C
    sw zero, 0x5F8(s1)
    addiu v0, v0, -0x5D40
    sb zero, 0x5FC(s1)
    addiu a0, s1, 0x600
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x60C(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x610
    sw v0, 0x61C(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x620
    sw v0, 0x62C(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    sb zero, 0x630(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw zero, 0x634(s1)
    addiu a0, s1, 0x640
    jal func_001F94C0
    sw v0, 0x64C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x650
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x65C(s1)
    lui v1, 0x447A
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v1, 0x660(s1)
    addiu a0, s1, 0x670
    jal func_001F94C0
    sw v0, 0x67C(s1)
    sw zero, 0x680(s1)
    lui v0, 0x85
    sw zero, 0x684(s1)
    lui a1, 0x7C
    addiu v1, zero, -0x1
    sw zero, 0x688(s1)
    sw v1, 0x68C(s1)
    addiu v0, v0, -0x5D40
    sw zero, 0x690(s1)
    addiu a0, s1, 0x6A0
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x6AC(s1)
    sw zero, 0x6B0(s1)
    lui a1, 0x18
    sw zero, 0x6B4(s1)
    lui a2, 0x18
    lui v1, 0x3F80
    sw zero, 0x6B8(s1)
    addiu v0, zero, -0x1
    sw v1, 0x6BC(s1)
    sw v0, 0x6C0(s1)
    addiu a0, s1, 0x6E0
    sw zero, 0x6C4(s1)
    addiu a1, a1, -0x1A00
    sw v0, 0x6C8(s1)
    addiu a2, a2, -0x1A80
    sw zero, 0x6CC(s1)
    addiu a3, zero, 0x40
    sw zero, 0x6D0(s1)
    addiu t0, zero, 0x1A
    jal __construct_array
    sw zero, 0x6D4(s1)
    addiu a0, s1, 0xD68
    addiu a1, sp, 0x5C
    addiu a2, sp, 0x58
    jal func_00193F60
    sd zero, 0xD60(s1)
    daddu v0, s1, zero
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on
/* CPlayerSpeedContext_Construct was func_0017DB20 (address 0x0017DB20); evidence: analysis/naming/names.csv */
