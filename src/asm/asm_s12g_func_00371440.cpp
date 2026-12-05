/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000F98C0(void);
extern "C" void func_001192E0(void);
extern "C" void func_00119AD0(void);
extern "C" void func_002C1020(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_002C2510(void);
extern "C" void func_0036E750(void);
extern "C" void func_0036E880(void);
extern "C" void func_00420340(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00371440(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_00119AD0
    daddu a0, s2, zero
    daddu s1, v0, zero
    addiu v0, zero, 0x3
    bnel s1, v0, L00371688
    addiu v0, zero, 0x1
    slti v0, s1, 0x2
    bnez v0, L00371494
    sw zero, 0xD4(sp)
    daddu a0, s2, zero
    addiu a1, zero, 0x2
    jal func_001192E0
    addiu a2, sp, 0xD4
L00371494:
    lw a1, 0xD4(sp)
    jal func_000DCC90
    addiu a0, sp, 0xC0
    slti v0, s1, 0x3
    bnez v0, L003714BC
    sw zero, 0xD0(sp)
    daddu a0, s2, zero
    addiu a1, zero, 0x3
    jal func_001192E0
    addiu a2, sp, 0xD0
L003714BC:
    lw a1, 0xD0(sp)
    jal func_000DCC90
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xA0
    jal func_000F98C0
    addiu a1, sp, 0xC0
    daddu a0, s0, zero
    addiu a1, sp, 0xA0
    jal func_0036E750
    addiu a2, sp, 0xDC
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    jal func_000F98C0
    addiu a1, sp, 0xB0
    daddu a0, s0, zero
    addiu a1, sp, 0x90
    jal func_0036E880
    addiu a2, sp, 0xD8
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x1
    addu v0, s0, v0
    lw s1, 0xDC(sp)
    lw v1, -0x5FC0(v0)
    addiu v0, zero, 0x2
    beq v1, v0, L00371668
    lw s2, 0xD8(sp)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0037158C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0037157C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xBF8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0037157C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0037158C:
    addiu a1, zero, 0x9
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    lui v0, 0x1
    lui a1, 0x76
    addu v0, s0, v0
    addiu a1, a1, 0xA40
    addiu a0, sp, 0x70
    sw zero, -0x5FC0(v0)
    addiu v1, zero, 0x7
L003715B8:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L003715B8
    nop
    sll v0, s1, 2
    addu v0, v0, sp
    bnez s2, L003715EC
    lw s3, 0x70(v0)
    b L003715F0
    daddu s1, zero, zero
L003715EC:
    addiu s1, zero, 0x1
L003715F0:
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00371648
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00371638
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xBF8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00371638:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L00371648:
    daddu a1, s3, zero
    lw a0, 0x8(v0)
    jal func_002C1020
    daddu a2, s1, zero
    lui v0, 0x1
    addiu v1, zero, 0x2
    addu v0, s0, v0
    sw v1, -0x5FC0(v0)
L00371668:
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC0
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0037183C
    daddu v0, zero, zero
L00371688:
    bnel s1, v0, L00371834
    xori v0, s1, 0x4
    jal func_00420340
    nop
    lw s2, 0x369C(v0)
    slti at, s2, 0x7
    beql at, zero, L0037183C
    daddu v0, zero, zero
    bltzl s2, L003716DC
    daddu s1, zero, zero
    slti at, s2, 0x7
    bnez at, L003716C8
    nop
    daddu s1, zero, zero
    b L003716DC
    nop
L003716C8:
    jal func_00420340
    nop
    sll v1, s2, 2
    addu v0, v0, v1
    lw s1, 0x3C94(v0)
L003716DC:
    lui v0, 0x1
    addiu v1, zero, 0x2
    addu v0, s0, v0
    lw v0, -0x5FC0(v0)
    beq v0, v1, L00371828
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0037174C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0037173C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xBF8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0037173C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0037174C:
    addiu a1, zero, 0x9
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    lui v0, 0x1
    lui a1, 0x76
    addu v0, s0, v0
    addiu a1, a1, 0xA40
    addiu a0, sp, 0x50
    sw zero, -0x5FC0(v0)
    addiu v1, zero, 0x7
L00371778:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L00371778
    nop
    sll v0, s2, 2
    addu v0, v0, sp
    bnez s1, L003717AC
    lw s2, 0x50(v0)
    b L003717B0
    daddu s1, zero, zero
L003717AC:
    addiu s1, zero, 0x1
L003717B0:
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00371808
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003717F8
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0xBF8
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003717F8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L00371808:
    daddu a1, s2, zero
    lw a0, 0x8(v0)
    jal func_002C1020
    daddu a2, s1, zero
    lui v0, 0x1
    addiu v1, zero, 0x2
    addu v0, s0, v0
    sw v1, -0x5FC0(v0)
L00371828:
    daddu v0, zero, zero
    b L0037183C
    nop
L00371834:
    sltu v0, zero, v0
    negu v0, v0
L0037183C:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

