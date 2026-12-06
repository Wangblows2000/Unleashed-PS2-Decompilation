/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E1950(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C4FC0(void);
extern "C" void func_002C5C30(void);
extern "C" void func_003432D0(void);
extern "C" void func_00453F30(void);
extern "C" void func_00539F80(void);
extern "C" void func_0053A030(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_00453FE0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x16C(a0)
    dsll32 v1, v1, 30
    dsrl32 v1, v1, 31
    bnez v1, L00454518
    daddu s0, a0, zero
    lw v0, -0x52B0(gp)
    bnel v0, zero, L00454058
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L00454048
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
    addiu a2, a2, 0x7C70
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00454048:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L00454058:
    jal func_000E19A0
    nop
    lw a0, 0x8(v0)
    andi v1, a0, 0x2
    beql v1, zero, L00454320
    andi v1, a0, 0x1
    addiu v1, sp, 0x40
    beqz v1, L00454098
    addiu v0, zero, 0x54
L0045407C:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0045407C
    nop
L00454098:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f1, 0x56A8(v0)
    ld a0, 0x56A0(v1)
    lui v0, 0x76
    sd a0, 0x40(sp)
    lwc1 $f2, 0x56B0(v0)
    lui v1, 0x76
    swc1 $f1, 0x48(sp)
    lwc1 $f0, 0x56B4(v1)
    lui v0, 0x76
    lwc1 $f1, 0x56B8(v0)
    swc1 $f2, 0x4C(sp)
    lui v1, 0x76
    swc1 $f0, 0x50(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56C0(v0)
    swc1 $f1, 0x54(sp)
    lui v0, 0x76
    lwc1 $f1, 0x56C4(v0)
    swc1 $f0, 0x58(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56C8(v0)
    swc1 $f1, 0x5C(sp)
    lwc1 $f1, 0x56D0(v1)
    swc1 $f0, 0x60(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56D4(v0)
    swc1 $f1, 0x64(sp)
    lui v1, 0x76
    lwc1 $f1, 0x56D8(v1)
    swc1 $f0, 0x68(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56E0(v0)
    swc1 $f1, 0x6C(sp)
    lui v1, 0x76
    lwc1 $f1, 0x56E4(v1)
    swc1 $f0, 0x70(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56E8(v0)
    swc1 $f1, 0x74(sp)
    lui v1, 0x76
    lwc1 $f1, 0x56F0(v1)
    swc1 $f0, 0x78(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56F4(v0)
    swc1 $f1, 0x7C(sp)
    lui v1, 0x76
    lwc1 $f1, 0x56F8(v1)
    swc1 $f0, 0x80(sp)
    lui v0, 0x76
    lwc1 $f0, 0x5700(v0)
    swc1 $f1, 0x84(sp)
    lui v1, 0x76
    lwc1 $f1, 0x5704(v1)
    swc1 $f0, 0x88(sp)
    lui v0, 0x76
    lwc1 $f0, 0x5708(v0)
    swc1 $f1, 0x8C(sp)
    swc1 $f0, 0x90(sp)
    lw v1, 0x174(s0)
    bltz v1, L004541BC
    sw zero, 0x180(s0)
    slti at, v1, 0x4
    beqz at, L004541BC
    nop
    sll v0, v1, 1
    daddu a0, s0, zero
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x40
L004541BC:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xC8
    addiu a1, s0, 0x124
    addiu a2, a2, -0x4678
    addiu a3, a3, -0x4748
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    jal func_003432D0
    lw a0, 0x164(s0)
    lw v0, -0x52B0(gp)
    bnel v0, zero, L00454254
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L00454244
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
    addiu a2, a2, 0x7C70
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00454244:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L00454254:
    jal func_000E1950
    daddu a1, zero, zero
    andi v1, v0, 0x7
    beql v1, zero, L00454304
    lui v0, 0x3
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004542C0
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004542B0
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
    addiu a2, a2, 0x7CA0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004542B0:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004542C0:
    beql a0, zero, L0045451C
    ld ra, 0x10(sp)
    lbu v1, 0x0(a0)
    beqz v1, L00454518
    nop
    lw a0, 0x4(a0)
    beqz a0, L00454518
    nop
    lui v0, 0x3
    addiu t0, zero, 0x1
    addiu a2, zero, 0x64
    ori a1, v0, 0x4A9
    daddu a3, zero, zero
    jal func_002C4FC0
    daddu t1, t0, zero
    b L00454518
    nop
L00454304:
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00454518
    nop
L00454320:
    beqz v1, L00454518
    nop
    lw a2, 0x17C(s0)
    bltzl a2, L00454400
    lw v0, -0x52B0(gp)
    lui a1, 0x76
    addiu a0, sp, 0x20
    addiu a1, a1, 0x5610
    addiu v1, zero, 0x7
L00454344:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L00454344
    nop
    lw v0, 0x174(s0)
    bltzl v0, L00454388
    lbu a1, 0x16C(s0)
    sll v0, v0, 2
    addiu a2, a2, 0x1
    addu v0, v0, sp
    lw a1, 0x20(v0)
    jal func_00681230
    addiu a0, sp, 0xA0
    lbu a1, 0x16C(s0)
L00454388:
    addiu v1, zero, -0x3
    lbu v0, -0x5D94(gp)
    daddiu a0, zero, 0x2
    and v1, a1, v1
    or v1, v1, a0
    beqz v0, L004543C0
    sb v1, 0x16C(s0)
    lui a2, 0x80
    addiu a0, s0, 0x124
    addiu a1, sp, 0xA0
    jal func_00217440
    addiu a2, a2, -0x4660
    bnez v0, L004543FC
    nop
L004543C0:
    lui a3, 0x80
    addiu a0, sp, 0xC0
    addiu a1, s0, 0x124
    addiu a2, sp, 0xA0
    addiu a3, a3, -0x4660
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    jal func_00453F30
    daddu a0, s0, zero
L004543FC:
    lw v0, -0x52B0(gp)
L00454400:
    bnel v0, zero, L00454454
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L00454444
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
    addiu a2, a2, 0x7C70
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00454444:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L00454454:
    jal func_000E1950
    daddu a1, zero, zero
    andi v1, v0, 0x7
    beql v1, zero, L00454504
    lui v0, 0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004544C0
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004544B0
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
    addiu a2, a2, 0x7CA0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004544B0:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004544C0:
    beqz a0, L00454518
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00454518
    nop
    lw a0, 0x4(a0)
    beqz a0, L00454518
    nop
    lui v0, 0x1
    addiu t0, zero, 0x1
    addiu a2, zero, 0x64
    ori a1, v0, 0x4A9
    daddu a3, zero, zero
    jal func_002C4FC0
    daddu t1, t0, zero
    b L00454518
    nop
L00454504:
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
L00454518:
    ld ra, 0x10(sp)
L0045451C:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

