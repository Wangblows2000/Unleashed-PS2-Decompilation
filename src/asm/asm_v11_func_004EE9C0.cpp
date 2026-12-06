/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C5C30(void);
extern "C" void func_004E7920(void);
extern "C" void func_004E7B50(void);
extern "C" void func_004E8F50(void);
extern "C" void func_004E98E0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004EE9C0(void) {
    addiu sp, sp, -0x60
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L004EEA24
    daddu s0, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L004EEA18
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, -0x76E0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004EEA18:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L004EEA24:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lw v1, 0x8(v0)
    daddu s1, v0, zero
    andi v0, v1, 0x1
    beql v0, zero, L004EEC40
    andi v0, v1, 0x2
    lw v0, 0x474(s0)
    bltz v0, L004EEC3C
    nop
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x4484(v0)
    daddu a2, zero, zero
    daddu a3, zero, zero
    jal func_002C5C30
    sw zero, 0x508(s0)
    lw v0, 0x474(s0)
    lui a2, 0x81
    addiu a2, a2, 0x4470
    sw v0, 0x478(s0)
    lw v1, 0x474(s0)
    sll v0, v1, 3
    subu v0, v0, v1
    sll v0, v0, 4
    addu v0, s0, v0
    lw a1, 0x38(v0)
    addiu s1, v0, 0x30
    jal func_00217440
    addiu a0, s1, 0x58
    bnel v0, zero, L004EEADC
    lw a1, 0x4(s1)
    lw a2, 0x8(s1)
    lui a3, 0x81
    addiu a0, sp, 0x58
    addiu a1, s1, 0x58
    addiu a3, a3, 0x4470
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lw a1, 0x4(s1)
L004EEADC:
    lui a2, 0x81
    addiu a0, s1, 0x58
    jal func_00217440
    addiu a2, a2, 0x4470
    bnel v0, zero, L004EEB2C
    lw a1, 0xC(s1)
    lw a2, 0x4(s1)
    lui a3, 0x81
    addiu a0, sp, 0x50
    addiu a1, s1, 0x58
    addiu a3, a3, 0x4470
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
    lw a1, 0xC(s1)
L004EEB2C:
    lui a2, 0x81
    addiu a0, s1, 0x58
    jal func_00217440
    addiu a2, a2, 0x4470
    bnel v0, zero, L004EEB7C
    lw s1, 0x8(s0)
    lw a2, 0xC(s1)
    lui a3, 0x81
    addiu a0, sp, 0x48
    addiu a1, s1, 0x58
    addiu a3, a3, 0x4470
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    lw s1, 0x8(s0)
L004EEB7C:
    bltzl s1, L004EEC10
    addiu a0, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004EEBDC
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004EEBCC
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004EEBCC:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004EEBDC:
    beqz a0, L004EEC0C
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004EEC0C
    nop
    lw a0, 0x4(a0)
    beqz a0, L004EEC0C
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004EEC0C:
    addiu a0, zero, -0x1
L004EEC10:
    lui v1, 0x77
    sw a0, 0x8(s0)
    lwc1 $f2, -0x7FE0(v1)
    lui a0, 0x77
    lwc1 $f1, -0x7FDC(a0)
    lui v1, 0x77
    lwc1 $f0, -0x7FD8(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    b L004EEFF8
    swc1 $f0, 0x7C0(s0)
L004EEC3C:
    andi v0, v1, 0x2
L004EEC40:
    beql v0, zero, L004EED24
    lw a0, 0x4(s0)
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x4490(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    lw s1, 0x8(s0)
    bltzl s1, L004EECF8
    addiu a0, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004EECC4
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004EECB4
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004EECB4:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004EECC4:
    beqz a0, L004EECF4
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004EECF4
    nop
    lw a0, 0x4(a0)
    beqz a0, L004EECF4
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004EECF4:
    addiu a0, zero, -0x1
L004EECF8:
    lui v1, 0x77
    sw a0, 0x8(s0)
    lwc1 $f2, -0x7FD0(v1)
    lui a0, 0x77
    lwc1 $f1, -0x7FCC(a0)
    lui v1, 0x77
    lwc1 $f0, -0x7FC8(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    b L004EEFF8
    swc1 $f0, 0x7C0(s0)
L004EED24:
    addiu v1, zero, 0x2
    bne a0, v1, L004EED60
    addiu v0, zero, -0x1
    lbu v1, 0x47C(s0)
    bnel v1, zero, L004EED64
    lw a0, 0x8(s1)
    jal func_004E98E0
    daddu a0, s0, zero
    bltz v0, L004EED60
    nop
    lw v1, 0x8(s1)
    andi v1, v1, 0x1
    bnez v1, L004EED60
    nop
    addiu v0, zero, -0x1
L004EED60:
    lw a0, 0x8(s1)
L004EED64:
    lui v1, 0x1
    and v1, a0, v1
    beql v1, zero, L004EED7C
    andi v1, a0, 0x8000
    b L004EED88
    daddu v0, zero, zero
L004EED7C:
    beql v1, zero, L004EED8C
    addiu t0, zero, 0x1
    addiu v0, zero, 0x1
L004EED88:
    addiu t0, zero, 0x1
L004EED8C:
    beql v0, t0, L004EEEC0
    lui a2, 0x81
    beql v0, zero, L004EEDA4
    lui a2, 0x81
    b L004EEFDC
    daddu a0, s0, zero
L004EEDA4:
    lui a3, 0x81
    addiu a0, sp, 0x40
    addiu a1, s0, 0x6B0
    addiu a2, a2, 0x4420
    jal func_002194A0
    addiu a3, a3, 0x4448
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x40(sp)
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x4484(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    sw zero, 0x508(s0)
    ld v1, -0x45C8(gp)
    sd v1, -0x45C0(gp)
    lw s1, 0x8(s0)
    bltzl s1, L004EEE90
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004EEE5C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004EEE4C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004EEE4C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004EEE5C:
    beqz a0, L004EEE8C
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004EEE8C
    nop
    lw a0, 0x4(a0)
    beqz a0, L004EEE8C
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004EEE8C:
    addiu v1, zero, -0x1
L004EEE90:
    lui a1, 0x77
    sw v1, 0x8(s0)
    lui a0, 0x77
    sw v1, 0x474(s0)
    lui v1, 0x77
    lwc1 $f2, -0x7FC0(a1)
    lwc1 $f1, -0x7FBC(a0)
    lwc1 $f0, -0x7FB8(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    b L004EEFF8
    swc1 $f0, 0x7C0(s0)
L004EEEC0:
    lui a3, 0x81
    addiu a0, sp, 0x38
    addiu a1, s0, 0x6B0
    addiu a2, a2, 0x4410
    jal func_002194A0
    addiu a3, a3, 0x4448
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x4484(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    sw zero, 0x508(s0)
    ld v1, -0x45C8(gp)
    sd v1, -0x45C0(gp)
    lw s1, 0x8(s0)
    bltzl s1, L004EEFAC
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004EEF78
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004EEF68
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004EEF68:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004EEF78:
    beqz a0, L004EEFA8
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004EEFA8
    nop
    lw a0, 0x4(a0)
    beqz a0, L004EEFA8
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004EEFA8:
    addiu v1, zero, -0x1
L004EEFAC:
    lui a1, 0x77
    sw v1, 0x8(s0)
    lui a0, 0x77
    sw v1, 0x474(s0)
    lui v1, 0x77
    lwc1 $f2, -0x7FB0(a1)
    lwc1 $f1, -0x7FAC(a0)
    lwc1 $f0, -0x7FA8(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    b L004EEFF8
    swc1 $f0, 0x7C0(s0)
L004EEFDC:
    jal func_004E8F50
    nop
    jal func_004E7920
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_004E7B50
    addiu a1, zero, 0x1
L004EEFF8:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

