/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00164070(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001DC4D0(void);
extern "C" void func_001E6A40(void);
extern "C" void func_001E6A60(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA620(void);
#pragma schedule off
extern "C" asm void func_0042FF10(void) {
    addiu sp, sp, -0x260
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu a0, a1, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0x240
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x24C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x23C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x22C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x21C(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x230
    addiu a2, sp, 0x220
    addiu a3, sp, 0x210
    addiu t0, sp, 0x25C
    jal func_001E6A60
    addiu t1, sp, 0x258
    jal func_001E6A40
    daddu a0, s1, zero
    lw v1, 0x14(v0)
    beqz v1, L00430264
    daddu s0, v0, zero
    addiu v0, zero, 0x1
    beql v1, v0, L0042FFD8
    lui v0, 0x85
    b L00430264
    nop
L0042FFD8:
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x20C(sp)
    lw v1, 0x18(s0)
    addiu v0, zero, 0x4
    beql v1, v0, L004300D8
    lui v0, 0x85
    addiu v0, zero, 0x3
    beql v1, v0, L0043009C
    lui v0, 0x85
    addiu v0, zero, 0x2
    beql v1, v0, L00430060
    lui v0, 0x85
    addiu v0, zero, 0x1
    beql v1, v0, L00430024
    lui v0, 0x85
    b L00430114
    addiu a0, sp, 0xE0
L00430024:
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x200
    sw v0, 0x1AC(sp)
    addiu a2, sp, 0x1A0
    lui v0, 0x3F80
    sw zero, 0x1A4(sp)
    sw v0, 0x1A0(sp)
    jal func_000DB420
    sw zero, 0x1A8(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
    b L00430110
    sw v0, 0x1AC(sp)
L00430060:
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x200
    sw v0, 0x18C(sp)
    addiu a2, sp, 0x180
    lui v0, 0xBF80
    sw zero, 0x184(sp)
    sw v0, 0x180(sp)
    jal func_000DB420
    sw zero, 0x188(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    b L00430110
    sw v0, 0x18C(sp)
L0043009C:
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x200
    sw v0, 0x16C(sp)
    addiu a2, sp, 0x160
    lui v0, 0x3F80
    sw zero, 0x160(sp)
    sw v0, 0x168(sp)
    jal func_000DB420
    sw zero, 0x164(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    b L00430110
    sw v0, 0x16C(sp)
L004300D8:
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x200
    sw v0, 0x14C(sp)
    addiu a2, sp, 0x140
    lui v0, 0xBF80
    sw zero, 0x140(sp)
    sw v0, 0x148(sp)
    jal func_000DB420
    sw zero, 0x144(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
L00430110:
    addiu a0, sp, 0xE0
L00430114:
    addiu a1, sp, 0x200
    jal func_001F8BE0
    addiu a2, sp, 0x210
    addiu a0, sp, 0xF0
    jal func_001F8A30
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x1C0
    jal func_001FA490
    addiu a1, sp, 0xF0
    daddu a2, s2, zero
    addiu a0, sp, 0xD0
    jal func_001FA620
    addiu a1, sp, 0x1C0
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x240
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    jal func_001DC4D0
    sw v0, 0xDC(sp)
    beqz v0, L00430258
    nop
    addiu a0, sp, 0x1B0
    jal func_001F93C0
    addiu a1, sp, 0x210
    addiu a0, sp, 0xB0
    jal func_0016FF70
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0xB0
    jal func_001F9300
    addiu a1, sp, 0x240
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    mov.s $f20, $f0
    jal func_0016FF70
    sw v0, 0xBC(sp)
    mov.s $f12, $f20
    addiu a0, sp, 0x90
    jal func_0016F6E0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x240
    jal func_001F92F0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    sw v0, 0x9C(sp)
    jal func_001F93C0
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    jal func_001F9300
    sw v0, 0x8C(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x70
    jal func_0016F6E0
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x240
    jal func_001F92F0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    jal func_001F92E0
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x60
    jal func_001F93C0
    addiu a1, sp, 0x240
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x1BC(sp)
L00430258:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
L00430264:
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    jal func_001F9760
    sw v0, 0xC(s3)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
    sw v1, 0x23C(sp)
    sw v1, 0x24C(sp)
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x260
}
#pragma schedule on

