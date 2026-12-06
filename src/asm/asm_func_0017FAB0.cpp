/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00166ED0(void);
extern "C" void func_00166F20(void);
extern "C" void func_001670B0(void);
extern "C" void func_00182C50(void);
extern "C" void func_00182C80(void);
extern "C" void func_00193180(void);
extern "C" void func_001932B0(void);
extern "C" void SqTable_ReadIntToAnyMap(void);
extern "C" void SqTable_ReadBoolToAnyMap(void);
extern "C" void func_001938E0(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void func_00307EC0(void);
extern "C" void func_00307F60(void);
extern "C" void func_00307FF0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0017FAB0(void) {
    addiu sp, sp, -0xB50
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x4C5C(gp)
    bnez v0, L0017FB18
    daddu s1, a1, zero
    lb v0, -0x5200(gp)
    bnel v0, zero, L0017FB14
    addiu v0, gp, -0x51FC
    jal func_00307EC0
    addiu a0, gp, -0x51FC
    lui a1, 0x30
    lui a2, 0x88
    addiu a0, gp, -0x51FC
    addiu a1, a1, 0x7F00
    jal func_00539F80
    addiu a2, a2, 0x120
    addiu v0, zero, 0x1
    sb v0, -0x5200(gp)
    addiu v0, gp, -0x51FC
L0017FB14:
    sw v0, -0x4C5C(gp)
L0017FB18:
    lw s0, -0x4C5C(gp)
    jal func_00307FF0
    daddu a0, s0, zero
    daddu a2, s1, zero
    addiu a0, sp, 0xAB0
    jal func_00307F60
    daddu a1, s0, zero
    lui a1, 0x7B
    lw s1, 0x114(s2)
    addiu a0, sp, 0xAA0
    jal func_000DCC90
    addiu a1, a1, 0x858
    lui v0, 0x4234
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x2
    addiu a3, sp, 0xAA0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1
    addiu a0, sp, 0xAA0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x3
    daddu a0, s1, zero
    lwc1 $f20, -0x7394(gp)
    sw v0, 0xB4C(sp)
    jal func_00193180
    addiu a1, sp, 0xB4C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L0017FBC4
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L0017FBC4:
    beqz a0, L0017FBDC
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0017FBDC:
    lui a1, 0x7B
    addiu a0, sp, 0xA90
    jal func_000DCC90
    addiu a1, a1, 0xB80
    lui v0, 0x4060
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x12
    addiu a3, sp, 0xA90
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1
    addiu a0, sp, 0xA90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA80
    jal func_000DCC90
    addiu a1, a1, 0xBA0
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x62
    addiu a3, sp, 0xA80
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0xA80
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA70
    jal func_000DCC90
    addiu a1, a1, 0xBB0
    lui v0, 0x428C
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x63
    addiu a3, sp, 0xA70
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0xA70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA60
    jal func_000DCC90
    addiu a1, a1, 0xBC0
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0xA60
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0xA60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA50
    jal func_000DCC90
    addiu a1, a1, 0xBE0
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0xA50
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0xA50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA40
    jal func_000DCC90
    addiu a1, a1, 0xC00
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x6
    addiu a3, sp, 0xA40
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0xA40
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA30
    jal func_000DCC90
    addiu a1, a1, 0xC20
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x7
    addiu a3, sp, 0xA30
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0xA30
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA20
    jal func_000DCC90
    addiu a1, a1, 0xC40
    lui v0, 0x4170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xA
    addiu a3, sp, 0xA20
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x10
    addiu a0, sp, 0xA20
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA10
    jal func_000DCC90
    addiu a1, a1, 0xC60
    lui v0, 0x42A0
    addiu a2, zero, 0x10
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a3, sp, 0xA10
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, a2, zero
    addiu a0, sp, 0xA10
    jal func_000D2760
    addiu a1, zero, -0x1
    lwc1 $f20, -0x7390(gp)
    daddu a0, s1, zero
    addiu a1, sp, 0xB48
    jal func_00193180
    sw zero, 0xB48(sp)
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L0017FE54
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L0017FE54:
    beqz a0, L0017FE6C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0017FE6C:
    lui a1, 0x7B
    addiu a0, sp, 0xA00
    jal func_000DCC90
    addiu a1, a1, 0xC70
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x9
    addiu a3, sp, 0xA00
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x10
    addiu a0, sp, 0xA00
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x9F0
    jal func_000DCC90
    addiu a1, a1, 0xC80
    lui v0, 0x42F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC
    addiu a3, sp, 0x9F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xF
    addiu a0, sp, 0x9F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x9E0
    jal func_000DCC90
    addiu a1, a1, 0xCA0
    lui v0, 0x42C8
    addiu a2, zero, 0xF
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a3, sp, 0x9E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, a2, zero
    addiu a0, sp, 0x9E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x9D0
    jal func_000DCC90
    addiu a1, a1, 0xCC0
    lwc1 $f12, -0x7DA8(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0xD
    addiu a3, sp, 0x9D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x9D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x9C0
    jal func_000DCC90
    addiu a1, a1, 0xCE0
    lui v0, 0x40A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xE
    addiu a3, sp, 0x9C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x9C0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x11
    daddu a0, s1, zero
    lwc1 $f20, -0x738C(gp)
    sw v0, 0xB44(sp)
    jal func_00193180
    addiu a1, sp, 0xB44
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L0017FFF4
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L0017FFF4:
    beqz a0, L0018000C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0018000C:
    lui a1, 0x7B
    addiu a0, sp, 0x9B0
    jal func_000DCC90
    addiu a1, a1, 0xD00
    lui v0, 0x3F00
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x1A
    addiu a3, sp, 0x9B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x9B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x9A0
    jal func_000DCC90
    addiu a1, a1, 0xD20
    lui v0, 0x4170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x1B
    addiu a3, sp, 0x9A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x9A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x990
    jal func_000DCC90
    addiu a1, a1, 0xD40
    lui v0, 0xC0A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x1C
    addiu a3, sp, 0x990
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x990
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x980
    jal func_000DCC90
    addiu a1, a1, 0xD60
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x1D
    addiu a3, sp, 0x980
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x980
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x1E
    daddu a0, s1, zero
    lwc1 $f20, -0x7388(gp)
    sw v0, 0xB40(sp)
    jal func_00193180
    addiu a1, sp, 0xB40
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00180154
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L00180154:
    beqz a0, L0018016C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0018016C:
    lui a1, 0x7B
    addiu a0, sp, 0x970
    jal func_000DCC90
    addiu a1, a1, 0xD80
    lwc1 $f12, -0x7DA4(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x1F
    addiu a3, sp, 0x970
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x970
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x960
    jal func_000DCC90
    addiu a1, a1, 0xDA0
    lui v0, 0x4000
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x6D
    addiu a3, sp, 0x960
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x960
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x950
    jal func_000DCC90
    addiu a1, a1, 0xDC0
    lui v0, 0x4100
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x6E
    addiu a3, sp, 0x950
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x950
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x6F
    daddu a0, s1, zero
    lwc1 $f20, -0x7384(gp)
    sw v0, 0xB3C(sp)
    jal func_00193180
    addiu a1, sp, 0xB3C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00180274
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L00180274:
    beqz a0, L0018028C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0018028C:
    addiu v0, zero, 0x21
    daddu a0, s1, zero
    lwc1 $f20, -0x7380(gp)
    sw v0, 0xB38(sp)
    jal func_00193180
    addiu a1, sp, 0xB38
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001802D8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001802D8:
    beqz a0, L001802F0
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001802F0:
    addiu v0, zero, 0x22
    daddu a0, s1, zero
    lwc1 $f20, -0x737C(gp)
    sw v0, 0xB34(sp)
    jal func_00193180
    addiu a1, sp, 0xB34
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L0018033C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L0018033C:
    beqz a0, L00180354
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00180354:
    addiu v0, zero, 0x23
    daddu a0, s1, zero
    lwc1 $f20, -0x7378(gp)
    sw v0, 0xB30(sp)
    jal func_00193180
    addiu a1, sp, 0xB30
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001803A0
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001803A0:
    beqz a0, L001803B8
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001803B8:
    lui a1, 0x7B
    addiu a0, sp, 0x940
    jal func_000DCC90
    addiu a1, a1, 0xDE0
    lui v0, 0x41A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x24
    addiu a3, sp, 0x940
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x12
    addiu a0, sp, 0x940
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x930
    jal func_000DCC90
    addiu a1, a1, 0xE00
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x25
    addiu a3, sp, 0x930
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x12
    addiu a0, sp, 0x930
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x920
    jal func_000DCC90
    addiu a1, a1, 0xE20
    lui v0, 0x4270
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x26
    addiu a3, sp, 0x920
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x12
    addiu a0, sp, 0x920
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x910
    jal func_000DCC90
    addiu a1, a1, 0xE40
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x27
    addiu a3, sp, 0x910
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x12
    addiu a0, sp, 0x910
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x900
    jal func_000DCC90
    addiu a1, a1, 0xE60
    lui v0, 0x4270
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x28
    addiu a3, sp, 0x900
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x12
    addiu a0, sp, 0x900
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x8F0
    jal func_000DCC90
    addiu a1, a1, 0xE80
    lui v0, 0x41C8
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x29
    addiu a3, sp, 0x8F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x12
    addiu a0, sp, 0x8F0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x2A
    daddu a0, s1, zero
    lwc1 $f20, -0x7374(gp)
    sw v0, 0xB2C(sp)
    jal func_00193180
    addiu a1, sp, 0xB2C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00180584
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L00180584:
    beqz a0, L0018059C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0018059C:
    addiu v0, zero, 0x2B
    daddu a0, s1, zero
    lwc1 $f20, -0x7370(gp)
    sw v0, 0xB28(sp)
    jal func_00193180
    addiu a1, sp, 0xB28
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001805E8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001805E8:
    beqz a0, L00180600
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00180600:
    addiu v0, zero, 0x2C
    daddu a0, s1, zero
    lwc1 $f20, -0x736C(gp)
    sw v0, 0xB24(sp)
    jal func_00193180
    addiu a1, sp, 0xB24
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L0018064C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L0018064C:
    beqz a0, L00180664
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00180664:
    addiu v0, zero, 0x2D
    daddu a0, s1, zero
    lwc1 $f20, -0x7368(gp)
    sw v0, 0xB20(sp)
    jal func_00193180
    addiu a1, sp, 0xB20
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001806B0
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001806B0:
    beqz a0, L001806C8
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001806C8:
    addiu v0, zero, 0x2E
    daddu a0, s1, zero
    lwc1 $f20, -0x7364(gp)
    sw v0, 0xB1C(sp)
    jal func_00193180
    addiu a1, sp, 0xB1C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00180714
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L00180714:
    beqz a0, L0018072C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0018072C:
    addiu v0, zero, 0x2F
    daddu a0, s1, zero
    lwc1 $f20, -0x7360(gp)
    sw v0, 0xB18(sp)
    jal func_00193180
    addiu a1, sp, 0xB18
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00180778
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L00180778:
    beqz a0, L00180790
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00180790:
    addiu v0, zero, 0x30
    daddu a0, s1, zero
    lwc1 $f20, -0x735C(gp)
    sw v0, 0xB14(sp)
    jal func_00193180
    addiu a1, sp, 0xB14
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001807DC
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001807DC:
    beqz a0, L001807F4
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001807F4:
    addiu v0, zero, 0x31
    daddu a0, s1, zero
    lwc1 $f20, -0x7358(gp)
    sw v0, 0xB10(sp)
    jal func_00193180
    addiu a1, sp, 0xB10
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00180840
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L00180840:
    beqz a0, L00180858
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00180858:
    addiu v0, zero, 0x32
    daddu a0, s1, zero
    lwc1 $f20, -0x7354(gp)
    sw v0, 0xB0C(sp)
    jal func_00193180
    addiu a1, sp, 0xB0C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001808A4
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001808A4:
    beqz a0, L001808BC
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001808BC:
    lui a1, 0x7B
    addiu a0, sp, 0x8E0
    jal func_000DCC90
    addiu a1, a1, 0xEA0
    lui v0, 0x40A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3E
    addiu a3, sp, 0x8E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x8E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x8D0
    jal func_000DCC90
    addiu a1, a1, 0xEB8
    lui v0, 0x42C8
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3F
    addiu a3, sp, 0x8D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x16
    addiu a0, sp, 0x8D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x8C0
    jal func_000DCC90
    addiu a1, a1, 0xED0
    lui v0, 0x4170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x45
    addiu a3, sp, 0x8C0
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x8C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x8B0
    jal func_000DCC90
    addiu a1, a1, 0xEF0
    lui v0, 0x40A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x46
    addiu a3, sp, 0x8B0
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x8B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x8A0
    jal func_000DCC90
    addiu a1, a1, 0xF10
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x44
    addiu a3, sp, 0x8A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x8A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x890
    jal func_000DCC90
    addiu a1, a1, 0xF30
    lui v0, 0x41B0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x42
    addiu a3, sp, 0x890
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x890
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x880
    jal func_000DCC90
    addiu a1, a1, 0xF50
    lui v0, 0x4130
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x43
    addiu a3, sp, 0x880
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x880
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x870
    jal func_000DCC90
    addiu a1, a1, 0xF70
    lui v0, 0x4130
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x41
    addiu a3, sp, 0x870
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x870
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x860
    jal func_000DCC90
    addiu a1, a1, 0xF90
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x48
    addiu a3, sp, 0x860
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x860
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x850
    jal func_000DCC90
    addiu a1, a1, 0xFB0
    lui v0, 0x4270
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x47
    addiu a3, sp, 0x850
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x850
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x840
    jal func_000DCC90
    addiu a1, a1, 0xFD0
    lui v0, 0x40A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x49
    addiu a3, sp, 0x840
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x840
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x830
    jal func_000DCC90
    addiu a1, a1, 0xFF0
    lui v0, 0x3F00
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4A
    addiu a3, sp, 0x830
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x830
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x820
    jal func_000DCC90
    addiu a1, a1, 0x1010
    lui v0, 0x3F80
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4B
    addiu a3, sp, 0x820
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x820
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x810
    jal func_000DCC90
    addiu a1, a1, 0x1030
    lui v0, 0x3F40
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x40
    addiu a3, sp, 0x810
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x810
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x800
    jal func_000DCC90
    addiu a1, a1, 0x1058
    lwc1 $f12, -0x7DA0(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, sp, 0x800
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xD
    addiu a0, sp, 0x800
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x7F0
    jal func_000DCC90
    addiu a1, a1, 0x1070
    lui v0, 0x4286
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x20
    addiu a3, sp, 0x7F0
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x15
    addiu a0, sp, 0x7F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x7E0
    jal func_000DCC90
    addiu a1, a1, 0x1088
    lui v0, 0x4194
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8
    addiu a3, sp, 0x7E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xD
    addiu a0, sp, 0x7E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x7D0
    jal func_000DCC90
    addiu a1, a1, 0x10A0
    lwc1 $f12, -0x7DA4(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x6A
    addiu a3, sp, 0x7D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xD
    addiu a0, sp, 0x7D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x7C0
    jal func_000DCC90
    addiu a1, a1, 0x10B8
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0xB
    addiu a3, sp, 0x7C0
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x10
    addiu a0, sp, 0x7C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x7B0
    jal func_000DCC90
    addiu a1, a1, 0x10C8
    lwc1 $f12, -0x7EC0(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x4C
    addiu a3, sp, 0x7B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x7B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x7A0
    jal func_000DCC90
    addiu a1, a1, 0x10E0
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x4D
    addiu a3, sp, 0x7A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x7A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x790
    jal func_000DCC90
    addiu a1, a1, 0x1100
    lui v0, 0x4120
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4E
    addiu a3, sp, 0x790
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x790
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x780
    jal func_000DCC90
    addiu a1, a1, 0x1110
    lwc1 $f12, -0x7EC0(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x58
    addiu a3, sp, 0x780
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x780
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x770
    jal func_000DCC90
    addiu a1, a1, 0x1128
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, zero, 0x64
    addiu t0, sp, 0x770
    addiu t1, s2, 0xD68
    jal SqTable_ReadIntToAnyMap
    daddu t2, zero, zero
    addiu a0, sp, 0x770
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x760
    jal func_000DCC90
    addiu a1, a1, 0x1140
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x2
    addiu a3, zero, 0x65
    addiu t0, sp, 0x760
    addiu t1, s2, 0xD68
    jal SqTable_ReadIntToAnyMap
    daddu t2, zero, zero
    addiu a0, sp, 0x760
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x750
    jal func_000DCC90
    addiu a1, a1, 0x1160
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, zero, 0x66
    addiu t0, sp, 0x750
    addiu t1, s2, 0xD68
    jal SqTable_ReadIntToAnyMap
    daddu t2, zero, zero
    addiu a0, sp, 0x750
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x740
    jal func_000DCC90
    addiu a1, a1, 0x1170
    lui v0, 0x4000
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x70
    addiu a3, sp, 0x740
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x740
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x730
    jal func_000DCC90
    addiu a1, a1, 0x1190
    lui v0, 0x4000
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x67
    addiu a3, sp, 0x730
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x730
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x720
    jal func_000DCC90
    addiu a1, a1, 0x11B0
    lui v0, 0x3F80
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x68
    addiu a3, sp, 0x720
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x720
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x710
    jal func_000DCC90
    addiu a1, a1, 0x11D0
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x19
    addiu t0, sp, 0x710
    addiu t1, s2, 0xD68
    jal SqTable_ReadBoolToAnyMap
    daddu t2, zero, zero
    addiu a0, sp, 0x710
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x700
    jal func_000DCC90
    addiu a1, a1, 0x11F0
    lui v0, 0xC1A4
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x13
    addiu a3, sp, 0x700
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x700
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x6F0
    jal func_000DCC90
    addiu a1, a1, 0x1210
    lui v0, 0xC23E
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x14
    addiu a3, sp, 0x6F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x6F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x6E0
    jal func_000DCC90
    addiu a1, a1, 0x1220
    lui v0, 0xC282
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x15
    addiu a3, sp, 0x6E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x6E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x6D0
    jal func_000DCC90
    addiu a1, a1, 0x1240
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x16
    addiu a3, sp, 0x6D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x6D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x6C0
    jal func_000DCC90
    addiu a1, a1, 0x1260
    lui v0, 0x42A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x17
    addiu a3, sp, 0x6C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x6C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x6B0
    jal func_000DCC90
    addiu a1, a1, 0x1280
    lui v0, 0x41A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x18
    addiu a3, sp, 0x6B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x6B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x6A0
    jal func_000DCC90
    addiu a1, a1, 0x12A0
    lui v0, 0x4020
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4F
    addiu a3, sp, 0x6A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x6A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x690
    jal func_000DCC90
    addiu a1, a1, 0x12C0
    lui v0, 0x4020
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x51
    addiu a3, sp, 0x690
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x690
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x680
    jal func_000DCC90
    addiu a1, a1, 0x12E0
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x50
    addiu a3, sp, 0x680
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x680
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x670
    jal func_000DCC90
    addiu a1, a1, 0x1300
    lui v0, 0x40A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x52
    addiu a3, sp, 0x670
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x670
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x660
    jal func_000DCC90
    addiu a1, a1, 0x1320
    lui v0, 0x4282
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x53
    addiu a3, sp, 0x660
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x660
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x650
    jal func_000DCC90
    addiu a1, a1, 0x1340
    lwc1 $f12, -0x7D9C(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x56
    addiu a3, sp, 0x650
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x650
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x640
    jal func_000DCC90
    addiu a1, a1, 0x1360
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x54
    addiu a3, sp, 0x640
    addiu t0, s2, 0xD68
    addiu t1, zero, 0x17
    jal func_001938E0
    mov.s $f13, $f12
    addiu a0, sp, 0x640
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x630
    jal func_000DCC90
    addiu a1, a1, 0x1380
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x55
    addiu a3, sp, 0x630
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x630
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x620
    jal func_000DCC90
    addiu a1, a1, 0x13A0
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x57
    addiu a3, sp, 0x620
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x620
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x610
    jal func_000DCC90
    addiu a1, a1, 0x13C0
    lui v0, 0x4170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x35
    addiu a3, sp, 0x610
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x610
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x600
    jal func_000DCC90
    addiu a1, a1, 0x13D0
    lwc1 $f12, -0x7D98(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x36
    addiu a3, sp, 0x600
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x600
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x5F0
    jal func_000DCC90
    addiu a1, a1, 0x13F0
    lui v0, 0x3E80
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x37
    addiu a3, sp, 0x5F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x5F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x5E0
    jal func_000DCC90
    addiu a1, a1, 0x1410
    lui v0, 0xC170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x33
    addiu a3, sp, 0x5E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x5E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x5D0
    jal func_000DCC90
    addiu a1, a1, 0x1430
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x34
    addiu a3, sp, 0x5D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x5D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x5C0
    jal func_000DCC90
    addiu a1, a1, 0x1450
    lui v0, 0x40C0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x38
    addiu a3, sp, 0x5C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x5C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x5B0
    jal func_000DCC90
    addiu a1, a1, 0x1470
    lui v0, 0x4234
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x39
    addiu a3, sp, 0x5B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x5B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x5A0
    jal func_000DCC90
    addiu a1, a1, 0x1490
    lui v0, 0x4234
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3A
    addiu a3, sp, 0x5A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x5A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x590
    jal func_000DCC90
    addiu a1, a1, 0x14B0
    lui v0, 0x4000
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3B
    addiu a3, sp, 0x590
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x590
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x580
    jal func_000DCC90
    addiu a1, a1, 0x14D0
    lui v0, 0x3F80
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3C
    addiu a3, sp, 0x580
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x580
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x570
    jal func_000DCC90
    addiu a1, a1, 0x14F0
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3D
    addiu a3, sp, 0x570
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x13
    addiu a0, sp, 0x570
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x560
    jal func_000DCC90
    addiu a1, a1, 0x1510
    lwc1 $f12, -0x7D94(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x59
    addiu a3, sp, 0x560
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x19
    addiu a0, sp, 0x560
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x550
    jal func_000DCC90
    addiu a1, a1, 0x1530
    lui v0, 0x3F80
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5A
    addiu a3, sp, 0x550
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x19
    addiu a0, sp, 0x550
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x540
    jal func_000DCC90
    addiu a1, a1, 0x1550
    lui v0, 0x40A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5B
    addiu a3, sp, 0x540
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x19
    addiu a0, sp, 0x540
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x530
    jal func_000DCC90
    addiu a1, a1, 0x1570
    lui v0, 0x4234
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5C
    addiu a3, sp, 0x530
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xD
    addiu a0, sp, 0x530
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x520
    jal func_000DCC90
    addiu a1, a1, 0x1590
    lui v0, 0x3FC0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5D
    addiu a3, sp, 0x520
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xD
    addiu a0, sp, 0x520
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x510
    jal func_000DCC90
    addiu a1, a1, 0x15B0
    lui v0, 0x41A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5E
    addiu a3, sp, 0x510
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xD
    addiu a0, sp, 0x510
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x500
    jal func_000DCC90
    addiu a1, a1, 0x15D0
    lwc1 $f12, -0x7D90(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x5F
    addiu a3, sp, 0x500
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1A
    addiu a0, sp, 0x500
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x4F0
    jal func_000DCC90
    addiu a1, a1, 0x15E0
    lui v0, 0x3F80
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x60
    addiu a3, sp, 0x4F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1A
    addiu a0, sp, 0x4F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x4E0
    jal func_000DCC90
    addiu a1, a1, 0x1600
    lui v0, 0x3F00
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a0, sp, 0xAB0
    addiu a2, zero, 0x61
    addiu a3, sp, 0x4E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1A
    addiu a0, sp, 0x4E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x114(s2)
    sw v0, 0x48C(s2)
    lw s1, 0x118(s2)
    lw v0, 0x490(s2)
    beql s1, v0, L00181964
    addiu a0, zero, 0x28
    beql s1, zero, L00181914
    lw s3, 0x490(s2)
    ld v0, 0x0(s1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s1)
    lw s3, 0x490(s2)
L00181914:
    beql s3, zero, L00181960
    sw s1, 0x490(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0018195C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0018195C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0018195C:
    sw s1, 0x490(s2)
L00181960:
    addiu a0, zero, 0x28
L00181964:
    jal func_000D6BD0
    nop
    beql v0, zero, L00181984
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x114
    daddu a1, v0, zero
L00181984:
    jal func_00182C80
    addiu a0, sp, 0x78
    addiu a0, sp, 0x78
    jal func_00182C50
    addiu a1, s2, 0x494
    addiu a0, sp, 0x78
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7B
    lw s1, 0x494(s2)
    addiu a0, sp, 0x4D0
    jal func_000DCC90
    addiu a1, a1, 0x858
    lui v0, 0x4234
    addiu a2, zero, 0x2
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a3, sp, 0x4D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, a2, zero
    addiu a0, sp, 0x4D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x4C0
    jal func_000DCC90
    addiu a1, a1, 0xB80
    lui v0, 0x4060
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x12
    addiu a3, sp, 0x4C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2
    addiu a0, sp, 0x4C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x4B0
    jal func_000DCC90
    addiu a1, a1, 0xBA0
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x62
    addiu a3, sp, 0x4B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x4B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x4A0
    jal func_000DCC90
    addiu a1, a1, 0xBB0
    lui v0, 0x428C
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x63
    addiu a3, sp, 0x4A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x4A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x490
    jal func_000DCC90
    addiu a1, a1, 0xBC0
    lui v0, 0x4148
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x490
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x490
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x480
    jal func_000DCC90
    addiu a1, a1, 0xBE0
    lui v0, 0x40F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x480
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x480
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x470
    jal func_000DCC90
    addiu a1, a1, 0xC00
    lwc1 $f12, -0x7F20(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x6
    addiu a3, sp, 0x470
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x470
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x460
    jal func_000DCC90
    addiu a1, a1, 0xC20
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x7
    addiu a3, sp, 0x460
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x460
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x450
    jal func_000DCC90
    addiu a1, a1, 0xC40
    lui v0, 0x40F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xA
    addiu a3, sp, 0x450
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x11
    addiu a0, sp, 0x450
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x440
    jal func_000DCC90
    addiu a1, a1, 0xC60
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x10
    addiu a3, sp, 0x440
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x11
    addiu a0, sp, 0x440
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x430
    jal func_000DCC90
    addiu a1, a1, 0xC70
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x9
    addiu a3, sp, 0x430
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x11
    addiu a0, sp, 0x430
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x420
    jal func_000DCC90
    addiu a1, a1, 0x1620
    lui v0, 0x3F00
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, sp, 0x420
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x420
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x410
    jal func_000DCC90
    addiu a1, a1, 0x1058
    lwc1 $f12, -0x7D8C(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, sp, 0x410
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x410
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x400
    jal func_000DCC90
    addiu a1, a1, 0x1088
    lui v0, 0x4194
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8
    addiu a3, sp, 0x400
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x400
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x3F0
    jal func_000DCC90
    addiu a1, a1, 0x10A0
    lwc1 $f12, -0x7DA4(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x6A
    addiu a3, sp, 0x3F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x3F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x3E0
    jal func_000DCC90
    addiu a1, a1, 0x10B8
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB
    addiu a3, sp, 0x3E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x11
    addiu a0, sp, 0x3E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x3D0
    jal func_000DCC90
    addiu a1, a1, 0xF10
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x44
    addiu a3, sp, 0x3D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x3D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x3C0
    jal func_000DCC90
    addiu a1, a1, 0xF30
    lui v0, 0x41B0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x42
    addiu a3, sp, 0x3C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x3C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x3B0
    jal func_000DCC90
    addiu a1, a1, 0xF50
    lui v0, 0x41C8
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x43
    addiu a3, sp, 0x3B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x3B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x3A0
    jal func_000DCC90
    addiu a1, a1, 0xF70
    lui v0, 0x41C8
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x41
    addiu a3, sp, 0x3A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x3A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x390
    jal func_000DCC90
    addiu a1, a1, 0xF90
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x48
    addiu a3, sp, 0x390
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x390
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x380
    jal func_000DCC90
    addiu a1, a1, 0xFB0
    lui v0, 0x4270
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x47
    addiu a3, sp, 0x380
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x380
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x370
    jal func_000DCC90
    addiu a1, a1, 0x1070
    lui v0, 0x4170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x20
    addiu a3, sp, 0x370
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x370
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x360
    jal func_000DCC90
    addiu a1, a1, 0x1590
    lui v0, 0x3FC0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5D
    addiu a3, sp, 0x360
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x360
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x350
    jal func_000DCC90
    addiu a1, a1, 0x15B0
    lui v0, 0x41A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5E
    addiu a3, sp, 0x350
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x350
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x340
    jal func_000DCC90
    addiu a1, a1, 0x12A0
    lui v0, 0x4020
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4F
    addiu a3, sp, 0x340
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x340
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x330
    jal func_000DCC90
    addiu a1, a1, 0x12C0
    lui v0, 0x4020
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x51
    addiu a3, sp, 0x330
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x330
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x320
    jal func_000DCC90
    addiu a1, a1, 0x12E0
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x50
    addiu a3, sp, 0x320
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x320
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x310
    jal func_000DCC90
    addiu a1, a1, 0x1300
    lui v0, 0x40A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x52
    addiu a3, sp, 0x310
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x310
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x300
    jal func_000DCC90
    addiu a1, a1, 0x1320
    lui v0, 0x4282
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x53
    addiu a3, sp, 0x300
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x300
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x2F0
    jal func_000DCC90
    addiu a1, a1, 0x1340
    lwc1 $f12, -0x7D88(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x56
    addiu a3, sp, 0x2F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x2F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x2E0
    jal func_000DCC90
    addiu a1, a1, 0x1360
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x54
    addiu a3, sp, 0x2E0
    addiu t0, s2, 0xD68
    addiu t1, zero, 0x18
    jal func_001938E0
    mov.s $f13, $f12
    addiu a0, sp, 0x2E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x2D0
    jal func_000DCC90
    addiu a1, a1, 0x1380
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x55
    addiu a3, sp, 0x2D0
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x2D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x2C0
    jal func_000DCC90
    addiu a1, a1, 0x13A0
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x57
    addiu a3, sp, 0x2C0
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x2C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x2B0
    jal func_000DCC90
    addiu a1, a1, 0x13C0
    lui v0, 0x4170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x35
    addiu a3, sp, 0x2B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x2B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x2A0
    jal func_000DCC90
    addiu a1, a1, 0x13D0
    lwc1 $f12, -0x7D84(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x36
    addiu a3, sp, 0x2A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x2A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x290
    jal func_000DCC90
    addiu a1, a1, 0x1410
    lui v0, 0xC170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x33
    addiu a3, sp, 0x290
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x290
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x280
    jal func_000DCC90
    addiu a1, a1, 0x1430
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x34
    addiu a3, sp, 0x280
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x280
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x270
    jal func_000DCC90
    addiu a1, a1, 0x1450
    lui v0, 0x40C0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x38
    addiu a3, sp, 0x270
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x270
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x260
    jal func_000DCC90
    addiu a1, a1, 0x1470
    lui v0, 0x4234
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x39
    addiu a3, sp, 0x260
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x260
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x250
    jal func_000DCC90
    addiu a1, a1, 0x1490
    lui v0, 0x4234
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3A
    addiu a3, sp, 0x250
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x250
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x240
    jal func_000DCC90
    addiu a1, a1, 0x14B0
    lui v0, 0x4000
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3B
    addiu a3, sp, 0x240
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x240
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x230
    jal func_000DCC90
    addiu a1, a1, 0x14D0
    lui v0, 0x3F80
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3C
    addiu a3, sp, 0x230
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x230
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x220
    jal func_000DCC90
    addiu a1, a1, 0x14F0
    lui v0, 0x41F0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x3D
    addiu a3, sp, 0x220
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x14
    addiu a0, sp, 0x220
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x5C
    daddu a0, s1, zero
    lwc1 $f20, -0x7350(gp)
    sw v0, 0xB08(sp)
    jal func_00193180
    addiu a1, sp, 0xB08
    addiu s1, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001824E8
    lw a0, 0x0(s1)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s1)
L001824E8:
    beqz a0, L00182500
    sw v0, 0x0(s1)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00182500:
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L00182520
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x48C
    daddu a1, v0, zero
L00182520:
    jal func_00182C80
    addiu a0, sp, 0x70
    addiu a0, sp, 0x70
    jal func_00182C50
    addiu a1, s2, 0x49C
    addiu a0, sp, 0x70
    jal func_00166F20
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L00182560
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x494
    daddu a1, v0, zero
L00182560:
    jal func_00182C80
    addiu a0, sp, 0x68
    addiu a0, sp, 0x68
    jal func_00182C50
    addiu a1, s2, 0x4A4
    addiu a0, sp, 0x68
    jal func_00166F20
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L0018259C
    daddu a1, v0, zero
    jal func_00166ED0
    daddu a0, v0, zero
    daddu a1, v0, zero
L0018259C:
    jal func_00182C80
    addiu a0, sp, 0x60
    addiu a0, sp, 0x60
    jal func_00182C50
    addiu a1, s2, 0x4AC
    addiu a0, sp, 0x60
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7B
    lw s1, 0x4AC(s2)
    addiu a0, sp, 0x210
    jal func_000DCC90
    addiu a1, a1, 0x1638
    lui v0, 0x4170
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x80
    addiu a3, sp, 0x210
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x210
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x200
    jal func_000DCC90
    addiu a1, a1, 0x1650
    lwc1 $f12, -0x7DA4(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x81
    addiu a3, sp, 0x200
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x200
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x1F0
    jal func_000DCC90
    addiu a1, a1, 0x1670
    lui v0, 0x41A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x82
    addiu a3, sp, 0x1F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x1F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x1E0
    jal func_000DCC90
    addiu a1, a1, 0x1690
    lui v0, 0x40A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x83
    addiu a3, sp, 0x1E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x1E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x1D0
    jal func_000DCC90
    addiu a1, a1, 0x16B0
    lui v0, 0x4120
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x84
    addiu a3, sp, 0x1D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x1D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x1C0
    jal func_000DCC90
    addiu a1, a1, 0x16D0
    lui v0, 0x4334
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x85
    addiu a3, sp, 0x1C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x1C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x1B0
    jal func_000DCC90
    addiu a1, a1, 0x16F0
    lui v0, 0x42B4
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x86
    addiu a3, sp, 0x1B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x1B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x1A0
    jal func_000DCC90
    addiu a1, a1, 0x1700
    lui v0, 0x4120
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x87
    addiu a3, sp, 0x1A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x1A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x190
    jal func_000DCC90
    addiu a1, a1, 0x1720
    lui v0, 0x41A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x88
    addiu a3, sp, 0x190
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x190
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x180
    jal func_000DCC90
    addiu a1, a1, 0x1730
    lui v0, 0x41A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x89
    addiu a3, sp, 0x180
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x180
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x170
    jal func_000DCC90
    addiu a1, a1, 0x1750
    lui v0, 0x4457
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8A
    addiu a3, sp, 0x170
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x170
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x160
    jal func_000DCC90
    addiu a1, a1, 0x1770
    lui v0, 0x4120
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8B
    addiu a3, sp, 0x160
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x160
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x150
    jal func_000DCC90
    addiu a1, a1, 0x1790
    lui v0, 0x41A0
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8C
    addiu a3, sp, 0x150
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x150
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x140
    jal func_000DCC90
    addiu a1, a1, 0x17B0
    lui v0, 0x4220
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8D
    addiu a3, sp, 0x140
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x140
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x130
    jal func_000DCC90
    addiu a1, a1, 0x17D0
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x8E
    addiu a3, sp, 0x130
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x130
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x120
    jal func_000DCC90
    addiu a1, a1, 0x17F0
    lwc1 $f12, -0x7F20(gp)
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x8F
    addiu a3, sp, 0x120
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x120
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x110
    jal func_000DCC90
    addiu a1, a1, 0x1810
    lui v0, 0x3F00
    addiu a0, sp, 0xAB0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x90
    addiu a3, sp, 0x110
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1C
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x100
    jal func_000DCC90
    addiu a1, a1, 0x1828
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x91
    addiu a3, sp, 0x100
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xF0
    jal func_000DCC90
    addiu a1, a1, 0x1838
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x92
    addiu a3, sp, 0xF0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0xF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xE0
    jal func_000DCC90
    addiu a1, a1, 0x1848
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x93
    addiu a3, sp, 0xE0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xD0
    jal func_000DCC90
    addiu a1, a1, 0x1858
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x94
    addiu a3, sp, 0xD0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0xD0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xC0
    jal func_000DCC90
    addiu a1, a1, 0x1868
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x95
    addiu a3, sp, 0xC0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0xC0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xB0
    jal func_000DCC90
    addiu a1, a1, 0x1878
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x96
    addiu a3, sp, 0xB0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0xA0
    jal func_000DCC90
    addiu a1, a1, 0x1890
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x97
    addiu a3, sp, 0xA0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x90
    jal func_000DCC90
    addiu a1, a1, 0x18A0
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    daddu a1, s1, zero
    addiu a2, zero, 0x98
    addiu a3, sp, 0x90
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7B
    addiu a0, sp, 0x80
    jal func_000DCC90
    addiu a1, a1, 0x18B0
    daddu a1, s1, zero
    addiu t0, s2, 0xD68
    mtc1 zero, $f12
    addiu a0, sp, 0xAB0
    addiu a2, zero, 0x99
    addiu a3, sp, 0x80
    jal func_001932B0
    addiu t1, zero, 0x1D
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_00307FF0
    daddu a0, s0, zero
    addiu a0, sp, 0xAB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB50
}
#pragma schedule on

