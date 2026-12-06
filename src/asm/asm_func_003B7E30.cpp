/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_0010D330(void);
extern "C" void func_0010D340(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00217990(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00312420(void);
extern "C" void func_00364F90(void);
extern "C" void func_00367720(void);
extern "C" void func_00368A80(void);
extern "C" void func_003ADD20(void);
#pragma schedule off
extern "C" asm void func_003B7E30(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s3, a0, zero
    sq s2, 0x20(sp)
    lui a0, 0x88
    sq s1, 0x10(sp)
    addiu a0, a0, -0x850
    jal func_0010D330
    sq s0, 0x0(sp)
    beql v0, zero, L003B7EA0
    lw a0, -0x5028(gp)
    lw a1, 0x874(s3)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x78
    addiu a2, a2, 0x18B0
    addiu a3, a3, 0x18C0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    b L003B7F2C
    lw a0, 0x874(s3)
L003B7EA0:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003B7EF4
    lw a1, 0x874(s3)
    lw a1, 0x874(s3)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x70
    addiu a2, a2, 0x18B0
    addiu a3, a3, 0x18C0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    b L003B7F28
    nop
L003B7EF4:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x68
    addiu a2, a2, 0x18B0
    addiu a3, a3, 0x18C0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
L003B7F28:
    lw a0, 0x874(s3)
L003B7F2C:
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x18B0
    lw a1, 0x874(s3)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x60
    addiu a2, a2, 0x1870
    addiu a3, a3, 0x18D0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lw a0, 0x874(s3)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x1870
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    bnel v0, zero, L003B7FB0
    daddu s2, zero, zero
    lw a0, 0x874(s3)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x1870
    jal func_00217990
    addiu a2, a2, 0x18D8
    daddu s2, zero, zero
L003B7FB0:
    lui a1, 0x7F
    addiu a0, sp, 0x90
    jal func_000DCC90
    addiu a1, a1, 0x18F0
    addiu v0, s2, 0x31
    addiu a0, sp, 0x90
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B7FE8
    addiu a2, sp, 0x91
    lw a2, 0x98(sp)
L003B7FE8:
    lw a1, 0x874(s3)
    lui a3, 0x7F
    addiu a0, sp, 0x58
    addiu a3, a3, 0x18D0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    addiu v0, zero, 0x2
    beq s2, v0, L003B8048
    nop
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B8038
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L003B8038:
    jal func_00217920
    lw a0, 0x874(s3)
    b L003B8158
    addiu a0, sp, 0x90
L003B8048:
    jal func_00364F90
    nop
    addiu a3, zero, 0xFF
    daddu a0, v0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_00367720
    daddu t0, a3, zero
    bnel v0, zero, L003B8094
    lw v0, 0x90(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B8084
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L003B8084:
    jal func_002178B0
    lw a0, 0x874(s3)
    b L003B8154
    nop
L003B8094:
    andi v0, v0, 0x1
    beql v0, zero, L003B80A4
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L003B80A4:
    jal func_00217920
    lw a0, 0x874(s3)
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00368A80
    addiu a1, zero, 0x3
    daddu s0, v0, zero
    daddu s1, zero, zero
    lui v0, 0x76
    lwc1 $f2, 0x19C0(v0)
    lui v0, 0x76
    lwc1 $f1, 0x19C4(v0)
    swc1 $f2, 0x80(sp)
    lui v0, 0x76
    lwc1 $f0, 0x19C8(v0)
    swc1 $f1, 0x84(sp)
    b L003B8140
    swc1 $f0, 0x88(sp)
L003B80F0:
    beql s0, v0, L003B8120
    lw v0, 0x90(sp)
    lw v0, 0x90(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B810C
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L003B810C:
    lw a0, 0x874(s3)
    jal func_00218A70
    addiu a3, zero, 0x1
    b L003B8140
    addiu s1, s1, 0x1
L003B8120:
    andi v0, v0, 0x1
    beql v0, zero, L003B8130
    addiu a1, sp, 0x91
    lw a1, 0x98(sp)
L003B8130:
    lw a0, 0x874(s3)
    jal func_00218A70
    daddu a3, zero, zero
    addiu s1, s1, 0x1
L003B8140:
    sll v0, s1, 2
    addu v0, v0, sp
    lw a2, 0x80(v0)
    bnel a2, zero, L003B80F0
    addiu v0, zero, 0x2
L003B8154:
    addiu a0, sp, 0x90
L003B8158:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
    sltiu v0, s2, 0x3
    bnez v0, L003B7FB0
    nop
    jal func_003ADD20
    daddu a0, s3, zero
    beql v0, zero, L003B81A4
    ld ra, 0x40(sp)
    lw a0, 0x874(s3)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x1900
    lw a0, 0x874(s3)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x1920
    ld ra, 0x40(sp)
L003B81A4:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

