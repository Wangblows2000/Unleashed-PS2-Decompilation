/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0013BBC0(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0013EB80(void);
extern "C" void SQTable_Construct(void);
extern "C" void func_0014B7D0(void);
#pragma schedule off
extern "C" asm void func_00139D40(void) {
    addiu sp, sp, -0x2A0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    sw t0, 0x40(a0)
    daddu s0, a3, zero
    sw t1, 0x44(a0)
    sw s2, 0x30(a0)
    jal func_0013EAD0
    addiu a0, zero, 0x2C
    daddu s4, v0, zero
    beqz s4, L00139D9C
    nop
    daddu a0, s4, zero
    daddu a1, s2, zero
    jal SQTable_Construct
    addiu a2, zero, 0x1A
L00139D9C:
    lui a1, 0x7B
    sw zero, 0x18(s4)
    daddu a0, s2, zero
    addiu a1, a1, -0x4788
    addiu a2, zero, -0x1
    jal func_0013EB80
    sw s4, 0x4(s3)
    lui v1, 0x800
    sw v0, 0x29C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00139DDC
    sw a0, 0x298(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00139DDC:
    addiu v0, zero, 0x112
    lui v1, 0x500
    sw v0, 0x294(sp)
    addiu a1, sp, 0x298
    ori v0, v1, 0x2
    sw v0, 0x290(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x290
    lw v1, 0x290(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00139E40
    lw v1, 0x298(sp)
    lw v1, 0x294(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00139E3C
    sw v0, 0x4(v1)
    lw a0, 0x294(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00139E3C:
    lw v1, 0x298(sp)
L00139E40:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00139E78
    nop
    lw v1, 0x29C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00139E78
    sw v0, 0x4(v1)
    lw a0, 0x29C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00139E78:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4780
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x28C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00139EB0
    sw a0, 0x288(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00139EB0:
    addiu v0, zero, 0x115
    lui v1, 0x500
    sw v0, 0x284(sp)
    addiu a1, sp, 0x288
    ori v0, v1, 0x2
    sw v0, 0x280(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x280
    lw v1, 0x280(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00139F14
    lw v1, 0x288(sp)
    lw v1, 0x284(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00139F10
    sw v0, 0x4(v1)
    lw a0, 0x284(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00139F10:
    lw v1, 0x288(sp)
L00139F14:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00139F4C
    nop
    lw v1, 0x28C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00139F4C
    sw v0, 0x4(v1)
    lw a0, 0x28C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00139F4C:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4778
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x27C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00139F84
    sw a0, 0x278(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00139F84:
    addiu v0, zero, 0x110
    lui v1, 0x500
    sw v0, 0x274(sp)
    addiu a1, sp, 0x278
    ori v0, v1, 0x2
    sw v0, 0x270(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x270
    lw v1, 0x270(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00139FE8
    lw v1, 0x278(sp)
    lw v1, 0x274(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00139FE4
    sw v0, 0x4(v1)
    lw a0, 0x274(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00139FE4:
    lw v1, 0x278(sp)
L00139FE8:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A020
    nop
    lw v1, 0x27C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A020
    sw v0, 0x4(v1)
    lw a0, 0x27C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A020:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4770
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x26C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A058
    sw a0, 0x268(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A058:
    addiu v0, zero, 0x111
    lui v1, 0x500
    sw v0, 0x264(sp)
    addiu a1, sp, 0x268
    ori v0, v1, 0x2
    sw v0, 0x260(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x260
    lw v1, 0x260(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A0BC
    lw v1, 0x268(sp)
    lw v1, 0x264(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A0B8
    sw v0, 0x4(v1)
    lw a0, 0x264(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A0B8:
    lw v1, 0x268(sp)
L0013A0BC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A0F4
    nop
    lw v1, 0x26C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A0F4
    sw v0, 0x4(v1)
    lw a0, 0x26C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A0F4:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4768
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x25C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A12C
    sw a0, 0x258(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A12C:
    addiu v0, zero, 0x113
    lui v1, 0x500
    sw v0, 0x254(sp)
    addiu a1, sp, 0x258
    ori v0, v1, 0x2
    sw v0, 0x250(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x250
    lw v1, 0x250(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A190
    lw v1, 0x258(sp)
    lw v1, 0x254(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A18C
    sw v0, 0x4(v1)
    lw a0, 0x254(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A18C:
    lw v1, 0x258(sp)
L0013A190:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A1C8
    nop
    lw v1, 0x25C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A1C8
    sw v0, 0x4(v1)
    lw a0, 0x25C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A1C8:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4760
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x24C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A200
    sw a0, 0x248(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A200:
    addiu v0, zero, 0x123
    lui v1, 0x500
    sw v0, 0x244(sp)
    addiu a1, sp, 0x248
    ori v0, v1, 0x2
    sw v0, 0x240(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x240
    lw v1, 0x240(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A264
    lw v1, 0x248(sp)
    lw v1, 0x244(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A260
    sw v0, 0x4(v1)
    lw a0, 0x244(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A260:
    lw v1, 0x248(sp)
L0013A264:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A29C
    nop
    lw v1, 0x24C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A29C
    sw v0, 0x4(v1)
    lw a0, 0x24C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A29C:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4750
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x23C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A2D4
    sw a0, 0x238(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A2D4:
    addiu v0, zero, 0x11E
    lui v1, 0x500
    sw v0, 0x234(sp)
    addiu a1, sp, 0x238
    ori v0, v1, 0x2
    sw v0, 0x230(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x230
    lw v1, 0x230(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A338
    lw v1, 0x238(sp)
    lw v1, 0x234(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A334
    sw v0, 0x4(v1)
    lw a0, 0x234(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A334:
    lw v1, 0x238(sp)
L0013A338:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A370
    nop
    lw v1, 0x23C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A370
    sw v0, 0x4(v1)
    lw a0, 0x23C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A370:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4748
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x22C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A3A8
    sw a0, 0x228(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A3A8:
    addiu v0, zero, 0x116
    lui v1, 0x500
    sw v0, 0x224(sp)
    addiu a1, sp, 0x228
    ori v0, v1, 0x2
    sw v0, 0x220(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x220
    lw v1, 0x220(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A40C
    lw v1, 0x228(sp)
    lw v1, 0x224(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A408
    sw v0, 0x4(v1)
    lw a0, 0x224(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A408:
    lw v1, 0x228(sp)
L0013A40C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A444
    nop
    lw v1, 0x22C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A444
    sw v0, 0x4(v1)
    lw a0, 0x22C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A444:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4740
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x21C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A47C
    sw a0, 0x218(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A47C:
    addiu v0, zero, 0x11D
    lui v1, 0x500
    sw v0, 0x214(sp)
    addiu a1, sp, 0x218
    ori v0, v1, 0x2
    sw v0, 0x210(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x210
    lw v1, 0x210(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A4E0
    lw v1, 0x218(sp)
    lw v1, 0x214(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A4DC
    sw v0, 0x4(v1)
    lw a0, 0x214(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A4DC:
    lw v1, 0x218(sp)
L0013A4E0:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A518
    nop
    lw v1, 0x21C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A518
    sw v0, 0x4(v1)
    lw a0, 0x21C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A518:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4730
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x20C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A550
    sw a0, 0x208(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A550:
    addiu v0, zero, 0x11B
    lui v1, 0x500
    sw v0, 0x204(sp)
    addiu a1, sp, 0x208
    ori v0, v1, 0x2
    sw v0, 0x200(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x200
    lw v1, 0x200(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A5B4
    lw v1, 0x208(sp)
    lw v1, 0x204(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A5B0
    sw v0, 0x4(v1)
    lw a0, 0x204(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A5B0:
    lw v1, 0x208(sp)
L0013A5B4:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A5EC
    nop
    lw v1, 0x20C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A5EC
    sw v0, 0x4(v1)
    lw a0, 0x20C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A5EC:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4728
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1FC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A624
    sw a0, 0x1F8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A624:
    addiu v0, zero, 0x114
    lui v1, 0x500
    sw v0, 0x1F4(sp)
    addiu a1, sp, 0x1F8
    ori v0, v1, 0x2
    sw v0, 0x1F0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x1F0
    lw v1, 0x1F0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A688
    lw v1, 0x1F8(sp)
    lw v1, 0x1F4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A684
    sw v0, 0x4(v1)
    lw a0, 0x1F4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A684:
    lw v1, 0x1F8(sp)
L0013A688:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A6C0
    nop
    lw v1, 0x1FC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A6C0
    sw v0, 0x4(v1)
    lw a0, 0x1FC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A6C0:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4720
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1EC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A6F8
    sw a0, 0x1E8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A6F8:
    addiu v0, zero, 0x117
    lui v1, 0x500
    sw v0, 0x1E4(sp)
    addiu a1, sp, 0x1E8
    ori v0, v1, 0x2
    sw v0, 0x1E0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x1E0
    lw v1, 0x1E0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A75C
    lw v1, 0x1E8(sp)
    lw v1, 0x1E4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A758
    sw v0, 0x4(v1)
    lw a0, 0x1E4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A758:
    lw v1, 0x1E8(sp)
L0013A75C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A794
    nop
    lw v1, 0x1EC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A794
    sw v0, 0x4(v1)
    lw a0, 0x1EC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A794:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4718
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1DC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A7CC
    sw a0, 0x1D8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A7CC:
    addiu v0, zero, 0x118
    lui v1, 0x500
    sw v0, 0x1D4(sp)
    addiu a1, sp, 0x1D8
    ori v0, v1, 0x2
    sw v0, 0x1D0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x1D0
    lw v1, 0x1D0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A830
    lw v1, 0x1D8(sp)
    lw v1, 0x1D4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A82C
    sw v0, 0x4(v1)
    lw a0, 0x1D4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A82C:
    lw v1, 0x1D8(sp)
L0013A830:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A868
    nop
    lw v1, 0x1DC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A868
    sw v0, 0x4(v1)
    lw a0, 0x1DC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A868:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4710
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1CC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A8A0
    sw a0, 0x1C8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A8A0:
    addiu v0, zero, 0x11F
    lui v1, 0x500
    sw v0, 0x1C4(sp)
    addiu a1, sp, 0x1C8
    ori v0, v1, 0x2
    sw v0, 0x1C0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x1C0
    lw v1, 0x1C0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A904
    lw v1, 0x1C8(sp)
    lw v1, 0x1C4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A900
    sw v0, 0x4(v1)
    lw a0, 0x1C4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A900:
    lw v1, 0x1C8(sp)
L0013A904:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013A93C
    nop
    lw v1, 0x1CC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A93C
    sw v0, 0x4(v1)
    lw a0, 0x1CC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A93C:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4708
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1BC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013A974
    sw a0, 0x1B8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013A974:
    addiu v0, zero, 0x106
    lui v1, 0x500
    sw v0, 0x1B4(sp)
    addiu a1, sp, 0x1B8
    ori v0, v1, 0x2
    sw v0, 0x1B0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x1B0
    lw v1, 0x1B0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013A9D8
    lw v1, 0x1B8(sp)
    lw v1, 0x1B4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013A9D4
    sw v0, 0x4(v1)
    lw a0, 0x1B4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013A9D4:
    lw v1, 0x1B8(sp)
L0013A9D8:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013AA10
    nop
    lw v1, 0x1BC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AA10
    sw v0, 0x4(v1)
    lw a0, 0x1BC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AA10:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46F8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x1AC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013AA48
    sw a0, 0x1A8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013AA48:
    addiu v0, zero, 0x107
    lui v1, 0x500
    sw v0, 0x1A4(sp)
    addiu a1, sp, 0x1A8
    ori v0, v1, 0x2
    sw v0, 0x1A0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x1A0
    lw v1, 0x1A0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013AAAC
    lw v1, 0x1A8(sp)
    lw v1, 0x1A4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AAA8
    sw v0, 0x4(v1)
    lw a0, 0x1A4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AAA8:
    lw v1, 0x1A8(sp)
L0013AAAC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013AAE4
    nop
    lw v1, 0x1AC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AAE4
    sw v0, 0x4(v1)
    lw a0, 0x1AC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AAE4:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46F0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x19C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013AB1C
    sw a0, 0x198(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013AB1C:
    addiu v0, zero, 0x125
    lui v1, 0x500
    sw v0, 0x194(sp)
    addiu a1, sp, 0x198
    ori v0, v1, 0x2
    sw v0, 0x190(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x190
    lw v1, 0x190(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013AB80
    lw v1, 0x198(sp)
    lw v1, 0x194(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AB7C
    sw v0, 0x4(v1)
    lw a0, 0x194(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AB7C:
    lw v1, 0x198(sp)
L0013AB80:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013ABB8
    nop
    lw v1, 0x19C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013ABB8
    sw v0, 0x4(v1)
    lw a0, 0x19C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013ABB8:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46E8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x18C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013ABF0
    sw a0, 0x188(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013ABF0:
    addiu v0, zero, 0x126
    lui v1, 0x500
    sw v0, 0x184(sp)
    addiu a1, sp, 0x188
    ori v0, v1, 0x2
    sw v0, 0x180(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x180
    lw v1, 0x180(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013AC54
    lw v1, 0x188(sp)
    lw v1, 0x184(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AC50
    sw v0, 0x4(v1)
    lw a0, 0x184(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AC50:
    lw v1, 0x188(sp)
L0013AC54:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013AC8C
    nop
    lw v1, 0x18C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AC8C
    sw v0, 0x4(v1)
    lw a0, 0x18C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AC8C:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46E0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x17C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013ACC4
    sw a0, 0x178(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013ACC4:
    addiu v0, zero, 0x127
    lui v1, 0x500
    sw v0, 0x174(sp)
    addiu a1, sp, 0x178
    ori v0, v1, 0x2
    sw v0, 0x170(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x170
    lw v1, 0x170(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013AD28
    lw v1, 0x178(sp)
    lw v1, 0x174(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AD24
    sw v0, 0x4(v1)
    lw a0, 0x174(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AD24:
    lw v1, 0x178(sp)
L0013AD28:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013AD60
    nop
    lw v1, 0x17C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AD60
    sw v0, 0x4(v1)
    lw a0, 0x17C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AD60:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46D8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x16C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013AD98
    sw a0, 0x168(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013AD98:
    addiu v0, zero, 0x11C
    lui v1, 0x500
    sw v0, 0x164(sp)
    addiu a1, sp, 0x168
    ori v0, v1, 0x2
    sw v0, 0x160(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x160
    lw v1, 0x160(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013ADFC
    lw v1, 0x168(sp)
    lw v1, 0x164(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013ADF8
    sw v0, 0x4(v1)
    lw a0, 0x164(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013ADF8:
    lw v1, 0x168(sp)
L0013ADFC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013AE34
    nop
    lw v1, 0x16C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AE34
    sw v0, 0x4(v1)
    lw a0, 0x16C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AE34:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46D0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x15C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013AE6C
    sw a0, 0x158(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013AE6C:
    addiu v0, zero, 0x124
    lui v1, 0x500
    sw v0, 0x154(sp)
    addiu a1, sp, 0x158
    ori v0, v1, 0x2
    sw v0, 0x150(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x150
    lw v1, 0x150(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013AED0
    lw v1, 0x158(sp)
    lw v1, 0x154(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AECC
    sw v0, 0x4(v1)
    lw a0, 0x154(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AECC:
    lw v1, 0x158(sp)
L0013AED0:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013AF08
    nop
    lw v1, 0x15C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AF08
    sw v0, 0x4(v1)
    lw a0, 0x15C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AF08:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46C8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x14C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013AF40
    sw a0, 0x148(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013AF40:
    addiu v0, zero, 0x12A
    lui v1, 0x500
    sw v0, 0x144(sp)
    addiu a1, sp, 0x148
    ori v0, v1, 0x2
    sw v0, 0x140(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x140
    lw v1, 0x140(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013AFA4
    lw v1, 0x148(sp)
    lw v1, 0x144(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AFA0
    sw v0, 0x4(v1)
    lw a0, 0x144(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AFA0:
    lw v1, 0x148(sp)
L0013AFA4:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013AFDC
    nop
    lw v1, 0x14C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013AFDC
    sw v0, 0x4(v1)
    lw a0, 0x14C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013AFDC:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46C0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x13C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B014
    sw a0, 0x138(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B014:
    addiu v0, zero, 0x10C
    lui v1, 0x500
    sw v0, 0x134(sp)
    addiu a1, sp, 0x138
    ori v0, v1, 0x2
    sw v0, 0x130(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x130
    lw v1, 0x130(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B078
    lw v1, 0x138(sp)
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B074
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B074:
    lw v1, 0x138(sp)
L0013B078:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B0B0
    nop
    lw v1, 0x13C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B0B0
    sw v0, 0x4(v1)
    lw a0, 0x13C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B0B0:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46B8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x12C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B0E8
    sw a0, 0x128(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B0E8:
    addiu v0, zero, 0x12C
    lui v1, 0x500
    sw v0, 0x124(sp)
    addiu a1, sp, 0x128
    ori v0, v1, 0x2
    sw v0, 0x120(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x120
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B14C
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B148
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B148:
    lw v1, 0x128(sp)
L0013B14C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B184
    nop
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B184
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B184:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46B0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x11C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B1BC
    sw a0, 0x118(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B1BC:
    addiu v0, zero, 0x12D
    lui v1, 0x500
    sw v0, 0x114(sp)
    addiu a1, sp, 0x118
    ori v0, v1, 0x2
    sw v0, 0x110(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x110
    lw v1, 0x110(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B220
    lw v1, 0x118(sp)
    lw v1, 0x114(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B21C
    sw v0, 0x4(v1)
    lw a0, 0x114(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B21C:
    lw v1, 0x118(sp)
L0013B220:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B258
    nop
    lw v1, 0x11C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B258
    sw v0, 0x4(v1)
    lw a0, 0x11C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B258:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46A8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x10C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B290
    sw a0, 0x108(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B290:
    addiu v0, zero, 0x12E
    lui v1, 0x500
    sw v0, 0x104(sp)
    addiu a1, sp, 0x108
    ori v0, v1, 0x2
    sw v0, 0x100(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x100
    lw v1, 0x100(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B2F4
    lw v1, 0x108(sp)
    lw v1, 0x104(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B2F0
    sw v0, 0x4(v1)
    lw a0, 0x104(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B2F0:
    lw v1, 0x108(sp)
L0013B2F4:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B32C
    nop
    lw v1, 0x10C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B32C
    sw v0, 0x4(v1)
    lw a0, 0x10C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B32C:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x46A0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xFC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B364
    sw a0, 0xF8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B364:
    addiu v0, zero, 0x131
    lui v1, 0x500
    sw v0, 0xF4(sp)
    addiu a1, sp, 0xF8
    ori v0, v1, 0x2
    sw v0, 0xF0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0xF0
    lw v1, 0xF0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B3C8
    lw v1, 0xF8(sp)
    lw v1, 0xF4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B3C4
    sw v0, 0x4(v1)
    lw a0, 0xF4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B3C4:
    lw v1, 0xF8(sp)
L0013B3C8:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B400
    nop
    lw v1, 0xFC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B400
    sw v0, 0x4(v1)
    lw a0, 0xFC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B400:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4698
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xEC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B438
    sw a0, 0xE8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B438:
    addiu v0, zero, 0x133
    lui v1, 0x500
    sw v0, 0xE4(sp)
    addiu a1, sp, 0xE8
    ori v0, v1, 0x2
    sw v0, 0xE0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0xE0
    lw v1, 0xE0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B49C
    lw v1, 0xE8(sp)
    lw v1, 0xE4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B498
    sw v0, 0x4(v1)
    lw a0, 0xE4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B498:
    lw v1, 0xE8(sp)
L0013B49C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B4D4
    nop
    lw v1, 0xEC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B4D4
    sw v0, 0x4(v1)
    lw a0, 0xEC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B4D4:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4690
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xDC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B50C
    sw a0, 0xD8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B50C:
    addiu v0, zero, 0x134
    lui v1, 0x500
    sw v0, 0xD4(sp)
    addiu a1, sp, 0xD8
    ori v0, v1, 0x2
    sw v0, 0xD0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0xD0
    lw v1, 0xD0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B570
    lw v1, 0xD8(sp)
    lw v1, 0xD4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B56C
    sw v0, 0x4(v1)
    lw a0, 0xD4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B56C:
    lw v1, 0xD8(sp)
L0013B570:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B5A8
    nop
    lw v1, 0xDC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B5A8
    sw v0, 0x4(v1)
    lw a0, 0xDC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B5A8:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4688
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xCC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B5E0
    sw a0, 0xC8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B5E0:
    addiu v0, zero, 0x136
    lui v1, 0x500
    sw v0, 0xC4(sp)
    addiu a1, sp, 0xC8
    ori v0, v1, 0x2
    sw v0, 0xC0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0xC0
    lw v1, 0xC0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B644
    lw v1, 0xC8(sp)
    lw v1, 0xC4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B640
    sw v0, 0x4(v1)
    lw a0, 0xC4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B640:
    lw v1, 0xC8(sp)
L0013B644:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B67C
    nop
    lw v1, 0xCC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B67C
    sw v0, 0x4(v1)
    lw a0, 0xCC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B67C:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4678
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xBC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B6B4
    sw a0, 0xB8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B6B4:
    addiu v0, zero, 0x137
    lui v1, 0x500
    sw v0, 0xB4(sp)
    addiu a1, sp, 0xB8
    ori v0, v1, 0x2
    sw v0, 0xB0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0xB0
    lw v1, 0xB0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B718
    lw v1, 0xB8(sp)
    lw v1, 0xB4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B714
    sw v0, 0x4(v1)
    lw a0, 0xB4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B714:
    lw v1, 0xB8(sp)
L0013B718:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B750
    nop
    lw v1, 0xBC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B750
    sw v0, 0x4(v1)
    lw a0, 0xBC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B750:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4668
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xAC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B788
    sw a0, 0xA8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B788:
    addiu v0, zero, 0x139
    lui v1, 0x500
    sw v0, 0xA4(sp)
    addiu a1, sp, 0xA8
    ori v0, v1, 0x2
    sw v0, 0xA0(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0xA0
    lw v1, 0xA0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B7EC
    lw v1, 0xA8(sp)
    lw v1, 0xA4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B7E8
    sw v0, 0x4(v1)
    lw a0, 0xA4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B7E8:
    lw v1, 0xA8(sp)
L0013B7EC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B824
    nop
    lw v1, 0xAC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B824
    sw v0, 0x4(v1)
    lw a0, 0xAC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B824:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4660
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x9C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B85C
    sw a0, 0x98(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B85C:
    addiu v0, zero, 0x13A
    lui v1, 0x500
    sw v0, 0x94(sp)
    addiu a1, sp, 0x98
    ori v0, v1, 0x2
    sw v0, 0x90(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x90
    lw v1, 0x90(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B8C0
    lw v1, 0x98(sp)
    lw v1, 0x94(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B8BC
    sw v0, 0x4(v1)
    lw a0, 0x94(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B8BC:
    lw v1, 0x98(sp)
L0013B8C0:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B8F8
    nop
    lw v1, 0x9C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B8F8
    sw v0, 0x4(v1)
    lw a0, 0x9C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B8F8:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4658
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x8C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013B930
    sw a0, 0x88(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013B930:
    addiu v0, zero, 0x13B
    lui v1, 0x500
    sw v0, 0x84(sp)
    addiu a1, sp, 0x88
    ori v0, v1, 0x2
    sw v0, 0x80(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x80
    lw v1, 0x80(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013B994
    lw v1, 0x88(sp)
    lw v1, 0x84(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B990
    sw v0, 0x4(v1)
    lw a0, 0x84(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B990:
    lw v1, 0x88(sp)
L0013B994:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013B9CC
    nop
    lw v1, 0x8C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013B9CC
    sw v0, 0x4(v1)
    lw a0, 0x8C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013B9CC:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4650
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x7C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013BA04
    sw a0, 0x78(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013BA04:
    addiu v0, zero, 0x13C
    lui v1, 0x500
    sw v0, 0x74(sp)
    addiu a1, sp, 0x78
    ori v0, v1, 0x2
    sw v0, 0x70(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x70
    lw v1, 0x70(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013BA68
    lw v1, 0x78(sp)
    lw v1, 0x74(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013BA64
    sw v0, 0x4(v1)
    lw a0, 0x74(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013BA64:
    lw v1, 0x78(sp)
L0013BA68:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013BAA0
    nop
    lw v1, 0x7C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013BAA0
    sw v0, 0x4(v1)
    lw a0, 0x7C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013BAA0:
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4648
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x6C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0013BAD8
    sw a0, 0x68(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0013BAD8:
    addiu v0, zero, 0x142
    lui v1, 0x500
    sw v0, 0x64(sp)
    addiu a1, sp, 0x68
    ori v0, v1, 0x2
    sw v0, 0x60(sp)
    lw a0, 0x4(s3)
    jal func_0014B7D0
    addiu a2, sp, 0x60
    lw v1, 0x60(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013BB3C
    lw v1, 0x68(sp)
    lw v1, 0x64(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013BB38
    sw v0, 0x4(v1)
    lw a0, 0x64(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013BB38:
    lw v1, 0x68(sp)
L0013BB3C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013BB78
    sw s1, 0x24(s3)
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0013BB74
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0013BB74:
    sw s1, 0x24(s3)
L0013BB78:
    addiu v1, zero, 0x1
    sw s0, 0x28(s3)
    addiu v0, zero, -0x1
    sw v1, 0xC(s3)
    daddu a0, s3, zero
    sw v1, 0x10(s3)
    sw zero, 0x14(s3)
    jal func_0013BBC0
    sw v0, 0x8(s3)
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x2A0
}
#pragma schedule on

