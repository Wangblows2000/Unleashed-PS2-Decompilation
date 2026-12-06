/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_0010D330(void);
extern "C" void func_001ED790(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00219030(void);
extern "C" void func_002194A0(void);
extern "C" void func_00222930(void);
extern "C" void func_00222AB0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00312420(void);
extern "C" void func_003A7680(void);
extern "C" void func_004456F0(void);
extern "C" void func_00445700(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_003A4BB0(void) {
    addiu sp, sp, -0x170
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lui a0, 0x88
    daddu s0, a1, zero
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L003A4C34
    lw a0, 0x86C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s2, 0x854
    addiu a1, a1, -0xF8
    jal func_00217440
    addiu a2, a2, -0xE8
    bnel v0, zero, L003A4C80
    daddiu v1, zero, 0x1
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s2, 0x854
    addiu a1, a1, -0xF8
    jal func_00217440
    addiu a2, a2, 0x4A8
    beql v0, zero, L003A4C80
    daddu v1, zero, zero
    daddiu v1, zero, 0x1
    b L003A4C80
    nop
L003A4C34:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, -0xF8
    jal func_00217440
    addiu a2, a2, -0xE8
    bnel v0, zero, L003A4C80
    daddiu v1, zero, 0x1
    lw a0, 0x86C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, -0xF8
    jal func_00217440
    addiu a2, a2, 0x4A8
    beqz v0, L003A4C7C
    nop
    daddiu v1, zero, 0x1
    b L003A4C80
    nop
L003A4C7C:
    daddu v1, zero, zero
L003A4C80:
    bnel v1, zero, L003A58E4
    ld ra, 0x50(sp)
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s1, v0, zero
    beqz s1, L003A58E0
    nop
    lui v0, 0x85
    sw zero, 0x80(sp)
    addiu v0, v0, 0x6338
    daddu a0, s1, zero
    sw v0, 0x8C(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x270(t9)
    jalr ra, t9
    addiu a1, sp, 0x80
    lui v0, 0x85
    sw zero, 0x60(sp)
    addiu v0, v0, 0x6328
    daddu a0, s1, zero
    sw v0, 0x6C(sp)
    lw t9, 0x1C(s1)
    lw t9, 0x26C(t9)
    jalr ra, t9
    addiu a1, sp, 0x60
    lw v0, 0xAE4(s2)
    beq s0, v0, L003A4E70
    daddu s4, zero, zero
    sltu at, v0, s0
    beql at, zero, L003A4DBC
    lw v0, 0x70(sp)
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x158
    addiu a2, a2, 0x580
    addiu a3, a3, 0x4D0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x158
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x158(sp)
    jal func_003A7680
    daddu a0, s2, zero
    jal func_004456F0
    daddu a0, s2, zero
    lw v1, 0x90(sp)
    lw v0, 0xAE4(s2)
    sltu at, v1, v0
    bnel at, zero, L003A4E74
    lw a0, 0x87C(s2)
    sltu at, v1, s0
    beqz at, L003A4E70
    nop
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x590
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x150
    addiu a2, a2, 0x590
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x150(sp)
    b L003A4E70
    nop
L003A4DBC:
    addiu t0, zero, 0x1
    bne v0, t0, L003A4E04
    daddiu s4, zero, 0x1
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x148
    addiu a2, a2, 0x580
    jal func_002194A0
    addiu a3, a3, 0x3E0
    lui v0, 0x85
    addiu a0, sp, 0x148
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x148(sp)
    b L003A4E44
    lw v1, 0x90(sp)
L003A4E04:
    bnez v0, L003A4E40
    nop
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x140
    addiu a2, a2, 0x580
    jal func_002194A0
    addiu a3, a3, 0x4E0
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x140(sp)
L003A4E40:
    lw v1, 0x90(sp)
L003A4E44:
    lw v0, 0xAE4(s2)
    sltu at, v1, v0
    beqz at, L003A4E70
    nop
    sltu at, v1, s0
    bnez at, L003A4E70
    nop
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x590
L003A4E70:
    lw a0, 0x87C(s2)
L003A4E74:
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x580
    beql v0, zero, L003A4EEC
    lw a0, 0x87C(s2)
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x580
    jal func_00217440
    addiu a2, a2, 0x4D0
    beqz v0, L003A4EE8
    nop
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x138
    addiu a2, a2, 0x580
    addiu a3, a3, -0x118
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x138
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x138(sp)
    jal func_003A7680
    daddu a0, s2, zero
L003A4EE8:
    lw a0, 0x87C(s2)
L003A4EEC:
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x580
    beql v0, zero, L003A4FA4
    lw v1, 0x90(sp)
    lw v0, 0xAE4(s2)
    bnel v0, zero, L003A4F4C
    lw a0, 0x87C(s2)
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x130
    addiu a2, a2, 0x580
    addiu a3, a3, 0x4F0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x130(sp)
    b L003A4FA0
    nop
L003A4F4C:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x580
    jal func_00217440
    addiu a2, a2, 0x4F0
    beqz v0, L003A4FA0
    nop
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x128
    addiu a2, a2, 0x580
    addiu a3, a3, -0x118
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x128
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x128(sp)
L003A4FA0:
    lw v1, 0x90(sp)
L003A4FA4:
    lw v0, 0xAE4(s2)
    divu v0, v1
    mflo s1
    bnel v0, v1, L003A4FC0
    lw a0, 0x87C(s2)
    daddu s1, zero, zero
    lw a0, 0x87C(s2)
L003A4FC0:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x5A0
    addiu a2, a2, -0x130
    jal func_00217440
    daddu s0, zero, zero
    bnel v0, zero, L003A5360
    lw a0, 0x87C(s2)
    daddu s3, zero, zero
L003A4FE4:
    lui a1, 0x7F
    addiu a0, sp, 0x160
    jal func_000DCC90
    addiu a1, a1, 0x5B0
    addiu v0, s3, 0x31
    addiu a0, sp, 0x160
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    sltu at, s3, s1
    beql at, zero, L003A518C
    lw v0, 0x160(sp)
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A5028
    addiu a1, sp, 0x161
    lw a1, 0x168(sp)
L003A5028:
    lw a0, 0x87C(s2)
    lui a2, 0x7F
    jal func_00217440
    addiu a2, a2, -0x128
    bnel v0, zero, L003A5070
    lw v0, 0x160(sp)
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A5054
    addiu a1, sp, 0x161
    lw a1, 0x168(sp)
L003A5054:
    lw a0, 0x87C(s2)
    lui a2, 0x7F
    jal func_00217440
    addiu a2, a2, -0x118
    beqz v0, L003A50B8
    nop
    lw v0, 0x160(sp)
L003A5070:
    andi v0, v0, 0x1
    beql v0, zero, L003A5080
    addiu a2, sp, 0x161
    lw a2, 0x168(sp)
L003A5080:
    lw a1, 0x87C(s2)
    lui a3, 0x7F
    addiu a0, sp, 0x120
    addiu a3, a3, 0x5C0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x120(sp)
    b L003A5344
    addiu a0, sp, 0x160
L003A50B8:
    beql s4, zero, L003A5120
    lw v0, 0x160(sp)
    lw v1, 0x70(sp)
    addiu v0, zero, 0x1
    bne v1, v0, L003A511C
    nop
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A50E4
    addiu a2, sp, 0x161
    lw a2, 0x168(sp)
L003A50E4:
    lw a1, 0x87C(s2)
    lui a3, 0x7F
    addiu a0, sp, 0x118
    addiu a3, a3, 0x5D0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    b L003A5340
    nop
L003A511C:
    lw v0, 0x160(sp)
L003A5120:
    andi v0, v0, 0x1
    beql v0, zero, L003A5130
    addiu a1, sp, 0x161
    lw a1, 0x168(sp)
L003A5130:
    jal func_002173B0
    lw a0, 0x87C(s2)
    beqz v0, L003A5340
    nop
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A5154
    addiu a2, sp, 0x161
    lw a2, 0x168(sp)
L003A5154:
    lw a1, 0x87C(s2)
    lui a3, 0x7F
    addiu a0, sp, 0x110
    addiu a3, a3, 0x5E0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    b L003A5340
    nop
L003A518C:
    andi v0, v0, 0x1
    beql v0, zero, L003A519C
    addiu a1, sp, 0x161
    lw a1, 0x168(sp)
L003A519C:
    lw a0, 0x87C(s2)
    lui a2, 0x7F
    jal func_00217440
    addiu a2, a2, 0x5C0
    bnel v0, zero, L003A51E4
    lw v1, 0x70(sp)
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A51C8
    addiu a1, sp, 0x161
    lw a1, 0x168(sp)
L003A51C8:
    lw a0, 0x87C(s2)
    lui a2, 0x7F
    jal func_00217440
    addiu a2, a2, 0x5E0
    beql v0, zero, L003A52DC
    lw v0, 0x160(sp)
    lw v1, 0x70(sp)
L003A51E4:
    addiu v0, zero, 0x1
    bne v1, v0, L003A523C
    nop
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A5204
    addiu a2, sp, 0x161
    lw a2, 0x168(sp)
L003A5204:
    lw a1, 0x87C(s2)
    lui a3, 0x7F
    addiu a0, sp, 0x108
    addiu a3, a3, 0x5F0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    b L003A5340
    nop
L003A523C:
    bnel v1, zero, L003A5290
    andi s0, v0, 0xFF
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A5258
    addiu a2, sp, 0x161
    lw a2, 0x168(sp)
L003A5258:
    lw a1, 0x87C(s2)
    lui a3, 0x7F
    addiu a0, sp, 0x100
    addiu a3, a3, 0x600
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    b L003A5340
    nop
L003A5290:
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A52A4
    addiu a2, sp, 0x161
    lw a2, 0x168(sp)
L003A52A4:
    lw a1, 0x87C(s2)
    lui a3, 0x7F
    addiu a0, sp, 0xF8
    addiu a3, a3, 0x610
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    b L003A5340
    nop
L003A52DC:
    andi v0, v0, 0x1
    beql v0, zero, L003A52EC
    addiu a1, sp, 0x161
    lw a1, 0x168(sp)
L003A52EC:
    jal func_002173B0
    lw a0, 0x87C(s2)
    beqz v0, L003A5340
    nop
    lw v0, 0x160(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A5310
    addiu a2, sp, 0x161
    lw a2, 0x168(sp)
L003A5310:
    lw a1, 0x87C(s2)
    lui a3, 0x7F
    addiu a0, sp, 0xF0
    addiu a3, a3, -0x118
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
L003A5340:
    addiu a0, sp, 0x160
L003A5344:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
    sltiu v0, s3, 0x6
    bnez v0, L003A4FE4
    nop
    lw a0, 0x87C(s2)
L003A5360:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x5A0
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A58B8
    lw v1, 0xBD8(s2)
    lw v0, -0x4EF0(gp)
    lui s4, 0x7F
    bnez v0, L003A53C8
    addiu s4, s4, 0x550
    lb v0, -0x5324(gp)
    bnel v0, zero, L003A53C4
    addiu v0, gp, -0x5320
    jal func_00222930
    addiu a0, gp, -0x5320
    lui a1, 0x22
    lui a2, 0x89
    addiu a0, gp, -0x5320
    addiu a1, a1, 0x2940
    jal func_00539F80
    addiu a2, a2, 0xF60
    addiu v0, zero, 0x1
    sb v0, -0x5324(gp)
    addiu v0, gp, -0x5320
L003A53C4:
    sw v0, -0x4EF0(gp)
L003A53C8:
    jal func_00222AB0
    lw a0, -0x4EF0(gp)
    beql v0, zero, L003A53E4
    addiu s3, s1, -0x1
    lui s4, 0x7F
    addiu s4, s4, 0x520
    addiu s3, s1, -0x1
L003A53E4:
    sltiu v0, s3, 0x6
    bnez v0, L003A53F4
    sw s1, 0xBDC(s2)
    addiu s3, zero, 0x5
L003A53F4:
    beqz s1, L003A57B0
    nop
    lw v0, 0xBE0(s2)
    beql s1, v0, L003A56C4
    lw a0, 0x87C(s2)
    sltu at, v0, s1
    beqz at, L003A5564
    nop
    bnel v0, zero, L003A5490
    lw a0, 0x87C(s2)
    sll v0, s3, 3
    lui a1, 0x7F
    addu v0, s4, v0
    lw a0, 0x87C(s2)
    lwc1 $f12, 0x0(v0)
    lwc1 $f13, 0x4(v0)
    jal func_00219030
    addiu a1, a1, 0x620
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x620
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE8
    addiu a2, a2, 0x620
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lw v0, 0xBDC(s2)
    b L003A5738
    sw v0, 0xBE0(s2)
L003A5490:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, -0x130
    beql v0, zero, L003A5528
    lw a1, 0x87C(s2)
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x620
    beql v0, zero, L003A573C
    lw a0, 0x87C(s2)
    sll v0, s3, 3
    lui a1, 0x7F
    addu v0, s4, v0
    lw a0, 0x87C(s2)
    lwc1 $f12, 0x0(v0)
    lwc1 $f13, 0x4(v0)
    jal func_00219030
    addiu a1, a1, 0x620
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE0
    addiu a2, a2, 0x620
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    lw v0, 0xBDC(s2)
    b L003A5738
    sw v0, 0xBE0(s2)
L003A5528:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD8
    addiu a2, a2, 0x620
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    b L003A5738
    nop
L003A5564:
    beql s0, zero, L003A55AC
    lw a0, 0x87C(s2)
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD0
    addiu a2, a2, 0x620
    addiu a3, a3, 0x630
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
    b L003A5738
    nop
L003A55AC:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A562C
    lw a0, 0x87C(s2)
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, 0x630
    bnez v0, L003A5628
    nop
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC8
    addiu a2, a2, 0x620
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    b L003A5738
    nop
L003A5628:
    lw a0, 0x87C(s2)
L003A562C:
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x620
    bnel v0, zero, L003A5664
    sll v0, s3, 3
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, -0x118
    beqz v0, L003A5738
    nop
    sll v0, s3, 3
L003A5664:
    lui a1, 0x7F
    addu v0, s4, v0
    lw a0, 0x87C(s2)
    lwc1 $f12, 0x0(v0)
    lwc1 $f13, 0x4(v0)
    jal func_00219030
    addiu a1, a1, 0x620
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC0
    addiu a2, a2, 0x620
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    lw v0, 0xBDC(s2)
    b L003A5738
    sw v0, 0xBE0(s2)
L003A56C4:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A5704
    lw a1, 0x87C(s2)
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, 0x630
    beqz v0, L003A5738
    nop
    lw a1, 0x87C(s2)
L003A5704:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xB8
    addiu a2, a2, 0x620
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
L003A5738:
    lw a0, 0x87C(s2)
L003A573C:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, -0x128
    beqz v0, L003A58B4
    nop
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x620
    beqz v0, L003A58B4
    nop
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xB0
    addiu a2, a2, 0x620
    addiu a3, a3, -0x118
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    b L003A58B4
    nop
L003A57B0:
    beql s0, zero, L003A57F8
    lw a0, 0x87C(s2)
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xA8
    addiu a2, a2, 0x620
    addiu a3, a3, 0x630
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    b L003A58B4
    nop
L003A57F8:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A5878
    lw a0, 0x87C(s2)
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, 0x630
    bnez v0, L003A5874
    nop
    lw a1, 0x87C(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xA0
    addiu a2, a2, 0x620
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    b L003A58B4
    nop
L003A5874:
    lw a0, 0x87C(s2)
L003A5878:
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x620
    bnel v0, zero, L003A58B0
    lw v1, 0xBDC(s2)
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x620
    jal func_00217440
    addiu a2, a2, -0x118
    beqz v0, L003A58B4
    nop
    lw v1, 0xBDC(s2)
L003A58B0:
    sw v1, 0xBE0(s2)
L003A58B4:
    lw v1, 0xBD8(s2)
L003A58B8:
    sltu at, v1, s1
    beqz at, L003A58CC
    nop
    jal func_00445700
    daddu a0, s2, zero
L003A58CC:
    lui v1, 0x85
    sw s1, 0xBD8(s2)
    addiu v1, v1, -0x59D0
    sw v1, 0x6C(sp)
    sw v1, 0x8C(sp)
L003A58E0:
    ld ra, 0x50(sp)
L003A58E4:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

