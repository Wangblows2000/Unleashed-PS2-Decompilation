/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void BasicString_AssignCStr(void);
extern "C" void func_000FEAD0(void);
extern "C" void func_00100740(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_call(void);
extern "C" void func_001F46B0(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5C00(void);
extern "C" void func_002173B0(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_00219270(void);
extern "C" void func_002194A0(void);
extern "C" void BasicString_Concat(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002B9660(void);
extern "C" void func_002B99D0(void);
extern "C" void func_002B99E0(void);
extern "C" void func_002C8120(void);
extern "C" void func_002CA680(void);
extern "C" void func_002CA6E0(void);
extern "C" void std_basic_streambuf_char_std_char_traits_char_Destruct(void);
extern "C" void func_002CA7B0(void);
extern "C" void func_002CA810(void);
extern "C" void func_002CA990(void);
extern "C" void func_002CAC80(void);
extern "C" void func_002CB7E0(void);
extern "C" void func_002CB880(void);
extern "C" void func_002CD140(void);
extern "C" void func_002CD550(void);
extern "C" void func_002CDA70(void);
extern "C" void boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2130(void);
extern "C" void func_002E24E0(void);
extern "C" void func_002E4C90(void);
extern "C" void func_002E4DA0(void);
extern "C" void func_002E4EB0(void);
extern "C" void func_002E4ED0(void);
extern "C" void func_0030A580(void);
extern "C" void func_0030A630(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_002C8350(void) {
    addiu sp, sp, -0x8F0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    swc1 $f12, 0x124(a0)
    lb v0, -0x4CFC(gp)
    bnez v0, L002C83B8
    daddu s4, a0, zero
    lui a0, 0x88
    lui a1, 0x7D
    addiu a0, a0, 0x5AB0
    jal func_000DCC90
    addiu a1, a1, -0x1878
    lui a0, 0x88
    lui a1, 0xD
    lui a2, 0x88
    addiu a0, a0, 0x5AB0
    addiu a1, a1, 0x2760
    jal func_00539F80
    addiu a2, a2, 0x5AA0
    addiu v0, zero, 0x1
    sb v0, -0x4CFC(gp)
L002C83B8:
    lui a1, 0x7D
    addiu a0, sp, 0x850
    jal func_000DCC90
    addiu a1, a1, -0x1870
    lw a1, 0x8(s4)
    addiu a0, sp, 0x8EC
    jal func_002E4DA0
    addiu a2, sp, 0x850
    addiu a0, sp, 0x850
    jal func_000D2760
    addiu a1, zero, -0x1
    lhu a0, 0x3C(s4)
    addiu v1, zero, 0x2DE
    beq a0, v1, L002CA56C
    addiu v0, zero, 0x1
    addiu v1, zero, 0x2CD
    beql a0, v1, L002CA478
    dsll32 v0, v0, 24
    addiu v1, zero, 0x2B7
    beql a0, v1, L002CA200
    dsll32 v0, v0, 24
    addiu v1, zero, 0x298
    beql a0, v1, L002C9F08
    dsll32 v0, v0, 24
    addiu v1, zero, 0x268
    beql a0, v1, L002C9BC0
    dsll32 v0, v0, 24
    addiu v1, zero, 0x1F8
    beql a0, v1, L002C92E8
    dsll32 v0, v0, 24
    addiu v1, zero, 0x1C1
    beql a0, v1, L002C8E9C
    dsll32 v0, v0, 24
    addiu v1, zero, 0x187
    beql a0, v1, L002C8B0C
    dsll32 v0, v0, 24
    addiu v1, zero, 0x17D
    beql a0, v1, L002C8A84
    dsll32 v0, v0, 24
    addiu v1, zero, 0x161
    beql a0, v1, L002C8850
    dsll32 v0, v0, 24
    addiu v1, zero, 0x148
    beql a0, v1, L002C8690
    dsll32 v0, v0, 24
    addiu v1, zero, 0xE7
    beql a0, v1, L002C864C
    dsll32 v0, v0, 24
    addiu v1, zero, 0xDD
    beql a0, v1, L002C84CC
    dsll32 v0, v0, 24
    beql a0, zero, L002C8494
    addiu v0, zero, -0x1
    b L002CA594
    addiu a0, sp, 0x8EC
L002C8494:
    lui a1, 0x7D
    sw v0, 0xE0(s4)
    addiu a0, s4, 0x118
    sb zero, 0x130(s4)
    addiu a1, a1, -0x1858
    sb zero, 0x131(s4)
    sb zero, 0x132(s4)
    jal BasicString_AssignCStr
    sb zero, 0xEC(s4)
    b L002C84F0
    lw a0, 0x8(s4)
L002C84C0:
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C84CC:
    dsra32 v0, v0, 24
    bnez v0, L002C84EC
    nop
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C84EC:
    lw a0, 0x8(s4)
L002C84F0:
    jal func_002E4ED0
    addiu a1, zero, 0xB
    beql v0, zero, L002C84C0
    addiu v1, zero, 0xDD
    lui a1, 0x7D
    addiu a0, sp, 0x840
    jal func_000DCC90
    addiu a1, a1, -0x1850
    addiu a0, sp, 0x8E0
    addiu a1, sp, 0x8EC
    jal func_002E24E0
    addiu a2, sp, 0x840
    jal func_002E2130
    addiu a0, sp, 0x8E0
    lui a3, 0x7D
    daddu a2, v0, zero
    addiu a0, sp, 0x830
    addiu a1, s4, 0x40
    jal func_0030A580
    addiu a3, a3, -0x1850
    addiu a0, sp, 0x830
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x8E0
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x840
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002C8120
    daddu a0, s4, zero
    addiu a0, sp, 0x820
    jal func_0030A630
    addiu a1, s4, 0x40
    addiu a0, sp, 0x820
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x4D4
L002C8588:
    jal SquirrelObject_Construct
    addiu s0, sp, 0x4D0
    jal SquirrelObject_Construct
    addiu a0, sp, 0x4E0
    lw v0, -0x5000(gp)
    jal func_001F5C00
    sw v0, 0x4D0(sp)
    daddu a1, v0, zero
    jal SquirrelObject_OperatorAssign
    addiu a0, s0, 0x4
    lui a2, 0x7D
    addiu a0, sp, 0x518
    addiu a1, s0, 0x4
    jal func_001F5340
    addiu a2, a2, -0x1840
    addiu a0, s0, 0x10
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x518
    addiu a0, sp, 0x518
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x4E4(sp)
    ldl a1, 0x4EB(sp)
    jal sq_pushobject
    lw a0, 0x4D0(sp)
    ld a1, 0x4D8(sp)
    jal sq_pushobject
    lw a0, 0x4D0(sp)
    lw a0, 0x4D0(sp)
    addiu a1, zero, 0x1
    daddu a2, a1, zero
    jal sq_call
    daddu a3, a1, zero
    daddu v0, zero, zero
    lw a1, 0x4D0(sp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal func_001F46B0
    dsra32 a0, a0, 24
    addiu a0, sp, 0x4E0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x4D4
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu v1, zero, 0xE7
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C864C:
    dsra32 v0, v0, 24
    bnel v0, zero, L002C8588
    addiu a0, sp, 0x4D4
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C866C:
    addiu a0, s4, 0x84
    jal func_002173B0
    addiu a1, a1, -0x1838
    bnel v0, zero, L002C86B0
    lui a2, 0x7D
    addiu v1, zero, 0x148
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C8690:
    dsra32 v0, v0, 24
    bnel v0, zero, L002C866C
    lui a1, 0x7D
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C86B0:
    lui a3, 0x7D
    addiu a0, sp, 0x818
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1838
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x818
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x818(sp)
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x810
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1820
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x810
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x810(sp)
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x808
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1810
    addiu a3, a3, -0x1800
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x808
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x808(sp)
L002C8754:
    b L002C87FC
    daddu s0, zero, zero
L002C875C:
    addiu a0, sp, 0x7F8
    jal func_000DCC90
    addiu a1, a1, -0x17F0
    addiu a0, sp, 0x7E8
    addiu a1, sp, 0x7F8
    jal BasicString_Concat
    addiu a2, s4, 0x118
    lw v0, 0x7E8(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C878C
    addiu a3, sp, 0x7E9
    lw a3, 0x7F0(sp)
L002C878C:
    sll v1, s0, 2
    lw v0, 0xDC(s4)
    addu v1, v1, s0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C87B8
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002C87B8:
    addiu a0, sp, 0x7E0
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x7E0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x7E0(sp)
    addiu a0, sp, 0x7E8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x7F8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
L002C87FC:
    lw v0, 0xD8(s4)
    sltu v0, s0, v0
    bnel v0, zero, L002C875C
    lui a1, 0x7D
    lw v0, 0xDC(s4)
L002C8810:
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C8828
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L002C8828:
    jal func_002173B0
    addiu a0, s4, 0x84
    bnel v0, zero, L002C8910
    daddu s0, zero, zero
    jal func_002CAC80
    daddu a0, s4, zero
    addiu v1, zero, 0x161
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C8850:
    dsra32 v0, v0, 24
    bnel v0, zero, L002C8810
    lw v0, 0xDC(s4)
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C8870:
    addiu a0, sp, 0x7D0
    jal func_000DCC90
    addiu a1, a1, -0x17E8
    addiu a0, sp, 0x7C0
    addiu a1, sp, 0x7D0
    jal BasicString_Concat
    addiu a2, s4, 0x118
    lw v0, 0x7C0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C88A0
    addiu a3, sp, 0x7C1
    lw a3, 0x7C8(sp)
L002C88A0:
    sll v1, s0, 2
    lw v0, 0xDC(s4)
    addu v1, v1, s0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C88CC
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002C88CC:
    addiu a0, sp, 0x7B8
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x7B8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x7B8(sp)
    addiu a0, sp, 0x7C0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x7D0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
L002C8910:
    lw v0, 0xD8(s4)
    sltu v0, s0, v0
    bnel v0, zero, L002C8870
    lui a1, 0x7D
    lw a0, 0xD0(s4)
    jal func_002B99D0
    daddu a1, zero, zero
    lw a0, 0xD0(s4)
    lui a1, 0x7D
    jal func_002B9660
    addiu a1, a1, -0x17E0
    lw v1, 0xE0(s4)
L002C8940:
    addiu v0, zero, -0x1
    beql v1, v0, L002C8964
    lw v0, 0x4(s4)
    lw v0, 0x4(s4)
    lw v0, 0x8(v0)
    andi v0, v0, 0x1
    bnel v0, zero, L002C8B30
    lw a0, 0xD0(s4)
    lw v0, 0x4(s4)
L002C8964:
    lw v1, 0x8(v0)
    andi v0, v1, 0x2
    beql v0, zero, L002C8988
    andi v0, v1, 0x100
    addiu v1, zero, 0x1
    addiu v0, zero, -0x1
    sb v1, 0x130(s4)
    b L002C8B2C
    sw v0, 0xE0(s4)
L002C8988:
    beql v0, zero, L002C8AE4
    daddu a0, s4, zero
    b L002C8A38
    daddu s0, zero, zero
L002C8998:
    addiu a0, sp, 0x7A8
    jal func_000DCC90
    addiu a1, a1, -0x17C8
    addiu a0, sp, 0x798
    addiu a1, sp, 0x7A8
    jal BasicString_Concat
    addiu a2, s4, 0x118
    lw v0, 0x798(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C89C8
    addiu a3, sp, 0x799
    lw a3, 0x7A0(sp)
L002C89C8:
    sll v1, s0, 2
    lw v0, 0xDC(s4)
    addu v1, v1, s0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C89F4
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002C89F4:
    addiu a0, sp, 0x790
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x790
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x790(sp)
    addiu a0, sp, 0x798
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x7A8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
L002C8A38:
    lw v0, 0xD8(s4)
    sltu v0, s0, v0
    bnel v0, zero, L002C8998
    lui a1, 0x7D
    lw v0, 0xDC(s4)
L002C8A4C:
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C8A64
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L002C8A64:
    jal func_002173B0
    addiu a0, s4, 0x84
    bnel v0, zero, L002C8AA4
    lui a1, 0x7D
    addiu v1, zero, 0x17D
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C8A84:
    dsra32 v0, v0, 24
    bnel v0, zero, L002C8A4C
    lw v0, 0xDC(s4)
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C8AA4:
    addiu a0, s4, 0x118
    jal func_00100740
    addiu a1, a1, -0x17C0
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    beql v0, zero, L002C8ACC
    lui a1, 0x7D
    lui a1, 0x7D
    b L002C8AD0
    addiu a1, a1, -0x1858
L002C8ACC:
    addiu a1, a1, -0x17C0
L002C8AD0:
    jal BasicString_AssignCStr
    addiu a0, s4, 0x118
    addiu v0, zero, -0x1
    b L002C8754
    sw v0, 0xE0(s4)
L002C8AE4:
    jal func_002CA810
    nop
    jal func_002CA990
    daddu a0, s4, zero
    jal func_002CAC80
    daddu a0, s4, zero
    addiu v1, zero, 0x187
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C8B0C:
    dsra32 v0, v0, 24
    bnel v0, zero, L002C8940
    lw v1, 0xE0(s4)
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C8B2C:
    lw a0, 0xD0(s4)
L002C8B30:
    jal func_002B99D0
    addiu a1, zero, 0x1
    jal func_002CD550
    addiu a0, s4, 0xFC
    sw zero, 0x8E8(sp)
    addiu a0, s4, 0xFC
    lw v1, 0x100(s4)
    addiu a2, zero, 0x1
    lw v0, 0x104(s4)
    addiu a3, sp, 0x8E8
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu a2, zero, 0x1
    addiu a0, s4, 0xFC
    sw a2, 0x8E8(sp)
    addiu a3, sp, 0x8E8
    lw v1, 0x100(s4)
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu v0, zero, 0x2
    addiu a0, s4, 0xFC
    sw v0, 0x8E8(sp)
    addiu a2, zero, 0x1
    lw v1, 0x100(s4)
    addiu a3, sp, 0x8E8
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu v0, zero, 0x3
    addiu a0, s4, 0xFC
    sw v0, 0x8E8(sp)
    addiu a2, zero, 0x1
    lw v1, 0x100(s4)
    addiu a3, sp, 0x8E8
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu v0, zero, 0x4
    addiu a0, s4, 0xFC
    sw v0, 0x8E8(sp)
    addiu a2, zero, 0x1
    lw v1, 0x100(s4)
    addiu a3, sp, 0x8E8
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu v0, zero, 0x5
    addiu a0, s4, 0xFC
    sw v0, 0x8E8(sp)
    addiu a2, zero, 0x1
    lw v1, 0x100(s4)
    addiu a3, sp, 0x8E8
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu v0, zero, 0x6
    addiu a0, s4, 0xFC
    sw v0, 0x8E8(sp)
    addiu a2, zero, 0x1
    lw v1, 0x100(s4)
    addiu a3, sp, 0x8E8
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu v0, zero, 0x7
    addiu a0, s4, 0xFC
    sw v0, 0x8E8(sp)
    addiu a2, zero, 0x1
    lw v1, 0x100(s4)
    addiu a3, sp, 0x8E8
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu v0, zero, 0x8
    addiu a0, s4, 0xFC
    sw v0, 0x8E8(sp)
    addiu a2, zero, 0x1
    lw v1, 0x100(s4)
    addiu a3, sp, 0x8E8
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    addiu v0, zero, 0x9
    addiu a0, s4, 0xFC
    sw v0, 0x8E8(sp)
    addiu a2, zero, 0x1
    lw v1, 0x100(s4)
    addiu a3, sp, 0x8E8
    lw v0, 0x104(s4)
    sll v1, v1, 2
    jal func_002CD140
    addu a1, v0, v1
    lw a0, 0xE0(s4)
    bltzl a0, L002C8E78
    daddu s0, zero, zero
    sll v1, a0, 2
    lw v0, 0xDC(s4)
    addu v1, v1, a0
    sll v1, v1, 4
    addiu a0, s4, 0xF0
    addu v0, v0, v1
    jal func_000FEAD0
    addiu a1, v0, 0x3C
    lui a1, 0x7D
    addiu a0, sp, 0x460
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x17B0
    addiu a0, sp, 0x460
    jal func_002CB880
    addiu a1, s4, 0xF0
    daddu a0, v0, zero
    jal func_002CB880
    addiu a1, s4, 0x30
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x780
    lw v0, 0x780(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C8D3C
    addiu a1, sp, 0x781
    lw a1, 0x788(sp)
L002C8D3C:
    jal func_000DCC90
    addiu a0, sp, 0x770
    lw a1, 0x8(s4)
    addiu a0, sp, 0x8E4
    jal func_002E4C90
    addiu a2, sp, 0x770
    addiu a0, sp, 0x770
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x780
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x4BC
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x498
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x488
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x46C
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x460
    jal func_002CA680
    addiu a1, zero, -0x1
    lw a0, 0x8(s4)
    jal func_002E4ED0
    addiu a1, zero, 0xB
    addiu a0, sp, 0x8E4
    jal func_002E1CD0
    addiu a1, zero, -0x1
    daddu s0, zero, zero
    b L002C8E78
    nop
L002C8DCC:
    beql v0, s0, L002C8E78
    addiu s0, s0, 0x1
    lui a1, 0x7D
    addiu a0, sp, 0x760
    jal func_000DCC90
    addiu a1, a1, -0x17C8
    addiu a0, sp, 0x750
    addiu a1, sp, 0x760
    jal BasicString_Concat
    addiu a2, s4, 0x118
    lw v0, 0x750(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C8E08
    addiu a3, sp, 0x751
    lw a3, 0x758(sp)
L002C8E08:
    sll v1, s0, 2
    lw v0, 0xDC(s4)
    addu v1, v1, s0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C8E34
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002C8E34:
    addiu a0, sp, 0x748
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x748
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x748(sp)
    addiu a0, sp, 0x750
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x760
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
L002C8E78:
    lw v0, 0xD8(s4)
    sltu v0, s0, v0
    bnel v0, zero, L002C8DCC
    lw v0, 0xE0(s4)
    b L002C8EC4
    sw zero, 0x50(s4)
L002C8E90:
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C8E9C:
    dsra32 v0, v0, 24
    bnel v0, zero, L002C8EBC
    lw v0, 0x50(s4)
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C8EBC:
    addiu v0, v0, 0x1
    sw v0, 0x50(s4)
L002C8EC4:
    lw v0, 0x50(s4)
    slti v0, v0, 0x14
    bnel v0, zero, L002C8E90
    addiu v1, zero, 0x1C1
    lbu v1, 0x130(s4)
    bnez v1, L002CA4C4
    nop
    lbu v0, 0xEC(s4)
L002C8EE4:
    beql v0, zero, L002C8F94
    sb zero, 0xEC(s4)
    lui a1, 0x7D
    addiu a0, sp, 0x738
    jal func_000DCC90
    addiu a1, a1, -0x17F0
    addiu a0, sp, 0x728
    addiu a1, sp, 0x738
    jal BasicString_Concat
    addiu a2, s4, 0x118
    lw v0, 0x728(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C8F20
    addiu a3, sp, 0x729
    lw a3, 0x730(sp)
L002C8F20:
    lw a0, 0xE0(s4)
    lw v0, 0xDC(s4)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C8F50
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002C8F50:
    addiu a0, sp, 0x720
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x720
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x720(sp)
    addiu a0, sp, 0x728
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x738
    jal func_000D2760
    addiu a1, zero, -0x1
    sb zero, 0xEC(s4)
L002C8F94:
    lw a0, 0xD0(s4)
    jal func_002B99D0
    daddu a1, zero, zero
    lw a0, 0xD0(s4)
    lui a1, 0x7D
    jal func_002B9660
    addiu a1, a1, -0x1780
    lui a1, 0x7D
    sw zero, 0xE4(s4)
    addiu a0, sp, 0x710
    addiu a1, a1, -0x1770
    jal func_000DCC90
    sw zero, 0xE8(s4)
    lui a2, 0x88
    addiu a0, sp, 0x700
    addiu a1, sp, 0x710
    jal BasicString_Concat
    addiu a2, a2, 0x5AB0
    lw v0, 0x700(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C8FF0
    addiu a1, sp, 0x701
    lw a1, 0x708(sp)
L002C8FF0:
    jal func_00217920
    addiu a0, s4, 0x84
    addiu a0, sp, 0x700
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x710
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x6F8
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1768
    addiu a3, a3, -0x1758
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x6F8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x6F8(sp)
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_00217920
    addiu a1, a1, -0x1750
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x6F0
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1750
    addiu a3, a3, -0x1758
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x6F0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x6F0(sp)
    lui v0, 0x7D
    lw s0, -0x1880(v0)
    b L002C91B8
    daddu s1, zero, zero
L002C90A0:
    addiu a0, sp, 0x3F0
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x1740
    addiu v0, s1, 0x1
    addiu a0, sp, 0x3F0
    sw v0, 0x8DC(sp)
    jal func_002CB7E0
    addiu a1, sp, 0x8DC
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x890
    addiu a0, sp, 0x44C
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x428
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x418
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x3FC
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x3F0
    jal func_002CA680
    addiu a1, zero, -0x1
    lw v0, 0x890(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C911C
    addiu a1, sp, 0x891
    lw a1, 0x898(sp)
L002C911C:
    jal func_00217920
    addiu a0, s4, 0x84
    lw v0, 0x890(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C9138
    addiu a2, sp, 0x891
    lw a2, 0x898(sp)
L002C9138:
    lui a3, 0x7D
    addiu a0, sp, 0x6E8
    addiu a1, s4, 0x84
    addiu a3, a3, -0x1758
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x6E8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x6E8(sp)
    lw a0, 0xE8(s4)
    lw v0, 0x890(sp)
    lw v1, 0x104(s4)
    addu a0, s1, a0
    sll a0, a0, 2
    andi v0, v0, 0x1
    beqz v0, L002C9190
    addu v1, v1, a0
    b L002C9194
    lw a1, 0x898(sp)
L002C9190:
    addiu a1, sp, 0x891
L002C9194:
    lw a3, 0x0(v1)
    lui a2, 0x7D
    addiu a0, s4, 0x84
    jal func_00218A70
    addiu a2, a2, -0x1730
    addiu a0, sp, 0x890
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L002C91B8:
    lw v0, 0x100(s4)
    sw v0, 0x8D8(sp)
    slt v0, v0, s0
    bnel v0, zero, L002C91D4
    addiu v0, sp, 0x8D8
    lui v0, 0x7D
    addiu v0, v0, -0x1880
L002C91D4:
    lw v0, 0x0(v0)
    slt v0, s1, v0
    bnel v0, zero, L002C90A0
    lui a1, 0x7D
    lw v0, 0xE8(s4)
    beql v0, zero, L002C9240
    lui a1, 0x7D
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_00217920
    addiu a1, a1, -0x18E0
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x6E0
    addiu a1, s4, 0x84
    addiu a2, a2, -0x18E0
    addiu a3, a3, -0x1758
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x6E0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x6E0(sp)
    b L002C9250
    lw v0, 0xE8(s4)
L002C9240:
    addiu a0, s4, 0x84
    jal func_002178B0
    addiu a1, a1, -0x18E0
    lw v0, 0xE8(s4)
L002C9250:
    lw v1, 0x100(s4)
    addiu v0, v0, 0x3
    sltu v0, v1, v0
    bnel v0, zero, L002C92B4
    lui a1, 0x7D
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_00217920
    addiu a1, a1, -0x1890
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x6D8
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1890
    addiu a3, a3, -0x1758
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x6D8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x6D8(sp)
    b L002C92C0
    nop
L002C92B4:
    addiu a0, s4, 0x84
    jal func_002178B0
    addiu a1, a1, -0x1890
L002C92C0:
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_002173B0
    addiu a1, a1, -0x1750
    bnel v0, zero, L002C9308
    lui a1, 0x7D
    addiu v1, zero, 0x1F8
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C92E8:
    dsra32 v0, v0, 24
    bnez v0, L002C92C0
    nop
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C9308:
    addiu a0, sp, 0x6C8
    jal func_000DCC90
    addiu a1, a1, -0x1770
    lui a2, 0x88
    addiu a0, sp, 0x6B8
    addiu a1, sp, 0x6C8
    jal BasicString_Concat
    addiu a2, a2, 0x5AB0
    lw v0, 0x6B8(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C933C
    addiu a2, sp, 0x6B9
    lw a2, 0x6C0(sp)
L002C933C:
    lui a3, 0x7D
    addiu a0, sp, 0x6B0
    addiu a1, s4, 0x84
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x6B0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x6B0(sp)
    addiu a0, sp, 0x6B8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x6C8
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x6A8
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1750
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x6A8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x6A8(sp)
    lui v0, 0x7D
    lw s0, -0x1880(v0)
    b L002C94A4
    daddu s1, zero, zero
L002C93CC:
    addiu a0, sp, 0x380
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x1740
    addiu v0, s1, 0x1
    addiu a0, sp, 0x380
    sw v0, 0x8D4(sp)
    jal func_002CB7E0
    addiu a1, sp, 0x8D4
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x880
    addiu a0, sp, 0x3DC
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x3B8
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x3A8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x38C
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x380
    jal func_002CA680
    addiu a1, zero, -0x1
    lw v1, 0xE4(s4)
    lw v0, 0xE8(s4)
    subu v0, v1, v0
    bnel s1, v0, L002C9454
    lui a3, 0x7D
    lui a3, 0x7D
    b L002C9458
    addiu a3, a3, -0x1720
L002C9454:
    addiu a3, a3, -0x1828
L002C9458:
    lw v0, 0x880(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C946C
    addiu a2, sp, 0x881
    lw a2, 0x888(sp)
L002C946C:
    addiu a0, sp, 0x6A0
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x6A0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x6A0(sp)
    addiu a0, sp, 0x880
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L002C94A4:
    lw v0, 0x100(s4)
    sw v0, 0x8D0(sp)
    slt v0, v0, s0
    bnel v0, zero, L002C94C0
    addiu v0, sp, 0x8D0
    lui v0, 0x7D
    addiu v0, v0, -0x1880
L002C94C0:
    lw v0, 0x0(v0)
    slt v0, s1, v0
    bnel v0, zero, L002C93CC
    lui a1, 0x7D
    lw v0, 0x100(s4)
    sltiu v0, v0, 0x4
    bnel v0, zero, L002C9554
    lw v0, 0x4(s4)
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x698
    addiu a1, s4, 0x84
    addiu a2, a2, -0x18E0
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x698
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x698(sp)
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x690
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1890
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x690
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x690(sp)
L002C9550:
    lw v0, 0x4(s4)
L002C9554:
    lw v1, 0x8(v0)
    andi v0, v1, 0x100
    beql v0, zero, L002C9654
    andi v0, v1, 0x2
    lui a1, 0x7D
    addiu a0, sp, 0x680
    jal func_000DCC90
    addiu a1, a1, -0x17C8
    addiu a0, sp, 0x670
    addiu a1, sp, 0x680
    jal BasicString_Concat
    addiu a2, s4, 0x118
    lw v0, 0x670(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C9598
    addiu a3, sp, 0x671
    lw a3, 0x678(sp)
L002C9598:
    lw a0, 0xE0(s4)
    lw v0, 0xDC(s4)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C95C8
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002C95C8:
    addiu a0, sp, 0x668
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x668
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x668(sp)
    addiu a0, sp, 0x670
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x680
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7D
    addiu a0, s4, 0x118
    jal func_00100740
    addiu a1, a1, -0x17C0
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    beql v0, zero, L002C9634
    lui a1, 0x7D
    lui a1, 0x7D
    b L002C9638
    addiu a1, a1, -0x1858
L002C9634:
    addiu a1, a1, -0x17C0
L002C9638:
    jal BasicString_AssignCStr
    addiu a0, s4, 0x118
    addiu v1, zero, -0x1
    addiu v0, zero, 0x1
    sw v1, 0xE4(s4)
    b L002CA220
    sb v0, 0xEC(s4)
L002C9654:
    beql v0, zero, L002C97C0
    lui a1, 0x76
    addiu v0, zero, -0x1
    lui a1, 0x7D
    addiu a0, sp, 0x658
    sw v0, 0xE4(s4)
    jal func_000DCC90
    addiu a1, a1, -0x17C8
    addiu a0, sp, 0x648
    addiu a1, sp, 0x658
    jal BasicString_Concat
    addiu a2, s4, 0x118
    lw v0, 0x648(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C9698
    addiu a3, sp, 0x649
    lw a3, 0x650(sp)
L002C9698:
    lw a0, 0xE0(s4)
    lw v0, 0xDC(s4)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 4
    addu v0, v0, v1
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002C96C8
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002C96C8:
    addiu a0, sp, 0x640
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x640
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x640(sp)
    addiu a0, sp, 0x648
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x658
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7D
    addiu a0, sp, 0x310
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x17B0
    addiu a0, sp, 0x310
    jal func_002CB880
    addiu a1, s4, 0xF0
    daddu a0, v0, zero
    jal func_002CB880
    addiu a1, s4, 0x30
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x630
    lw v0, 0x630(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C9750
    addiu a1, sp, 0x631
    lw a1, 0x638(sp)
L002C9750:
    jal func_000DCC90
    addiu a0, sp, 0x620
    lw a0, 0x8(s4)
    jal func_002E4EB0
    addiu a1, sp, 0x620
    addiu a0, sp, 0x620
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x630
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x36C
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x348
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x338
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x31C
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x310
    jal func_002CA680
    addiu a1, zero, -0x1
    b L002CA220
    nop
L002C97C0:
    daddu s3, zero, zero
    addiu a1, a1, -0x1050
    addiu a0, sp, 0x4F0
    addiu v1, zero, 0x7
L002C97D0:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L002C97D0
    nop
    daddu v0, zero, zero
    lw a0, 0xD0(s4)
    dsll32 a3, v0, 24
    addiu a1, s4, 0x84
    dsra32 a3, a3, 24
    jal func_002B99E0
    addiu a2, sp, 0x4F0
    daddu s2, v0, zero
    bltzl s2, L002C98AC
    lw v0, 0x4(s4)
    lw v0, 0x4(s4)
    lw v1, 0x8(v0)
    andi v0, v1, 0x10
    beql v0, zero, L002C9840
    andi v0, v1, 0x20
    lw v1, 0xE8(s4)
    daddu s2, zero, zero
    lw v0, 0xE4(s4)
    addiu v1, v1, -0x1
    b L002C9948
    subu s3, v1, v0
L002C9840:
    beqz v0, L002C9860
    nop
    lw v1, 0xE8(s4)
    addiu s2, zero, 0x5
    lw v0, 0xE4(s4)
    addiu v1, v1, 0x4
    b L002C9948
    subu s3, v1, v0
L002C9860:
    bnel s2, zero, L002C987C
    addiu v0, zero, 0x5
    andi v0, v1, 0x1
    beqz v0, L002C9948
    nop
    b L002C9948
    addiu s3, zero, -0x1
L002C987C:
    bnel s2, v0, L002C9898
    lw v1, 0xE8(s4)
    andi v0, v1, 0x1
    beqz v0, L002C9948
    nop
    b L002C9948
    addiu s3, zero, 0x1
L002C9898:
    lw v0, 0xE4(s4)
    addu v1, v1, s2
    addiu v1, v1, -0x1
    b L002C9948
    subu s3, v1, v0
L002C98AC:
    lw v1, 0x8(v0)
    andi v0, v1, 0x10
    beql v0, zero, L002C98F4
    andi v0, v1, 0x20
    lw a0, 0xE4(s4)
    addiu s3, zero, -0x1
    lw v1, 0xE8(s4)
    lw v0, -0x68A0(gp)
    subu v1, a0, v1
    addiu v1, v1, -0x1
    slt at, v0, v1
    beqz at, L002C98E8
    sw v1, 0x8C8(sp)
    b L002C98EC
    addiu v0, sp, 0x8C8
L002C98E8:
    addiu v0, gp, -0x68A0
L002C98EC:
    b L002C9948
    lw s2, 0x0(v0)
L002C98F4:
    beql v0, zero, L002C993C
    lw v1, 0xE4(s4)
    lw a0, 0xE4(s4)
    lui v0, 0x7D
    lw v1, 0xE8(s4)
    addiu s3, zero, 0x1
    lw v0, -0x1880(v0)
    subu v1, a0, v1
    addiu v1, v1, 0x1
    slt at, v0, v1
    beqz at, L002C992C
    sw v1, 0x8C4(sp)
    b L002C9934
    addiu v0, sp, 0x8C4
L002C992C:
    lui v0, 0x7D
    addiu v0, v0, -0x1880
L002C9934:
    b L002C9948
    lw s2, 0x0(v0)
L002C993C:
    lw v0, 0xE8(s4)
    subu v0, v1, v0
    addiu s2, v0, 0x1
L002C9948:
    bltzl s2, L002C99CC
    daddu s1, zero, zero
    sll v0, s2, 2
    addiu a0, sp, 0x610
    addu v0, v0, sp
    addiu s1, v0, 0x4F0
    lw a2, 0x0(s1)
    jal func_00219270
    addiu a1, s4, 0x84
    lui a1, 0x7D
    addiu a0, sp, 0x610
    jal func_00100740
    addiu a1, a1, -0x1720
    sltu s0, zero, v0
    addiu a0, sp, 0x610
    jal func_000D2760
    addiu a1, zero, -0x1
    beqz s0, L002C99C8
    nop
    lw a2, 0x0(s1)
    lui a3, 0x7D
    addiu a0, sp, 0x608
    addiu a1, s4, 0x84
    addiu a3, a3, -0x1720
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x608
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x608(sp)
L002C99C8:
    daddu s1, zero, zero
L002C99CC:
    beql s1, s2, L002C9A50
    addiu s1, s1, 0x1
    sll v0, s1, 2
    addiu a0, sp, 0x5F8
    addu v0, v0, sp
    addiu s0, v0, 0x4F0
    lw a2, 0x0(s0)
    jal func_00219270
    addiu a1, s4, 0x84
    lui a1, 0x7D
    addiu a0, sp, 0x5F8
    jal func_00100740
    addiu a1, a1, -0x1828
    sltu s5, zero, v0
    addiu a0, sp, 0x5F8
    jal func_000D2760
    addiu a1, zero, -0x1
    beqz s5, L002C9A4C
    nop
    lw a2, 0x0(s0)
    lui a3, 0x7D
    addiu a0, sp, 0x5F0
    addiu a1, s4, 0x84
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x5F0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x5F0(sp)
L002C9A4C:
    addiu s1, s1, 0x1
L002C9A50:
    slti v0, s1, 0x6
    bnez v0, L002C99CC
    nop
    blez s2, L002C9BE8
    nop
    slti at, s2, 0x5
    beqz at, L002C9BE8
    nop
    lw v0, 0x4(s4)
    lw v0, 0x8(v0)
    andi v0, v0, 0x1
    beqz v0, L002C9BE8
    nop
    lui v0, 0x7D
    lw s0, -0x1880(v0)
    b L002C9B6C
    daddu s1, zero, zero
L002C9A94:
    addiu a0, sp, 0x2A0
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x1740
    addiu v0, s1, 0x1
    addiu a0, sp, 0x2A0
    sw v0, 0x8C0(sp)
    jal func_002CB7E0
    addiu a1, sp, 0x8C0
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x5E0
    lw v1, 0xE4(s4)
    lw v0, 0xE8(s4)
    subu v0, v1, v0
    bnel s1, v0, L002C9AE0
    lui a3, 0x7D
    lui a3, 0x7D
    b L002C9AE4
    addiu a3, a3, -0x1718
L002C9AE0:
    addiu a3, a3, -0x1828
L002C9AE4:
    lw v0, 0x5E0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C9AF8
    addiu a2, sp, 0x5E1
    lw a2, 0x5E8(sp)
L002C9AF8:
    addiu a0, sp, 0x5D8
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x5D8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x5D8(sp)
    addiu a0, sp, 0x5E0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2FC
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2D8
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2C8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2AC
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2A0
    jal func_002CA680
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L002C9B6C:
    lw v0, 0x100(s4)
    sw v0, 0x8BC(sp)
    slt v0, v0, s0
    bnel v0, zero, L002C9B88
    addiu v0, sp, 0x8BC
    lui v0, 0x7D
    addiu v0, v0, -0x1880
L002C9B88:
    lw v0, 0x0(v0)
    slt v0, s1, v0
    bnel v0, zero, L002C9A94
    lui a1, 0x7D
L002C9B98:
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_002173B0
    addiu a1, a1, -0x18D0
    bnel v0, zero, L002C9BE0
    addiu v0, zero, 0x1
    addiu v1, zero, 0x268
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C9BC0:
    dsra32 v0, v0, 24
    bnez v0, L002C9B98
    nop
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C9BE0:
    b L002CA220
    sb v0, 0x132(s4)
L002C9BE8:
    beql s3, zero, L002CA1E8
    daddu a0, s4, zero
    lw v0, 0xE4(s4)
    addu v0, v0, s3
    sw v0, 0xE4(s4)
    lw v0, 0x100(s4)
    addiu v1, v0, -0x1
    sw v1, 0x8B8(sp)
    lw v0, 0xE4(s4)
    slt at, v1, v0
    beql at, zero, L002C9C1C
    addiu v0, s4, 0xE4
    addiu v0, sp, 0x8B8
L002C9C1C:
    lw v1, 0x0(v0)
    sw v1, 0xE4(s4)
    lw v0, -0x689C(gp)
    slt at, v1, v0
    beql at, zero, L002C9C38
    addiu v0, s4, 0xE4
    addiu v0, gp, -0x689C
L002C9C38:
    lw v0, 0x0(v0)
    sw v0, 0xE4(s4)
    lw s0, 0xE8(s4)
    subu v0, v0, s0
    bgezl v0, L002C9C5C
    slti v0, v0, 0x4
    addiu v0, s0, -0x1
    b L002C9C6C
    sw v0, 0xE8(s4)
L002C9C5C:
    bnel v0, zero, L002C9C70
    lw v0, 0xE8(s4)
    addiu v0, s0, 0x1
    sw v0, 0xE8(s4)
L002C9C6C:
    lw v0, 0xE8(s4)
L002C9C70:
    beq s0, v0, L002CA08C
    nop
    bgezl s3, L002C9C8C
    lui a2, 0x7D
    lui a2, 0x7D
    b L002C9C90
    addiu a2, a2, -0x18E0
L002C9C8C:
    addiu a2, a2, -0x1890
L002C9C90:
    lui a3, 0x7D
    addiu a0, sp, 0x5D0
    addiu a1, s4, 0x84
    addiu a3, a3, -0x1720
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x5D0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x5D0(sp)
    lui a1, 0x7D
    addiu a0, sp, 0x230
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x1740
    addiu a0, sp, 0x230
    jal func_002CB7E0
    addiu a1, gp, -0x6898
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x5C0
    lw v0, 0x5C0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C9CFC
    addiu a1, sp, 0x5C1
    lw a1, 0x5C8(sp)
L002C9CFC:
    jal func_00217920
    addiu a0, s4, 0x84
    addiu a0, sp, 0x5C0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x28C
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x268
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x258
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x23C
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x230
    jal func_002CA680
    addiu a1, zero, -0x1
    b L002C9EB0
    daddu s1, zero, zero
L002C9D54:
    addiu a0, sp, 0x1C0
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x1740
    addiu v0, s1, 0x1
    addiu a0, sp, 0x1C0
    sw v0, 0x8B4(sp)
    jal func_002CB7E0
    addiu a1, sp, 0x8B4
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x870
    addiu a0, sp, 0x21C
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1F8
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1E8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1CC
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1C0
    jal func_002CA680
    addiu a1, zero, -0x1
    bgezl s3, L002C9DD0
    lui a3, 0x7D
    lui a3, 0x7D
    b L002C9DD4
    addiu a3, a3, -0x1710
L002C9DD0:
    addiu a3, a3, -0x1700
L002C9DD4:
    lw v0, 0x870(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C9DE8
    addiu a2, sp, 0x871
    lw a2, 0x878(sp)
L002C9DE8:
    addiu a0, sp, 0x5B8
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x5B8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x5B8(sp)
    bgtzl s3, L002C9E28
    addu v0, s1, s0
    slti at, s1, 0x4
    beql at, zero, L002C9E68
    lw a0, 0xE8(s4)
    addu v0, s1, s0
L002C9E28:
    lw v1, 0x104(s4)
    sll a0, v0, 2
    lw v0, 0x870(sp)
    andi v0, v0, 0x1
    beqz v0, L002C9E48
    addu v1, v1, a0
    b L002C9E4C
    lw a1, 0x878(sp)
L002C9E48:
    addiu a1, sp, 0x871
L002C9E4C:
    lw a3, 0x0(v1)
    lui a2, 0x7D
    addiu a0, s4, 0x84
    jal func_00218A70
    addiu a2, a2, -0x1730
    b L002C9EA4
    addiu a0, sp, 0x870
L002C9E68:
    lw v0, 0x870(sp)
    lw v1, 0x104(s4)
    sll a0, a0, 2
    andi v0, v0, 0x1
    beqz v0, L002C9E88
    addu v1, v1, a0
    b L002C9E8C
    lw a1, 0x878(sp)
L002C9E88:
    addiu a1, sp, 0x871
L002C9E8C:
    lw a3, 0x0(v1)
    lui a2, 0x7D
    addiu a0, s4, 0x84
    jal func_00218A70
    addiu a2, a2, -0x1730
    addiu a0, sp, 0x870
L002C9EA4:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L002C9EB0:
    lw v1, 0x100(s4)
    lw v0, -0x6894(gp)
    slt v0, v1, v0
    bnez v0, L002C9ECC
    sw v1, 0x8B0(sp)
    b L002C9ED0
    addiu v0, gp, -0x6894
L002C9ECC:
    addiu v0, sp, 0x8B0
L002C9ED0:
    lw v0, 0x0(v0)
    slt v0, s1, v0
    bnel v0, zero, L002C9D54
    lui a1, 0x7D
L002C9EE0:
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_002173B0
    addiu a1, a1, -0x18D0
    bnel v0, zero, L002C9F28
    lui a1, 0x7D
    addiu v1, zero, 0x298
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002C9F08:
    dsra32 v0, v0, 24
    bnez v0, L002C9EE0
    nop
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002C9F28:
    addiu a0, sp, 0x150
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x1740
    addiu a0, sp, 0x150
    jal func_002CB7E0
    addiu a1, gp, -0x6890
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x5A8
    lw v0, 0x5A8(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002C9F60
    addiu a1, sp, 0x5A9
    lw a1, 0x5B0(sp)
L002C9F60:
    jal func_002178B0
    addiu a0, s4, 0x84
    addiu a0, sp, 0x5A8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1AC
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x188
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x178
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x15C
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x150
    jal func_002CA680
    addiu a1, zero, -0x1
    lw v0, 0xE8(s4)
    beql v0, zero, L002CA00C
    lui a1, 0x7D
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_00217920
    addiu a1, a1, -0x18E0
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x5A0
    addiu a1, s4, 0x84
    addiu a2, a2, -0x18E0
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x5A0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x5A0(sp)
    b L002CA01C
    lw v0, 0xE8(s4)
L002CA00C:
    addiu a0, s4, 0x84
    jal func_002178B0
    addiu a1, a1, -0x18E0
    lw v0, 0xE8(s4)
L002CA01C:
    lw v1, 0x100(s4)
    addiu v0, v0, 0x3
    sltu v0, v1, v0
    bnel v0, zero, L002CA080
    lui a1, 0x7D
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_00217920
    addiu a1, a1, -0x1890
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x598
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1890
    addiu a3, a3, -0x1828
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x598
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x598(sp)
    b L002CA08C
    nop
L002CA080:
    addiu a0, s4, 0x84
    jal func_002178B0
    addiu a1, a1, -0x1890
L002CA08C:
    lui v0, 0x7D
    lw s0, -0x1880(v0)
    b L002CA1B4
    daddu s1, zero, zero
L002CA09C:
    addiu a0, sp, 0xE0
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x1740
    addiu v0, s1, 0x1
    addiu a0, sp, 0xE0
    sw v0, 0x8AC(sp)
    jal func_002CB7E0
    addiu a1, sp, 0x8AC
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x860
    addiu a0, sp, 0x13C
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x108
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xEC
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xE0
    jal func_002CA680
    addiu a1, zero, -0x1
    lw v1, 0xE4(s4)
    lw v0, 0xE8(s4)
    subu v0, v1, v0
    bnel s1, v0, L002CA124
    lui a3, 0x7D
    lui a3, 0x7D
    b L002CA128
    addiu a3, a3, -0x1720
L002CA124:
    addiu a3, a3, -0x1828
L002CA128:
    lw v0, 0x860(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002CA13C
    addiu a2, sp, 0x861
    lw a2, 0x868(sp)
L002CA13C:
    addiu a0, sp, 0x590
    addiu a1, s4, 0x84
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x590
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x590(sp)
    lw a0, 0xE8(s4)
    lw v0, 0x860(sp)
    lw v1, 0x104(s4)
    addu a0, s1, a0
    sll a0, a0, 2
    andi v0, v0, 0x1
    beqz v0, L002CA18C
    addu v1, v1, a0
    b L002CA190
    lw a1, 0x868(sp)
L002CA18C:
    addiu a1, sp, 0x861
L002CA190:
    lw a3, 0x0(v1)
    lui a2, 0x7D
    addiu a0, s4, 0x84
    jal func_00218A70
    addiu a2, a2, -0x1730
    addiu a0, sp, 0x860
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L002CA1B4:
    lw v0, 0x100(s4)
    sw v0, 0x8A8(sp)
    slt v0, v0, s0
    bnel v0, zero, L002CA1D0
    addiu v0, sp, 0x8A8
    lui v0, 0x7D
    addiu v0, v0, -0x1880
L002CA1D0:
    lw v0, 0x0(v0)
    slt v0, s1, v0
    bnel v0, zero, L002CA09C
    lui a1, 0x7D
    b L002CA1F4
    addiu v1, zero, 0x2B7
L002CA1E8:
    jal func_002CA990
    nop
    addiu v1, zero, 0x2B7
L002CA1F4:
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002CA200:
    dsra32 v0, v0, 24
    bnez v0, L002C9550
    nop
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002CA220:
    lui a1, 0x7D
    addiu a0, sp, 0x580
    jal func_000DCC90
    addiu a1, a1, -0x1770
    lui a2, 0x88
    addiu a0, sp, 0x570
    addiu a1, sp, 0x580
    jal BasicString_Concat
    addiu a2, a2, 0x5AB0
    lw v0, 0x570(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002CA258
    addiu a2, sp, 0x571
    lw a2, 0x578(sp)
L002CA258:
    lui a3, 0x7D
    addiu a0, sp, 0x568
    addiu a1, s4, 0x84
    addiu a3, a3, -0x16F8
    jal func_002194A0
    addiu t0, zero, 0x2
    lui v0, 0x85
    addiu a0, sp, 0x568
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x568(sp)
    addiu a0, sp, 0x570
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x580
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x560
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1750
    addiu a3, a3, -0x16F8
    jal func_002194A0
    addiu t0, zero, 0x2
    lui v0, 0x85
    addiu a0, sp, 0x560
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x560(sp)
    lui v0, 0x7D
    lw s0, -0x1880(v0)
    b L002CA3A4
    daddu s1, zero, zero
L002CA2E8:
    addiu a0, sp, 0x70
    jal boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct
    addiu a1, a1, -0x1740
    addiu v0, s1, 0x1
    addiu a0, sp, 0x70
    sw v0, 0x8A4(sp)
    jal func_002CB7E0
    addiu a1, sp, 0x8A4
    daddu a1, v0, zero
    jal func_002CDA70
    addiu a0, sp, 0x550
    lw v0, 0x550(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002CA328
    addiu a2, sp, 0x551
    lw a2, 0x558(sp)
L002CA328:
    lui a3, 0x7D
    addiu a0, sp, 0x548
    addiu a1, s4, 0x84
    addiu a3, a3, -0x16F8
    jal func_002194A0
    addiu t0, zero, 0x2
    lui v0, 0x85
    addiu a0, sp, 0x548
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x548(sp)
    addiu a0, sp, 0x550
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xCC
    jal func_002CA7B0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA8
    jal std_basic_streambuf_char_std_char_traits_char_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x7C
    jal func_002CA6E0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x70
    jal func_002CA680
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L002CA3A4:
    lw v0, 0x100(s4)
    sw v0, 0x8A0(sp)
    slt v0, v0, s0
    bnel v0, zero, L002CA3C0
    addiu v0, sp, 0x8A0
    lui v0, 0x7D
    addiu v0, v0, -0x1880
L002CA3C0:
    lw v0, 0x0(v0)
    slt v0, s1, v0
    bnel v0, zero, L002CA2E8
    lui a1, 0x7D
    lw v0, 0x100(s4)
    sltiu v0, v0, 0x4
    bnez v0, L002CA450
    nop
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x540
    addiu a1, s4, 0x84
    addiu a2, a2, -0x18E0
    addiu a3, a3, -0x16F8
    jal func_002194A0
    addiu t0, zero, 0x2
    lui v0, 0x85
    addiu a0, sp, 0x540
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x540(sp)
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x538
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1890
    addiu a3, a3, -0x16F8
    jal func_002194A0
    addiu t0, zero, 0x2
    lui v0, 0x85
    addiu a0, sp, 0x538
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x538(sp)
L002CA450:
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_002173B0
    addiu a1, a1, -0x1750
    bnel v0, zero, L002CA498
    lbu v0, 0xEC(s4)
    addiu v1, zero, 0x2CD
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
    dsll32 v0, v0, 24
L002CA478:
    dsra32 v0, v0, 24
    bnez v0, L002CA450
    nop
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002CA498:
    bnel v0, zero, L002C8EE4
    lbu v0, 0xEC(s4)
    lbu v1, 0x130(s4)
    bnez v1, L002CA4C4
    nop
    lbu v0, 0x132(s4)
    bnez v0, L002CA4C4
    nop
    lbu v0, 0x131(s4)
    beqz v0, L002C8754
    nop
L002CA4C4:
    bnez v1, L002CA4D8
    nop
    lbu v0, 0x131(s4)
    beqz v0, L002CA590
    nop
L002CA4D8:
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x530
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1838
    addiu a3, a3, -0x16F8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x530
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x530(sp)
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x528
    addiu a1, s4, 0x84
    addiu a2, a2, -0x1820
    addiu a3, a3, -0x16F8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x528
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x528(sp)
L002CA548:
    lui a1, 0x7D
    addiu a0, s4, 0x84
    jal func_002173B0
    addiu a1, a1, -0x1838
    bnez v0, L002CA590
    nop
    addiu v1, zero, 0x2DE
    daddu v0, zero, zero
    sh v1, 0x3C(s4)
L002CA56C:
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnez v0, L002CA548
    nop
    addiu a0, sp, 0x8EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L002CA5A4
    addiu v0, zero, 0x1
L002CA590:
    addiu a0, sp, 0x8EC
L002CA594:
    addiu a1, zero, -0x1
    jal func_002E1CD0
    sh zero, 0x3C(s4)
    addiu v0, zero, 0x3
L002CA5A4:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x8F0
}
#pragma schedule on

