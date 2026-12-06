/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E960(void);
extern "C" void func_0016EA00(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00176A80(void);
extern "C" void func_00176AD0(void);
extern "C" void func_00176D50(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_00185AB0(void);
extern "C" void Message_MsgCameraBeginQuickStep_MakeSharedPtr(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void CSonicContext_CStateQuickStep_vfunc04(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xCC(sp)
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    addiu a1, sp, 0xD0
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a2, sp, 0xC0
    lui a1, 0x7B
    addiu a0, sp, 0xF0
    addiu a1, a1, 0x6C00
    sb zero, 0x90(s2)
    jal func_000DCC90
    daddiu s0, zero, 0x1
    addiu a0, sp, 0xFC
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0xF0
    lw v1, 0xFC(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L001B3080
    addiu a0, sp, 0xF0
    lw a0, 0x18(v1)
    beql a0, zero, L001B3050
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001B3058
    lw a0, 0x0(v0)
L001B3050:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L001B3058:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x1790(v0)
    bnez v0, L001B307C
    nop
    lw v0, 0xFC(sp)
    jal func_00176A80
    addiu a0, v0, 0x18
    andi s0, v0, 0xFF
L001B307C:
    addiu a0, sp, 0xF0
L001B3080:
    jal func_000D2760
    addiu a1, zero, -0x1
    beql s0, zero, L001B30A0
    lui v0, 0xBF80
    lui v0, 0x3F80
    mtc1 v0, $f20
    b L001B30A8
    addiu a0, sp, 0xB0
L001B30A0:
    mtc1 v0, $f20
    addiu a0, sp, 0xB0
L001B30A8:
    jal func_0016E610
    daddu a1, s1, zero
    addiu a0, sp, 0xD0
    jal func_001F9300
    addiu a1, sp, 0xB0
    mul.s $f1, $f0, $f20
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1t L001B30F4
    sw v0, 0xBC(sp)
    daddu a0, s1, zero
    jal func_0016E2C0
    addiu a1, zero, 0x6D
    b L001B3100
    nop
L001B30F4:
    daddu a0, s1, zero
    jal func_0016E2C0
    addiu a1, zero, 0x6E
L001B3100:
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L001B3144
    addiu a0, sp, 0x80
    addiu a0, sp, 0xA0
    jal func_0016FF70
    addiu a1, sp, 0xC0
    addiu a0, sp, 0x90
    addiu a1, s2, 0x80
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    b L001B315C
    sw v0, 0xAC(sp)
L001B3144:
    addiu a1, s2, 0x80
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
L001B315C:
    beql s0, zero, L001B3194
    addiu a0, sp, 0x60
    addiu a0, sp, 0x70
    addiu a1, s2, 0x70
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x2E
    jal func_001856D0
    sw v0, 0x7C(sp)
    b L001B31CC
    daddu a0, s1, zero
L001B3194:
    jal func_0016FF70
    addiu a1, sp, 0xD0
    addiu a0, sp, 0x50
    addiu a1, s2, 0x70
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x2E
    sw v0, 0x5C(sp)
    jal func_001856E0
    sw v0, 0x6C(sp)
    daddu a0, s1, zero
L001B31CC:
    jal func_001856D0
    addiu a1, zero, 0x5
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_00185AB0
    daddu a0, s1, zero
    jal func_00176D50
    daddu a0, s2, zero
    jal func_001E6A50
    daddu a0, s1, zero
    bnel v0, zero, L001B32EC
    daddu a0, s1, zero
    jal Message_MsgCameraBeginQuickStep_MakeSharedPtr
    addiu a0, sp, 0xE8
    lw v1, 0xE8(sp)
    lw v0, 0xEC(sp)
    sw v1, 0xE0(sp)
    beqz v0, L001B3228
    sw v0, 0xE4(sp)
    lw v1, 0xE4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001B3228:
    jal func_0016EA00
    daddu a0, s1, zero
    lui a1, 0x7B
    daddu a3, v0, zero
    daddu a0, s1, zero
    addiu a1, a1, 0x6C10
    mtc1 zero, $f12
    addiu a2, zero, 0x4E
    jal func_0016E960
    addiu t0, sp, 0xE0
    lw s0, 0xE4(sp)
    beql s0, zero, L001B32A0
    lw s0, 0xEC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B329C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B329C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B329C:
    lw s0, 0xEC(sp)
L001B32A0:
    beqz s0, L001B32E8
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B32E8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B32E8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B32E8:
    daddu a0, s1, zero
L001B32EC:
    jal func_001856D0
    addiu a1, zero, 0x2C
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x9
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xCC(sp)
    sw v1, 0xDC(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on
/* CSonicContext_CStateQuickStep_vfunc04 was func_001B2F90 (address 0x001B2F90); evidence: analysis/naming/names.csv */
