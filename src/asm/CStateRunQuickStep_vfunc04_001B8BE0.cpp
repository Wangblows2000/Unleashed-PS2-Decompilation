/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E960(void);
extern "C" void func_0016EA00(void);
extern "C" void func_00176A80(void);
extern "C" void func_00176AD0(void);
extern "C" void func_00176D50(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void Message_MsgCameraBeginQuickStep_MakeSharedPtr(void);
extern "C" void func_001B8940(void);
extern "C" void func_001B8A20(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void CStateRunQuickStep_vfunc04(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x8C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x7C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6C(sp)
    daddu a0, s2, zero
    addiu a1, sp, 0x80
    addiu a2, sp, 0x70
    jal func_001B8940
    addiu a3, sp, 0x60
    lui a1, 0x7B
    sb zero, 0x91(s2)
    addiu v0, zero, 0x1
    addiu a0, sp, 0xA0
    sb v0, 0x92(s2)
    jal func_000DCC90
    addiu a1, a1, 0x7898
    addiu a0, sp, 0xAC
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0xA0
    lw v1, 0xAC(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L001B8CE4
    addiu a0, sp, 0xA0
    lw a0, 0x18(v1)
    beql a0, zero, L001B8CB4
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001B8CBC
    lw a0, 0x0(v0)
L001B8CB4:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L001B8CBC:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x1790(v0)
    bnez v0, L001B8CE0
    nop
    lw v0, 0xAC(sp)
    jal func_00176A80
    addiu a0, v0, 0x18
    sb v0, 0x92(s2)
L001B8CE0:
    addiu a0, sp, 0xA0
L001B8CE4:
    jal func_000D2760
    addiu a1, zero, -0x1
    lbu s0, 0x92(s2)
    jal func_00164070
    daddu a0, s2, zero
    jal func_001E6A50
    daddu a0, v0, zero
    beql v0, zero, L001B8D28
    daddu a0, s2, zero
    daddu a1, s0, zero
    daddu a0, s2, zero
    addiu a2, sp, 0x80
    addiu a3, sp, 0x70
    jal func_001B8A20
    addiu t0, sp, 0x60
    b L001B8D74
    nop
L001B8D28:
    jal func_00164070
    nop
    beql s0, zero, L001B8D48
    lui v1, 0xBF80
    lui v1, 0x3F80
    mtc1 v1, $f20
    b L001B8D50
    daddu a1, v0, zero
L001B8D48:
    mtc1 v1, $f20
    daddu a1, v0, zero
L001B8D50:
    jal func_0016E610
    addiu a0, sp, 0x50
    addiu a0, sp, 0x70
    jal func_001F9300
    addiu a1, sp, 0x50
    mul.s $f0, $f20, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
L001B8D74:
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L001B8DA8
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001856D0
    addiu a1, zero, 0x2E
    daddu a0, s1, zero
    jal func_0016E2C0
    addiu a1, zero, 0x6F
    b L001B8DC0
    daddu a0, s2, zero
L001B8DA8:
    jal func_001856E0
    addiu a1, zero, 0x2E
    daddu a0, s1, zero
    jal func_0016E2C0
    addiu a1, zero, 0x70
    daddu a0, s2, zero
L001B8DC0:
    jal func_00176D50
    nop
    jal Message_MsgCameraBeginQuickStep_MakeSharedPtr
    addiu a0, sp, 0x98
    lw v1, 0x98(sp)
    lw v0, 0x9C(sp)
    sw v1, 0x90(sp)
    beqz v0, L001B8DF4
    sw v0, 0x94(sp)
    lw v1, 0x94(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001B8DF4:
    jal func_0016EA00
    daddu a0, s1, zero
    lui a1, 0x7B
    daddu a3, v0, zero
    daddu a0, s1, zero
    addiu a1, a1, 0x78A0
    mtc1 zero, $f12
    addiu a2, zero, 0x122
    jal func_0016E960
    addiu t0, sp, 0x90
    lw s0, 0x94(sp)
    beql s0, zero, L001B8E6C
    lw s0, 0x9C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B8E68
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B8E68
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B8E68:
    lw s0, 0x9C(sp)
L001B8E6C:
    beql s0, zero, L001B8EB8
    daddu a0, s1, zero
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B8EB4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B8EB4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B8EB4:
    daddu a0, s1, zero
L001B8EB8:
    jal func_001856D0
    addiu a1, zero, 0x2D
    sb zero, 0x93(s2)
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x9
    daddu a0, s1, zero
    addiu a1, zero, 0x30
    jal func_001856C0
    sb zero, 0x94(s2)
    beqz v0, L001B8EF8
    nop
    addiu v1, zero, 0x1
    sb v1, 0x94(s2)
L001B8EF8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x6C(sp)
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on
/* CStateRunQuickStep_vfunc04 was func_001B8BE0 (address 0x001B8BE0); evidence: analysis/naming/names.csv */
