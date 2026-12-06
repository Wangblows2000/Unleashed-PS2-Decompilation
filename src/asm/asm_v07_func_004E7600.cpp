/* ASM FALLBACK: C attempt did not reproduce the original (local object layout and struct-copy loop) */
#include "common.h"
extern "C" void func_000E02E0(void);
extern "C" void func_000E04F0(void);
extern "C" void func_000E0500(void);
extern "C" void func_000E5FA0(void);
extern "C" void func_000E5FD0(void);
extern "C" void func_000E6010(void);
extern "C" void func_000E6060(void);
extern "C" void func_000E6090(void);
extern "C" void func_000E60D0(void);
extern "C" void func_000E60E0(void);
extern "C" void func_000E6100(void);
extern "C" void func_000E6110(void);
extern "C" void func_000E6150(void);
extern "C" void func_000E6190(void);
extern "C" void func_000E61D0(void);
extern "C" void func_000E6220(void);
extern "C" void func_000E6260(void);
extern "C" void func_000E6270(void);
extern "C" void func_000E6280(void);
extern "C" void func_000E6290(void);
extern "C" void func_000F6230(void);
extern "C" void func_000F6240(void);
extern "C" void func_000F6A30(void);
extern "C" void func_001F97A0(void);
extern "C" void CVector_Construct36(void);
#pragma schedule off
extern "C" asm void func_004E7600(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x40(sp)
    lwc1 $f1, -0x7650(gp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x538(a0)
    lwc1 $f0, 0x30(v0)
    swc1 $f0, 0x4C4(a0)
    lw v0, 0x538(a0)
    lwc1 $f0, 0x34(v0)
    swc1 $f0, 0x4C8(a0)
    lwc1 $f0, 0x4C0(a0)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_000F6230
    lw a0, 0x530(a0)
    lwc1 $f12, 0x4C8(s3)
    lwc1 $f13, 0x4C4(s3)
    jal func_000F6240
    lw a0, 0x530(s3)
    jal func_000E6290
    addiu a0, sp, 0x60
    jal func_000E6280
    addiu a0, sp, 0x60
    jal func_000E6270
    addiu a0, sp, 0x60
    jal CVector_Construct36
    addiu a0, sp, 0x60
    jal func_000E6260
    addiu a0, sp, 0x60
    jal func_000E6220
    addiu a0, sp, 0x60
    jal func_000E61D0
    addiu a0, sp, 0x60
    jal func_000E6190
    addiu a0, sp, 0x60
    jal func_000E6150
    addiu a0, sp, 0x60
    jal func_000E6110
    addiu a0, sp, 0x60
    jal func_000E6100
    addiu a0, sp, 0x60
    jal func_000E60E0
    addiu a0, sp, 0x60
    jal func_000E60D0
    addiu a0, sp, 0x60
    jal func_000E6090
    addiu a0, sp, 0x60
    jal func_000E6060
    addiu a0, sp, 0x60
    jal func_000E6010
    addiu a0, sp, 0x60
    jal func_000E5FD0
    addiu a0, sp, 0x60
    jal func_000E5FA0
    addiu a0, sp, 0x60
    addiu a0, sp, 0xC0
    addiu a1, s3, 0x4E0
    jal func_001F97A0
    sw zero, 0x54(sp)
    lwc1 $f2, 0xC0(sp)
    addiu a0, sp, 0xB0
    lwc1 $f1, 0xC4(sp)
    addiu a1, s3, 0x4D0
    lwc1 $f0, 0xC8(sp)
    swc1 $f2, 0x60(sp)
    swc1 $f1, 0x64(sp)
    jal func_001F97A0
    swc1 $f0, 0x68(sp)
    lwc1 $f2, 0xB0(sp)
    addiu a0, sp, 0xA0
    lwc1 $f1, 0xB4(sp)
    addiu a1, s3, 0x4F0
    lwc1 $f0, 0xB8(sp)
    swc1 $f2, 0x6C(sp)
    swc1 $f1, 0x70(sp)
    jal func_001F97A0
    swc1 $f0, 0x74(sp)
    lwc1 $f2, 0xA0(sp)
    lw a1, 0x54(sp)
    lwc1 $f1, 0xA4(sp)
    addiu a2, sp, 0x50
    lwc1 $f0, 0xA8(sp)
    swc1 $f2, 0x78(sp)
    swc1 $f1, 0x7C(sp)
    swc1 $f0, 0x80(sp)
    lw a0, 0x530(s3)
    mtc1 zero, $f12
    jal func_000F6A30
    daddu a3, zero, zero
    lw a3, 0x530(s3)
    addiu a2, sp, 0x60
    lw v0, 0x50(sp)
    addiu a0, zero, 0x8
    lw a1, 0x340(a3)
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 4
    addu v1, a3, v1
    sw v0, 0x200(v1)
    addiu v0, v1, 0x200
    addiu a1, v0, 0x10
    lw v0, 0x54(sp)
    sw v0, 0x204(v1)
L004E77B0:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L004E77B0
    addiu a1, a1, 0x8
    lui s2, 0x87
    addiu s2, s2, 0x76C0
    jal func_000E04F0
    daddu a0, s2, zero
    lw v0, 0x538(s3)
    lwc1 $f12, 0x44(v0)
    lwc1 $f13, 0x48(v0)
    lwc1 $f14, 0x4C(v0)
    jal func_000E0500
    daddu a0, s2, zero
    daddu s1, zero, zero
    b L004E7894
    daddu s0, zero, zero
L004E7804:
    addiu v1, zero, 0x1
    addu t0, s3, v0
    daddu a0, s2, zero
    addu v0, v0, s1
    sw v1, 0x63C(t0)
    sll v0, v0, 2
    lw v1, 0x538(s3)
    addu a2, s3, v0
    addiu a1, t0, 0x63C
    sll v0, s0, 3
    addu v0, v0, s0
    sll a3, v0, 2
    addu a3, v1, a3
    addiu v0, a2, 0x540
    lw v1, 0x58(a3)
    sw v1, 0x540(a2)
    lwc1 $f3, 0x5C(a3)
    lwc1 $f2, 0x60(a3)
    lwc1 $f1, 0x64(a3)
    lwc1 $f0, 0x68(a3)
    swc1 $f3, 0x544(a2)
    swc1 $f2, 0x548(a2)
    swc1 $f1, 0x54C(a2)
    swc1 $f0, 0x550(a2)
    lwc1 $f0, 0x6C(a3)
    swc1 $f0, 0x554(a2)
    lwc1 $f2, 0x70(a3)
    lwc1 $f1, 0x74(a3)
    lwc1 $f0, 0x78(a3)
    swc1 $f2, 0x558(a2)
    swc1 $f1, 0x55C(a2)
    swc1 $f0, 0x560(a2)
    jal func_000E02E0
    sw v0, 0x640(t0)
    addiu s1, s1, 0x1
    addiu s0, s0, 0x1
L004E7894:
    lw v1, 0x538(s3)
    lw v1, 0x54(v1)
    slt v1, s0, v1
    bnel v1, zero, L004E7804
    sll v0, s1, 3
    b L004E78E4
    daddu s0, zero, zero
L004E78B0:
    addiu v0, zero, 0x100
    addu a2, s3, v1
    daddu a0, s2, zero
    sw v0, 0x63C(a2)
    sll v1, s0, 5
    lw v0, 0x538(s3)
    addiu a1, a2, 0x63C
    addu v0, v0, v1
    addiu v0, v0, 0x168
    jal func_000E02E0
    sw v0, 0x640(a2)
    addiu s1, s1, 0x1
    addiu s0, s0, 0x1
L004E78E4:
    lw v1, 0x538(s3)
    lw v1, 0x164(v1)
    slt v1, s0, v1
    bnel v1, zero, L004E78B0
    sll v1, s1, 3
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

