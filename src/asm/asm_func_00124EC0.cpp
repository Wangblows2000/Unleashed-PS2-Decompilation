/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001233F0(void);
extern "C" void func_001234F0(void);
extern "C" void func_001235B0(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00126930(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137050(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_00124EC0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_001235B0
    sq s0, 0x0(sp)
    lw a0, 0x0(s2)
L00124EEC:
    addiu v1, zero, 0x7C
    bnel a0, v1, L00124F1C
    lw a0, 0x0(s2)
    lui a2, 0x76
    daddu a0, s2, zero
    addiu a1, zero, 0x12
    addiu a2, a2, -0x5750
    jal func_001234F0
    addiu a3, zero, 0x2
    b L00124EEC
    lw a0, 0x0(s2)
L00124F18:
    lw a0, 0x0(s2)
L00124F1C:
    addiu v1, zero, 0x137
    beql a0, v1, L001251EC
    lui v1, 0x76
    addiu v1, zero, 0x118
    beql a0, v1, L00125170
    lui v1, 0x76
    addiu v1, zero, 0x10E
    beql a0, v1, L00124F48
    lw a0, 0x4(s2)
    b L00125268
    ld ra, 0x60(sp)
L00124F48:
    jal func_00137050
    nop
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu s0, v0, zero
    addiu v0, zero, 0x2B
    addiu a1, sp, 0xB8
    sb v0, 0xBC(sp)
    sb s0, 0xBD(sp)
    sw zero, 0xB8(sp)
    sb s3, 0xBE(sp)
    jal func_00138220
    sb zero, 0xBF(sp)
    lw a0, 0x4(s2)
    lw v0, 0x64(a0)
    beq s0, s3, L00124FB8
    addiu s1, v0, -0x1
    addiu v0, zero, 0xA
    addiu a1, sp, 0xB0
    sb v0, 0xB4(sp)
    sw s3, 0xB0(sp)
    sb s0, 0xB5(sp)
    sb zero, 0xB6(sp)
    jal func_00138220
    sb zero, 0xB7(sp)
L00124FB8:
    jal func_0013C050
    addiu a0, s2, 0x10
    sw v0, 0x0(s2)
    jal func_001233F0
    daddu a0, s2, zero
L00124FCC:
    lw v1, 0x0(s2)
L00124FD0:
    addiu v0, zero, 0x137
    beql v1, v0, L001250F0
    lui a2, 0x76
    addiu v0, zero, 0x118
    beql v1, v0, L001250D4
    lui a2, 0x76
    addiu v0, zero, 0x10E
    beql v1, v0, L00124FFC
    lw a0, 0x4(s2)
    b L0012510C
    lw v0, 0x4(s2)
L00124FFC:
    jal func_00137050
    nop
    lw a0, 0x4(s2)
    daddu s5, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu s4, v0, zero
    addiu a1, zero, 0x2B
    daddu a2, s4, zero
    daddu a3, zero, zero
    daddu t0, s5, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s2)
    beq s4, s5, L00125060
    daddu s3, v0, zero
    lw a0, 0x4(s2)
    daddu a3, s5, zero
    addiu a1, zero, 0xA
    daddu a2, s4, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00125060:
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_00124EC0
    daddu a0, s2, zero
    jal func_00124960
    lw a0, 0x4(s2)
    jal func_00137050
    lw a0, 0x4(s2)
    beql s4, v0, L001250A8
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a2, s4, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L001250A8:
    jal func_00124960
    nop
    jal func_00124970
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    subu a3, v0, s3
    daddu a1, s3, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    b L00124FD0
    lw v1, 0x0(s2)
L001250D4:
    daddu a0, s2, zero
    addiu a1, zero, 0x29
    addiu a2, a2, -0x5740
    jal func_001234F0
    daddu a3, zero, zero
    b L00124FCC
    nop
L001250F0:
    daddu a0, s2, zero
    addiu a1, zero, 0x2A
    addiu a2, a2, -0x5730
    jal func_001234F0
    daddu a3, zero, zero
    b L00124FCC
    nop
L0012510C:
    sb zero, 0xCC(v0)
    jal func_00137050
    lw a0, 0x4(s2)
    beql s0, v0, L00125148
    lw v0, 0x4(s2)
    lw a0, 0x4(s2)
    addiu v1, zero, 0xA
    addiu a1, sp, 0xA8
    sb v1, 0xAC(sp)
    sw v0, 0xA8(sp)
    sb s0, 0xAD(sp)
    sb zero, 0xAE(sp)
    jal func_00138220
    sb zero, 0xAF(sp)
    lw v0, 0x4(s2)
L00125148:
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    sb zero, 0xCC(v0)
    lw a0, 0x4(s2)
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s1
    b L00124F18
    nop
L00125170:
    lui v0, 0x76
    ld v1, -0x5740(v1)
    lwc1 $f0, -0x5738(v0)
    addiu a0, s2, 0x10
    sd v1, 0x98(sp)
    jal func_0013C050
    swc1 $f0, 0xA0(sp)
    sw v0, 0x0(s2)
    daddu a0, s2, zero
    jal func_0053A030
    addiu t9, sp, 0x98
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    jal func_00137050
    daddu s1, v0, zero
    lw a0, 0x4(s2)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu v1, zero, 0x29
    addiu a1, sp, 0x80
    sb v1, 0x84(sp)
    sb v0, 0x85(sp)
    sw s1, 0x80(sp)
    sb s0, 0x86(sp)
    jal func_00138220
    sb zero, 0x87(sp)
    b L00124F18
    nop
L001251EC:
    lui v0, 0x76
    ld v1, -0x5730(v1)
    lwc1 $f0, -0x5728(v0)
    addiu a0, s2, 0x10
    sd v1, 0x88(sp)
    jal func_0013C050
    swc1 $f0, 0x90(sp)
    sw v0, 0x0(s2)
    daddu a0, s2, zero
    jal func_0053A030
    addiu t9, sp, 0x88
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    jal func_00137050
    daddu s1, v0, zero
    lw a0, 0x4(s2)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu v1, zero, 0x2A
    addiu a1, sp, 0x78
    sb v1, 0x7C(sp)
    sb v0, 0x7D(sp)
    sw s1, 0x78(sp)
    sb s0, 0x7E(sp)
    jal func_00138220
    sb zero, 0x7F(sp)
    b L00124F18
    nop
L00125268:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

