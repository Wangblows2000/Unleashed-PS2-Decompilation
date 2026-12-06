/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00217A50(void);
extern "C" void func_002194A0(void);
extern "C" void MovieManager_Construct(void);
extern "C" void func_0023BC90(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_002C2510(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E650(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004B9780(void) {
    addiu sp, sp, -0x50
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x61B(a0)
    beqz v1, L004B9CD8
    daddu s1, a0, zero
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L004B97F4
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004B97E4
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x8A
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, -0x7BB0
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004B97E4:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004B97F4:
    jal func_0023BC90
    nop
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004B9854
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004B9844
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
    addiu a2, a2, -0x7BC0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004B9844:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004B9854:
    jal func_000E19A0
    nop
    lw a0, 0x8(v0)
    andi v1, a0, 0x2
    beqz v1, L004B9948
    daddu s0, v0, zero
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B9890
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B988C
    nop
    b L004B9890
    daddiu v1, zero, 0x1
L004B988C:
    daddu v1, zero, zero
L004B9890:
    beql v1, zero, L004B994C
    andi v1, a0, 0x8000
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B9948
    nop
    swc1 $f0, 0x654(s1)
    lui v0, 0x3FC0
    sw v0, 0x658(s1)
    addiu v0, zero, 0x1
    sb v0, 0x618(s1)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004B991C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004B990C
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
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004B990C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004B991C:
    addiu a1, zero, 0x9
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E650
    addiu a1, zero, 0x1
    b L004B9B10
    lw v1, 0x8(s0)
L004B9948:
    andi v1, a0, 0x8000
L004B994C:
    beql v1, zero, L004B9A30
    lui v1, 0x1
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B9978
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B9974
    nop
    b L004B9978
    daddiu v1, zero, 0x1
L004B9974:
    daddu v1, zero, zero
L004B9978:
    beqz v1, L004B9A2C
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B9A2C
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004B99F0
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004B99E0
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
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004B99E0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004B99F0:
    addiu a1, zero, 0x9
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    sw zero, 0x654(s1)
    lui v0, 0x3FC0
    sw v0, 0x658(s1)
    addiu v0, zero, 0x1
    jal func_0040E580
    sb v0, 0x618(s1)
    daddu a0, v0, zero
    jal func_0040E650
    addiu a1, zero, 0x3
    b L004B9B0C
    nop
L004B9A2C:
    lui v1, 0x1
L004B9A30:
    and v1, a0, v1
    beqz v1, L004B9B0C
    nop
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B9A60
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B9A5C
    nop
    b L004B9A60
    daddiu v1, zero, 0x1
L004B9A5C:
    daddu v1, zero, zero
L004B9A60:
    beqz v1, L004B9B0C
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B9B0C
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004B9AD8
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004B9AC8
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
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004B9AC8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004B9AD8:
    addiu a1, zero, 0x9
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    sw zero, 0x654(s1)
    lui v0, 0x3FC0
    sw v0, 0x658(s1)
    addiu v0, zero, 0x1
    jal func_0040E580
    sb v0, 0x618(s1)
    daddu a0, v0, zero
    jal func_0040E650
    addiu a1, zero, 0x4
L004B9B0C:
    lw v1, 0x8(s0)
L004B9B10:
    andi v1, v1, 0x1
    beql v1, zero, L004B9C10
    lwc1 $f1, 0x65C(s1)
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B9B58
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B9B54
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B9B54
    nop
    b L004B9B58
    daddiu v1, zero, 0x1
L004B9B54:
    daddu v1, zero, zero
L004B9B58:
    beqz v1, L004B9C0C
    nop
    lui a1, 0x80
    addiu a0, s1, 0x2E4
    jal func_00217A50
    addiu a1, a1, 0x3010
    beqz v0, L004B9C0C
    nop
    lui a1, 0x80
    addiu a0, s1, 0x2E4
    jal func_00217920
    addiu a1, a1, 0x3000
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x48
    addiu a1, s1, 0x2E4
    addiu a2, a2, 0x3000
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    lui a1, 0x80
    addiu a0, s1, 0x2E4
    jal func_00217920
    addiu a1, a1, 0x3010
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x40
    addiu a1, s1, 0x2E4
    addiu a2, a2, 0x3010
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x40(sp)
    sw zero, 0x65C(s1)
L004B9C0C:
    lwc1 $f1, 0x65C(s1)
L004B9C10:
    lui v1, 0x40A0
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1tl L004B9CDC
    ld ra, 0x20(sp)
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x2E4
    addiu a1, a1, 0x3000
    jal func_00217440
    addiu a2, a2, 0x2DA0
    bnez v0, L004B9C98
    nop
    lui a1, 0x80
    addiu a0, s1, 0x2E4
    jal func_00217A50
    addiu a1, a1, 0x3010
    bnez v0, L004B9C98
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x38
    addiu a1, s1, 0x2E4
    addiu a2, a2, 0x3000
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
L004B9C98:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x2E4
    addiu a1, a1, 0x3000
    jal func_00217530
    addiu a2, a2, 0x2DA0
    beqz v0, L004B9CD8
    nop
    lui a1, 0x80
    addiu a0, s1, 0x2E4
    jal func_002178B0
    addiu a1, a1, 0x3000
    lui a1, 0x80
    addiu a0, s1, 0x2E4
    jal func_002178B0
    addiu a1, a1, 0x3010
L004B9CD8:
    ld ra, 0x20(sp)
L004B9CDC:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

