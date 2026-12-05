/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001ECC90(void);
extern "C" void func_001ED970(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA490(void);
extern "C" void func_002745C0(void);
extern "C" void func_0038A810(void);
extern "C" void func_004424E0(void);
extern "C" void func_004E3260(void);
extern "C" void func_004E32D0(void);
extern "C" void func_004E3300(void);
extern "C" void func_004E3360(void);
extern "C" void func_004E33A0(void);
extern "C" void func_004E33E0(void);
extern "C" void func_004E3450(void);
extern "C" void func_004E3490(void);
extern "C" void func_004E3520(void);
extern "C" void func_004E3590(void);
extern "C" void func_004E3610(void);
extern "C" void func_004E3690(void);
extern "C" void func_004E36F0(void);
extern "C" void func_004E3750(void);
extern "C" void func_004E4890(void);
#pragma schedule off
extern "C" asm void func_004E2EB0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    daddu s0, a1, zero
    lw v1, 0x24(a0)
    beqz v1, L004E3244
    mov.s $f20, $f12
    lw v1, 0x14(s1)
    bnel v1, zero, L004E2F0C
    lw v1, 0x4(s1)
    lui v0, 0x3F00
    mtc1 v0, $f12
    jal func_002745C0
    addiu a0, s0, 0xA50
    lw a0, -0x5288(gp)
    beql a0, zero, L004E322C
    lw v1, 0x14(s1)
    addiu v1, zero, 0x1
    b L004E3228
    sb v1, 0x6C(a0)
L004E2F0C:
    sltiu at, v1, 0x7
    beqz at, L004E3228
    nop
    lui a0, 0x81
    sll v1, v1, 2
    addiu a0, a0, 0x4210
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    b L004E3248
    ld ra, 0x30(sp)
    lwc1 $f1, 0x18(s1)
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1tl L004E2F90
    lwc1 $f12, -0x7B08(gp)
    jal func_0038A810
    nop
    beqz v0, L004E2F8C
    nop
    lw v1, 0x4(s1)
    addiu v0, zero, 0x2
    bnel v1, v0, L004E2F8C
    sw zero, 0x4(s1)
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_004424E0
    daddu a0, v0, zero
    sw zero, 0x4(s1)
L004E2F8C:
    lwc1 $f12, -0x7B08(gp)
L004E2F90:
    jal func_002745C0
    addiu a0, s0, 0xA50
    b L004E3228
    nop
    lw v1, 0x20(s1)
    beql v1, zero, L004E2FC4
    lw a0, 0x0(s1)
    lw v1, -0x5288(gp)
    beqz v1, L004E2FC0
    nop
    sb zero, 0x6C(v1)
    sw zero, 0x20(s1)
L004E2FC0:
    lw a0, 0x0(s1)
L004E2FC4:
    addiu v1, zero, 0x78
    beql a0, v1, L004E3178
    daddu a0, s1, zero
    addiu v1, zero, 0x77
    beql a0, v1, L004E3164
    daddu a0, s1, zero
    addiu v1, zero, 0x76
    beql a0, v1, L004E3150
    daddu a0, s1, zero
    addiu v1, zero, 0x75
    beql a0, v1, L004E313C
    daddu a0, s1, zero
    addiu v1, zero, 0x74
    beql a0, v1, L004E3128
    daddu a0, s1, zero
    addiu v1, zero, 0x73
    beql a0, v1, L004E3114
    daddu a0, s1, zero
    addiu v1, zero, 0x72
    beql a0, v1, L004E3100
    daddu a0, s1, zero
    addiu v1, zero, 0x71
    beql a0, v1, L004E30EC
    daddu a0, s1, zero
    addiu v1, zero, 0x70
    beql a0, v1, L004E30D8
    daddu a0, s1, zero
    addiu v1, zero, 0x6F
    beql a0, v1, L004E30C4
    daddu a0, s1, zero
    addiu v1, zero, 0x6E
    beql a0, v1, L004E30B0
    daddu a0, s1, zero
    addiu v1, zero, 0x65
    beql a0, v1, L004E309C
    daddu a0, s1, zero
    addiu v1, zero, 0x66
    beql a0, v1, L004E3088
    daddu a0, s1, zero
    addiu v1, zero, 0x64
    beql a0, v1, L004E3074
    daddu a0, s1, zero
    b L004E3188
    lwc1 $f0, 0x10(s1)
L004E3074:
    daddu a1, s0, zero
    jal func_004E3260
    mov.s $f12, $f20
    b L004E3184
    nop
L004E3088:
    daddu a1, s0, zero
    jal func_004E32D0
    mov.s $f12, $f20
    b L004E3184
    nop
L004E309C:
    daddu a1, s0, zero
    jal func_004E3300
    mov.s $f12, $f20
    b L004E3184
    nop
L004E30B0:
    daddu a1, s0, zero
    jal func_004E3360
    mov.s $f12, $f20
    b L004E3184
    nop
L004E30C4:
    daddu a1, s0, zero
    jal func_004E33A0
    mov.s $f12, $f20
    b L004E3184
    nop
L004E30D8:
    daddu a1, s0, zero
    jal func_004E33E0
    mov.s $f12, $f20
    b L004E3184
    nop
L004E30EC:
    daddu a1, s0, zero
    jal func_004E3450
    mov.s $f12, $f20
    b L004E3184
    nop
L004E3100:
    daddu a1, s0, zero
    jal func_004E3490
    mov.s $f12, $f20
    b L004E3184
    nop
L004E3114:
    daddu a1, s0, zero
    jal func_004E3520
    mov.s $f12, $f20
    b L004E3184
    nop
L004E3128:
    daddu a1, s0, zero
    jal func_004E3590
    mov.s $f12, $f20
    b L004E3184
    nop
L004E313C:
    daddu a1, s0, zero
    jal func_004E36F0
    mov.s $f12, $f20
    b L004E3184
    nop
L004E3150:
    daddu a1, s0, zero
    jal func_004E3750
    mov.s $f12, $f20
    b L004E3184
    nop
L004E3164:
    daddu a1, s0, zero
    jal func_004E3610
    mov.s $f12, $f20
    b L004E3184
    nop
L004E3178:
    daddu a1, s0, zero
    jal func_004E3690
    mov.s $f12, $f20
L004E3184:
    lwc1 $f0, 0x10(s1)
L004E3188:
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1t L004E3228
    nop
    sub.s $f0, $f0, $f20
    c.le.s $f0, $f1
    bc1f L004E3228
    swc1 $f0, 0x10(s1)
    lw a0, -0x5028(gp)
    addiu v0, zero, 0x1
    daddu a1, zero, zero
    jal func_001ECC90
    sw v0, 0x34(a0)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x40
    jal func_001FA490
    addiu a1, v0, 0x120
    lw v0, -0x4EAC(gp)
    beql v0, zero, L004E31EC
    lw v0, -0x5028(gp)
    addiu a1, v0, 0x14A0
    jal func_001F9D70
    addiu a0, sp, 0x40
    lw v0, -0x5028(gp)
L004E31EC:
    addiu a1, sp, 0x40
    jal func_001FA490
    addiu a0, v0, 0x40
    lw v0, -0x5028(gp)
    lw v0, 0x38(v0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    beql v0, zero, L004E321C
    addiu v0, zero, 0x3
    addiu v0, zero, 0x4
    b L004E3220
    sw v0, 0x4(s1)
L004E321C:
    sw v0, 0x4(s1)
L004E3220:
    jal func_004E4890
    nop
L004E3228:
    lw v1, 0x14(s1)
L004E322C:
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lwc1 $f1, 0x3E0(s0)
    lwc1 $f0, 0x18(s1)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x18(s1)
L004E3244:
    ld ra, 0x30(sp)
L004E3248:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

