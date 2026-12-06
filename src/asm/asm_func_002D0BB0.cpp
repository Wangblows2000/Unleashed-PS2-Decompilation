/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_002CE8A0(void);
extern "C" void std_basic_ios_char_std_char_traits_char_Destruct(void);
extern "C" void func_002CFBE0(void);
extern "C" void std_basic_ostream_char_std_char_traits_char_Destruct2(void);
extern "C" void func_002CFE00(void);
extern "C" void std_basic_ios_char_std_char_traits_char_Construct(void);
extern "C" void func_002D0AF0(void);
extern "C" void std_basic_ostream_char_std_char_traits_char_Construct(void);
extern "C" void func_002D1F10(void);
extern "C" void func_002D20E0(void);
extern "C" void func_002D2130(void);
extern "C" void func_002D23B0(void);
extern "C" void func_002D2670(void);
extern "C" void func_002D2860(void);
extern "C" void func_002D36D0(void);
#pragma schedule off
extern "C" asm void func_002D0BB0(void) {
    addiu sp, sp, -0x1A0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, t0, zero
    sq s6, 0x60(sp)
    daddu s7, a0, zero
    sq s5, 0x50(sp)
    addiu a0, sp, 0x128
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    sw a0, 0x118(sp)
    jal std_basic_ios_char_std_char_traits_char_Construct
    addiu s0, sp, 0x110
    daddu v0, zero, zero
    daddu a0, s0, zero
    dsll32 a2, v0, 24
    daddu a1, s1, zero
    jal func_002D0AF0
    dsra32 a2, a2, 24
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
    addiu a0, s3, 0x20
    sw a1, 0x0(v1)
    lw v1, 0x8(s0)
    subu v0, v0, v1
    sw v0, 0x48(v1)
    lw a1, 0x118(sp)
    jal func_002D36D0
    daddu a2, fp, zero
    lw v0, 0x118(sp)
    lh s0, 0x38(v0)
    ld s5, 0x30(v0)
    andi v0, s0, 0xFFFF
    andi v0, v0, 0x10
    andi v0, v0, 0xFFFF
    beqz v0, L002D0CA4
    daddu s4, zero, zero
    beql s5, zero, L002D0CA8
    lw v0, 0x0(s2)
    daddiu s4, zero, 0x1
L002D0CA4:
    lw v0, 0x0(s2)
L002D0CA8:
    andi v0, v0, 0x1
    beql v0, zero, L002D0CBC
    lbu v0, 0x0(s2)
    b L002D0CC4
    lw a2, 0x4(s2)
L002D0CBC:
    dsll32 v0, v0, 24
    dsrl32 a2, v0, 25
L002D0CC4:
    daddu a0, s2, zero
    daddu a1, zero, zero
    daddu a3, zero, zero
    jal func_002CE8A0
    daddu t0, zero, zero
    bnel s4, zero, L002D0DA8
    addiu a0, sp, 0x118
    blezl s5, L002D0CF4
    daddu a1, s7, zero
    lw v0, 0x118(sp)
    sd zero, 0x30(v0)
    daddu a1, s7, zero
L002D0CF4:
    jal func_002D2670
    addiu a0, sp, 0x118
    lw v0, 0x48(s3)
    lw a1, 0x10(s1)
    andi v0, v0, 0x2
    beqz v0, L002D0D40
    daddu t2, zero, zero
    lw v0, 0x14(s1)
    subu v0, v0, a1
    beql v0, zero, L002D0D40
    addiu t2, zero, 0x20
    lb v1, 0x0(a1)
    addiu v0, zero, 0x2B
    beql v1, v0, L002D0D44
    lw v1, 0x14(s1)
    addiu v0, zero, 0x2D
    beq v1, v0, L002D0D40
    nop
    addiu t2, zero, 0x20
L002D0D40:
    lw v1, 0x14(s1)
L002D0D44:
    sltu v0, zero, t2
    subu a0, v1, a1
    sw a0, 0x194(sp)
    ld v1, 0x40(s3)
    dsubu v0, v1, v0
    dsll32 v0, v0, 0
    dsra32 v0, v0, 0
    sltu at, a0, v0
    beqz at, L002D0D74
    sw v0, 0x198(sp)
    b L002D0D78
    addiu v1, sp, 0x194
L002D0D74:
    addiu v1, sp, 0x198
L002D0D78:
    lw a2, 0x0(v1)
    daddu a0, s2, zero
    lw v0, 0x48(s3)
    daddu a3, s5, zero
    daddu t1, s0, zero
    lw v1, 0x118(sp)
    andi v0, v0, 0x4
    lb t0, 0x44(v1)
    jal func_002D23B0
    sltu t3, zero, v0
    b L002D10C8
    daddu a0, s1, zero
L002D0DA8:
    jal func_002D2670
    daddu a1, s7, zero
    lw v0, 0x48(s3)
    daddu s0, zero, zero
    lw a1, 0x10(s1)
    lw v1, 0x14(s1)
    andi v0, v0, 0x2
    beqz v0, L002D0DF4
    subu s6, v1, a1
    beql s6, zero, L002D0DF4
    daddiu s0, zero, 0x1
    lb v1, 0x0(a1)
    addiu v0, zero, 0x2B
    beql v1, v0, L002D0DF8
    dsll32 v0, s5, 0
    addiu v0, zero, 0x2D
    beq v1, v0, L002D0DF4
    nop
    daddiu s0, zero, 0x1
L002D0DF4:
    dsll32 v0, s5, 0
L002D0DF8:
    dsra32 v0, v0, 0
    bnel s6, v0, L002D0E34
    daddu a0, s2, zero
    ld v0, 0x40(s3)
    slt at, v0, s5
    bnez at, L002D0E30
    nop
    bnez s0, L002D0E30
    nop
    daddu a0, s2, zero
    jal func_002D2130
    daddu a2, s6, zero
    b L002D10C4
    nop
L002D0E30:
    daddu a0, s2, zero
L002D0E34:
    jal func_002D2130
    daddu a2, s6, zero
    jal func_002D1F10
    daddu a0, s1, zero
    addiu a0, sp, 0xB8
    addiu s4, sp, 0xA0
    jal std_basic_ios_char_std_char_traits_char_Construct
    sw a0, 0xA8(sp)
    daddu v0, zero, zero
    daddu a0, s4, zero
    dsll32 a2, v0, 24
    daddu a1, s1, zero
    jal func_002D0AF0
    dsra32 a2, a2, 24
    jal func_002CFE00
    daddu a0, s4, zero
    daddu a2, v0, zero
    addiu a0, s4, 0x8
    jal std_basic_ostream_char_std_char_traits_char_Construct
    daddu a1, zero, zero
    lui v0, 0x85
    lui a1, 0x85
    addiu v0, v0, 0x2F10
    addiu a1, a1, 0x2F28
    sw v0, 0x10(s4)
    daddu a2, fp, zero
    lui v0, 0x85
    addiu v0, v0, 0x2F18
    sw v0, 0xC(s4)
    lw v1, 0x8(s4)
    addiu v0, s4, 0x18
    sw a1, 0x0(v1)
    lw v1, 0x8(s4)
    subu v0, v0, v1
    sw v0, 0x48(v1)
    lw a1, 0xA8(sp)
    jal func_002D36D0
    addiu a0, s3, 0x20
    lw v0, 0xA8(sp)
    beqz s0, L002D0EE4
    sd zero, 0x30(v0)
    addiu a0, sp, 0xA8
    jal func_002D2860
    addiu a1, zero, 0x20
L002D0EE4:
    daddu a1, s7, zero
    jal func_002D2670
    addiu a0, sp, 0xA8
    lw v1, 0x14(s1)
    lw v0, 0x10(s1)
    subu v0, v1, v0
    bnel v0, zero, L002D0F28
    lw s4, 0x10(s1)
    lw v0, 0x48(s3)
    andi v0, v0, 0x2
    beqz v0, L002D0F24
    nop
    addiu a0, sp, 0xA8
    addiu a1, zero, 0x20
    jal func_002D2860
    daddiu s0, zero, 0x1
L002D0F24:
    lw s4, 0x10(s1)
L002D0F28:
    lw v0, 0x14(s1)
    subu v1, v0, s4
    sw v1, 0x18C(sp)
    lw v0, 0x40(s3)
    sltu at, v1, v0
    beqz at, L002D0F4C
    sw v0, 0x190(sp)
    b L002D0F50
    addiu v0, sp, 0x18C
L002D0F4C:
    addiu v0, sp, 0x190
L002D0F50:
    lw a2, 0x0(v0)
    dsll32 v0, s5, 0
    dsra32 v0, v0, 0
    sltu at, a2, v0
    bnez at, L002D0F7C
    sw a2, 0x19C(sp)
    daddu a0, s2, zero
    jal func_002D2130
    daddu a1, s4, zero
    b L002D1068
    nop
L002D0F7C:
    andi t0, s0, 0xFF
    addu v0, s6, t0
    sltu at, a2, v0
    beqz at, L002D0F98
    sw v0, 0x188(sp)
    b L002D0F9C
    addiu v0, sp, 0x19C
L002D0F98:
    addiu v0, sp, 0x188
L002D0F9C:
    lw a3, 0x0(v0)
    andi t1, s0, 0xFF
    daddu s0, t1, zero
    b L002D0FB0
    addiu v1, s2, 0x1
L002D0FB0:
    sltu at, s0, a3
    beql at, zero, L002D0FF4
    sltu v0, s0, a2
    lw v0, 0x0(s2)
    addu a0, s4, s0
    andi v0, v0, 0x1
    beqz v0, L002D0FD8
    lb a1, 0x0(a0)
    b L002D0FDC
    lw a0, 0x8(s2)
L002D0FD8:
    daddu a0, v1, zero
L002D0FDC:
    subu v0, s0, t0
    addu v0, a0, v0
    lb v0, 0x0(v0)
    beql a1, v0, L002D0FB0
    addiu s0, s0, 0x1
    sltu v0, s0, a2
L002D0FF4:
    bnel v0, zero, L002D1004
    daddu a0, s2, zero
    daddu s0, t1, zero
    daddu a0, s2, zero
L002D1004:
    daddu a1, s4, zero
    jal func_002D2130
    daddu a2, s0, zero
    lw v1, 0xA8(sp)
    lw v0, 0x0(s2)
    lwu a0, 0x19C(sp)
    lb t0, 0x44(v1)
    andi v0, v0, 0x1
    beqz v0, L002D1034
    dsubu a0, s5, a0
    b L002D1040
    lw a1, 0x4(s2)
L002D1034:
    lbu v0, 0x0(s2)
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L002D1040:
    dsll32 a3, a0, 0
    daddu a2, zero, zero
    dsra32 a3, a3, 0
    jal func_002CE8A0
    daddu a0, s2, zero
    lw v0, 0x19C(sp)
    addu a1, s4, s0
    daddu a0, s2, zero
    jal func_002D20E0
    subu a2, v0, s0
L002D1068:
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x2F10
    addiu v0, v0, 0x2F18
    sw v1, 0xB0(sp)
    lui a2, 0x85
    lw v1, 0xA8(sp)
    addiu a2, a2, 0x2F28
    sw v0, 0xAC(sp)
    addiu a0, sp, 0xA8
    addiu v0, sp, 0xB8
    daddu a1, zero, zero
    sw a2, 0x0(v1)
    lw v1, 0xA8(sp)
    subu v0, v0, v1
    jal std_basic_ostream_char_std_char_traits_char_Destruct2
    sw v0, 0x48(v1)
    addiu a0, sp, 0xA0
    jal func_002CFBE0
    daddu a1, zero, zero
    addiu a0, sp, 0xB8
    jal std_basic_ios_char_std_char_traits_char_Destruct
    daddu a1, zero, zero
L002D10C4:
    daddu a0, s1, zero
L002D10C8:
    jal func_002D1F10
    nop
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x2F10
    addiu v0, v0, 0x2F18
    sw v1, 0x120(sp)
    lui a2, 0x85
    lw v1, 0x118(sp)
    addiu a2, a2, 0x2F28
    sw v0, 0x11C(sp)
    addiu a0, sp, 0x118
    addiu v0, sp, 0x128
    daddu a1, zero, zero
    sw a2, 0x0(v1)
    lw v1, 0x118(sp)
    subu v0, v0, v1
    jal std_basic_ostream_char_std_char_traits_char_Destruct2
    sw v0, 0x48(v1)
    addiu a0, sp, 0x110
    jal func_002CFBE0
    daddu a1, zero, zero
    addiu a0, sp, 0x128
    jal std_basic_ios_char_std_char_traits_char_Destruct
    daddu a1, zero, zero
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
    addiu sp, sp, 0x1A0
}
#pragma schedule on

