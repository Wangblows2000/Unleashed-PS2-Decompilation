/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void func_00121210(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0013EB80(void);
extern "C" void func_00145AF0(void);
extern "C" void func_00148C40(void);
extern "C" void func_0014A9A0(void);
extern "C" void SQTable_Construct(void);
extern "C" void func_0014B7D0(void);
#pragma schedule off
extern "C" asm void SQSharedState_Init(void) {
    addiu sp, sp, -0x270
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw zero, 0xA4(a0)
    daddu s0, a0, zero
    sw zero, 0xA8(a0)
    sw zero, 0x3C(a0)
    jal func_0013EAD0
    addiu a0, zero, 0xC
    beqz v0, L00145E48
    sw v0, 0x14(s0)
    jal func_0014A9A0
    daddu a0, v0, zero
L00145E48:
    jal func_0013EAD0
    addiu a0, zero, 0xC
    beqz v0, L00145E64
    sw v0, 0x0(s0)
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    sw zero, 0x8(v0)
L00145E64:
    jal func_0013EAD0
    addiu a0, zero, 0xC
    beqz v0, L00145E80
    sw v0, 0xC(s0)
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    sw zero, 0x8(v0)
L00145E80:
    jal func_0013EAD0
    addiu a0, zero, 0xC
    beqz v0, L00145E9C
    sw v0, 0x10(s0)
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    sw zero, 0x8(v0)
L00145E9C:
    jal func_0013EAD0
    addiu a0, zero, 0x2C
    daddu s1, v0, zero
    beql s1, zero, L00145EC4
    lui v0, 0xA00
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal SQTable_Construct
    addiu a2, zero, 0x11
    lui v0, 0xA00
L00145EC4:
    sw zero, 0x18(s1)
    ori v1, v0, 0x20
    sw s1, 0x234(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00145EEC
    sw v1, 0x230(sp)
    lw v0, 0x4(s1)
    addiu v0, v0, 0x1
    sw v0, 0x4(s1)
L00145EEC:
    lwc1 $f1, 0x8(s0)
    lw a0, 0x4(s0)
    lwc1 $f0, 0x234(sp)
    lw v1, 0x230(sp)
    lui v0, 0x800
    swc1 $f1, 0x26C(sp)
    swc1 $f0, 0x8(s0)
    and v0, v1, v0
    beqz v0, L00145F24
    sw v1, 0x4(s0)
    lw v1, 0x8(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00145F24:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00145F5C
    lw v1, 0x230(sp)
    lw a0, 0x26C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00145F58
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00145F58:
    lw v1, 0x230(sp)
L00145F5C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00145F90
    nop
    lw a0, 0x234(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00145F90
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00145F90:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x41B0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x22C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00145FC8
    sw a0, 0x228(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00145FC8:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00145FF0
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00145FF0:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146024
    lw v1, 0x228(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x228
    lw v1, 0x228(sp)
L00146024:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014605C
    nop
    lw v1, 0x22C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014605C
    sw v0, 0x4(v1)
    lw a0, 0x22C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014605C:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x41A8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x224(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146094
    sw a0, 0x220(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146094:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L001460BC
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L001460BC:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001460F0
    lw v1, 0x220(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x220
    lw v1, 0x220(sp)
L001460F0:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146128
    nop
    lw v1, 0x224(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146128
    sw v0, 0x4(v1)
    lw a0, 0x224(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146128:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x41A0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x21C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146160
    sw a0, 0x218(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146160:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146188
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146188:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001461BC
    lw v1, 0x218(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x218
    lw v1, 0x218(sp)
L001461BC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001461F4
    nop
    lw v1, 0x21C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001461F4
    sw v0, 0x4(v1)
    lw a0, 0x21C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001461F4:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4198
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x214(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0014622C
    sw a0, 0x210(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0014622C:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146254
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146254:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146288
    lw v1, 0x210(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x210
    lw v1, 0x210(sp)
L00146288:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001462C0
    nop
    lw v1, 0x214(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001462C0
    sw v0, 0x4(v1)
    lw a0, 0x214(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001462C0:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4190
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x20C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001462F8
    sw a0, 0x208(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001462F8:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146320
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146320:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146354
    lw v1, 0x208(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x208
    lw v1, 0x208(sp)
L00146354:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014638C
    nop
    lw v1, 0x20C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014638C
    sw v0, 0x4(v1)
    lw a0, 0x20C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014638C:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4188
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x204(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001463C4
    sw a0, 0x200(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001463C4:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L001463EC
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L001463EC:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146420
    lw v1, 0x200(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x200
    lw v1, 0x200(sp)
L00146420:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146458
    nop
    lw v1, 0x204(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146458
    sw v0, 0x4(v1)
    lw a0, 0x204(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146458:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4178
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1FC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146490
    sw a0, 0x1F8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146490:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L001464B8
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L001464B8:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001464EC
    lw v1, 0x1F8(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1F8
    lw v1, 0x1F8(sp)
L001464EC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146524
    nop
    lw v1, 0x1FC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146524
    sw v0, 0x4(v1)
    lw a0, 0x1FC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146524:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4170
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1F4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0014655C
    sw a0, 0x1F0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0014655C:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146584
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146584:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001465B8
    lw v1, 0x1F0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1F0
    lw v1, 0x1F0(sp)
L001465B8:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001465F0
    nop
    lw v1, 0x1F4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001465F0
    sw v0, 0x4(v1)
    lw a0, 0x1F4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001465F0:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4168
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1EC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146628
    sw a0, 0x1E8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146628:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146650
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146650:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146684
    lw v1, 0x1E8(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1E8
    lw v1, 0x1E8(sp)
L00146684:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001466BC
    nop
    lw v1, 0x1EC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001466BC
    sw v0, 0x4(v1)
    lw a0, 0x1EC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001466BC:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4158
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1E4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001466F4
    sw a0, 0x1E0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001466F4:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L0014671C
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L0014671C:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146750
    lw v1, 0x1E0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1E0
    lw v1, 0x1E0(sp)
L00146750:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146788
    nop
    lw v1, 0x1E4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146788
    sw v0, 0x4(v1)
    lw a0, 0x1E4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146788:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4148
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1DC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001467C0
    sw a0, 0x1D8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001467C0:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L001467E8
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L001467E8:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L0014681C
    lw v1, 0x1D8(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1D8
    lw v1, 0x1D8(sp)
L0014681C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146854
    nop
    lw v1, 0x1DC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146854
    sw v0, 0x4(v1)
    lw a0, 0x1DC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146854:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4138
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1D4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0014688C
    sw a0, 0x1D0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0014688C:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L001468B4
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L001468B4:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001468E8
    lw v1, 0x1D0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1D0
    lw v1, 0x1D0(sp)
L001468E8:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146920
    nop
    lw v1, 0x1D4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146920
    sw v0, 0x4(v1)
    lw a0, 0x1D4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146920:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4130
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1CC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146958
    sw a0, 0x1C8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146958:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146980
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146980:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001469B4
    lw v1, 0x1C8(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1C8
    lw v1, 0x1C8(sp)
L001469B4:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001469EC
    nop
    lw v1, 0x1CC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001469EC
    sw v0, 0x4(v1)
    lw a0, 0x1CC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001469EC:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4128
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1C4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146A24
    sw a0, 0x1C0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146A24:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146A4C
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146A4C:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146A80
    lw v1, 0x1C0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1C0
    lw v1, 0x1C0(sp)
L00146A80:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146AB8
    nop
    lw v1, 0x1C4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146AB8
    sw v0, 0x4(v1)
    lw a0, 0x1C4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146AB8:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4118
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1BC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146AF0
    sw a0, 0x1B8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146AF0:
    lw s1, 0xC(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146B18
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146B18:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146B4C
    lw v1, 0x1B8(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1B8
    lw v1, 0x1B8(sp)
L00146B4C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146B84
    nop
    lw v1, 0x1BC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146B84
    sw v0, 0x4(v1)
    lw a0, 0x1BC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146B84:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4110
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1B4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146BBC
    sw a0, 0x1B0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146BBC:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146BE4
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146BE4:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146C18
    lw v1, 0x1B0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1B0
    lw v1, 0x1B0(sp)
L00146C18:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00146C54
    lw a0, 0x0(s0)
    lw v1, 0x1B4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146C50
    sw v0, 0x4(v1)
    lw a0, 0x1B4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146C50:
    lw a0, 0x0(s0)
L00146C54:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x1A8
    lw v1, 0x4(a0)
    sw v0, 0x1A8(sp)
    addiu v0, v1, -0x1
    sw v0, 0x1AC(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x1A8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146CC0
    nop
    lw v1, 0x1AC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146CC0
    sw v0, 0x4(v1)
    lw a0, 0x1AC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146CC0:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4108
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1A4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146CF8
    sw a0, 0x1A0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146CF8:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146D20
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146D20:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146D54
    lw v1, 0x1A0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x1A0
    lw v1, 0x1A0(sp)
L00146D54:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00146D90
    lw a0, 0x0(s0)
    lw v1, 0x1A4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146D8C
    sw v0, 0x4(v1)
    lw a0, 0x1A4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146D8C:
    lw a0, 0x0(s0)
L00146D90:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x198
    lw v1, 0x4(a0)
    sw v0, 0x198(sp)
    addiu v0, v1, -0x1
    sw v0, 0x19C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x198(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146DFC
    nop
    lw v1, 0x19C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146DFC
    sw v0, 0x4(v1)
    lw a0, 0x19C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146DFC:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4100
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x194(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146E34
    sw a0, 0x190(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146E34:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146E5C
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146E5C:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146E90
    lw v1, 0x190(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x190
    lw v1, 0x190(sp)
L00146E90:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00146ECC
    lw a0, 0x0(s0)
    lw v1, 0x194(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146EC8
    sw v0, 0x4(v1)
    lw a0, 0x194(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146EC8:
    lw a0, 0x0(s0)
L00146ECC:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x188
    lw v1, 0x4(a0)
    sw v0, 0x188(sp)
    addiu v0, v1, -0x1
    sw v0, 0x18C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x188(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00146F38
    nop
    lw v1, 0x18C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00146F38
    sw v0, 0x4(v1)
    lw a0, 0x18C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00146F38:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40F8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x184(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00146F70
    sw a0, 0x180(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00146F70:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00146F98
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00146F98:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00146FCC
    lw v1, 0x180(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x180
    lw v1, 0x180(sp)
L00146FCC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147008
    lw a0, 0x0(s0)
    lw v1, 0x184(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147004
    sw v0, 0x4(v1)
    lw a0, 0x184(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147004:
    lw a0, 0x0(s0)
L00147008:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x178
    lw v1, 0x4(a0)
    sw v0, 0x178(sp)
    addiu v0, v1, -0x1
    sw v0, 0x17C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x178(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147074
    nop
    lw v1, 0x17C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147074
    sw v0, 0x4(v1)
    lw a0, 0x17C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147074:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40F0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x174(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001470AC
    sw a0, 0x170(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001470AC:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L001470D4
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L001470D4:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147108
    lw v1, 0x170(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x170
    lw v1, 0x170(sp)
L00147108:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147144
    lw a0, 0x0(s0)
    lw v1, 0x174(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147140
    sw v0, 0x4(v1)
    lw a0, 0x174(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147140:
    lw a0, 0x0(s0)
L00147144:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x168
    lw v1, 0x4(a0)
    sw v0, 0x168(sp)
    addiu v0, v1, -0x1
    sw v0, 0x16C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x168(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001471B0
    nop
    lw v1, 0x16C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001471B0
    sw v0, 0x4(v1)
    lw a0, 0x16C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001471B0:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40E8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x164(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001471E8
    sw a0, 0x160(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001471E8:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147210
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147210:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147244
    lw v1, 0x160(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x160
    lw v1, 0x160(sp)
L00147244:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147280
    lw a0, 0x0(s0)
    lw v1, 0x164(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014727C
    sw v0, 0x4(v1)
    lw a0, 0x164(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014727C:
    lw a0, 0x0(s0)
L00147280:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x158
    lw v1, 0x4(a0)
    sw v0, 0x158(sp)
    addiu v0, v1, -0x1
    sw v0, 0x15C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x158(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001472EC
    nop
    lw v1, 0x15C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001472EC
    sw v0, 0x4(v1)
    lw a0, 0x15C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001472EC:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40E0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x154(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147324
    sw a0, 0x150(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147324:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L0014734C
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L0014734C:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147380
    lw v1, 0x150(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x150
    lw v1, 0x150(sp)
L00147380:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001473BC
    lw a0, 0x0(s0)
    lw v1, 0x154(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001473B8
    sw v0, 0x4(v1)
    lw a0, 0x154(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001473B8:
    lw a0, 0x0(s0)
L001473BC:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x148
    lw v1, 0x4(a0)
    sw v0, 0x148(sp)
    addiu v0, v1, -0x1
    sw v0, 0x14C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x148(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147428
    nop
    lw v1, 0x14C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147428
    sw v0, 0x4(v1)
    lw a0, 0x14C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147428:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40D8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x144(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147460
    sw a0, 0x140(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147460:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147488
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147488:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001474BC
    lw v1, 0x140(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x140
    lw v1, 0x140(sp)
L001474BC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001474F8
    lw a0, 0x0(s0)
    lw v1, 0x144(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001474F4
    sw v0, 0x4(v1)
    lw a0, 0x144(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001474F4:
    lw a0, 0x0(s0)
L001474F8:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x138
    lw v1, 0x4(a0)
    sw v0, 0x138(sp)
    addiu v0, v1, -0x1
    sw v0, 0x13C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x138(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147564
    nop
    lw v1, 0x13C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147564
    sw v0, 0x4(v1)
    lw a0, 0x13C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147564:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40D0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x134(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0014759C
    sw a0, 0x130(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0014759C:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L001475C4
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L001475C4:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001475F8
    lw v1, 0x130(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x130
    lw v1, 0x130(sp)
L001475F8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147634
    lw a0, 0x0(s0)
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147630
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147630:
    lw a0, 0x0(s0)
L00147634:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x128
    lw v1, 0x4(a0)
    sw v0, 0x128(sp)
    addiu v0, v1, -0x1
    sw v0, 0x12C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x128(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001476A0
    nop
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001476A0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001476A0:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40C8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x124(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001476D8
    sw a0, 0x120(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001476D8:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147700
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147700:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147734
    lw v1, 0x120(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x120
    lw v1, 0x120(sp)
L00147734:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147770
    lw a0, 0x0(s0)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014776C
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014776C:
    lw a0, 0x0(s0)
L00147770:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x118
    lw v1, 0x4(a0)
    sw v0, 0x118(sp)
    addiu v0, v1, -0x1
    sw v0, 0x11C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001477DC
    nop
    lw v1, 0x11C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001477DC
    sw v0, 0x4(v1)
    lw a0, 0x11C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001477DC:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40C0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x114(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147814
    sw a0, 0x110(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147814:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L0014783C
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L0014783C:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147870
    lw v1, 0x110(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x110
    lw v1, 0x110(sp)
L00147870:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001478AC
    lw a0, 0x0(s0)
    lw v1, 0x114(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001478A8
    sw v0, 0x4(v1)
    lw a0, 0x114(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001478A8:
    lw a0, 0x0(s0)
L001478AC:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x108
    lw v1, 0x4(a0)
    sw v0, 0x108(sp)
    addiu v0, v1, -0x1
    sw v0, 0x10C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x108(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147918
    nop
    lw v1, 0x10C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147918
    sw v0, 0x4(v1)
    lw a0, 0x10C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147918:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40B8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x104(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147950
    sw a0, 0x100(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147950:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147978
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147978:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L001479AC
    lw v1, 0x100(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0x100
    lw v1, 0x100(sp)
L001479AC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001479E8
    lw a0, 0x0(s0)
    lw v1, 0x104(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001479E4
    sw v0, 0x4(v1)
    lw a0, 0x104(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001479E4:
    lw a0, 0x0(s0)
L001479E8:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0xF8
    lw v1, 0x4(a0)
    sw v0, 0xF8(sp)
    addiu v0, v1, -0x1
    sw v0, 0xFC(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0xF8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147A54
    nop
    lw v1, 0xFC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147A54
    sw v0, 0x4(v1)
    lw a0, 0xFC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147A54:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40B0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xF4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147A8C
    sw a0, 0xF0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147A8C:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147AB4
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147AB4:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147AE8
    lw v1, 0xF0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0xF0
    lw v1, 0xF0(sp)
L00147AE8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147B24
    lw a0, 0x0(s0)
    lw v1, 0xF4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147B20
    sw v0, 0x4(v1)
    lw a0, 0xF4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147B20:
    lw a0, 0x0(s0)
L00147B24:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0xE8
    lw v1, 0x4(a0)
    sw v0, 0xE8(sp)
    addiu v0, v1, -0x1
    sw v0, 0xEC(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0xE8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147B90
    nop
    lw v1, 0xEC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147B90
    sw v0, 0x4(v1)
    lw a0, 0xEC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147B90:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x40A8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xE4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147BC8
    sw a0, 0xE0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147BC8:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147BF0
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147BF0:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147C24
    lw v1, 0xE0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0xE0
    lw v1, 0xE0(sp)
L00147C24:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147C60
    lw a0, 0x0(s0)
    lw v1, 0xE4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147C5C
    sw v0, 0x4(v1)
    lw a0, 0xE4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147C5C:
    lw a0, 0x0(s0)
L00147C60:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0xD8
    lw v1, 0x4(a0)
    sw v0, 0xD8(sp)
    addiu v0, v1, -0x1
    sw v0, 0xDC(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0xD8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147CCC
    nop
    lw v1, 0xDC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147CCC
    sw v0, 0x4(v1)
    lw a0, 0xDC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147CCC:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4098
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xD4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147D04
    sw a0, 0xD0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147D04:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147D2C
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147D2C:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147D60
    lw v1, 0xD0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0xD0
    lw v1, 0xD0(sp)
L00147D60:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147D9C
    lw a0, 0x0(s0)
    lw v1, 0xD4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147D98
    sw v0, 0x4(v1)
    lw a0, 0xD4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147D98:
    lw a0, 0x0(s0)
L00147D9C:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0xC8
    lw v1, 0x4(a0)
    sw v0, 0xC8(sp)
    addiu v0, v1, -0x1
    sw v0, 0xCC(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0xC8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147E08
    nop
    lw v1, 0xCC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147E08
    sw v0, 0x4(v1)
    lw a0, 0xCC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147E08:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4088
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xC4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147E40
    sw a0, 0xC0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147E40:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147E68
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147E68:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147E9C
    lw v1, 0xC0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0xC0
    lw v1, 0xC0(sp)
L00147E9C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00147ED8
    lw a0, 0x0(s0)
    lw v1, 0xC4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147ED4
    sw v0, 0x4(v1)
    lw a0, 0xC4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147ED4:
    lw a0, 0x0(s0)
L00147ED8:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0xB8
    lw v1, 0x4(a0)
    sw v0, 0xB8(sp)
    addiu v0, v1, -0x1
    sw v0, 0xBC(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0xB8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00147F44
    nop
    lw v1, 0xBC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00147F44
    sw v0, 0x4(v1)
    lw a0, 0xBC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00147F44:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4078
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xB4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00147F7C
    sw a0, 0xB0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00147F7C:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L00147FA4
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L00147FA4:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00147FD8
    lw v1, 0xB0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0xB0
    lw v1, 0xB0(sp)
L00147FD8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00148014
    lw a0, 0x0(s0)
    lw v1, 0xB4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00148010
    sw v0, 0x4(v1)
    lw a0, 0xB4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148010:
    lw a0, 0x0(s0)
L00148014:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0xA8
    lw v1, 0x4(a0)
    sw v0, 0xA8(sp)
    addiu v0, v1, -0x1
    sw v0, 0xAC(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0xA8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148080
    nop
    lw v1, 0xAC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00148080
    sw v0, 0x4(v1)
    lw a0, 0xAC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148080:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4068
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xA4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001480B8
    sw a0, 0xA0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001480B8:
    lw s1, 0x0(s0)
    lw v1, 0x4(s1)
    lw v0, 0x8(s1)
    sltu at, v1, v0
    bnel at, zero, L001480E0
    lw v1, 0x4(s1)
    sll a1, v1, 1
    jal func_00148C40
    daddu a0, s1, zero
    lw v1, 0x4(s1)
L001480E0:
    addiu a0, zero, 0x8
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 3
    lw v0, 0x0(s1)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00148114
    lw v1, 0xA0(sp)
    daddu a0, v0, zero
    jal func_00121210
    addiu a1, sp, 0xA0
    lw v1, 0xA0(sp)
L00148114:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00148150
    lw a0, 0x0(s0)
    lw v1, 0xA4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014814C
    sw v0, 0x4(v1)
    lw a0, 0xA4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014814C:
    lw a0, 0x0(s0)
L00148150:
    lui v0, 0x500
    ori v0, v0, 0x2
    addiu a2, sp, 0x98
    lw v1, 0x4(a0)
    sw v0, 0x98(sp)
    addiu v0, v1, -0x1
    sw v0, 0x9C(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    lw a0, 0x8(s0)
    jal func_0014B7D0
    addu a1, v0, v1
    lw v1, 0x98(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001481BC
    nop
    lw v1, 0x9C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001481BC
    sw v0, 0x4(v1)
    lw a0, 0x9C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001481BC:
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4058
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x94(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001481F4
    sw a0, 0x90(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001481F4:
    lwc1 $f1, 0x38(s0)
    lw a0, 0x34(s0)
    lwc1 $f0, 0x94(sp)
    lw v1, 0x90(sp)
    lui v0, 0x800
    swc1 $f1, 0x268(sp)
    swc1 $f0, 0x38(s0)
    and v0, v1, v0
    beqz v0, L0014822C
    sw v1, 0x34(s0)
    lw v1, 0x38(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014822C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148264
    lw v1, 0x90(sp)
    lw a0, 0x268(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148260
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148260:
    lw v1, 0x90(sp)
L00148264:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014829C
    addiu a0, zero, 0x2C
    lw a0, 0x94(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148298
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148298:
    addiu a0, zero, 0x2C
L0014829C:
    jal func_0013EAD0
    nop
    daddu s1, v0, zero
    beql s1, zero, L001482C4
    lui v0, 0xA00
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal SQTable_Construct
    daddu a2, zero, zero
    lui v0, 0xA00
L001482C4:
    sw zero, 0x18(s1)
    ori v1, v0, 0x20
    sw s1, 0x8C(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001482EC
    sw v1, 0x88(sp)
    lw v0, 0x4(s1)
    addiu v0, v0, 0x1
    sw v0, 0x4(s1)
L001482EC:
    lwc1 $f1, 0x30(s0)
    lw a0, 0x2C(s0)
    lwc1 $f0, 0x8C(sp)
    lw v1, 0x88(sp)
    lui v0, 0x800
    swc1 $f1, 0x264(sp)
    swc1 $f0, 0x30(s0)
    and v0, v1, v0
    beqz v0, L00148324
    sw v1, 0x2C(s0)
    lw v1, 0x30(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148324:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014835C
    lw v1, 0x88(sp)
    lw a0, 0x264(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148358
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148358:
    lw v1, 0x88(sp)
L0014835C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148390
    nop
    lw a0, 0x8C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148390
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148390:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x5CE0
    lui v1, 0xA00
    sw v0, 0x84(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L001483C8
    sw a0, 0x80(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001483C8:
    lwc1 $f1, 0x4C(s0)
    lw a0, 0x48(s0)
    lwc1 $f0, 0x84(sp)
    lw v1, 0x80(sp)
    lui v0, 0x800
    swc1 $f1, 0x260(sp)
    swc1 $f0, 0x4C(s0)
    and v0, v1, v0
    beqz v0, L00148400
    sw v1, 0x48(s0)
    lw v1, 0x4C(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148400:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148438
    lw v1, 0x80(sp)
    lw a0, 0x260(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148434
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148434:
    lw v1, 0x80(sp)
L00148438:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014846C
    nop
    lw a0, 0x84(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014846C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014846C:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x5C50
    lui v1, 0xA00
    sw v0, 0x7C(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L001484A4
    sw a0, 0x78(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001484A4:
    lwc1 $f1, 0x54(s0)
    lw a0, 0x50(s0)
    lwc1 $f0, 0x7C(sp)
    lw v1, 0x78(sp)
    lui v0, 0x800
    swc1 $f1, 0x25C(sp)
    swc1 $f0, 0x54(s0)
    and v0, v1, v0
    beqz v0, L001484DC
    sw v1, 0x50(s0)
    lw v1, 0x54(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001484DC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148514
    lw v1, 0x78(sp)
    lw a0, 0x25C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148510
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148510:
    lw v1, 0x78(sp)
L00148514:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148548
    nop
    lw a0, 0x7C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148548
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148548:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x5B50
    lui v1, 0xA00
    sw v0, 0x74(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L00148580
    sw a0, 0x70(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00148580:
    lwc1 $f1, 0x5C(s0)
    lw a0, 0x58(s0)
    lwc1 $f0, 0x74(sp)
    lw v1, 0x70(sp)
    lui v0, 0x800
    swc1 $f1, 0x258(sp)
    swc1 $f0, 0x5C(s0)
    and v0, v1, v0
    beqz v0, L001485B8
    sw v1, 0x58(s0)
    lw v1, 0x5C(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001485B8:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L001485F0
    lw v1, 0x70(sp)
    lw a0, 0x258(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001485EC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001485EC:
    lw v1, 0x70(sp)
L001485F0:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148624
    nop
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148624
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148624:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x5AB0
    lui v1, 0xA00
    sw v0, 0x6C(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L0014865C
    sw a0, 0x68(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0014865C:
    lwc1 $f1, 0x64(s0)
    lw a0, 0x60(s0)
    lwc1 $f0, 0x6C(sp)
    lw v1, 0x68(sp)
    lui v0, 0x800
    swc1 $f1, 0x254(sp)
    swc1 $f0, 0x64(s0)
    and v0, v1, v0
    beqz v0, L00148694
    sw v1, 0x60(s0)
    lw v1, 0x64(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148694:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L001486CC
    lw v1, 0x68(sp)
    lw a0, 0x254(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001486C8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001486C8:
    lw v1, 0x68(sp)
L001486CC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148700
    nop
    lw a0, 0x6C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148700
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148700:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x5A50
    lui v1, 0xA00
    sw v0, 0x64(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L00148738
    sw a0, 0x60(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00148738:
    lwc1 $f1, 0x74(s0)
    lw a0, 0x70(s0)
    lwc1 $f0, 0x64(sp)
    lw v1, 0x60(sp)
    lui v0, 0x800
    swc1 $f1, 0x250(sp)
    swc1 $f0, 0x74(s0)
    and v0, v1, v0
    beqz v0, L00148770
    sw v1, 0x70(s0)
    lw v1, 0x74(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148770:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L001487A8
    lw v1, 0x60(sp)
    lw a0, 0x250(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001487A4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001487A4:
    lw v1, 0x60(sp)
L001487A8:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001487DC
    nop
    lw a0, 0x64(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001487DC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001487DC:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x59C0
    lui v1, 0xA00
    sw v0, 0x5C(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L00148814
    sw a0, 0x58(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00148814:
    lwc1 $f1, 0x6C(s0)
    lw a0, 0x68(s0)
    lwc1 $f0, 0x5C(sp)
    lw v1, 0x58(sp)
    lui v0, 0x800
    swc1 $f1, 0x24C(sp)
    swc1 $f0, 0x6C(s0)
    and v0, v1, v0
    beqz v0, L0014884C
    sw v1, 0x68(s0)
    lw v1, 0x6C(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014884C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148884
    lw v1, 0x58(sp)
    lw a0, 0x24C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148880
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148880:
    lw v1, 0x58(sp)
L00148884:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001488B8
    nop
    lw a0, 0x5C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001488B8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001488B8:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x5980
    lui v1, 0xA00
    sw v0, 0x54(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L001488F0
    sw a0, 0x50(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001488F0:
    lwc1 $f1, 0x7C(s0)
    lw a0, 0x78(s0)
    lwc1 $f0, 0x54(sp)
    lw v1, 0x50(sp)
    lui v0, 0x800
    swc1 $f1, 0x248(sp)
    swc1 $f0, 0x7C(s0)
    and v0, v1, v0
    beqz v0, L00148928
    sw v1, 0x78(s0)
    lw v1, 0x7C(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148928:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148960
    lw v1, 0x50(sp)
    lw a0, 0x248(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014895C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014895C:
    lw v1, 0x50(sp)
L00148960:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148994
    nop
    lw a0, 0x54(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148994
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148994:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x5920
    lui v1, 0xA00
    sw v0, 0x4C(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L001489CC
    sw a0, 0x48(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001489CC:
    lwc1 $f1, 0x84(s0)
    lw a0, 0x80(s0)
    lwc1 $f0, 0x4C(sp)
    lw v1, 0x48(sp)
    lui v0, 0x800
    swc1 $f1, 0x244(sp)
    swc1 $f0, 0x84(s0)
    and v0, v1, v0
    beqz v0, L00148A04
    sw v1, 0x80(s0)
    lw v1, 0x84(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148A04:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148A3C
    lw v1, 0x48(sp)
    lw a0, 0x244(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148A38
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148A38:
    lw v1, 0x48(sp)
L00148A3C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148A70
    nop
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148A70
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148A70:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x58B0
    lui v1, 0xA00
    sw v0, 0x44(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L00148AA8
    sw a0, 0x40(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00148AA8:
    lwc1 $f1, 0x8C(s0)
    lw a0, 0x88(s0)
    lwc1 $f0, 0x44(sp)
    lw v1, 0x40(sp)
    lui v0, 0x800
    swc1 $f1, 0x240(sp)
    swc1 $f0, 0x8C(s0)
    and v0, v1, v0
    beqz v0, L00148AE0
    sw v1, 0x88(s0)
    lw v1, 0x8C(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00148AE0:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00148B18
    lw v1, 0x40(sp)
    lw a0, 0x240(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148B14
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148B14:
    lw v1, 0x40(sp)
L00148B18:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00148B4C
    nop
    lw a0, 0x44(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00148B4C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148B4C:
    lui a1, 0x76
    daddu a0, s0, zero
    jal func_00145AF0
    addiu a1, a1, -0x5860
    lui v1, 0xA00
    sw v0, 0x3C(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L00148B84
    sw a0, 0x38(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00148B84:
    lwc1 $f1, 0x94(s0)
    lw a1, 0x90(s0)
    lwc1 $f0, 0x3C(sp)
    lw a0, 0x38(sp)
    lui v1, 0x800
    swc1 $f1, 0x23C(sp)
    swc1 $f0, 0x94(s0)
    and v1, a0, v1
    beqz v1, L00148BBC
    sw a0, 0x90(s0)
    lw a0, 0x94(s0)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L00148BBC:
    lui v1, 0x800
    and v1, a1, v1
    beql v1, zero, L00148BF4
    lw a0, 0x38(sp)
    lw a0, 0x23C(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00148BF0
    sw v1, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148BF0:
    lw a0, 0x38(sp)
L00148BF4:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00148C2C
    ld ra, 0x20(sp)
    lw a0, 0x3C(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00148C28
    sw v1, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00148C28:
    ld ra, 0x20(sp)
L00148C2C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x270
}
#pragma schedule on
/* SQSharedState_Init was func_00145E10 (address 0x00145E10); evidence: analysis/naming/names.csv */
