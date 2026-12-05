/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016DF10(void);
extern "C" void func_0016E4F0(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_00170A40(void);
extern "C" void func_00182E50(void);
extern "C" void func_00182E60(void);
extern "C" void func_00183250(void);
extern "C" void func_001835B0(void);
extern "C" void func_001835D0(void);
extern "C" void func_001856C0(void);
extern "C" void func_00188F90(void);
extern "C" void func_0018A7F0(void);
extern "C" void func_0018B630(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_0020F470(void);
extern "C" void func_00211690(void);
extern "C" void func_002119A0(void);
extern "C" void func_002119F0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_002131B0(void);
extern "C" void func_002131C0(void);
extern "C" void func_00213240(void);
extern "C" void func_00213680(void);
extern "C" void func_00290550(void);
#pragma schedule off
extern "C" asm void func_00263FC0(void) {
    addiu sp, sp, -0x290
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a2, zero
    jal func_00170A40
    mov.s $f20, $f12
    daddu s3, v0, zero
    daddu a1, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x28C(sp)
    jal func_00182E60
    daddu a0, s3, zero
    andi s1, v0, 0xFF
    jal func_00182E50
    daddu a0, s3, zero
    andi s0, v0, 0xFF
    addiu a0, sp, 0x260
    jal func_001835D0
    daddu a1, s3, zero
    addiu a0, sp, 0x250
    addiu a1, s4, 0x10
    jal func_000DB420
    addiu a2, sp, 0x260
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x25C(sp)
    jal func_0016DE60
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x230
    addiu a1, s4, 0x20
    jal func_000DB420
    addiu a2, sp, 0x240
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x23C(sp)
    jal func_00183250
    sw v0, 0x24C(sp)
    addiu a0, sp, 0x210
    daddu a1, s4, zero
    jal func_000DB420
    addiu a2, sp, 0x220
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x40
    sw v0, 0x21C(sp)
    addiu a2, s4, 0x10
    jal func_000DB420
    sw v0, 0x22C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x50
    sw v0, 0x20C(sp)
    jal func_000DB420
    addiu a2, s4, 0x20
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x30
    sw v0, 0x1FC(sp)
    jal func_000DB420
    daddu a2, s4, zero
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_001835B0
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x1C0
    addiu a1, s4, 0x60
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x1CC(sp)
    jal func_0016DF10
    sw v0, 0x1DC(sp)
    lwc1 $f0, 0x1B0(sp)
    daddu a0, s3, zero
    swc1 $f0, 0x70(s4)
    lwc1 $f0, 0x1B4(sp)
    swc1 $f0, 0x74(s4)
    lwc1 $f0, 0x1B8(sp)
    swc1 $f0, 0x78(s4)
    lwc1 $f0, 0x1BC(sp)
    jal func_0016E550
    swc1 $f0, 0x7C(s4)
    beqz s0, L002641A4
    daddu s2, v0, zero
    addiu a0, sp, 0x1A0
    jal func_001835B0
    daddu a1, s3, zero
    jal func_0018B630
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x190
    jal func_0016F6D0
    addiu a1, sp, 0x1A0
    addiu a0, s4, 0x20
    jal func_001F92E0
    addiu a1, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
L002641A4:
    lw a0, 0xD0(s3)
    lw t9, 0x1C(a0)
    lw t9, 0x8C(t9)
    jalr ra, t9
    nop
    jal func_00290550
    addiu a0, v0, 0x20
    beql v0, zero, L002642EC
    daddu a0, s3, zero
    lw a0, 0xD0(s3)
    lw t9, 0x1C(a0)
    lw t9, 0x8C(t9)
    jalr ra, t9
    nop
    addiu a1, v0, 0x20
    jal func_0016E4F0
    addiu a0, sp, 0x270
    lwc1 $f0, 0x278(sp)
    addiu a0, sp, 0x150
    addiu a1, s4, 0x70
    neg.s $f0, $f0
    jal func_001FA1B0
    swc1 $f0, 0x278(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x150
    jal func_001FA620
    addiu a2, sp, 0x270
    addiu a0, sp, 0x130
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x10
    sw v0, 0x13C(sp)
    jal func_00212E30
    sw v0, 0x14C(sp)
    daddu a0, s2, zero
    jal func_00212DD0
    addiu a1, s4, 0x20
    daddu a0, s2, zero
    jal func_002119A0
    addiu a1, sp, 0x270
    addiu a0, sp, 0x120
    jal func_0016DF10
    daddu a1, s3, zero
    daddu a0, s2, zero
    jal func_00211690
    addiu a1, sp, 0x120
    jal func_00188F90
    daddu a0, s3, zero
    daddu a1, v0, zero
    jal func_002131B0
    daddu a0, s2, zero
    jal func_0018A7F0
    daddu a0, s3, zero
    mov.s $f12, $f0
    jal func_002131C0
    daddu a0, s2, zero
    lwc1 $f12, -0x7E64(gp)
    jal func_00213240
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_00213680
    addiu a1, sp, 0x270
    daddu a0, s2, zero
    jal func_0020F470
    mov.s $f12, $f20
    addiu a0, sp, 0x110
    jal func_00212E20
    daddu a1, s2, zero
    addiu a0, sp, 0x100
    addiu a1, s4, 0x20
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x27C(sp)
    daddu a0, s3, zero
L002642EC:
    jal func_001856C0
    addiu a1, zero, 0x48
    beqz v0, L0026431C
    nop
    lui a2, 0x7C
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
L0026431C:
    beql s1, zero, L0026438C
    daddu a0, s2, zero
    addiu a0, sp, 0xE0
    jal func_001835B0
    daddu a1, s3, zero
    addiu a0, sp, 0xD0
    jal func_001835B0
    daddu a1, s3, zero
    addiu a0, sp, 0x280
    jal func_001F9300
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    nop
    c.lt.s $f12, $f0
    bc1fl L0026435C
    mov.s $f12, $f0
L0026435C:
    addiu a0, sp, 0xC0
    jal func_0016F6E0
    addiu a1, sp, 0xD0
    addiu a0, sp, 0x280
    jal func_001F92F0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    daddu a0, s2, zero
L0026438C:
    jal func_00212E30
    addiu a1, s4, 0x10
    daddu a0, s2, zero
    jal func_00212DD0
    addiu a1, s4, 0x20
    daddu a0, s2, zero
    jal func_002119A0
    addiu a1, sp, 0x280
    addiu a0, sp, 0xB0
    jal func_0016DF10
    daddu a1, s3, zero
    daddu a0, s2, zero
    jal func_00211690
    addiu a1, sp, 0xB0
    jal func_00188F90
    daddu a0, s3, zero
    daddu a1, v0, zero
    jal func_002131B0
    daddu a0, s2, zero
    jal func_0018A7F0
    daddu a0, s3, zero
    mov.s $f12, $f0
    jal func_002131C0
    daddu a0, s2, zero
    lwc1 $f12, -0x7E64(gp)
    jal func_00213240
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_00213680
    addiu a1, sp, 0x280
    mov.s $f12, $f20
    jal func_0020F470
    daddu a0, s2, zero
    addiu a0, sp, 0xA0
    jal func_002119F0
    daddu a1, s2, zero
    addiu a0, sp, 0x90
    daddu a1, s4, zero
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x80
    sw v0, 0x9C(sp)
    jal func_00212E20
    sw v0, 0xAC(sp)
    addiu a1, s4, 0x20
    addiu a0, sp, 0x70
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
    sw v1, 0x28C(sp)
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x290
}
#pragma schedule on

