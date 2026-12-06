/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_00116D20(void);
extern "C" void func_001191F0(void);
extern "C" void func_00119270(void);
extern "C" void sq_getstring(void);
extern "C" void func_00119AD0(void);
extern "C" void sq_throwerror(void);
extern "C" void func_0029F010(void);
extern "C" asm void SimpleModel_SqChainPlay(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    daddu a0, s0, zero
    jal func_00119AD0
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    addiu a1, zero, 0x2
    bnel s2, a1, L_002A2054
    addiu a1, zero, 0x3
    slti v0, s2, 0x2
    bnez v0, L_002A2028
    sw zero, 0x9C(sp)
    daddu a0, s0, zero
    jal sq_getstring
    addiu a2, sp, 0x9C
L_002A2028:
    lw a0, 0x110(s1)
    lwc1 $f12, -0x7EC4(gp)
    lw a1, 0x9C(sp)
    daddu a2, zero, zero
    jal func_0029F010
    daddu a3, zero, zero
    andi a1, v0, 0xFF
    jal func_00116D20
    daddu a0, s0, zero
    b L_002A2264
    addiu v0, zero, 0x1
L_002A2054:
    bnel s2, a1, L_002A20D4
    addiu a1, zero, 0x4
    slti v0, s2, 0x3
    bnel v0, zero, L_002A2088
    daddu v0, zero, zero
    daddu a0, s0, zero
    jal func_00119270
    addiu a2, sp, 0x98
    bltz v0, L_002A2084
    nop
    b L_002A2088
    lw v0, 0x98(sp)
L_002A2084:
    daddu v0, zero, zero
L_002A2088:
    sltu s3, zero, v0
    slti v0, s2, 0x2
    bnez v0, L_002A20A8
    sw zero, 0x94(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal sq_getstring
    addiu a2, sp, 0x94
L_002A20A8:
    lw a0, 0x110(s1)
    lwc1 $f12, -0x7EC4(gp)
    lw a1, 0x94(sp)
    daddu a2, s3, zero
    jal func_0029F010
    daddu a3, zero, zero
    andi a1, v0, 0xFF
    jal func_00116D20
    daddu a0, s0, zero
    b L_002A2264
    addiu v0, zero, 0x1
L_002A20D4:
    bnel s2, a1, L_002A2188
    addiu a1, zero, 0x5
    slti v0, s2, 0x4
    bnel v0, zero, L_002A2108
    daddu v0, zero, zero
    daddu a0, s0, zero
    jal func_00119270
    addiu a2, sp, 0x90
    bltz v0, L_002A2104
    nop
    b L_002A2108
    lw v0, 0x90(sp)
L_002A2104:
    daddu v0, zero, zero
L_002A2108:
    sltu s3, zero, v0
    slti v0, s2, 0x3
    bnel v0, zero, L_002A213C
    daddu v0, zero, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    jal func_00119270
    addiu a2, sp, 0x8C
    bltz v0, L_002A2138
    nop
    b L_002A213C
    lw v0, 0x8C(sp)
L_002A2138:
    daddu v0, zero, zero
L_002A213C:
    sltu s4, zero, v0
    slti v0, s2, 0x2
    bnez v0, L_002A215C
    sw zero, 0x88(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal sq_getstring
    addiu a2, sp, 0x88
L_002A215C:
    lw a0, 0x110(s1)
    lwc1 $f12, -0x7EC4(gp)
    lw a1, 0x88(sp)
    daddu a2, s4, zero
    jal func_0029F010
    daddu a3, s3, zero
    andi a1, v0, 0xFF
    jal func_00116D20
    daddu a0, s0, zero
    b L_002A2264
    addiu v0, zero, 0x1
L_002A2188:
    bnel s2, a1, L_002A2258
    lui a1, 0x7D
    slti v0, s2, 0x5
    bnez v0, L_002A21A8
    sw zero, 0x84(sp)
    daddu a0, s0, zero
    jal func_001191F0
    addiu a2, sp, 0x84
L_002A21A8:
    slti v0, s2, 0x4
    bnez v0, L_002A21D4
    lwc1 $f20, 0x84(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4
    jal func_00119270
    addiu a2, sp, 0x80
    bltzl v0, L_002A21D8
    daddu v0, zero, zero
    b L_002A21D8
    lw v0, 0x80(sp)
L_002A21D4:
    daddu v0, zero, zero
L_002A21D8:
    sltu s3, zero, v0
    slti v0, s2, 0x3
    bnel v0, zero, L_002A220C
    daddu v0, zero, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    jal func_00119270
    addiu a2, sp, 0x7C
    bltz v0, L_002A2208
    nop
    b L_002A220C
    lw v0, 0x7C(sp)
L_002A2208:
    daddu v0, zero, zero
L_002A220C:
    sltu s4, zero, v0
    slti v0, s2, 0x2
    bnez v0, L_002A222C
    sw zero, 0x78(sp)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal sq_getstring
    addiu a2, sp, 0x78
L_002A222C:
    lw a0, 0x110(s1)
    daddu a2, s4, zero
    lw a1, 0x78(sp)
    daddu a3, s3, zero
    jal func_0029F010
    mov.s $f12, $f20
    andi a1, v0, 0xFF
    jal func_00116D20
    daddu a0, s0, zero
    b L_002A2264
    addiu v0, zero, 0x1
L_002A2258:
    daddu a0, s0, zero
    jal sq_throwerror
    addiu a1, a1, -0x33D0
L_002A2264:
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xA0
}
/* SimpleModel_SqChainPlay was func_002A1FD0 (address 0x002A1FD0); evidence: analysis/naming/names.csv */
