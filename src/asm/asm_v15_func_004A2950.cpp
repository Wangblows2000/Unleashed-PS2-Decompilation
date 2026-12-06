/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void BasicString_AssignCStr(void);
extern "C" void func_000F98C0(void);
extern "C" void func_00100740(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void SquirrelObject_GetFloatByName(void);
extern "C" void func_001F54F0(void);
extern "C" void func_001F5580(void);
extern "C" void MovieManager_Construct(void);
extern "C" void func_0023C300(void);
extern "C" void func_004363A0(void);
extern "C" void func_004363B0(void);
extern "C" void func_00436400(void);
extern "C" void func_00436440(void);
extern "C" void func_00436490(void);
extern "C" void func_00436600(void);
extern "C" void func_004A0CC0(void);
extern "C" void func_004A3500(void);
extern "C" void func_004A37E0(void);
extern "C" void func_004A39F0(void);
extern "C" void func_004A43D0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004A2950(void) {
    addiu sp, sp, -0x160
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lbu v1, 0x171(a0)
    beqz v1, L004A2F80
    daddu s4, a0, zero
    lw v0, 0x1F8(s4)
    addiu a0, zero, 0x1
    bnel v0, a0, L004A2B90
    lwc1 $f12, 0x20C(s4)
    lw t0, 0x1DC(s4)
    lui a2, 0x76
    lui a1, 0x76
    lui v1, 0x76
    lui v0, 0x76
    addiu a2, a2, 0x6B50
    sll a3, t0, 3
    addiu a1, a1, 0x6B54
    addu a3, a3, t0
    addiu v1, v1, 0x6B58
    sll a3, a3, 2
    addiu v0, v0, 0x6B5C
    addu a2, a2, a3
    addu a1, a1, a3
    addu v1, v1, a3
    addu v0, v0, a3
    lwc1 $f22, 0x0(a1)
    lwc1 $f21, 0x0(v1)
    lwc1 $f20, 0x0(v0)
    beqz t0, L004A2A14
    lwc1 $f23, 0x0(a2)
    jal func_00436440
    mov.s $f12, $f23
    mov.s $f12, $f22
    addiu a0, zero, 0x1
    jal func_00436490
    mov.s $f23, $f0
    mov.s $f22, $f0
L004A2A14:
    add.s $f1, $f23, $f21
    add.s $f0, $f22, $f20
    swc1 $f23, 0x15C(sp)
    swc1 $f22, 0x158(sp)
    swc1 $f1, 0x154(sp)
    swc1 $f0, 0x150(sp)
    lw v0, 0x1DC(s4)
    bnez v0, L004A2A54
    nop
    addiu a0, sp, 0x15C
    addiu a1, sp, 0x158
    addiu a2, sp, 0x154
    jal func_00436600
    addiu a3, sp, 0x150
    b L004A2B1C
    lw v0, -0x4EC0(gp)
L004A2A54:
    jal func_004363A0
    nop
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    bnel v1, v0, L004A2AC8
    addiu a0, sp, 0x15C
    lwc1 $f2, 0x154(sp)
    lui v0, 0x4000
    lwc1 $f1, 0x15C(sp)
    mtc1 v0, $f3
    lui v0, 0x4180
    sub.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    div.s $f1, $f1, $f0
    lui v0, 0x4110
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    lwc1 $f5, 0x158(sp)
    lwc1 $f4, 0x150(sp)
    div.s $f0, $f0, $f3
    add.s $f4, $f5, $f4
    div.s $f2, $f4, $f3
    sub.s $f1, $f2, $f0
    add.s $f0, $f2, $f0
    swc1 $f1, 0x158(sp)
    swc1 $f0, 0x150(sp)
    addiu a0, sp, 0x15C
L004A2AC8:
    addiu a1, sp, 0x158
    addiu a2, sp, 0x154
    jal func_00436600
    addiu a3, sp, 0x150
    lwc1 $f12, 0x15C(sp)
    jal func_004363B0
    addiu a0, zero, 0x1
    lwc1 $f12, 0x158(sp)
    addiu a0, zero, 0x1
    jal func_00436400
    swc1 $f0, 0x15C(sp)
    lwc1 $f12, 0x154(sp)
    addiu a0, zero, 0x1
    jal func_004363B0
    swc1 $f0, 0x158(sp)
    lwc1 $f12, 0x150(sp)
    addiu a0, zero, 0x1
    jal func_00436400
    swc1 $f0, 0x154(sp)
    swc1 $f0, 0x150(sp)
    lw v0, -0x4EC0(gp)
L004A2B1C:
    bnel v0, zero, L004A2B70
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004A2B60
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
    addiu a2, a2, -0x7D30
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004A2B60:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004A2B70:
    lwc1 $f13, 0x158(sp)
    lwc1 $f14, 0x154(sp)
    lwc1 $f15, 0x150(sp)
    jal func_0023C300
    lwc1 $f12, 0x15C(sp)
    jal func_004A43D0
    addiu a0, s4, 0x3F0
    lwc1 $f12, 0x20C(s4)
L004A2B90:
    jal func_004A0CC0
    nop
    lw s3, 0x244(s4)
    bltzl s3, L004A2F78
    lwc1 $f12, 0x4AC(s4)
    lw v0, 0x248(s4)
    slt at, v0, s3
    bnez at, L004A2F74
    nop
    b L004A2F68
    lw v0, 0x248(s4)
L004A2BBC:
    bltzl s3, L004A2F64
    addiu s3, s3, 0x1
    lw v0, 0x230(s4)
    slt at, s3, v0
    beqz at, L004A2F60
    nop
    addiu a0, sp, 0x110
    addiu a1, s4, 0x224
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    lui a1, 0x80
    addiu a0, sp, 0x110
    jal func_001F54F0
    addiu a1, a1, 0x1DB8
    daddu s2, v0, zero
    addiu a0, sp, 0x110
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x100
    addiu a1, s4, 0x224
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    lui a1, 0x80
    addiu a0, sp, 0x100
    jal func_001F54F0
    addiu a1, a1, 0x1DB8
    addiu v1, zero, 0x3
    addiu a0, sp, 0x100
    div v0, v1
    mfhi s6
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF0
    addiu a1, s4, 0x224
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    lui a1, 0x80
    addiu a0, sp, 0xF0
    jal func_001F5580
    addiu a1, a1, 0x1DB0
    daddu a1, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0x140
    addiu a0, sp, 0xF0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xE0
    jal func_000F98C0
    addiu a1, sp, 0x140
    daddu a0, s4, zero
    addiu a1, zero, 0x1
    daddu a2, s2, zero
    jal func_004A37E0
    addiu a3, sp, 0xE0
    daddu s1, v0, zero
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    bltzl s1, L004A2F58
    addiu a0, sp, 0x140
    lw a3, 0x1DC(s4)
    lui v0, 0x76
    addiu v0, v0, 0x6B50
    addiu a0, sp, 0xD0
    addiu a1, s4, 0x224
    sll v1, a3, 3
    addu v1, v1, a3
    sll v1, v1, 2
    addu v0, v0, v1
    lwc1 $f21, 0x20(v0)
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    lui a1, 0x80
    addiu a0, sp, 0xD0
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x1D58
    lwc1 $f1, 0x238(s4)
    addiu a0, sp, 0xD0
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sub.s $f20, $f0, $f1
    addiu a0, sp, 0xC0
    addiu a1, s4, 0x24C
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lui a1, 0x80
    addiu a0, sp, 0xC0
    jal func_001F5580
    addiu a1, a1, 0x1DB8
    daddu a1, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0x130
    addiu a0, sp, 0xC0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a1, -0x58BC(gp)
    jal func_00100740
    addiu a0, sp, 0x130
    bnel v0, zero, L004A2D80
    addiu a0, sp, 0x130
    lw a1, -0x58B8(gp)
    jal func_00100740
    addiu a0, sp, 0x140
    bnez v0, L004A2D7C
    nop
    lwc1 $f0, -0x58B4(gp)
    c.lt.s $f20, $f0
    bc1f L004A2D7C
    nop
    addiu v0, zero, 0x1
    mov.s $f20, $f0
    sb v0, 0x4B0(s4)
L004A2D7C:
    addiu a0, sp, 0x130
L004A2D80:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    addiu a1, s4, 0x24C
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lui a1, 0x80
    addiu a0, sp, 0xB0
    jal func_001F5580
    addiu a1, a1, 0x1DB8
    daddu a1, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0x120
    addiu a0, sp, 0xB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L004A2E54
    daddu s0, zero, zero
L004A2DC8:
    lui v0, 0x76
    addu v1, v1, s0
    addiu v0, v0, 0x6C30
    sll v1, v1, 2
    addu s5, v0, v1
    lw a1, 0x0(s5)
    jal func_00100740
    addiu a0, sp, 0x120
    bnel v0, zero, L004A2E54
    addiu s0, s0, 0x1
    lw a1, 0x4(s5)
    jal func_00100740
    addiu a0, sp, 0x140
    bnez v0, L004A2E50
    nop
    lw a1, 0x8(s5)
    addiu a0, sp, 0xA0
    jal func_000DCC90
    addiu s7, s5, 0x8
    daddu a0, s4, zero
    addiu a1, zero, 0x1
    daddu a2, s2, zero
    jal func_004A37E0
    addiu a3, sp, 0xA0
    daddu s5, v0, zero
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    bltz s5, L004A2E50
    nop
    lw a1, 0x0(s7)
    jal BasicString_AssignCStr
    addiu a0, sp, 0x140
    daddu s1, s5, zero
L004A2E50:
    addiu s0, s0, 0x1
L004A2E54:
    lw v0, -0x58AC(gp)
    slt v0, s0, v0
    bnel v0, zero, L004A2DC8
    sll v1, s0, 1
    addiu a0, sp, 0x120
    jal func_000D2760
    addiu a1, zero, -0x1
    bltz s1, L004A2F54
    nop
    mov.s $f12, $f21
    jal func_00436440
    addiu a0, zero, 0x1
    mov.s $f12, $f20
    addiu a0, zero, 0x1
    jal func_00436490
    mov.s $f21, $f0
    sll v0, s1, 2
    daddu a0, s4, zero
    addu v0, v0, s1
    addiu a1, zero, 0x1
    mov.s $f20, $f0
    sll s0, v0, 4
    jal func_004A39F0
    daddu a2, s6, zero
    lw v0, 0x4(v0)
    addu v0, v0, s0
    lhu v0, 0xC(v0)
    bltzl v0, L004A2ED4
    srl v1, v0, 1
    mtc1 v0, $f0
    b L004A2EEC
    cvt.s.w $f22, $f0
L004A2ED4:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f22, $f0
    add.s $f22, $f22, $f22
L004A2EEC:
    daddu a0, s4, zero
    addiu a1, zero, 0x1
    jal func_004A39F0
    daddu a2, s6, zero
    lw v0, 0x4(v0)
    addu v0, v0, s0
    lhu v0, 0xE(v0)
    bltzl v0, L004A2F1C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L004A2F34
    cvt.s.w $f15, $f0
L004A2F1C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f15, $f0
    add.s $f15, $f15, $f15
L004A2F34:
    daddu a2, s6, zero
    daddu a3, s1, zero
    mov.s $f12, $f21
    daddu a0, s4, zero
    mov.s $f13, $f20
    addiu a1, zero, 0x1
    jal func_004A3500
    mov.s $f14, $f22
L004A2F54:
    addiu a0, sp, 0x140
L004A2F58:
    jal func_000D2760
    addiu a1, zero, -0x1
L004A2F60:
    addiu s3, s3, 0x1
L004A2F64:
    lw v0, 0x248(s4)
L004A2F68:
    slt at, v0, s3
    beqz at, L004A2BBC
    nop
L004A2F74:
    lwc1 $f12, 0x4AC(s4)
L004A2F78:
    jal func_004A0CC0
    nop
L004A2F80:
    ld ra, 0x90(sp)
    lwc1 $f23, 0xC(sp)
    lq s7, 0x80(sp)
    lwc1 $f22, 0x8(sp)
    lq s6, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

