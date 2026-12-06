/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_000D1CA0(void);
extern "C" void func_000D23E0(void);
extern "C" void Heap_Alloc(void);
extern "C" void func_000D6700(void);
extern "C" void func_000D6BD0(void);
extern "C" void TextureArchiveData_Construct(void);
extern "C" void func_000DE040(void);
extern "C" void func_000FDAF0(void);
extern "C" void func_000FDEA0(void);
extern "C" void func_006584E0(void);
extern "C" void func_0067DA60(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681AF0(void);
extern "C" void func_00683658(void);
extern "C" asm void func_000D1D70(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x5318(gp)
    beqz v0, L_000D1DB0
    daddu s6, a0, zero
    jal func_000D1CA0
    nop
L_000D1DB0:
    lui a2, 0x7A
    addiu a0, sp, 0xB0
    daddu a1, s6, zero
    jal func_000FDEA0
    addiu a2, a2, 0x60D0
    lw v1, 0xB4(sp)
    daddu s4, zero, zero
    addiu a0, s4, 0x8
    sll v0, v1, 2
    addu v0, v0, v1
    sll v0, v0, 3
    addu s4, a0, v0
    andi v0, s4, 0x1F
    beql v0, zero, L_000D1DF8
    daddu s3, s4, zero
    ori v0, s4, 0x1F
    addiu s4, v0, 0x1
    daddu s3, s4, zero
L_000D1DF8:
    b L_000D1E4C
    daddu s0, zero, zero
L_000D1E00:
    lw v0, 0xB8(sp)
    addu v1, v1, s0
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x1
    beql v0, zero, L_000D1E24
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L_000D1E24:
    jal func_000FDAF0
    daddu a0, s6, zero
    lw v0, 0x18(v0)
    addu s4, s4, v0
    andi v0, s4, 0x1F
    beql v0, zero, L_000D1E4C
    addiu s0, s0, 0x1
    ori v0, s4, 0x1F
    addiu s4, v0, 0x1
    addiu s0, s0, 0x1
L_000D1E4C:
    lw v0, 0xB4(sp)
    sltu v0, s0, v0
    bnel v0, zero, L_000D1E00
    sll v1, s0, 1
    daddu a0, s4, zero
    addiu a1, zero, 0x1
    daddu a2, zero, zero
    jal Heap_Alloc
    daddu a3, zero, zero
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x1C
    beql v0, zero, L_000D1E90
    sw v0, -0x5318(gp)
    jal TextureArchiveData_Construct
    daddu a0, v0, zero
    sw v0, -0x5318(gp)
L_000D1E90:
    bnel v0, zero, L_000D1EB4
    daddu a0, zero, zero
    jal func_000D6700
    daddu a0, s2, zero
    addiu a0, sp, 0xB0
    jal func_000D23E0
    daddu a1, zero, zero
    b L_000D1FF8
    daddu v0, zero, zero
L_000D1EB4:
    jal func_006584E0
    nop
    addiu v0, s2, 0x8
    lui v1, 0x5458
    sq v0, 0xA0(sp)
    daddu s1, zero, zero
    ori v0, v1, 0x4153
    sw v0, 0x0(s2)
    lw v0, 0xB4(sp)
    b L_000D1FB4
    sw v0, 0x4(s2)
L_000D1EE0:
    lw v0, 0xB8(sp)
    addu v1, v1, s1
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x1
    beql v0, zero, L_000D1F04
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L_000D1F04:
    jal func_000FDAF0
    daddu a0, s6, zero
    sll v1, s1, 2
    daddu fp, v0, zero
    addu v1, v1, s1
    sll a0, v1, 3
    lq v1, 0xA0(sp)
    addu a0, v1, a0
    sw s3, 0x0(a0)
    addiu s5, a0, 0x8
    lw v1, 0x18(v0)
    sw v1, 0x4(a0)
    lw s0, 0x8(v0)
    jal func_00681AF0
    daddu a0, s0, zero
    b L_000D1F70
    addiu s7, v0, -0x4
L_000D1F48:
    jal func_0067DA60
    lb a0, 0x0(s0)
    beql v0, zero, L_000D1F60
    lb v0, 0x0(s0)
    jal func_00683658
    lb a0, 0x0(s0)
L_000D1F60:
    sb v0, 0x0(s5)
    addiu s7, s7, -0x1
    addiu s5, s5, 0x1
    addiu s0, s0, 0x1
L_000D1F70:
    bgtz s7, L_000D1F48
    nop
    sb zero, 0x0(s5)
    addu a0, s2, s3
    lw a1, 0x14(fp)
    lw v0, 0x18(fp)
    addu v0, a1, v0
    jal func_0067EB10
    subu a2, v0, a1
    lw v0, 0x18(fp)
    addu s3, s3, v0
    andi v0, s3, 0x1F
    beql v0, zero, L_000D1FB4
    addiu s1, s1, 0x1
    ori v0, s3, 0x1F
    addiu s3, v0, 0x1
    addiu s1, s1, 0x1
L_000D1FB4:
    lw v0, 0xB4(sp)
    sltu v0, s1, v0
    bnel v0, zero, L_000D1EE0
    sll v1, s1, 1
    jal func_006584E0
    daddu a0, zero, zero
    lw a0, -0x5318(gp)
    daddu a1, s2, zero
    jal func_000DE040
    daddu a2, s4, zero
    lbu v0, -0x5314(gp)
    addiu a0, sp, 0xB0
    daddu a1, zero, zero
    ori v0, v0, 0x1
    jal func_000D23E0
    sb v0, -0x5314(gp)
    addiu v0, zero, 0x1
L_000D1FF8:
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
    addiu sp, sp, 0xC0
}
