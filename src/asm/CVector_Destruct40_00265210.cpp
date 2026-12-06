/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000DB420(void);
extern "C" void func_001F9760(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void CVector_Destruct40(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    beqz s3, L0026574C
    sq s0, 0x0(sp)
    lui at, 0x800
    sltu at, s3, at
    beqz at, L0026527C
    nop
    lui v1, 0x7FF
    lw a0, 0x4(s5)
    ori v1, v1, 0xFFFF
    subu v1, v1, s3
    sltu at, v1, a0
    beql at, zero, L002652A0
    lw a1, 0x4(s5)
L0026527C:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x5980
    jal func_0067B560
    nop
    lw a1, 0x4(s5)
L002652A0:
    lw v1, 0x0(s5)
    addu a0, a1, s3
    sltu at, v1, a0
    bnel at, zero, L002654FC
    lw s0, 0x0(s5)
    lw v1, 0x8(s5)
    sll a0, a1, 5
    addu s0, v1, a0
    subu v1, s0, s4
    bgez v1, L002652D4
    sra s7, v1, 5
    addiu v1, v1, 0x1F
    sra s7, v1, 5
L002652D4:
    sltu at, s7, s3
    beql at, zero, L002653B8
    sll fp, s3, 5
    b L0026533C
    daddu s1, s0, zero
L002652E8:
    beql s1, zero, L0026532C
    lw v1, 0x4(s5)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    jal func_001F9760
    sw v0, 0xC(s1)
    lwc1 $f0, 0x10(s2)
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x14(s2)
    swc1 $f0, 0x14(s1)
    lbu v1, 0x18(s2)
    sb v1, 0x18(s1)
    lwc1 $f0, 0x1C(s2)
    swc1 $f0, 0x1C(s1)
    lw v1, 0x4(s5)
L0026532C:
    addiu s1, s1, 0x20
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L0026533C:
    sltu at, s7, s3
    bnez at, L002652E8
    nop
    b L002653A4
    daddu s6, s4, zero
L00265350:
    beql s1, zero, L00265394
    lw v1, 0x4(s5)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, s6, zero
    jal func_001F9760
    sw v0, 0xC(s1)
    lwc1 $f0, 0x10(s6)
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x14(s6)
    swc1 $f0, 0x14(s1)
    lbu v1, 0x18(s6)
    sb v1, 0x18(s1)
    lwc1 $f0, 0x1C(s6)
    swc1 $f0, 0x1C(s1)
    lw v1, 0x4(s5)
L00265394:
    addiu s6, s6, 0x20
    addiu s1, s1, 0x20
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002653A4:
    sltu v1, s6, s0
    bnez v1, L00265350
    nop
    b L002654A4
    nop
L002653B8:
    daddu s1, s0, zero
    b L00265418
    subu s6, s0, fp
L002653C4:
    beql s1, zero, L00265408
    lw v1, 0x4(s5)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, s6, zero
    jal func_001F9760
    sw v0, 0xC(s1)
    lwc1 $f0, 0x10(s6)
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x14(s6)
    swc1 $f0, 0x14(s1)
    lbu v1, 0x18(s6)
    sb v1, 0x18(s1)
    lwc1 $f0, 0x1C(s6)
    swc1 $f0, 0x1C(s1)
    lw v1, 0x4(s5)
L00265408:
    addiu s6, s6, 0x20
    addiu s1, s1, 0x20
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L00265418:
    sltu v1, s6, s0
    bnez v1, L002653C4
    nop
    subu v1, s7, s3
    sll a0, v1, 5
    subu v1, s0, a0
    sltu at, s2, v1
    bnel at, zero, L00265498
    addu s1, s4, a0
    sltu at, s2, s0
    beqz at, L0026544C
    nop
    addu s2, s2, fp
L0026544C:
    addu s1, s4, a0
    b L00265498
    nop
L00265458:
    addiu s0, s0, -0x20
    addiu a0, sp, 0xB0
    daddu a1, s0, zero
    jal func_000DB420
    daddu a2, s1, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    lwc1 $f0, 0x10(s1)
    swc1 $f0, 0x10(s0)
    lwc1 $f0, 0x14(s1)
    swc1 $f0, 0x14(s0)
    lbu v1, 0x18(s1)
    sb v1, 0x18(s0)
    lwc1 $f0, 0x1C(s1)
    swc1 $f0, 0x1C(s0)
L00265498:
    sltu at, s4, s1
    bnel at, zero, L00265458
    addiu s1, s1, -0x20
L002654A4:
    b L002654EC
    nop
L002654AC:
    daddu a1, s4, zero
    jal func_000DB420
    daddu a2, s2, zero
    lui v1, 0x85
    addiu s3, s3, -0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    lwc1 $f0, 0x10(s2)
    swc1 $f0, 0x10(s4)
    lwc1 $f0, 0x14(s2)
    swc1 $f0, 0x14(s4)
    lbu v1, 0x18(s2)
    sb v1, 0x18(s4)
    lwc1 $f0, 0x1C(s2)
    swc1 $f0, 0x1C(s4)
    addiu s4, s4, 0x20
L002654EC:
    bnel s3, zero, L002654AC
    addiu a0, sp, 0xA0
    b L00265750
    ld ra, 0x90(sp)
L002654FC:
    sw zero, 0xC0(sp)
    sw zero, 0xC4(sp)
    beqz s0, L00265514
    sw zero, 0xC8(sp)
    b L0026551C
    lui v0, 0x7FF
L00265514:
    addiu s0, zero, 0x1
    lui v0, 0x7FF
L0026551C:
    b L00265538
    ori v0, v0, 0xFFFF
L00265524:
    ori at, at, 0xFFFF
    sltu at, s0, at
    beql at, zero, L00265538
    daddu s0, v0, zero
    sll s0, s0, 1
L00265538:
    sltu at, s0, a0
    bnel at, zero, L00265524
    lui at, 0x3FF
    jal func_000D6BD0
    sll a0, s0, 5
    daddu s1, v0, zero
    bnel s1, zero, L0026557C
    sw s0, 0xC0(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x5960
    jal func_0067B560
    nop
    sw s0, 0xC0(sp)
L0026557C:
    lw v1, 0x4(s5)
    lw s0, 0x8(s5)
    sw s1, 0xC8(sp)
    sll v1, v1, 5
    b L002655E8
    addu s6, s0, v1
L00265594:
    beql s1, zero, L002655D8
    lw v1, 0xC4(sp)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_001F9760
    sw v0, 0xC(s1)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x14(s1)
    lbu v1, 0x18(s0)
    sb v1, 0x18(s1)
    lwc1 $f0, 0x1C(s0)
    swc1 $f0, 0x1C(s1)
    lw v1, 0xC4(sp)
L002655D8:
    addiu s0, s0, 0x20
    addiu s1, s1, 0x20
    addiu v1, v1, 0x1
    sw v1, 0xC4(sp)
L002655E8:
    sltu v1, s0, s4
    bnez v1, L00265594
    nop
    b L00265650
    nop
L002655FC:
    beql s1, zero, L00265640
    lw v1, 0xC4(sp)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    jal func_001F9760
    sw v0, 0xC(s1)
    lwc1 $f0, 0x10(s2)
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x14(s2)
    swc1 $f0, 0x14(s1)
    lbu v1, 0x18(s2)
    sb v1, 0x18(s1)
    lwc1 $f0, 0x1C(s2)
    swc1 $f0, 0x1C(s1)
    lw v1, 0xC4(sp)
L00265640:
    addiu s1, s1, 0x20
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0xC4(sp)
L00265650:
    bnez s3, L002655FC
    nop
    b L002656B8
    sltu v1, s0, s6
L00265660:
    beql s1, zero, L002656A4
    lw v1, 0xC4(sp)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_001F9760
    sw v0, 0xC(s1)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x14(s1)
    lbu v1, 0x18(s0)
    sb v1, 0x18(s1)
    lwc1 $f0, 0x1C(s0)
    swc1 $f0, 0x1C(s1)
    lw v1, 0xC4(sp)
L002656A4:
    addiu s0, s0, 0x20
    addiu s1, s1, 0x20
    addiu v1, v1, 0x1
    sw v1, 0xC4(sp)
    sltu v1, s0, s6
L002656B8:
    bnez v1, L00265660
    nop
    addiu v1, sp, 0xC0
    beql v1, s5, L00265700
    lw a0, 0xC4(sp)
    lw a2, 0xC0(sp)
    lw v1, 0x0(s5)
    lw a1, 0xC8(sp)
    lw a0, 0xC4(sp)
    sw v1, 0xC0(sp)
    sw a2, 0x0(s5)
    lw v1, 0x8(s5)
    sw v1, 0xC8(sp)
    sw a1, 0x8(s5)
    lw v1, 0x4(s5)
    sw a0, 0x4(s5)
    sw v1, 0xC4(sp)
    lw a0, 0xC4(sp)
L00265700:
    lui v1, 0x85
    lw a1, 0xC8(sp)
    addiu v1, v1, -0x5D40
    sll a0, a0, 5
    b L0026572C
    addu a0, a1, a0
L00265718:
    beql a0, zero, L00265730
    sltu at, a1, a0
    beqz a0, L0026572C
    nop
    sw v1, 0xC(a0)
L0026572C:
    sltu at, a1, a0
L00265730:
    bnel at, zero, L00265718
    addiu a0, a0, -0x20
    lw a0, 0xC8(sp)
    beqz a0, L0026574C
    sw zero, 0xC4(sp)
    jal func_000D6BF0
    nop
L0026574C:
    ld ra, 0x90(sp)
L00265750:
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on
/* CVector_Destruct40 was func_00265210 (address 0x00265210); evidence: analysis/naming/names.csv */
