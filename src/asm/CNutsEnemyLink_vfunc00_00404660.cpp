/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_000D6C10(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
extern "C" void func_002A37F0(void);
extern "C" void func_002A3DA0(void);
extern "C" void func_002A4390(void);
extern "C" void func_002A46F0(void);
extern "C" void func_002A4870(void);
extern "C" void func_002A4A90(void);
extern "C" void func_002A4E10(void);
extern "C" void func_002A5690(void);
extern "C" void func_002A5810(void);
extern "C" void func_002A5A30(void);
extern "C" void func_004055F0(void);
extern "C" void func_004056A0(void);
extern "C" void func_00539630(void);
extern "C" void func_00539830(void);
extern "C" void func_0067ECC8(void);
extern "C" void func_00681230(void);
extern "C" void func_00681890(void);
extern "C" void func_006819D8(void);
#pragma schedule off
extern "C" asm void CNutsEnemyLink_vfunc00(void) {
    addiu sp, sp, -0x1E0
    addiu v1, zero, 0x5
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    lui s7, 0x7F
    sq s5, 0x60(sp)
    lui s6, 0x7F
    sq s4, 0x50(sp)
    daddu s5, a0, zero
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    lui a1, 0x76
    sq s1, 0x20(sp)
    addiu s6, s6, 0x66E8
    sq s0, 0x10(sp)
    addiu s7, s7, 0x66F8
    addiu a1, a1, 0x3780
    addiu a0, sp, 0xC0
L004046B4:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L004046B4
    nop
    daddu a0, s4, zero
    daddu a1, s6, zero
    jal func_001F5230
    sw zero, 0xC(s5)
    beql v0, zero, L004055BC
    ld ra, 0xA0(sp)
    addiu a0, sp, 0x1D0
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s6, zero
    jal SqObject_GetSize
    addiu a0, sp, 0x1D0
    sw v0, 0x10(s5)
    addiu a0, sp, 0x1D0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw a0, 0x14(s5)
    beql a0, zero, L00404730
    lw s0, 0x10(s5)
    lui a1, 0x40
    jal func_00539630
    addiu a1, a1, 0x5780
    sw zero, 0x14(s5)
    lw s0, 0x10(s5)
L00404730:
    sll v0, s0, 3
    subu v0, v0, s0
    sll v0, v0, 2
    addu v0, v0, s0
    sll v0, v0, 3
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x40
    lui a2, 0x40
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x5760
    addiu a2, a2, 0x5780
    jal func_00539830
    addiu a3, zero, 0xE8
    sw v0, 0x14(s5)
    daddu a0, v0, zero
    lw v1, 0x10(s5)
    daddu a1, zero, zero
    sll v0, v1, 3
    subu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, v1
    jal func_0067ECC8
    sll a2, v0, 3
    lw s3, 0x14(s5)
    b L004055A0
    daddu s2, zero, zero
L004047A0:
    lui t1, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, t0, 0x6708
    addiu t1, t1, 0x6710
    jal func_002A5690
    sw s2, 0x0(s3)
    daddu a1, v0, zero
    jal func_006819D8
    addiu a0, s3, 0x4
    addiu v0, zero, 0x1
    daddu a0, zero, zero
    sw v0, 0xC4(s3)
L004047DC:
    sll v0, a0, 3
    addu v1, s3, v0
    addiu a0, a0, 0x1
    sw zero, 0x84(v1)
    slti v0, a0, 0x4
    bnez v0, L004047DC
    sw zero, 0xA4(v1)
    daddu s1, zero, zero
    b L0040499C
    daddu s0, zero, zero
L00404804:
    lui a1, 0x7F
    addu v0, v0, sp
    addiu a0, sp, 0xE0
    lw a2, 0xC0(v0)
    jal func_00681230
    addiu a1, a1, 0x6718
    addiu a0, sp, 0x1C0
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s6, zero
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1C0
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x1B0
    jal func_001F5230
    addiu a1, sp, 0xE0
    daddu fp, v0, zero
    addiu a0, sp, 0x1B0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1C0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql fp, zero, L0040499C
    addiu s1, s1, 0x1
    lui t1, 0x7F
    lui t2, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6728
    jal func_002A5810
    addiu t2, t2, 0x66C0
    daddu fp, v0, zero
    lui a1, 0x7F
    addiu a1, a1, 0x6730
    jal func_00681890
    daddu a0, fp, zero
    bnel v0, zero, L004048EC
    lui a1, 0x7F
    sll v1, s0, 3
    lui t1, 0x7F
    addiu v0, zero, 0x1
    addu fp, s3, v1
    daddu a0, s5, zero
    sw v0, 0x84(fp)
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6740
    jal func_002A4870
    daddu t2, zero, zero
    b L00404988
    sw v0, 0x88(fp)
L004048EC:
    daddu a0, fp, zero
    jal func_00681890
    addiu a1, a1, 0x6748
    bnel v0, zero, L0040493C
    lui a1, 0x7F
    sll v1, s0, 3
    lui t1, 0x7F
    addiu v0, zero, 0x2
    addu fp, s3, v1
    daddu a0, s5, zero
    sw v0, 0x84(fp)
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6740
    jal func_002A4870
    daddu t2, zero, zero
    b L00404988
    sw v0, 0x88(fp)
L0040493C:
    daddu a0, fp, zero
    jal func_00681890
    addiu a1, a1, 0x6750
    bnel v0, zero, L0040498C
    addiu s0, s0, 0x1
    sll v1, s0, 3
    lui t1, 0x7F
    addiu v0, zero, 0x3
    addu fp, s3, v1
    daddu a0, s5, zero
    sw v0, 0x84(fp)
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6740
    jal func_002A4870
    daddu t2, zero, zero
    sw v0, 0x88(fp)
L00404988:
    addiu s0, s0, 0x1
L0040498C:
    slti at, s0, 0x4
    beql at, zero, L004049AC
    daddu s1, zero, zero
    addiu s1, s1, 0x1
L0040499C:
    slti v0, s1, 0x5
    bnel v0, zero, L00404804
    sll v0, s1, 2
    daddu s1, zero, zero
L004049AC:
    b L00404B4C
    daddu s0, zero, zero
L004049B4:
    lui a1, 0x7F
    addu v0, v0, sp
    addiu a0, sp, 0xE0
    lw a2, 0xC0(v0)
    jal func_00681230
    addiu a1, a1, 0x6758
    addiu a0, sp, 0x1A0
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s6, zero
    addiu a0, sp, 0x190
    addiu a1, sp, 0x1A0
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x190
    jal func_001F5230
    addiu a1, sp, 0xE0
    daddu fp, v0, zero
    addiu a0, sp, 0x190
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1A0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql fp, zero, L00404B4C
    addiu s1, s1, 0x1
    lui t1, 0x7F
    lui t2, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6728
    jal func_002A5810
    addiu t2, t2, 0x66C0
    daddu fp, v0, zero
    lui a1, 0x7F
    addiu a1, a1, 0x6730
    jal func_00681890
    daddu a0, fp, zero
    bnel v0, zero, L00404A9C
    lui a1, 0x7F
    sll v1, s0, 3
    lui t1, 0x7F
    addiu v0, zero, 0x1
    addu fp, s3, v1
    daddu a0, s5, zero
    sw v0, 0xA4(fp)
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6740
    jal func_002A4870
    daddu t2, zero, zero
    b L00404B38
    sw v0, 0xA8(fp)
L00404A9C:
    daddu a0, fp, zero
    jal func_00681890
    addiu a1, a1, 0x6748
    bnel v0, zero, L00404AEC
    lui a1, 0x7F
    sll v1, s0, 3
    lui t1, 0x7F
    addiu v0, zero, 0x2
    addu fp, s3, v1
    daddu a0, s5, zero
    sw v0, 0xA4(fp)
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6740
    jal func_002A4870
    daddu t2, zero, zero
    b L00404B38
    sw v0, 0xA8(fp)
L00404AEC:
    daddu a0, fp, zero
    jal func_00681890
    addiu a1, a1, 0x6750
    bnel v0, zero, L00404B3C
    addiu s0, s0, 0x1
    sll v1, s0, 3
    lui t1, 0x7F
    addiu v0, zero, 0x3
    addu fp, s3, v1
    daddu a0, s5, zero
    sw v0, 0xA4(fp)
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6740
    jal func_002A4870
    daddu t2, zero, zero
    sw v0, 0xA8(fp)
L00404B38:
    addiu s0, s0, 0x1
L00404B3C:
    slti at, s0, 0x4
    beqz at, L00404B58
    nop
    addiu s1, s1, 0x1
L00404B4C:
    slti v0, s1, 0x5
    bnel v0, zero, L004049B4
    sll v0, s1, 2
L00404B58:
    lui t1, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, sp, 0xE0
    addiu t1, t1, 0x6760
    jal func_002A4870
    addiu t2, zero, 0x1
    lui t0, 0x7F
    sw v0, 0xC4(s3)
    mtc1 zero, $f12
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    jal func_002A37F0
    addiu t0, t0, 0x6768
    lui t0, 0x7F
    daddu a0, s5, zero
    swc1 $f0, 0xC8(s3)
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, t0, 0x6778
    jal func_002A46F0
    addiu t1, zero, 0x64
    lui t0, 0x7F
    sw v0, 0xCC(s3)
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, t0, 0x6788
    jal func_002A46F0
    daddu t1, v0, zero
    lui t0, 0x7F
    sw v0, 0xCC(s3)
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, t0, 0x6798
    jal func_002A46F0
    daddu t1, zero, zero
    lui t0, 0x7F
    sw v0, 0xD0(s3)
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, t0, 0x67A8
    jal func_002A46F0
    daddu t1, zero, zero
    lui t0, 0x7F
    sw v0, 0xD4(s3)
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, t0, 0x67B8
    jal func_002A46F0
    daddu t1, zero, zero
    lui t0, 0x7F
    sw v0, 0xD8(s3)
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addiu t0, t0, 0x67C8
    jal func_002A46F0
    daddu t1, zero, zero
    sw v0, 0xDC(s3)
    sw zero, 0xE0(s3)
    lw a0, 0xE4(s3)
    beql a0, zero, L00404C9C
    addiu a0, sp, 0x180
    jal func_000D6C10
    nop
    sw zero, 0xE4(s3)
    addiu a0, sp, 0x180
L00404C9C:
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s6, zero
    addiu a0, sp, 0x170
    addiu a1, sp, 0x180
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x170
    jal func_001F5230
    daddu a1, s7, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x170
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x180
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql s0, zero, L0040559C
    addiu s2, s2, 0x1
    addiu a0, sp, 0x160
    daddu a1, s4, zero
    jal func_001F5340
    daddu a2, s6, zero
    addiu a0, sp, 0x150
    addiu a1, sp, 0x160
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x140
    addiu a1, sp, 0x150
    jal func_001F5340
    daddu a2, s7, zero
    jal SqObject_GetSize
    addiu a0, sp, 0x140
    sw v0, 0xE0(s3)
    addiu a0, sp, 0x140
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x150
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x160
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v1, 0xE0(s3)
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_000D6BE0
    sll a0, v0, 4
    sw v0, 0xE4(s3)
    b L00405588
    daddu s1, zero, zero
L00404D68:
    lui t3, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    daddu t0, s7, zero
    daddu t1, s1, zero
    addiu t2, t2, 0x67D0
    jal func_002A5A30
    addiu t3, t3, 0x66C0
    daddu s0, v0, zero
    lui a1, 0x7F
    addiu a1, a1, 0x67D8
    jal func_00681890
    daddu a0, s0, zero
    bnel v0, zero, L00404F18
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    lui t3, 0x7F
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    addiu v1, zero, 0x1
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    addu v0, v0, s0
    daddu a3, s2, zero
    sw v1, 0x4(v0)
    daddu t0, s7, zero
    daddu t1, s1, zero
    addiu t2, t2, 0x67E0
    jal func_002A5A30
    addiu t3, t3, 0x67E8
    daddu a0, s5, zero
    jal func_004056A0
    daddu a1, v0, zero
    lw v1, 0xE4(s3)
    addiu a0, sp, 0x130
    daddu a1, s4, zero
    daddu a2, s6, zero
    addu v1, v1, s0
    jal func_001F5340
    sw v0, 0x8(v1)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x130
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x110
    addiu a1, sp, 0x120
    jal func_001F5340
    daddu a2, s7, zero
    addiu a0, sp, 0x100
    addiu a1, sp, 0x110
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    lui a2, 0x7F
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x100
    jal func_001F5340
    addiu a2, a2, 0x67F0
    jal SqObject_GetSize
    addiu a0, sp, 0xF0
    sq v0, 0xB0(sp)
    addiu a0, sp, 0xF0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x100
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x120
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x130
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0xE4(s3)
    daddu fp, zero, zero
    addu v1, v0, s0
    lq v0, 0xB0(sp)
    b L00404F00
    sw v0, 0xC(v1)
L00404EC0:
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    daddu t0, s7, zero
    daddu t1, s1, zero
    addiu t2, t2, 0x67F0
    daddu t3, fp, zero
    jal func_002A4A90
    sd zero, 0x0(sp)
    lw a0, 0xE4(s3)
    sll v1, fp, 2
    addiu fp, fp, 0x1
    addu a0, s0, a0
    addu v1, a0, v1
    sw v0, 0x10(v1)
L00404F00:
    lq v0, 0xB0(sp)
    slt v0, fp, v0
    bnel v0, zero, L00404EC0
    lui t2, 0x7F
    b L00405550
    nop
L00404F18:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x67F8
    bnel v0, zero, L00404F80
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    addiu v1, zero, 0x2
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addu v0, v0, s0
    daddu t0, s7, zero
    sw v1, 0x4(v0)
    daddu t1, s1, zero
    addiu t2, t2, 0x6730
    jal func_002A4E10
    daddu t3, zero, zero
    lw v1, 0xE4(s3)
    addu v1, v1, s0
    b L00405550
    sw v0, 0x8(v1)
L00404F80:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x6808
    bnel v0, zero, L00404FE8
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    addiu v1, zero, 0x3
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addu v0, v0, s0
    daddu t0, s7, zero
    sw v1, 0x4(v0)
    daddu t1, s1, zero
    addiu t2, t2, 0x6730
    jal func_002A4E10
    daddu t3, zero, zero
    lw v1, 0xE4(s3)
    addu v1, v1, s0
    b L00405550
    sw v0, 0x8(v1)
L00404FE8:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x6818
    bnel v0, zero, L00405194
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    addiu v1, zero, 0x4
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addu v0, v0, s0
    daddu t0, s7, zero
    sw v1, 0x4(v0)
    daddu t1, s1, zero
    addiu t2, t2, 0x6828
    jal func_002A4E10
    daddu t3, zero, zero
    lw v1, 0xE4(s3)
    lui t2, 0x7F
    lui t3, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    addu v1, v1, s0
    daddu a3, s2, zero
    daddu t0, s7, zero
    daddu t1, s1, zero
    sw v0, 0x8(v1)
    addiu t2, t2, 0x67E0
    jal func_002A5A30
    addiu t3, t3, 0x67E8
    daddu a0, s5, zero
    jal func_004056A0
    daddu a1, v0, zero
    lw v1, 0xE4(s3)
    lui t2, 0x7F
    lui t3, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    addu v1, v1, s0
    daddu a3, s2, zero
    daddu t0, s7, zero
    daddu t1, s1, zero
    sw v0, 0x10(v1)
    addiu t2, t2, 0x6830
    jal func_002A5A30
    addiu t3, t3, 0x6838
    daddu fp, v0, zero
    lui a1, 0x7F
    addiu a1, a1, 0x6838
    jal func_00681890
    daddu a0, fp, zero
    bnel v0, zero, L004050E8
    lui a1, 0x7F
    lw v0, 0xE4(s3)
    addu v0, v0, s0
    b L00405550
    sw zero, 0xC(v0)
L004050E8:
    daddu a0, fp, zero
    jal func_00681890
    addiu a1, a1, 0x6840
    bnel v0, zero, L00405110
    lui a1, 0x7F
    lw v0, 0xE4(s3)
    addiu v1, zero, 0x2
    addu v0, v0, s0
    b L00405550
    sw v1, 0xC(v0)
L00405110:
    daddu a0, fp, zero
    jal func_00681890
    addiu a1, a1, 0x6848
    bnel v0, zero, L00405138
    lui a1, 0x7F
    lw v0, 0xE4(s3)
    addiu v1, zero, 0x1
    addu v0, v0, s0
    b L00405550
    sw v1, 0xC(v0)
L00405138:
    daddu a0, fp, zero
    jal func_00681890
    addiu a1, a1, 0x6850
    bnel v0, zero, L00405160
    lui a1, 0x7F
    lw v0, 0xE4(s3)
    addiu v1, zero, 0x4
    addu v0, v0, s0
    b L00405550
    sw v1, 0xC(v0)
L00405160:
    daddu a0, fp, zero
    jal func_00681890
    addiu a1, a1, 0x6858
    bnel v0, zero, L00405188
    lw v0, 0xE4(s3)
    lw v0, 0xE4(s3)
    addiu v1, zero, 0x3
    addu v0, v0, s0
    b L00405550
    sw v1, 0xC(v0)
L00405188:
    addu v0, v0, s0
    b L00405550
    sw zero, 0xC(v0)
L00405194:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x6860
    bnel v0, zero, L00405200
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu v0, v0, s1
    lw v1, 0xE4(s3)
    sll s0, v0, 4
    addiu a2, zero, 0x5
    lui v0, 0x3F80
    daddu a0, s5, zero
    mtc1 v0, $f12
    daddu a1, s4, zero
    addu v0, v1, s0
    daddu a3, s2, zero
    sw a2, 0x4(v0)
    daddu t0, s7, zero
    daddu a2, s6, zero
    daddu t1, s1, zero
    jal func_002A3DA0
    addiu t2, t2, 0x6870
    lw v0, 0xE4(s3)
    addu v0, v0, s0
    b L00405550
    swc1 $f0, 0x8(v0)
L00405200:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x6878
    bnel v0, zero, L004052AC
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    lui t3, 0x7F
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    addiu v1, zero, 0x6
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    addu v0, v0, s0
    daddu a3, s2, zero
    sw v1, 0x4(v0)
    daddu t0, s7, zero
    daddu t1, s1, zero
    addiu t2, t2, 0x67E0
    jal func_002A5A30
    addiu t3, t3, 0x67E8
    daddu a0, s5, zero
    jal func_004056A0
    daddu a1, v0, zero
    lw v1, 0xE4(s3)
    lui t2, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addu v1, v1, s0
    daddu t0, s7, zero
    daddu t1, s1, zero
    sw v0, 0x8(v1)
    addiu t2, t2, 0x6888
    jal func_002A4E10
    addiu t3, zero, 0x1
    lw v1, 0xE4(s3)
    addu v1, v1, s0
    b L00405550
    sw v0, 0xC(v1)
L004052AC:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x6890
    bnel v0, zero, L00405370
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    addiu v1, zero, 0x7
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addu v0, v0, s0
    daddu t0, s7, zero
    sw v1, 0x4(v0)
    daddu t1, s1, zero
    addiu t2, t2, 0x6730
    jal func_002A4E10
    daddu t3, zero, zero
    lw v1, 0xE4(s3)
    lui t2, 0x7F
    lui t3, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    addu v1, v1, s0
    daddu a3, s2, zero
    daddu t0, s7, zero
    daddu t1, s1, zero
    sw v0, 0x8(v1)
    addiu t2, t2, 0x68A0
    jal func_002A5A30
    addiu t3, t3, 0x68A8
    daddu a0, s5, zero
    jal func_004055F0
    daddu a1, v0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L00405364
    lw v0, 0xE4(s3)
    lw v0, 0xE4(s3)
    addu v0, v0, s0
    b L00405550
    sw zero, 0xC(v0)
L00405364:
    addu v0, v0, s0
    b L00405550
    sw v1, 0xC(v0)
L00405370:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x68B0
    bnel v0, zero, L00405434
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    addiu v1, zero, 0x8
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addu v0, v0, s0
    daddu t0, s7, zero
    sw v1, 0x4(v0)
    daddu t1, s1, zero
    addiu t2, t2, 0x68C0
    jal func_002A4E10
    daddu t3, zero, zero
    lw v1, 0xE4(s3)
    lui t2, 0x7F
    lui t3, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    addu v1, v1, s0
    daddu a3, s2, zero
    daddu t0, s7, zero
    daddu t1, s1, zero
    sw v0, 0x8(v1)
    addiu t2, t2, 0x68A0
    jal func_002A5A30
    addiu t3, t3, 0x68A8
    daddu a0, s5, zero
    jal func_004055F0
    daddu a1, v0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L00405428
    lw v0, 0xE4(s3)
    lw v0, 0xE4(s3)
    addu v0, v0, s0
    b L00405550
    sw zero, 0xC(v0)
L00405428:
    addu v0, v0, s0
    b L00405550
    sw v1, 0xC(v0)
L00405434:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x68C8
    bnel v0, zero, L0040549C
    lui a1, 0x7F
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    addiu v1, zero, 0x9
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addu v0, v0, s0
    daddu t0, s7, zero
    sw v1, 0x4(v0)
    daddu t1, s1, zero
    addiu t2, t2, 0x67C8
    jal func_002A4E10
    addiu t3, zero, 0x1
    lw v1, 0xE4(s3)
    addu v1, v1, s0
    b L00405550
    sw v0, 0x8(v1)
L0040549C:
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x68D8
    bnel v0, zero, L0040553C
    sll v1, s1, 2
    sll v0, s1, 2
    lui t2, 0x7F
    addu a0, v0, s1
    addiu v1, zero, 0xA
    lw v0, 0xE4(s3)
    sll s0, a0, 4
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    addu v0, v0, s0
    daddu t0, s7, zero
    sw v1, 0x4(v0)
    daddu t1, s1, zero
    addiu t2, t2, 0x68A8
    jal func_002A4390
    addiu t3, zero, 0x1
    lw a3, 0xE4(s3)
    lui v1, 0x3F80
    mtc1 v1, $f12
    lui t2, 0x7F
    daddu a0, s5, zero
    daddu a1, s4, zero
    addu v1, a3, s0
    daddu a2, s6, zero
    daddu a3, s2, zero
    sw v0, 0x8(v1)
    daddu t0, s7, zero
    daddu t1, s1, zero
    jal func_002A3DA0
    addiu t2, t2, 0x68E8
    lw v0, 0xE4(s3)
    addu v0, v0, s0
    b L00405550
    swc1 $f0, 0xC(v0)
L0040553C:
    lw v0, 0xE4(s3)
    addu v1, v1, s1
    sll s0, v1, 4
    addu v0, v0, s0
    sw zero, 0x4(v0)
L00405550:
    lui t2, 0x7F
    daddu a0, s5, zero
    mtc1 zero, $f12
    daddu a1, s4, zero
    daddu a2, s6, zero
    daddu a3, s2, zero
    daddu t0, s7, zero
    daddu t1, s1, zero
    jal func_002A3DA0
    addiu t2, t2, 0x6768
    lw v1, 0xE4(s3)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    swc1 $f0, 0x0(v1)
L00405588:
    lw v1, 0xE0(s3)
    slt v1, s1, v1
    bnel v1, zero, L00404D68
    lui t2, 0x7F
    addiu s2, s2, 0x1
L0040559C:
    addiu s3, s3, 0xE8
L004055A0:
    lw v1, 0x10(s5)
    slt v1, s2, v1
    bnel v1, zero, L004047A0
    lui t0, 0x7F
    addiu v1, zero, 0x1
    sw v1, 0xC(s5)
    ld ra, 0xA0(sp)
L004055BC:
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1E0
}
#pragma schedule on
/* CNutsEnemyLink_vfunc00 was func_00404660 (address 0x00404660); evidence: analysis/naming/names.csv */
