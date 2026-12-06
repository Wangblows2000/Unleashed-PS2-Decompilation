/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_002371F0(void);
extern "C" void func_00237260(void);
extern "C" void std_basic_ios_char_std_char_traits_char_Destruct(void);
extern "C" void func_002CFBE0(void);
extern "C" void std_basic_ostream_char_std_char_traits_char_Destruct2(void);
extern "C" void func_002CFD40(void);
extern "C" void func_002CFDB0(void);
extern "C" void func_002CFDD0(void);
extern "C" void func_002CFE00(void);
extern "C" void func_002CFE10(void);
extern "C" void boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Construct(void);
extern "C" void func_002CFF30(void);
extern "C" void std_basic_ios_char_std_char_traits_char_Construct(void);
extern "C" void func_002D0120(void);
extern "C" void func_002D0260(void);
extern "C" void func_002D04D0(void);
extern "C" void func_002D04E0(void);
extern "C" void func_002D11E0(void);
extern "C" void std_basic_ostream_char_std_char_traits_char_Construct(void);
extern "C" void func_002D1C50(void);
extern "C" void func_002D1CE0(void);
#pragma schedule off
extern "C" asm void func_002CF420(void) {
    addiu sp, sp, -0x1B0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    addiu a0, sp, 0x118
    sq s0, 0x0(sp)
    daddu s2, a1, zero
    sw a0, 0x108(sp)
    jal std_basic_ios_char_std_char_traits_char_Construct
    addiu s0, sp, 0x100
    jal func_000D6BD0
    addiu a0, zero, 0x24
    daddu s1, v0, zero
    beql s1, zero, L002CF498
    daddu a1, s1, zero
    addiu a0, zero, 0x8
    jal func_002CFF30
    addiu a1, zero, 0x10
    daddu a0, s1, zero
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Construct
    daddu a1, v0, zero
    daddu s1, v0, zero
    daddu a1, s1, zero
L002CF498:
    jal func_002CFE10
    daddu a0, s0, zero
    jal func_002CFE00
    daddu a0, s0, zero
    daddu a2, v0, zero
    addiu a0, s0, 0x8
    jal std_basic_ostream_char_std_char_traits_char_Construct
    daddu a1, zero, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x2F10
    lui a1, 0x85
    addiu v0, v0, 0x2F18
    sw v1, 0x10(s0)
    sw v0, 0xC(s0)
    addiu a1, a1, 0x2F28
    lw v1, 0x8(s0)
    addiu v0, s0, 0x18
    addiu a0, sp, 0x100
    sw a1, 0x0(v1)
    lw v1, 0x8(s0)
    subu v0, v0, v1
    jal func_002D04D0
    sw v0, 0x48(v1)
    lbu a3, 0x34(s3)
    daddu a0, s2, zero
    addiu a1, zero, 0x25
    addiu a2, sp, 0x100
    daddiu fp, zero, 0x1
    jal func_002D0260
    addiu s1, zero, -0x1
    daddu a1, v0, zero
    jal func_002D1CE0
    daddu a0, s3, zero
    daddu s6, zero, zero
    daddu s0, zero, zero
    daddu s4, zero, zero
    sb zero, 0xA0(sp)
    b L002CF738
    daddu s5, zero, zero
L002CF538:
    bnel s5, zero, L002CF548
    addiu a0, s5, -0x1
    b L002CF560
    addiu a0, s3, 0x28
L002CF548:
    lw v0, 0x8(s3)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu a0, v0, 0x10
L002CF560:
    lw v0, 0x0(s2)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    andi a2, v0, 0xFF
    beql a2, zero, L002CF580
    lw v0, 0x8(s2)
    addiu v0, s2, 0x1
L002CF580:
    beqz a2, L002CF590
    addu a1, v0, s4
    b L002CF594
    addiu v0, s2, 0x1
L002CF590:
    lw v0, 0x8(s2)
L002CF594:
    addu v1, v0, s4
    lb v0, 0x0(a1)
    lb v1, 0x1(v1)
    bne v1, v0, L002CF5F4
    nop
    beql a2, zero, L002CF5B4
    lw a1, 0x8(s2)
    addiu a1, s2, 0x1
L002CF5B4:
    lw v0, 0x0(s2)
    addiu v1, s4, 0x1
    andi v0, v0, 0x1
    beqz v0, L002CF5D0
    addu v1, a1, v1
    b L002CF5D4
    lw v0, 0x8(s2)
L002CF5D0:
    addiu v0, s2, 0x1
L002CF5D4:
    dsll32 a2, v1, 0
    addu a1, v0, s0
    dsra32 a2, a2, 0
    jal func_002D04E0
    daddu a3, zero, zero
    addiu s4, s4, 0x2
    b L002CF738
    daddu s0, s4, zero
L002CF5F4:
    beql s4, s0, L002CF638
    lw v0, 0x0(s2)
    beql a2, zero, L002CF608
    lw v0, 0x8(s2)
    addiu v0, s2, 0x1
L002CF608:
    addu v1, v0, s4
    lw v0, 0x0(s2)
    andi v0, v0, 0x1
    beql v0, zero, L002CF620
    addiu v0, s2, 0x1
    lw v0, 0x8(s2)
L002CF620:
    dsll32 a2, v1, 0
    addu a1, v0, s0
    dsra32 a2, a2, 0
    jal func_002D04E0
    daddu a3, zero, zero
    lw v0, 0x0(s2)
L002CF638:
    andi v0, v0, 0x1
    beql v0, zero, L002CF648
    addiu v1, s2, 0x1
    lw v1, 0x8(s2)
L002CF648:
    addiu v0, s4, 0x1
    addu v0, v1, v0
    sw v0, 0x1AC(sp)
    lw v0, 0x0(s2)
    andi v0, v0, 0x1
    bnel v0, zero, L002CF678
    lw v1, 0x8(s2)
    lbu v0, 0x0(s2)
    addiu v1, s2, 0x1
    dsll32 v0, v0, 24
    b L002CF67C
    dsrl32 v0, v0, 25
L002CF678:
    lw v0, 0x4(s2)
L002CF67C:
    addu v0, v1, v0
    addiu t0, s4, 0x1
    sw v0, 0x1A8(sp)
    addiu a0, sp, 0x1AC
    sll v0, s5, 2
    lbu t1, 0x34(s3)
    addu v1, v0, s5
    addiu a1, sp, 0x1A8
    lw v0, 0x8(s3)
    sll s7, v1, 4
    addiu a3, sp, 0x100
    jal func_002D11E0
    addu a2, v0, s7
    andi a0, v0, 0xFF
    lw v0, 0x0(s2)
    andi v0, v0, 0x1
    beql v0, zero, L002CF6C8
    addiu v1, s2, 0x1
    lw v1, 0x8(s2)
L002CF6C8:
    lw v0, 0x1AC(sp)
    beqz a0, L002CF738
    subu s4, v0, v1
    lw v0, 0x8(s3)
    daddu s0, s4, zero
    jal func_002D0120
    addu a0, v0, s7
    lw v1, 0x8(s3)
    addiu v0, zero, -0x3
    addu v1, v1, s7
    lw v1, 0x0(v1)
    beql v1, v0, L002CF73C
    daddu a2, s4, zero
    addiu v0, zero, -0x1
    bnel v1, v0, L002CF710
    addiu v0, zero, -0x2
    b L002CF730
    daddu fp, zero, zero
L002CF710:
    bnel v1, v0, L002CF724
    slt at, s1, v1
    daddiu v0, zero, 0x1
    b L002CF730
    sb v0, 0xA0(sp)
L002CF724:
    beql at, zero, L002CF734
    addiu s6, s6, 0x1
    daddu s1, v1, zero
L002CF730:
    addiu s6, s6, 0x1
L002CF734:
    addiu s5, s5, 0x1
L002CF738:
    daddu a2, s4, zero
L002CF73C:
    daddu a0, s2, zero
    jal func_002371F0
    addiu a1, zero, 0x25
    daddu s4, v0, zero
    addiu v0, zero, -0x1
    bne s4, v0, L002CF538
    nop
    bnel s5, zero, L002CF768
    addiu a0, s5, -0x1
    b L002CF780
    addiu a0, s3, 0x28
L002CF768:
    lw v0, 0x8(s3)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu a0, v0, 0x10
L002CF780:
    lw v0, 0x0(s2)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    andi a1, v0, 0xFF
    beql a1, zero, L002CF7A8
    lw v1, 0x4(s2)
    lbu v0, 0x0(s2)
    dsll32 v0, v0, 24
    dsrl32 v1, v0, 25
L002CF7A8:
    beql a1, zero, L002CF7B4
    lw v0, 0x8(s2)
    addiu v0, s2, 0x1
L002CF7B4:
    addu v1, v0, v1
    lw v0, 0x0(s2)
    andi v0, v0, 0x1
    beql v0, zero, L002CF7CC
    addiu v0, s2, 0x1
    lw v0, 0x8(s2)
L002CF7CC:
    dsll32 a2, v1, 0
    addu a1, v0, s0
    dsra32 a2, a2, 0
    jal func_002D04E0
    daddu a3, zero, zero
    bnel fp, zero, L002CF874
    addiu a0, sp, 0x100
    bltzl s1, L002CF82C
    daddu a2, zero, zero
    lbu v0, 0x34(s3)
    andi v0, v0, 0x1
    beqz v0, L002CF828
    nop
    lui v0, 0x85
    addiu a0, sp, 0x168
    addiu v0, v0, 0x2F00
    sw s1, 0x16C(sp)
    sw v0, 0x168(sp)
    jal func_000D15C0
    sw zero, 0x170(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x168(sp)
L002CF828:
    daddu a2, zero, zero
L002CF82C:
    daddu a1, zero, zero
    b L002CF860
    addiu v1, zero, -0x1
L002CF838:
    lw v0, 0x8(s3)
    addu a0, a0, a1
    sll a0, a0, 4
    addu a0, v0, a0
    lw v0, 0x0(a0)
    bnel v0, v1, L002CF860
    addiu a1, a1, 0x1
    sw a2, 0x0(a0)
    addiu a2, a2, 0x1
    addiu a1, a1, 0x1
L002CF860:
    slt v0, a1, s6
    bnel v0, zero, L002CF838
    sll a0, a1, 2
    addiu s1, a2, -0x1
    addiu a0, sp, 0x100
L002CF874:
    jal func_002D04D0
    nop
    addiu v0, zero, -0x1
    addiu a0, sp, 0xB4
    sw v0, 0xB0(sp)
    jal func_00237260
    addiu s0, sp, 0xB0
    jal func_00237260
    addiu a0, sp, 0xC0
    addiu a0, s0, 0x20
    jal func_002CFDD0
    addiu a1, zero, 0x20
    jal func_002CFDB0
    nop
    sd v0, 0xF0(sp)
    daddu a1, s6, zero
    daddu a0, s3, zero
    daddu a2, s0, zero
    jal func_002D1C50
    sw zero, 0xF8(sp)
    addiu a0, sp, 0xD0
    jal func_002CFD40
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB4
    jal func_000D2760
    addiu a1, zero, -0x1
    lbu v0, 0xA0(sp)
    beql v0, zero, L002CF904
    addiu v0, s1, 0x1
    lw v0, 0x18(s3)
    ori v0, v0, 0x4
    sw v0, 0x18(s3)
    addiu v0, s1, 0x1
L002CF904:
    beqz fp, L002CF91C
    sw v0, 0x20(s3)
    lw v0, 0x18(s3)
    ori v0, v0, 0x1
    b L002CF92C
    sw v0, 0x18(s3)
L002CF91C:
    lw v1, 0x18(s3)
    addiu v0, zero, -0x2
    and v0, v1, v0
    sw v0, 0x18(s3)
L002CF92C:
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x2F10
    addiu v0, v0, 0x2F18
    sw v1, 0x110(sp)
    lui a2, 0x85
    lw v1, 0x108(sp)
    addiu a2, a2, 0x2F28
    sw v0, 0x10C(sp)
    addiu a0, sp, 0x108
    addiu v0, sp, 0x118
    daddu a1, zero, zero
    sw a2, 0x0(v1)
    lw v1, 0x108(sp)
    subu v0, v0, v1
    jal std_basic_ostream_char_std_char_traits_char_Destruct2
    sw v0, 0x48(v1)
    addiu a0, sp, 0x100
    jal func_002CFBE0
    daddu a1, zero, zero
    addiu a0, sp, 0x118
    jal std_basic_ios_char_std_char_traits_char_Destruct
    daddu a1, zero, zero
    daddu v0, s3, zero
    ld ra, 0x90(sp)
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
    addiu sp, sp, 0x1B0
}
#pragma schedule on

