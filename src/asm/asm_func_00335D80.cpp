/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000FEAD0(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_00217440(void);
extern "C" void func_00217920(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00332690(void);
extern "C" void func_00332790(void);
extern "C" void func_00333270(void);
extern "C" void func_00336510(void);
#pragma schedule off
extern "C" asm void func_00335D80(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x20(sp)
    addiu v1, sp, 0x90
    sq s0, 0x10(sp)
    daddu s0, a0, zero
    swc1 $f20, 0x0(sp)
    daddu a0, zero, zero
L00335D9C:
    sll v0, a0, 2
    addu v0, v1, v0
    addiu a0, a0, 0x1
    sw zero, 0x0(v0)
    sltiu v0, a0, 0x3
    bnez v0, L00335D9C
    nop
    addiu a0, sp, 0x80
    daddu a1, s0, zero
    jal func_00332790
    daddu a2, zero, zero
    addiu a0, sp, 0x90
    jal func_000FEAD0
    addiu a1, sp, 0x80
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00335DF4
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L00335DF4:
    lui a2, 0x7D
    addiu a0, s0, 0x1BC
    jal func_00217440
    addiu a2, a2, 0x4FB8
    bnel v0, zero, L00335FE0
    addiu a0, sp, 0x60
    lbu v0, 0x9A(s0)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L00335E88
    lui a0, 0x88
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00335E34
    addiu a2, sp, 0x91
    lw a2, 0x98(sp)
L00335E34:
    lui a3, 0x7D
    addiu a0, sp, 0x78
    addiu a1, s0, 0x1BC
    addiu a3, a3, 0x5210
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00335E78
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L00335E78:
    jal func_00217920
    addiu a0, s0, 0x1BC
    b L00335FDC
    nop
L00335E88:
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00335EB0
    daddu a0, s0, zero
    jal func_00336510
    daddu a0, s0, zero
    beql v0, zero, L00335F74
    daddu v0, zero, zero
    b L00335F74
    daddiu v0, zero, 0x1
L00335EB0:
    jal func_00332690
    nop
    lui a0, 0x88
    mov.s $f20, $f0
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L00335F5C
    daddu a0, s0, zero
    lui v0, 0x88
    lw v1, -0x850(v0)
    mtc1 zero, $f0
    addiu v0, zero, 0x58
    beql v1, v0, L00335F50
    lui v0, 0x43E1
    addiu v0, zero, 0x57
    beql v1, v0, L00335F44
    lui v0, 0x43D2
    addiu v0, zero, 0x4C
    beql v1, v0, L00335F38
    lui v0, 0x4396
    addiu v0, zero, 0x46
    beql v1, v0, L00335F2C
    lui v0, 0x4396
    addiu v0, zero, 0x3A
    beql v1, v0, L00335F20
    lui v0, 0x4396
    b L00335F54
    nop
L00335F20:
    mtc1 v0, $f0
    b L00335F54
    nop
L00335F2C:
    mtc1 v0, $f0
    b L00335F54
    nop
L00335F38:
    mtc1 v0, $f0
    b L00335F54
    nop
L00335F44:
    mtc1 v0, $f0
    b L00335F54
    nop
L00335F50:
    mtc1 v0, $f0
L00335F54:
    b L00335F64
    nop
L00335F5C:
    jal func_00333270
    nop
L00335F64:
    c.lt.s $f20, $f0
    bc1fl L00335F74
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00335F74:
    beqz v0, L00335FDC
    nop
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00335F90
    addiu a2, sp, 0x91
    lw a2, 0x98(sp)
L00335F90:
    lui a3, 0x7D
    addiu a0, sp, 0x70
    addiu a1, s0, 0x1BC
    addiu a3, a3, 0x4FB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00335FD4
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L00335FD4:
    jal func_00217920
    addiu a0, s0, 0x1BC
L00335FDC:
    addiu a0, sp, 0x60
L00335FE0:
    daddu a1, s0, zero
    jal func_00332790
    addiu a2, zero, 0x1
    addiu a0, sp, 0x90
    jal func_000FEAD0
    addiu a1, sp, 0x60
    addiu a0, sp, 0x60
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00336018
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L00336018:
    lui a2, 0x7D
    addiu a0, s0, 0x1BC
    jal func_00217440
    addiu a2, a2, 0x4FB8
    bnel v0, zero, L0033618C
    addiu a0, sp, 0x40
    lbu v0, 0x9A(s0)
    dsll32 v0, v0, 30
    dsrl32 v0, v0, 31
    sltu v0, zero, v0
    beql v0, zero, L003360B0
    lui a0, 0x88
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0033605C
    addiu a2, sp, 0x91
    lw a2, 0x98(sp)
L0033605C:
    lui a3, 0x7D
    addiu a0, sp, 0x58
    addiu a1, s0, 0x1BC
    addiu a3, a3, 0x5210
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003360A0
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L003360A0:
    jal func_00217920
    addiu a0, s0, 0x1BC
    b L00336188
    nop
L003360B0:
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L00336120
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L003360E0
    lbu v0, -0x64FC(gp)
    daddu v0, zero, zero
    b L00336120
    nop
L003360E0:
    beql v0, zero, L00336104
    lwc1 $f1, 0x148(s0)
    lwc1 $f1, 0x148(s0)
    lwc1 $f0, 0x14C(s0)
    c.lt.s $f1, $f0
    bc1tl L00336120
    daddu v0, zero, zero
    b L00336120
    daddiu v0, zero, 0x1
L00336104:
    lwc1 $f0, 0x14C(s0)
    c.lt.s $f1, $f0
    bc1t L0033611C
    nop
    b L00336120
    daddiu v0, zero, 0x1
L0033611C:
    daddu v0, zero, zero
L00336120:
    beqz v0, L00336188
    nop
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0033613C
    addiu a2, sp, 0x91
    lw a2, 0x98(sp)
L0033613C:
    lui a3, 0x7D
    addiu a0, sp, 0x50
    addiu a1, s0, 0x1BC
    addiu a3, a3, 0x4FB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00336180
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L00336180:
    jal func_00217920
    addiu a0, s0, 0x1BC
L00336188:
    addiu a0, sp, 0x40
L0033618C:
    daddu a1, s0, zero
    jal func_00332790
    addiu a2, zero, 0x2
    addiu a0, sp, 0x90
    jal func_000FEAD0
    addiu a1, sp, 0x40
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003361C4
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L003361C4:
    lui a2, 0x7D
    addiu a0, s0, 0x1BC
    jal func_00217440
    addiu a2, a2, 0x4FB8
    bnel v0, zero, L00336338
    addiu a0, sp, 0x90
    lbu v0, 0x9A(s0)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    sltu v0, zero, v0
    beql v0, zero, L0033625C
    lui a0, 0x88
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00336208
    addiu a2, sp, 0x91
    lw a2, 0x98(sp)
L00336208:
    lui a3, 0x7D
    addiu a0, sp, 0x38
    addiu a1, s0, 0x1BC
    addiu a3, a3, 0x5210
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0033624C
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L0033624C:
    jal func_00217920
    addiu a0, s0, 0x1BC
    b L00336334
    nop
L0033625C:
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L003362CC
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L0033628C
    lbu v0, -0x64F8(gp)
    daddu v0, zero, zero
    b L003362CC
    nop
L0033628C:
    beql v0, zero, L003362B0
    lwc1 $f1, 0x13C(s0)
    lwc1 $f1, 0x13C(s0)
    lwc1 $f0, 0x140(s0)
    c.lt.s $f1, $f0
    bc1tl L003362CC
    daddu v0, zero, zero
    b L003362CC
    daddiu v0, zero, 0x1
L003362B0:
    lwc1 $f0, 0x140(s0)
    c.lt.s $f1, $f0
    bc1t L003362C8
    nop
    b L003362CC
    daddiu v0, zero, 0x1
L003362C8:
    daddu v0, zero, zero
L003362CC:
    beqz v0, L00336334
    nop
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003362E8
    addiu a2, sp, 0x91
    lw a2, 0x98(sp)
L003362E8:
    lui a3, 0x7D
    addiu a0, sp, 0x30
    addiu a1, s0, 0x1BC
    addiu a3, a3, 0x4FB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x30
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x30(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0033632C
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L0033632C:
    jal func_00217920
    addiu a0, s0, 0x1BC
L00336334:
    addiu a0, sp, 0x90
L00336338:
    jal func_000D2760
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

