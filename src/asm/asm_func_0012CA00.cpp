/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_00124910(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00124980(void);
extern "C" void func_00124AC0(void);
extern "C" void func_00124B60(void);
extern "C" void func_00125290(void);
extern "C" void func_00125370(void);
extern "C" void func_00126490(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00128410(void);
extern "C" void func_00128830(void);
extern "C" void func_00128840(void);
extern "C" void func_00131CD0(void);
extern "C" void func_00136AA0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_00138220(void);
extern "C" void func_001386C0(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_0012CA00(void) {
    addiu sp, sp, -0x150
    addiu v0, zero, 0x134
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    addiu s3, zero, -0x1
    sq s1, 0x10(sp)
    daddu s4, s3, zero
    sq s0, 0x0(sp)
    lw v1, 0x0(a0)
    bne v1, v0, L0012CDC4
    daddu s0, a0, zero
    jal func_0013C050
    addiu a0, s0, 0x10
    sw v0, 0x0(s0)
    jal func_00125290
    daddu a0, s0, zero
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x0(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x1(v0)
    jal func_00124B60
    daddu a0, s0, zero
    lw s3, 0x0(s0)
    addiu v0, zero, 0x3F
    beql s3, v0, L0012CC64
    daddu a0, s0, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L0012CADC
    addiu a0, s0, 0x64
    addiu v0, zero, 0x13E
    beq s3, v0, L0012CAD8
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L0012CAD8
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L0012CAD8
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L0012CAD8
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L0012CAD8
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L0012CAD8
    nop
    b L0012CDB0
    addiu a0, sp, 0x148
L0012CAD8:
    addiu a0, s0, 0x64
L0012CADC:
    jal func_00126490
    nop
    lw s2, 0x4(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    lbu s1, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s2, v0, L0012CB14
    daddu a0, s0, zero
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s0, zero
L0012CB14:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x130
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L0012CC48
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s3, v0, L0012CC44
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L0012CC44
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L0012CC44
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L0012CC44
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L0012CBD4
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L0012CB88
    nop
    b L0012CDAC
    nop
L0012CB88:
    beql s1, zero, L0012CBA4
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L0012CBA4:
    bnel s2, v0, L0012CBC0
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L0012CDAC
    nop
L0012CBC0:
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L0012CDAC
    nop
L0012CBD4:
    beql s1, zero, L0012CBF0
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L0012CBF0:
    bnel s2, v0, L0012CC0C
    lw a0, 0x4(s0)
    daddu a0, s0, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L0012CDAC
    nop
L0012CC0C:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    jal func_00137030
    daddu s1, v0, zero
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012CDAC
    nop
L0012CC44:
    addiu v0, zero, -0x2
L0012CC48:
    daddu a1, s3, zero
    xor v0, s2, v0
    daddu a0, s0, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L0012CDAC
    nop
L0012CC64:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    daddu a1, s4, zero
    daddu s5, v0, zero
    addiu a0, sp, 0x128
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s0)
    beql s5, v0, L0012CCEC
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s5, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L0012CCEC:
    jal func_00124970
    nop
    lw a0, 0x4(s0)
    daddu s2, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x120
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s0)
    daddu s3, v0, zero
    addiu a0, sp, 0x118
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s0)
    beql s5, v0, L0012CD70
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, s5, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L0012CD70:
    jal func_00124970
    nop
    lw a0, 0x4(s0)
    subu a3, v0, s3
    daddu a1, s3, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s0)
    subu v0, s2, s1
    daddu a1, s1, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s0)
L0012CDAC:
    addiu a0, sp, 0x148
L0012CDB0:
    jal func_00124910
    daddu a1, s0, zero
    jal func_00137030
    lw a0, 0x4(s0)
    daddu s3, v0, zero
L0012CDC4:
    lw v1, 0x0(s0)
    addiu v0, zero, 0x140
    bnel v1, v0, L0012D088
    lw v0, 0x0(s0)
    jal func_0013C050
    addiu a0, s0, 0x10
    sw v0, 0x0(s0)
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1E
    addiu a1, sp, 0x140
    sb v1, 0x144(sp)
    sb v0, 0x145(sp)
    sw zero, 0x140(sp)
    sb zero, 0x146(sp)
    jal func_00138220
    sb zero, 0x147(sp)
    jal func_00124970
    lw a0, 0x4(s0)
    lw v1, 0x0(s0)
    daddu s2, v0, zero
    addiu v0, zero, 0x141
    beq v1, v0, L0012D05C
    daddu s1, zero, zero
    b L0012D050
    lw s4, 0x0(s0)
L0012CE34:
    beql s4, v0, L0012CF48
    daddu a0, s0, zero
    addiu v0, zero, 0x136
    beql s4, v0, L0012CE60
    daddu a0, s0, zero
    addiu v0, zero, 0x11D
    beq s4, v0, L0012CE5C
    nop
    b L0012CF90
    lw a0, 0x4(s0)
L0012CE5C:
    daddu a0, s0, zero
L0012CE60:
    jal func_00126AE0
    nop
    addiu v0, zero, 0x11D
    bnel s4, v0, L0012CE8C
    lw a1, 0x4(s0)
    addiu a0, sp, 0x108
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x102
    b L0012CEA4
    addiu v0, sp, 0x108
L0012CE8C:
    lui a2, 0x7B
    addiu a0, sp, 0x100
    addiu a2, a2, -0x49D0
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu v0, sp, 0x100
L0012CEA4:
    lwc1 $f1, 0x0(v0)
    addiu a0, sp, 0xF8
    lwc1 $f0, 0x4(v0)
    daddu a1, s0, zero
    addiu a2, zero, 0x28
    swc1 $f1, 0x110(sp)
    jal func_00126540
    swc1 $f0, 0x114(sp)
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu s4, v0, zero
    jal func_00136AA0
    addiu a1, sp, 0x110
    lw a0, 0x4(s0)
    daddu a2, s4, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s0, zero
    jal func_00128840
    addiu a1, sp, 0x110
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s4, v0, zero
    lw v0, 0x4(s0)
    jal func_00128830
    addiu a0, v0, 0x3C
    lw a0, 0x4(s0)
    addiu a3, v0, -0x1
    daddu a2, s4, zero
    addiu a1, zero, 0x30
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012CFF8
    lw v1, 0x0(s0)
L0012CF48:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s0, zero
    addiu a0, sp, 0xF0
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x5D
    addiu a0, sp, 0xE8
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3D
    addiu a0, sp, 0xE0
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    b L0012CFF4
    nop
L0012CF90:
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s4, v0, zero
    addiu a0, sp, 0xD8
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x102
    lw a0, 0x4(s0)
    jal func_00136AA0
    addiu a1, sp, 0xD8
    lw a0, 0x4(s0)
    daddu a2, s4, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0xD0
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3D
    addiu a0, sp, 0xC8
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
L0012CFF4:
    lw v1, 0x0(s0)
L0012CFF8:
    addiu v0, zero, 0x2C
    bnel v1, v0, L0012D010
    lw a0, 0x4(s0)
    jal func_00126AE0
    daddu a0, s0, zero
    lw a0, 0x4(s0)
L0012D010:
    jal func_00137050
    addiu s1, s1, 0x1
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s5, v0, zero
    lw a0, 0x4(s0)
    jal func_00137030
    daddu s4, v0, zero
    lw a0, 0x4(s0)
    daddu a3, v0, zero
    daddu t0, s4, zero
    daddu t1, s5, zero
    addiu a1, zero, 0x3C
    jal func_00126930
    daddu a2, zero, zero
    lw s4, 0x0(s0)
L0012D050:
    addiu v0, zero, 0x141
    bnel s4, v0, L0012CE34
    addiu v0, zero, 0x5B
L0012D05C:
    lw a0, 0x4(s0)
    daddu a1, s2, zero
    daddu a3, s1, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00126AE0
    daddu a0, s0, zero
    jal func_00137030
    lw a0, 0x4(s0)
    daddu s4, v0, zero
    lw v0, 0x0(s0)
L0012D088:
    addiu a2, zero, 0x7B
    beql v0, a2, L0012D0A8
    addiu a0, sp, 0xC0
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xC0
L0012D0A8:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0xC0
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu v0, zero, -0x1
    beql s4, v0, L0012D0DC
    addiu v0, zero, -0x1
    jal func_00137050
    lw a0, 0x4(s0)
    addiu v0, zero, -0x1
L0012D0DC:
    beql s3, v0, L0012D0F0
    lw a0, 0x4(s0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
L0012D0F0:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x3B
    addiu a1, sp, 0x138
    sb v1, 0x13C(sp)
    sb v0, 0x13D(sp)
    sw s3, 0x138(sp)
    sb s4, 0x13E(sp)
    jal func_00138220
    sb zero, 0x13F(sp)
    jal func_00124970
    lw a0, 0x4(s0)
    b L0012D3DC
    lw v1, 0x0(s0)
L0012D12C:
    daddu s4, zero, zero
    bne v1, v0, L0012D17C
    daddu s3, zero, zero
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x1E
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00126AE0
    daddu a0, s0, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x2C
    jal func_00131CD0
    addiu a2, zero, 0x141
    daddiu s4, zero, 0x1
L0012D17C:
    lw v1, 0x0(s0)
    addiu v0, zero, 0x142
    bnel v1, v0, L0012D19C
    lw s1, 0x0(s0)
    daddu a0, s0, zero
    jal func_00126AE0
    daddiu s3, zero, 0x1
    lw s1, 0x0(s0)
L0012D19C:
    addiu v0, zero, 0x5B
    beql s1, v0, L0012D2B4
    daddu a0, s0, zero
    addiu v0, zero, 0x136
    beql s1, v0, L0012D1CC
    daddu a0, s0, zero
    addiu v0, zero, 0x11D
    beq s1, v0, L0012D1C8
    nop
    b L0012D2FC
    lw a0, 0x4(s0)
L0012D1C8:
    daddu a0, s0, zero
L0012D1CC:
    jal func_00126AE0
    nop
    addiu v0, zero, 0x11D
    bnel s1, v0, L0012D1F8
    lw a1, 0x4(s0)
    addiu a0, sp, 0xB0
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x102
    b L0012D210
    addiu v0, sp, 0xB0
L0012D1F8:
    lui a2, 0x7B
    addiu a0, sp, 0xA8
    addiu a2, a2, -0x49D0
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu v0, sp, 0xA8
L0012D210:
    lwc1 $f1, 0x0(v0)
    addiu a0, sp, 0xA0
    lwc1 $f0, 0x4(v0)
    daddu a1, s0, zero
    addiu a2, zero, 0x28
    swc1 $f1, 0xB8(sp)
    jal func_00126540
    swc1 $f0, 0xBC(sp)
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136AA0
    addiu a1, sp, 0xB8
    lw a0, 0x4(s0)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s0, zero
    jal func_00128840
    addiu a1, sp, 0xB8
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s1, v0, zero
    lw v0, 0x4(s0)
    jal func_00128830
    addiu a0, v0, 0x3C
    lw a0, 0x4(s0)
    addiu a3, v0, -0x1
    daddu a2, s1, zero
    addiu a1, zero, 0x30
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012D364
    lw v1, 0x0(s0)
L0012D2B4:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s0, zero
    addiu a0, sp, 0x98
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x5D
    addiu a0, sp, 0x90
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3D
    addiu a0, sp, 0x88
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    b L0012D360
    nop
L0012D2FC:
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s1, v0, zero
    addiu a0, sp, 0x80
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x102
    lw a0, 0x4(s0)
    jal func_00136AA0
    addiu a1, sp, 0x80
    lw a0, 0x4(s0)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x78
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3D
    addiu a0, sp, 0x70
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
L0012D360:
    lw v1, 0x0(s0)
L0012D364:
    addiu v0, zero, 0x3B
    bnel v1, v0, L0012D37C
    lw a0, 0x4(s0)
    jal func_00126AE0
    daddu a0, s0, zero
    lw a0, 0x4(s0)
L0012D37C:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s2, v0, zero
    beqz s4, L0012D3A0
    daddu s1, v0, zero
    jal func_00137050
    lw a0, 0x4(s0)
L0012D3A0:
    beql s3, zero, L0012D3AC
    daddu s5, zero, zero
    addiu s5, zero, 0x2
L0012D3AC:
    lw a0, 0x4(s0)
    jal func_00137030
    andi s3, s4, 0xFF
    lw a0, 0x4(s0)
    or v1, s3, s5
    daddu a3, v0, zero
    andi a2, v1, 0xFF
    daddu t0, s1, zero
    daddu t1, s2, zero
    jal func_00126930
    addiu a1, zero, 0x3C
    lw v1, 0x0(s0)
L0012D3DC:
    addiu v0, zero, 0x7D
    bnel v1, v0, L0012D12C
    addiu v0, zero, 0x140
    jal func_00126AE0
    daddu a0, s0, zero
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

