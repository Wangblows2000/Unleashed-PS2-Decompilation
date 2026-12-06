/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217F80(void);
extern "C" void func_002194A0(void);
extern "C" void func_00219E90(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C5C30(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void CVectorSq_Construct(void);
extern "C" void func_003173C0(void);
extern "C" void func_00317410(void);
extern "C" void func_003432D0(void);
extern "C" void func_0045C180(void);
extern "C" void func_0045C3E0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0045BA60(void) {
    addiu sp, sp, -0x80
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L0045BAD0
    daddu s1, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L0045BAC4
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7CC0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0045BAC4:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0045BAD0:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lw v0, 0x8(v0)
    andi v0, v0, 0x1
    beql v0, zero, L0045BE18
    lw v0, 0x108(s1)
    lui v0, 0x3
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    addiu v0, zero, 0x1
    sb v0, -0x475C(gp)
    lw s0, 0x6C(s1)
    bltzl s0, L0045BBA8
    andi v0, zero, 0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0045BB6C
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0045BB5C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0045BB5C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0045BB6C:
    beql v1, zero, L0045BBA0
    addiu v0, zero, -0x1
    lbu v0, 0x0(v1)
    beqz v0, L0045BB9C
    nop
    lw a0, 0x4(v1)
    beqz a0, L0045BB9C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0045BB9C:
    addiu v0, zero, -0x1
L0045BBA0:
    sw v0, 0x6C(s1)
    andi v0, zero, 0x1
L0045BBA8:
    lbu a0, 0x4(s1)
    sll v1, v0, 2
    lui a1, 0x80
    addiu v0, zero, -0x5
    lui a2, 0x80
    and v0, a0, v0
    addiu a1, a1, -0x4360
    or v0, v0, v1
    sb v0, 0x4(s1)
    lw v0, 0x108(s1)
    lw a0, 0xF0(v0)
    jal func_00217440
    addiu a2, a2, -0x43C0
    beql v0, zero, L0045BC24
    lw v0, 0x108(s1)
    lw v0, 0x108(s1)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x60
    addiu a2, a2, -0x4360
    addiu a3, a3, -0x4368
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lw v0, 0x108(s1)
L0045BC24:
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4350
    lw a0, 0xF0(v0)
    jal func_00217440
    addiu a2, a2, -0x43C0
    beql v0, zero, L0045BCAC
    lw v0, 0x108(s1)
    lw v0, 0x108(s1)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x58
    addiu a2, a2, -0x4350
    addiu a3, a3, -0x4368
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lw v0, 0x108(s1)
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_002178B0
    addiu a1, a1, -0x42E0
    lw v0, 0x108(s1)
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_002178B0
    addiu a1, a1, -0x42D0
    lw v0, 0x108(s1)
L0045BCAC:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x50
    addiu a2, a2, -0x4288
    addiu a3, a3, -0x4368
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
    lw v0, 0x108(s1)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4340
    lw a0, 0xF0(v0)
    jal func_00217440
    addiu a2, a2, -0x43C0
    beql v0, zero, L0045BD48
    lw v0, 0x7C(s1)
    lw v0, 0x108(s1)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x48
    addiu a2, a2, -0x4340
    addiu a3, a3, -0x4368
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    lw v0, 0x7C(s1)
L0045BD48:
    slti v0, v0, 0x5
    bnel v0, zero, L0045BD64
    daddu a0, s1, zero
    jal func_0045C3E0
    daddu a0, s1, zero
    b L0045BD70
    lw v0, 0x108(s1)
L0045BD64:
    jal func_0045C180
    nop
    lw v0, 0x108(s1)
L0045BD70:
    jal func_003432D0
    lw a0, 0xF8(v0)
    lw s0, 0x6C(s1)
    bltz s0, L0045BE14
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0045BDDC
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0045BDCC
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0045BDCC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0045BDDC:
    beql v1, zero, L0045BE10
    addiu v0, zero, -0x1
    lbu v0, 0x0(v1)
    beqz v0, L0045BE0C
    nop
    lw a0, 0x4(v1)
    beqz a0, L0045BE0C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0045BE0C:
    addiu v0, zero, -0x1
L0045BE10:
    sw v0, 0x6C(s1)
L0045BE14:
    lw v0, 0x108(s1)
L0045BE18:
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4350
    lw a0, 0xF0(v0)
    jal func_00217530
    addiu a2, a2, -0x43C0
    beql v0, zero, L0045BED8
    lwc1 $f2, 0x5C(s1)
    lw s0, 0x6C(s1)
    bltz s0, L0045BED4
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0045BE9C
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0045BE8C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0045BE8C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0045BE9C:
    beql v1, zero, L0045BED0
    addiu v0, zero, -0x1
    lbu v0, 0x0(v1)
    beqz v0, L0045BECC
    nop
    lw a0, 0x4(v1)
    beqz a0, L0045BECC
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0045BECC:
    addiu v0, zero, -0x1
L0045BED0:
    sw v0, 0x6C(s1)
L0045BED4:
    lwc1 $f2, 0x5C(s1)
L0045BED8:
    lui v0, 0x3F80
    lwc1 $f1, -0x5CA0(gp)
    mtc1 v0, $f0
    nop
    add.s $f1, $f2, $f1
    c.le.s $f1, $f0
    bc1t L0045BEFC
    swc1 $f1, 0x5C(s1)
    swc1 $f0, 0x5C(s1)
L0045BEFC:
    lwc1 $f1, 0x5C(s1)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L0045BF1C
    addiu a0, sp, 0x78
    swc1 $f0, 0x5C(s1)
    addiu a0, sp, 0x78
L0045BF1C:
    jal CVectorSq_Construct
    nop
    lw v0, 0x64(s1)
    slti v0, v0, 0x3
    bnel v0, zero, L0045BF74
    lw v0, 0x108(s1)
    lw v0, 0x108(s1)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x70
    addiu a2, a2, -0x4360
    lw a1, 0xF0(v0)
    jal func_00219E90
    addiu a3, a3, -0x4188
    addiu a0, sp, 0x78
    jal func_003173C0
    addiu a1, sp, 0x70
    addiu a0, sp, 0x70
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    b L0045BFAC
    lw v0, 0x64(s1)
L0045BF74:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x68
    addiu a2, a2, -0x4360
    lw a1, 0xF0(v0)
    jal func_00219E90
    addiu a3, a3, -0x4328
    addiu a0, sp, 0x78
    jal func_003173C0
    addiu a1, sp, 0x68
    addiu a0, sp, 0x68
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x64(s1)
L0045BFAC:
    bnel v0, zero, L0045C080
    lw v1, 0x64(s1)
    jal func_00317410
    addiu a0, sp, 0x78
    lwc1 $f2, -0x5C94(gp)
    lw a0, 0x60(s1)
    lui v0, 0x4400
    mtc1 v0, $f6
    add.s $f20, $f2, $f0
    addiu v1, a0, 0x1
    lbu v0, -0x5C9C(gp)
    lwc1 $f1, -0x5C90(gp)
    mtc1 a0, $f0
    nop
    cvt.s.w $f3, $f0
    lwc1 $f2, -0x5C84(gp)
    mul.s $f7, $f6, $f1
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    mul.s $f2, $f6, $f2
    lwc1 $f4, -0x5C88(gp)
    mul.s $f1, $f2, $f1
    lwc1 $f0, -0x5C98(gp)
    mul.s $f4, $f6, $f4
    mul.s $f1, $f0, $f1
    lwc1 $f5, -0x5C8C(gp)
    mula.s $f4, $f3
    beqz v0, L0045C030
    madd.s $f22, $f6, $f5
    lwc1 $f0, -0x5D70(gp)
    mul.s $f22, $f22, $f0
    mul.s $f1, $f1, $f0
L0045C030:
    lw v0, 0x108(s1)
    sub.s $f21, $f7, $f1
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x42E0
    addiu a2, a2, -0x4180
    lw a0, 0xF0(v0)
    mov.s $f13, $f20
    jal func_00217F80
    mov.s $f12, $f21
    lw v0, 0x108(s1)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x42D0
    add.s $f12, $f22, $f21
    addiu a2, a2, -0x4180
    lw a0, 0xF0(v0)
    jal func_00217F80
    mov.s $f13, $f20
    lw v1, 0x64(s1)
L0045C080:
    addiu v0, zero, 0x1
    bnel v1, v0, L0045C150
    addiu a0, sp, 0x78
    jal func_00317410
    addiu a0, sp, 0x78
    lwc1 $f2, -0x5C80(gp)
    lw a0, 0x60(s1)
    lui v0, 0x4400
    mtc1 v0, $f5
    add.s $f20, $f2, $f0
    addiu v1, a0, 0x1
    lbu v0, -0x5C9C(gp)
    lwc1 $f1, -0x5C7C(gp)
    mtc1 a0, $f0
    nop
    cvt.s.w $f3, $f0
    lwc1 $f2, -0x5C74(gp)
    mul.s $f6, $f5, $f1
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    mul.s $f2, $f5, $f2
    lwc1 $f4, -0x5C78(gp)
    mul.s $f1, $f2, $f1
    mul.s $f4, $f5, $f4
    lwc1 $f0, -0x5C98(gp)
    mul.s $f22, $f4, $f3
    beqz v0, L0045C100
    mul.s $f1, $f0, $f1
    lwc1 $f0, -0x5D70(gp)
    mul.s $f22, $f22, $f0
    mul.s $f1, $f1, $f0
L0045C100:
    lw v0, 0x108(s1)
    sub.s $f21, $f6, $f1
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x42E0
    addiu a2, a2, -0x4180
    lw a0, 0xF0(v0)
    mov.s $f13, $f20
    jal func_00217F80
    mov.s $f12, $f21
    lw v0, 0x108(s1)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x42D0
    add.s $f12, $f22, $f21
    addiu a2, a2, -0x4180
    lw a0, 0xF0(v0)
    jal func_00217F80
    mov.s $f13, $f20
    addiu a0, sp, 0x78
L0045C150:
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

