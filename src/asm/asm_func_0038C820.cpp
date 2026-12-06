/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_000EFA30(void);
extern "C" void MovieManager_Construct(void);
extern "C" void func_0023BDB0(void);
extern "C" void func_0023BF00(void);
extern "C" void func_0023C050(void);
extern "C" void func_002C0B90(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C2510(void);
extern "C" void CScenarioMovie_Construct(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0038C820(void) {
    addiu sp, sp, -0x30
    addiu v0, zero, 0x3
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw v1, 0x0(a1)
    beq v1, v0, L0038CDB4
    daddu s0, a1, zero
    addiu v0, zero, 0x2
    beql v1, v0, L0038CD50
    lw v0, -0x4EC0(gp)
    addiu v0, zero, 0x1
    beql v1, v0, L0038C8EC
    lw v0, -0x4EC0(gp)
    beql v1, zero, L0038C86C
    lui v0, 0x88
    b L0038CDCC
    addiu v0, zero, 0x1
L0038C86C:
    addiu v1, zero, 0x2E
    lw v0, -0x850(v0)
    bnel v0, v1, L0038C8B4
    addiu a0, zero, 0xA8
    jal func_000D6BD0
    addiu a0, zero, 0xA8
    beql v0, zero, L0038CDC8
    sw v0, 0x1EC(s1)
    lwc1 $f0, 0x4(s0)
    addiu a1, s0, 0x8
    daddu a0, v0, zero
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    jal CScenarioMovie_Construct
    addiu a3, zero, 0x6
    sw v0, 0x1EC(s1)
    b L0038CDC8
    nop
L0038C8B4:
    jal func_000D6BD0
    nop
    beql v0, zero, L0038CDC8
    sw v0, 0x1EC(s1)
    lwc1 $f0, 0x4(s0)
    addiu a1, s0, 0x8
    daddu a0, v0, zero
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    jal CScenarioMovie_Construct
    addiu a3, zero, 0xB
    sw v0, 0x1EC(s1)
    b L0038CDC8
    nop
L0038C8EC:
    bnel v0, zero, L0038C940
    lw v1, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0038C930
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x89
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, 0xDA0
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0038C930:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw v1, -0x4EC0(gp)
L0038C940:
    lbu v0, 0x0(v1)
    beql v0, zero, L0038CDCC
    daddu v0, zero, zero
    lw v0, 0x1EC(s1)
    lw v0, 0xA4(v0)
    beqz v0, L0038CD44
    nop
    bnel v1, zero, L0038C9B0
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0038C9A0
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x89
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, 0xDA0
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0038C9A0:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L0038C9B0:
    jal func_0023BF00
    daddu a1, zero, zero
    beql v0, zero, L0038CA98
    lw v0, -0x52B0(gp)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0038CA18
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038CA08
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038CA08:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038CA18:
    addiu a1, zero, 0x25
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0038CA80
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038CA70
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038CA70:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038CA80:
    daddu a1, zero, zero
    lw a0, 0x8(v0)
    jal func_002C0B90
    addiu a2, zero, 0x5
    b L0038CDCC
    addiu v0, zero, 0x1
L0038CA98:
    bnel v0, zero, L0038CAEC
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0038CADC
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
    addiu a2, a2, 0xDB0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0038CADC:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0038CAEC:
    jal func_000E19A0
    nop
    lw v0, 0x8(v0)
    andi v0, v0, 0x4
    beql v0, zero, L0038CBF0
    lw v0, -0x4EC0(gp)
    lw v0, 0x1EC(s1)
    lw v0, 0x5C(v0)
    beqz v0, L0038CBEC
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0038CB6C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038CB5C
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038CB5C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038CB6C:
    addiu a1, zero, 0x25
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0038CBD4
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038CBC4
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038CBC4:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038CBD4:
    daddu a1, zero, zero
    lw a0, 0x8(v0)
    jal func_002C0B90
    addiu a2, zero, 0x5
    b L0038CDCC
    addiu v0, zero, 0x1
L0038CBEC:
    lw v0, -0x4EC0(gp)
L0038CBF0:
    bnel v0, zero, L0038CC44
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0038CC34
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x89
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, 0xDA0
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0038CC34:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L0038CC44:
    jal func_0023C050
    daddu a1, zero, zero
    mtc1 v0, $f0
    nop
    cvt.s.w $f1, $f0
    lwc1 $f0, 0x4(s0)
    c.lt.s $f1, $f0
    bc1fl L0038CC70
    lw v0, -0x4D0C(gp)
    b L0038CDCC
    daddu v0, zero, zero
L0038CC70:
    bnel v0, zero, L0038CCC4
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038CCB4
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038CCB4:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038CCC4:
    addiu a1, zero, 0x25
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0038CD2C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038CD1C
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038CD1C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038CD2C:
    daddu a1, zero, zero
    lw a0, 0x8(v0)
    jal func_002C0B90
    addiu a2, zero, 0x5
    b L0038CDCC
    addiu v0, zero, 0x1
L0038CD44:
    daddu v0, zero, zero
    b L0038CDCC
    nop
L0038CD50:
    bnel v0, zero, L0038CDA4
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0038CD94
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x89
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, 0xDA0
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0038CD94:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L0038CDA4:
    jal func_0023BDB0
    daddu a1, zero, zero
    b L0038CDC8
    sw zero, 0x1EC(s1)
L0038CDB4:
    lw a0, -0x5288(gp)
    jal func_000EFA30
    daddu a1, zero, zero
    b L0038CDCC
    addiu v0, zero, 0x1
L0038CDC8:
    addiu v0, zero, 0x1
L0038CDCC:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

