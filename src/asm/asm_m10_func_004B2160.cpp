/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_00217920(void);
extern "C" void func_00217A50(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_004224B0(void);
extern "C" void func_004B3C40(void);
extern "C" void func_004B3D90(void);
extern "C" void func_004B3EE0(void);
extern "C" void MediaViewer_NextItemPage(void);
extern "C" void MediaViewer_PrevItemPage(void);
extern "C" void func_004B7930(void);
extern "C" void func_004B7FD0(void);
extern "C" void func_004B8000(void);
extern "C" void func_004BA140(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004B2160(void) {
    addiu sp, sp, -0xD0
    lui v1, 0x76
    sd ra, 0x50(sp)
    lui a1, 0x76
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lwc1 $f2, 0x6F80(v1)
    lwc1 $f1, 0x6F84(a1)
    lui v1, 0x76
    lwc1 $f0, 0x6F88(v1)
    swc1 $f2, 0xC0(sp)
    swc1 $f1, 0xC4(sp)
    swc1 $f0, 0xC8(sp)
    lbu v1, 0x60E(a0)
    bnez v1, L004B2238
    daddu s1, a0, zero
    lh a0, 0x678(s1)
    lui v1, 0x80
    addiu v1, v1, 0x2D18
    lh a1, 0x664(s1)
    sll a0, a0, 1
    addu v1, v1, a0
    lh v1, 0x0(v1)
    beql a1, v1, L004B2CC0
    ld ra, 0x50(sp)
    lui a1, 0x80
    addiu a0, s1, 0x1CC
    jal func_002173B0
    addiu a1, a1, 0x2FD8
    beqz v0, L004B2CBC
    nop
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217920
    addiu a1, a1, 0x2EA0
    lui a2, 0x80
    lui a3, 0x80
    addiu a1, s1, 0x240
    addiu a0, sp, 0xB8
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    b L004B2CBC
    nop
L004B2238:
    lh a0, 0x66E(s1)
    addiu v1, zero, -0x1
    bne a0, v1, L004B2CBC
    nop
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004B22A0
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004B2290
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
L004B2290:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004B22A0:
    jal func_000E19A0
    nop
    lw v1, 0x8(v0)
    daddu s2, v0, zero
    lui v0, 0x1
    and v0, v1, v0
    beql v0, zero, L004B23EC
    lw v0, 0x8(s2)
    jal func_004B8000
    daddu a0, s1, zero
    bnez v0, L004B23E8
    nop
    lh v1, 0x66E(s1)
    addiu v0, zero, -0x1
    bne v1, v0, L004B23E8
    nop
    lbu v0, 0x618(s1)
    bnel v0, zero, L004B231C
    daddu v0, zero, zero
    lbu v0, 0x619(s1)
    bnez v0, L004B2318
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B2318
    nop
    b L004B231C
    daddiu v0, zero, 0x1
L004B2318:
    daddu v0, zero, zero
L004B231C:
    beqz v0, L004B23E8
    nop
    lh v0, 0x67C(s1)
    bnez v0, L004B23E8
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnel v0, zero, L004B2520
    daddu a0, s1, zero
    jal func_004B7930
    daddu a0, s1, zero
    beqz v0, L004B251C
    nop
    jal func_004BA140
    daddu a0, s1, zero
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xB0
    addiu a1, s1, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2FE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    jal MediaViewer_NextItemPage
    daddu a0, s1, zero
    lbu v0, 0x614(s1)
    beql v0, zero, L004B23DC
    addiu v0, zero, -0x1
    addiu v1, zero, -0x1
    addiu v0, zero, -0x2
    sh v1, 0x670(s1)
    sh v0, 0x672(s1)
    sb zero, 0x614(s1)
    sh v1, 0x666(s1)
    sh zero, 0x668(s1)
    b L004B251C
    sb zero, 0x612(s1)
    addiu v0, zero, -0x1
L004B23DC:
    sh v0, 0x672(s1)
    b L004B251C
    sh v0, 0x670(s1)
L004B23E8:
    lw v0, 0x8(s2)
L004B23EC:
    andi v0, v0, 0x8000
    beqz v0, L004B251C
    nop
    jal func_004B7FD0
    daddu a0, s1, zero
    bnez v0, L004B251C
    nop
    lh v1, 0x66E(s1)
    addiu v0, zero, -0x1
    bne v1, v0, L004B251C
    nop
    lbu v0, 0x618(s1)
    bnel v0, zero, L004B2454
    daddu v0, zero, zero
    lbu v0, 0x619(s1)
    bnez v0, L004B2450
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B2450
    nop
    b L004B2454
    daddiu v0, zero, 0x1
L004B2450:
    daddu v0, zero, zero
L004B2454:
    beqz v0, L004B251C
    nop
    lh v0, 0x67C(s1)
    bnez v0, L004B251C
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnez v0, L004B251C
    nop
    jal func_004B7930
    daddu a0, s1, zero
    beqz v0, L004B251C
    nop
    jal func_004BA140
    daddu a0, s1, zero
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xA8
    addiu a1, s1, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2FE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    jal MediaViewer_PrevItemPage
    daddu a0, s1, zero
    lbu v0, 0x614(s1)
    beql v0, zero, L004B2514
    addiu v0, zero, -0x1
    addiu v1, zero, -0x1
    addiu v0, zero, -0x2
    sh v1, 0x670(s1)
    sh v0, 0x672(s1)
    sb zero, 0x614(s1)
    sh v1, 0x666(s1)
    sh zero, 0x668(s1)
    b L004B251C
    sb zero, 0x612(s1)
    addiu v0, zero, -0x1
L004B2514:
    sh v0, 0x672(s1)
    sh v0, 0x670(s1)
L004B251C:
    daddu a0, s1, zero
L004B2520:
    jal func_004B3EE0
    nop
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EB8
    beql v0, zero, L004B2564
    daddu a0, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnez v0, L004B256C
    nop
    daddu a0, s1, zero
L004B2564:
    jal func_004B3C40
    nop
L004B256C:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EA0
    beql v0, zero, L004B25A8
    daddu a0, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnel v0, zero, L004B25B4
    lh v0, 0x670(s1)
    daddu a0, s1, zero
L004B25A8:
    jal func_004B3D90
    nop
    lh v0, 0x670(s1)
L004B25B4:
    sh v0, 0x672(s1)
    lw v0, 0x624(s1)
    bnel v0, zero, L004B27FC
    lw v0, -0x52B0(gp)
    daddu v0, zero, zero
    addiu a0, s1, 0x12C
    dsll32 a3, v0, 24
    addiu a1, s1, 0x240
    dsra32 a3, a3, 24
    jal func_004224B0
    addiu a2, sp, 0xC0
    daddu s0, v0, zero
    bgezl s0, L004B2604
    sh s0, 0x670(s1)
    lbu v1, 0x614(s1)
    beql v1, zero, L004B2694
    lbu v1, 0x621(s1)
    b L004B2690
    lh s0, 0x670(s1)
    sh s0, 0x670(s1)
L004B2604:
    lh v1, 0x672(s1)
    beq s0, v1, L004B2690
    nop
    bnez s0, L004B2658
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xA0
    addiu a1, s1, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    b L004B2690
    nop
L004B2658:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x98
    addiu a1, s1, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
L004B2690:
    lbu v1, 0x621(s1)
L004B2694:
    bnez v1, L004B26A4
    nop
    b L004B29E8
    sh s0, 0x670(s1)
L004B26A4:
    bgez s0, L004B29E8
    nop
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004B2704
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004B26F4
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
L004B26F4:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004B2704:
    jal func_000E19A0
    nop
    lw a0, 0x8(v0)
    lui v1, 0x1
    and v1, a0, v1
    beql v1, zero, L004B2778
    andi v1, a0, 0x8000
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B275C
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B2758
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B2758
    nop
    b L004B275C
    daddiu v1, zero, 0x1
L004B2758:
    daddu v1, zero, zero
L004B275C:
    beqz v1, L004B2774
    nop
    addiu v1, zero, 0x1
    sh v1, 0x672(s1)
    b L004B27EC
    sh v1, 0x670(s1)
L004B2774:
    andi v1, a0, 0x8000
L004B2778:
    beql v1, zero, L004B27D4
    lbu v1, 0x614(s1)
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B27BC
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B27B8
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B27B8
    nop
    b L004B27BC
    daddiu v1, zero, 0x1
L004B27B8:
    daddu v1, zero, zero
L004B27BC:
    beqz v1, L004B27D0
    nop
    sh zero, 0x672(s1)
    b L004B27EC
    sh zero, 0x670(s1)
L004B27D0:
    lbu v1, 0x614(s1)
L004B27D4:
    bnel v1, zero, L004B29E8
    lh s0, 0x670(s1)
    addiu a0, zero, -0x2
    addiu v1, zero, -0x3
    sh a0, 0x670(s1)
    sh v1, 0x672(s1)
L004B27EC:
    lh s0, 0x670(s1)
    b L004B29E8
    nop
    lw v0, -0x52B0(gp)
L004B27FC:
    bnel v0, zero, L004B2850
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004B2840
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
L004B2840:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004B2850:
    jal func_000E19A0
    nop
    lw a0, 0x8(v0)
    lui v1, 0x1
    and v1, a0, v1
    beql v1, zero, L004B28C4
    andi v1, a0, 0x8000
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B28A8
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B28A4
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B28A4
    nop
    b L004B28A8
    daddiu v1, zero, 0x1
L004B28A4:
    daddu v1, zero, zero
L004B28A8:
    beqz v1, L004B28C0
    nop
    addiu v1, zero, 0x1
    sh v1, 0x672(s1)
    b L004B2938
    sh v1, 0x670(s1)
L004B28C0:
    andi v1, a0, 0x8000
L004B28C4:
    beql v1, zero, L004B2920
    lbu v1, 0x614(s1)
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B2908
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B2904
    nop
    lwc1 $f1, 0x654(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B2904
    nop
    b L004B2908
    daddiu v1, zero, 0x1
L004B2904:
    daddu v1, zero, zero
L004B2908:
    beqz v1, L004B291C
    nop
    sh zero, 0x672(s1)
    b L004B2938
    sh zero, 0x670(s1)
L004B291C:
    lbu v1, 0x614(s1)
L004B2920:
    bnel v1, zero, L004B293C
    lh s0, 0x670(s1)
    addiu a0, zero, -0x2
    addiu v1, zero, -0x3
    sh a0, 0x670(s1)
    sh v1, 0x672(s1)
L004B2938:
    lh s0, 0x670(s1)
L004B293C:
    bgezl s0, L004B295C
    sh s0, 0x670(s1)
    lbu v1, 0x614(s1)
    beqz v1, L004B29E8
    nop
    b L004B29E8
    nop
    sh s0, 0x670(s1)
L004B295C:
    lh v1, 0x672(s1)
    beq s0, v1, L004B29E8
    nop
    bnez s0, L004B29B0
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x90
    addiu a1, s1, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    b L004B29E8
    nop
L004B29B0:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x88
    addiu a1, s1, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
L004B29E8:
    bgezl s0, L004B2A10
    lh v0, 0x672(s1)
    lh v1, 0x672(s1)
    beq s0, v1, L004B2CBC
    nop
    jal func_004B3EE0
    daddu a0, s1, zero
    b L004B2CBC
    nop
    lh v0, 0x672(s1)
L004B2A10:
    beql s0, v0, L004B2A60
    sll v0, s0, 2
    sll v0, s0, 2
    lui a3, 0x80
    addu v0, v0, sp
    addiu a1, s1, 0x240
    lw a2, 0xC0(v0)
    addiu a0, sp, 0x80
    addiu a3, a3, 0x2EB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    b L004B2CBC
    nop
    sll v0, s0, 2
L004B2A60:
    lui a2, 0x80
    addu v0, v0, sp
    addiu a0, s1, 0x240
    addiu s4, v0, 0xC0
    lw a1, 0x0(s4)
    jal func_00217530
    addiu a2, a2, 0x2EB0
    bnel v0, zero, L004B2AA4
    lw a2, 0x0(s4)
    lw a1, 0x0(s4)
    lui a2, 0x80
    addiu a0, s1, 0x240
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beql v0, zero, L004B2AD8
    lw v1, 0x8(s2)
    lw a2, 0x0(s4)
L004B2AA4:
    lui a3, 0x80
    addiu a0, sp, 0x78
    addiu a1, s1, 0x240
    addiu a3, a3, 0x2FF0
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lw v1, 0x8(s2)
L004B2AD8:
    andi v1, v1, 0x1
    beqz v1, L004B2CBC
    nop
    jal func_004B7930
    daddu a0, s1, zero
    beqz v0, L004B2CBC
    nop
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B2B18
    daddu v1, zero, zero
    lbu v1, 0x619(s1)
    bnez v1, L004B2B14
    nop
    b L004B2B18
    daddiu v1, zero, 0x1
L004B2B14:
    daddu v1, zero, zero
L004B2B18:
    beqz v1, L004B2CBC
    nop
    jal func_004B7FD0
    daddu a0, s1, zero
    andi s3, v0, 0xFF
    jal func_004B8000
    daddu a0, s1, zero
    bnez s0, L004B2C00
    andi s2, v0, 0xFF
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnez v0, L004B2CBC
    nop
    bnez s3, L004B2B84
    nop
    jal MediaViewer_PrevItemPage
    daddu a0, s1, zero
    jal func_004BA140
    daddu a0, s1, zero
    addiu v0, zero, -0x1
    sh v0, 0x666(s1)
    sh zero, 0x668(s1)
    sb zero, 0x612(s1)
L004B2B84:
    bnez s3, L004B2B94
    nop
    beql s2, zero, L004B2BC8
    lw a2, 0x0(s4)
L004B2B94:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EB8
    bnez v0, L004B2BC4
    nop
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EA0
    beqz v0, L004B2CBC
    nop
L004B2BC4:
    lw a2, 0x0(s4)
L004B2BC8:
    lui a3, 0x80
    addiu a1, s1, 0x240
    addiu a0, sp, 0x70
    addiu a3, a3, 0x2FE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    b L004B2CBC
    nop
L004B2C00:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnez v0, L004B2CBC
    nop
    bnez s2, L004B2C48
    nop
    jal func_004BA140
    daddu a0, s1, zero
    jal MediaViewer_NextItemPage
    daddu a0, s1, zero
    addiu v0, zero, -0x1
    sh v0, 0x666(s1)
    sh zero, 0x668(s1)
    sb zero, 0x612(s1)
L004B2C48:
    bnez s3, L004B2C58
    nop
    beql s2, zero, L004B2C8C
    lw a2, 0x0(s4)
L004B2C58:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EB8
    bnez v0, L004B2C88
    nop
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EA0
    beqz v0, L004B2CBC
    nop
L004B2C88:
    lw a2, 0x0(s4)
L004B2C8C:
    lui a3, 0x80
    addiu a1, s1, 0x240
    addiu a0, sp, 0x68
    addiu a3, a3, 0x2FE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
L004B2CBC:
    ld ra, 0x50(sp)
L004B2CC0:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

