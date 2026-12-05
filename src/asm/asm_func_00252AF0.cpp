/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_002530D0(void);
extern "C" void func_00253210(void);
extern "C" void func_00253270(void);
extern "C" void func_00253450(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFA30(void);
extern "C" void func_002AFAE0(void);
extern "C" void func_002AFB80(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00252AF0(void) {
    addiu sp, sp, -0x150
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lbu v0, 0x380(a1)
    beqz v0, L00252EA4
    daddu s0, a1, zero
    jal func_00253270
    addiu a2, sp, 0x50
    daddu s3, zero, zero
    sll v1, s3, 2
L00252B28:
    addiu v0, zero, -0x1
    addu v1, s1, v1
    addiu s2, v1, 0x4
    lw v1, 0x4(v1)
    bnel v1, v0, L00252C28
    lw v0, -0x4D3C(gp)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00252B98
    sll v0, s3, 6
    lb v0, -0x5284(gp)
    bnez v0, L00252B88
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252B88:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    sll v0, s3, 6
L00252B98:
    lw a0, -0x4D3C(gp)
    addu v0, v0, sp
    addiu a1, zero, 0x134
    addiu a2, v0, 0x50
    daddu a3, s0, zero
    jal func_002AF780
    daddu t0, zero, zero
    sw v0, 0x0(s2)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00252C10
    lw a1, 0x0(s2)
    lb v0, -0x5284(gp)
    bnez v0, L00252C00
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252C00:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x0(s2)
L00252C10:
    addiu a2, zero, 0x1
    lw a0, -0x4D3C(gp)
    jal func_002AFB80
    daddu a3, zero, zero
    b L00252C94
    addiu s3, s3, 0x1
L00252C28:
    bnel v0, zero, L00252C7C
    sll v0, s3, 6
    lb v0, -0x5284(gp)
    bnez v0, L00252C6C
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252C6C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    sll v0, s3, 6
L00252C7C:
    lw a1, 0x0(s2)
    addu v0, v0, sp
    lw a0, -0x4D3C(gp)
    jal func_002AFA30
    addiu a2, v0, 0x50
    addiu s3, s3, 0x1
L00252C94:
    slti v0, s3, 0x4
    bnel v0, zero, L00252B28
    sll v1, s3, 2
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_00253210
    addiu a2, sp, 0x50
    lw v1, 0x14(s1)
    lui v0, 0x8000
    ori v0, v0, 0x1
    bnel v1, v0, L00252D38
    lw v0, -0x4D3C(gp)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00252D1C
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00252D0C
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252D0C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00252D1C:
    addiu a1, zero, 0x135
    addiu a2, sp, 0x50
    daddu a3, s0, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    b L00252D98
    sw v0, 0x14(s1)
L00252D38:
    bnel v0, zero, L00252D8C
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00252D7C
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252D7C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00252D8C:
    lw a1, 0x14(s1)
    jal func_002AFA30
    addiu a2, sp, 0x50
L00252D98:
    daddu s3, zero, zero
    sll v1, s3, 2
L00252DA0:
    addu v1, s1, v1
    addiu s2, v1, 0x4
    lw v1, 0x4(v1)
    bltzl v1, L00252E90
    addiu s3, s3, 0x1
    lw v0, 0x0(s1)
    beql v0, zero, L00252E2C
    lw v0, -0x4D3C(gp)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00252E18
    lw a1, 0x0(s2)
    lb v0, -0x5284(gp)
    bnez v0, L00252E08
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252E08:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x0(s2)
L00252E18:
    lw a0, -0x4D3C(gp)
    jal func_002AFAE0
    addiu a2, zero, 0x1
    b L00252E8C
    nop
L00252E2C:
    bnel v0, zero, L00252E80
    lw a1, 0x0(s2)
    lb v0, -0x5284(gp)
    bnez v0, L00252E70
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252E70:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x0(s2)
L00252E80:
    lw a0, -0x4D3C(gp)
    jal func_002AFAE0
    daddu a2, zero, zero
L00252E8C:
    addiu s3, s3, 0x1
L00252E90:
    slti v1, s3, 0x4
    bnel v1, zero, L00252DA0
    sll v1, s3, 2
    b L00253084
    lwc1 $f2, 0x18(s1)
L00252EA4:
    lbu v0, 0x399(s0)
    beqz v0, L00253078
    nop
    jal func_00253450
    addiu a2, sp, 0x50
    lw v1, 0x4(s1)
    addiu v0, zero, -0x1
    bnel v1, v0, L00252FA8
    lw v0, -0x4D3C(gp)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00252F20
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00252F10
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252F10:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00252F20:
    addiu a1, zero, 0x141
    addiu a2, sp, 0x50
    daddu a3, s0, zero
    jal func_002AF780
    daddu t0, zero, zero
    sw v0, 0x4(s1)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00252F90
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00252F80
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252F80:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00252F90:
    addiu a2, zero, 0x1
    lw a1, 0x4(s1)
    jal func_002AFB80
    daddu a3, zero, zero
    b L00253080
    nop
L00252FA8:
    bnel v0, zero, L00252FFC
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00252FEC
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252FEC:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00252FFC:
    lw a1, 0x4(s1)
    jal func_002AFA30
    addiu a2, sp, 0x50
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00253060
    lw v0, 0x0(s1)
    lb v0, -0x5284(gp)
    bnez v0, L00253050
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00253050:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw v0, 0x0(s1)
L00253060:
    lw a0, -0x4D3C(gp)
    lw a1, 0x4(s1)
    jal func_002AFAE0
    sltu a2, zero, v0
    b L00253080
    nop
L00253078:
    jal func_002530D0
    nop
L00253080:
    lwc1 $f2, 0x18(s1)
L00253084:
    mtc1 zero, $f1
    nop
    c.le.s $f2, $f1
    bc1tl L002530B4
    ld ra, 0x40(sp)
    lwc1 $f0, 0x3E0(s0)
    sub.s $f0, $f2, $f0
    c.lt.s $f0, $f1
    bc1f L002530B0
    swc1 $f0, 0x18(s1)
    swc1 $f1, 0x18(s1)
L002530B0:
    ld ra, 0x40(sp)
L002530B4:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

