/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_000D6C10(void);
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void func_001F4520(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
extern "C" void func_002A37F0(void);
extern "C" void func_002A3B90(void);
extern "C" void func_002A46F0(void);
extern "C" void func_002A5500(void);
extern "C" void func_002A5690(void);
extern "C" void func_00539830(void);
#pragma schedule off
extern "C" asm void CNutsBattleField_vfunc00(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lw v0, 0x48(a0)
    beqz v0, L002FA35C
    daddu s0, a1, zero
    beql v0, zero, L002FA35C
    sw zero, 0x48(s1)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x48(s1)
L002FA35C:
    lui a1, 0x7D
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x1BE8
    beqz v0, L002FAAE0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0xE0
    daddu a1, s0, zero
    jal func_001F5340
    addiu a2, a2, 0x1BE8
    jal SqObject_GetSize
    addiu a0, sp, 0xE0
    sw v0, 0x4C(s1)
    addiu a0, sp, 0xE0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s2, 0x4C(s1)
    sll v0, s2, 4
    subu v0, v0, s2
    sll v0, v0, 2
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x30
    daddu t0, s2, zero
    daddu a0, v0, zero
    addiu a1, a1, -0x5EB0
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x3C
    sw v0, 0x48(s1)
    b L002FA6D0
    daddu s4, zero, zero
L002FA3E0:
    addiu a0, sp, 0xD0
    daddu a1, s0, zero
    jal func_001F5340
    addiu a2, a2, 0x1BE8
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xD0
    jal SquirrelObject_GetValueInt
    daddu a2, s4, zero
    lui a1, 0x7D
    addiu a0, sp, 0xC0
    jal func_001F5230
    addiu a1, a1, 0x1BF8
    daddu s2, v0, zero
    addiu a0, sp, 0xC0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql s2, zero, L002FA6D0
    addiu s4, s4, 0x1
    lui a2, 0x7D
    addiu a0, sp, 0xB0
    daddu a1, s0, zero
    jal func_001F5340
    addiu a2, a2, 0x1BE8
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xB0
    jal SquirrelObject_GetValueInt
    daddu a2, s4, zero
    lui a2, 0x7D
    addiu a0, sp, 0x90
    addiu a1, sp, 0xA0
    jal func_001F5340
    addiu a2, a2, 0x1BF8
    ldr a1, 0x94(sp)
    ldl a1, 0x9B(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal func_001F4520
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    mov.s $f20, $f0
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f20
    bc1tl L002FA4EC
    sub.s $f0, $f20, $f0
    cvt.w.s $f0, $f20
    mfc1 v1, $f0
    b L002FA500
    nop
L002FA4EC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L002FA500:
    bnez v1, L002FA6CC
    nop
    lwc1 $f12, 0x14(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    jal func_002A37F0
    addiu t0, t0, 0x1C00
    swc1 $f0, 0x14(s1)
    lui a2, 0x7D
    lwc1 $f12, 0x18(s1)
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    jal func_002A37F0
    addiu t0, t0, 0x1C10
    swc1 $f0, 0x18(s1)
    lui a2, 0x7D
    lwc1 $f12, 0x1C(s1)
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    jal func_002A37F0
    addiu t0, t0, 0x1C20
    swc1 $f0, 0x1C(s1)
    lui a2, 0x7D
    lwc1 $f12, 0x20(s1)
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    jal func_002A37F0
    addiu t0, t0, 0x1C30
    swc1 $f0, 0x20(s1)
    lui a2, 0x7D
    lwc1 $f12, 0x24(s1)
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    jal func_002A37F0
    addiu t0, t0, 0x1C40
    swc1 $f0, 0x24(s1)
    lui a2, 0x7D
    lwc1 $f12, 0x28(s1)
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    jal func_002A37F0
    addiu t0, t0, 0x1C48
    swc1 $f0, 0x28(s1)
    daddu s3, zero, zero
L002FA5FC:
    sll v0, s3, 2
    lui a2, 0x7D
    addu s2, s1, v0
    lui t0, 0x7D
    lwc1 $f12, 0x2C(s2)
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    addiu t0, t0, 0x1C50
    daddu t1, s3, zero
    jal func_002A3B90
    addiu s5, s2, 0x2C
    swc1 $f0, 0x0(s5)
    lui a2, 0x7D
    lwc1 $f12, 0x34(s2)
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    addiu t0, t0, 0x1C70
    daddu t1, s3, zero
    jal func_002A3B90
    addiu s5, s2, 0x34
    swc1 $f0, 0x0(s5)
    lui a2, 0x7D
    lwc1 $f12, 0x3C(s2)
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s4, zero
    addiu t0, t0, 0x1C90
    daddu t1, s3, zero
    jal func_002A3B90
    addiu s5, s2, 0x3C
    addiu s3, s3, 0x1
    slti v0, s3, 0x2
    bnez v0, L002FA5FC
    swc1 $f0, 0x0(s5)
    lwc1 $f12, 0x44(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a3, s4, zero
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    jal func_002A37F0
    addiu t0, t0, 0x1CA8
    b L002FA6E0
    swc1 $f0, 0x44(s1)
L002FA6CC:
    addiu s4, s4, 0x1
L002FA6D0:
    lw v0, 0x4C(s1)
    slt v0, s4, v0
    bnel v0, zero, L002FA3E0
    lui a2, 0x7D
L002FA6E0:
    b L002FAAD0
    daddu s5, zero, zero
L002FA6E8:
    lw t1, 0xC(s1)
    subu v0, v0, s5
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    sll s3, v0, 2
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s5, zero
    jal func_002A46F0
    addiu t0, t0, 0x1BF8
    lw v1, 0x48(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    lui t1, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addu v1, v1, s3
    addiu a2, a2, 0x1BE8
    daddu a3, s5, zero
    addiu t0, t0, 0x1CB8
    addiu t1, t1, 0x1CC0
    jal func_002A5690
    sw v0, 0x0(v1)
    lb v1, 0x0(v0)
    addiu v0, zero, 0x68
    beql v1, v0, L002FA8A0
    lw v0, 0x48(s1)
    addiu v0, zero, 0x48
    beq v1, v0, L002FA89C
    nop
    addiu v0, zero, 0x67
    beql v1, v0, L002FA88C
    lw v0, 0x48(s1)
    addiu v0, zero, 0x47
    beq v1, v0, L002FA888
    nop
    addiu v0, zero, 0x66
    beql v1, v0, L002FA878
    lw v0, 0x48(s1)
    addiu v0, zero, 0x46
    beq v1, v0, L002FA874
    nop
    addiu v0, zero, 0x65
    beql v1, v0, L002FA864
    lw v0, 0x48(s1)
    addiu v0, zero, 0x45
    beq v1, v0, L002FA860
    nop
    addiu v0, zero, 0x64
    beql v1, v0, L002FA850
    lw v0, 0x48(s1)
    addiu v0, zero, 0x44
    beq v1, v0, L002FA84C
    nop
    addiu v0, zero, 0x63
    beql v1, v0, L002FA83C
    lw v0, 0x48(s1)
    addiu v0, zero, 0x43
    beq v1, v0, L002FA838
    nop
    addiu v0, zero, 0x62
    beql v1, v0, L002FA828
    lw v0, 0x48(s1)
    addiu v0, zero, 0x42
    beq v1, v0, L002FA824
    nop
    addiu v0, zero, 0x61
    beql v1, v0, L002FA818
    lw v0, 0x48(s1)
    addiu v0, zero, 0x41
    beq v1, v0, L002FA814
    nop
    b L002FA8B0
    lw v0, 0x48(s1)
L002FA814:
    lw v0, 0x48(s1)
L002FA818:
    addu v0, v0, s3
    b L002FA8BC
    sw zero, 0x4(v0)
L002FA824:
    lw v0, 0x48(s1)
L002FA828:
    addiu v1, zero, 0x1
    addu v0, v0, s3
    b L002FA8BC
    sw v1, 0x4(v0)
L002FA838:
    lw v0, 0x48(s1)
L002FA83C:
    addiu v1, zero, 0x2
    addu v0, v0, s3
    b L002FA8BC
    sw v1, 0x4(v0)
L002FA84C:
    lw v0, 0x48(s1)
L002FA850:
    addiu v1, zero, 0x3
    addu v0, v0, s3
    b L002FA8BC
    sw v1, 0x4(v0)
L002FA860:
    lw v0, 0x48(s1)
L002FA864:
    addiu v1, zero, 0x4
    addu v0, v0, s3
    b L002FA8BC
    sw v1, 0x4(v0)
L002FA874:
    lw v0, 0x48(s1)
L002FA878:
    addiu v1, zero, 0x5
    addu v0, v0, s3
    b L002FA8BC
    sw v1, 0x4(v0)
L002FA888:
    lw v0, 0x48(s1)
L002FA88C:
    addiu v1, zero, 0x6
    addu v0, v0, s3
    b L002FA8BC
    sw v1, 0x4(v0)
L002FA89C:
    lw v0, 0x48(s1)
L002FA8A0:
    addiu v1, zero, 0x7
    addu v0, v0, s3
    b L002FA8BC
    sw v1, 0x4(v0)
L002FA8B0:
    addiu v1, zero, 0x9
    addu v0, v0, s3
    sw v1, 0x4(v0)
L002FA8BC:
    lwc1 $f12, 0x14(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s5, zero
    jal func_002A37F0
    addiu t0, t0, 0x1C00
    lw v0, 0x48(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    addu v0, v0, s3
    daddu a3, s5, zero
    swc1 $f0, 0x8(v0)
    lwc1 $f12, 0x18(s1)
    jal func_002A37F0
    addiu t0, t0, 0x1C10
    lw v0, 0x48(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    addu v0, v0, s3
    daddu a3, s5, zero
    swc1 $f0, 0xC(v0)
    lwc1 $f12, 0x1C(s1)
    jal func_002A37F0
    addiu t0, t0, 0x1C20
    lw v0, 0x48(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    addu v0, v0, s3
    daddu a3, s5, zero
    swc1 $f0, 0x10(v0)
    lwc1 $f12, 0x20(s1)
    jal func_002A37F0
    addiu t0, t0, 0x1C30
    lw v0, 0x48(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    addu v0, v0, s3
    daddu a3, s5, zero
    swc1 $f0, 0x14(v0)
    lwc1 $f12, 0x24(s1)
    jal func_002A37F0
    addiu t0, t0, 0x1C40
    lw v0, 0x48(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    addu v0, v0, s3
    daddu a3, s5, zero
    swc1 $f0, 0x18(v0)
    lwc1 $f12, 0x28(s1)
    jal func_002A37F0
    addiu t0, t0, 0x1C48
    lw v0, 0x48(s1)
    daddu s4, zero, zero
    addu v0, v0, s3
    swc1 $f0, 0x1C(v0)
L002FA9E0:
    sll s2, s4, 2
    lui a2, 0x7D
    addu s6, s1, s2
    lui t0, 0x7D
    lwc1 $f12, 0x2C(s6)
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s5, zero
    addiu t0, t0, 0x1C50
    jal func_002A3B90
    daddu t1, s4, zero
    lw v0, 0x48(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    addu v0, s3, v0
    daddu a3, s5, zero
    addu v0, v0, s2
    addiu t0, t0, 0x1C70
    swc1 $f0, 0x20(v0)
    lwc1 $f12, 0x34(s6)
    jal func_002A3B90
    daddu t1, s4, zero
    lw v0, 0x48(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    addu v0, s3, v0
    daddu a3, s5, zero
    addu v0, v0, s2
    addiu t0, t0, 0x1C90
    swc1 $f0, 0x28(v0)
    lwc1 $f12, 0x3C(s6)
    jal func_002A3B90
    daddu t1, s4, zero
    lw v1, 0x48(s1)
    addiu s4, s4, 0x1
    slti v0, s4, 0x2
    addu v1, s3, v1
    addu v1, v1, s2
    bnez v0, L002FA9E0
    swc1 $f0, 0x30(v1)
    lwc1 $f12, 0x44(s1)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x1BE8
    daddu a3, s5, zero
    jal func_002A37F0
    addiu t0, t0, 0x1CA8
    lw v0, 0x48(s1)
    addiu s5, s5, 0x1
    addu v0, v0, s3
    swc1 $f0, 0x38(v0)
L002FAAD0:
    lw v0, 0x4C(s1)
    slt v0, s5, v0
    bnel v0, zero, L002FA6E8
    sll v0, s5, 4
L002FAAE0:
    lui s5, 0x7D
    daddu a0, s0, zero
    addiu s5, s5, 0x1CC8
    jal func_001F5230
    daddu a1, s5, zero
    beql v0, zero, L002FABB4
    ld ra, 0x80(sp)
    daddu s3, zero, zero
L002FAB00:
    lui v0, 0x76
    lui t0, 0x7D
    sll v1, s3, 2
    addiu v0, v0, -0xC90
    addu v1, v0, v1
    daddu a0, s1, zero
    lw s4, 0x0(v1)
    sll v0, s3, 1
    addu v0, v0, s3
    daddu a1, s0, zero
    sll s2, v0, 2
    daddu a2, s5, zero
    daddu a3, s4, zero
    addiu t0, t0, 0x1CD8
    jal func_002A5500
    addiu t1, zero, 0x1
    lw v1, 0x50(s1)
    lui t0, 0x7D
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s5, zero
    daddu a3, s4, zero
    addu v1, v1, s2
    addiu t0, t0, 0x1CE0
    addiu t1, zero, 0x1
    jal func_002A5500
    sw v0, 0x0(v1)
    lw v1, 0x50(s1)
    lui t0, 0x7D
    daddu a3, s4, zero
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s5, zero
    addu v1, v1, s2
    addiu t0, t0, 0x1CE8
    addiu t1, zero, 0x1
    jal func_002A5500
    sw v0, 0x4(v1)
    lw a0, 0x50(s1)
    addiu s3, s3, 0x1
    slti v1, s3, 0x1A
    addu a0, a0, s2
    bnez v1, L002FAB00
    sw v0, 0x8(a0)
    ld ra, 0x80(sp)
L002FABB4:
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on
/* CNutsBattleField_vfunc00 was func_002FA310 (address 0x002FA310); evidence: analysis/naming/names.csv */
