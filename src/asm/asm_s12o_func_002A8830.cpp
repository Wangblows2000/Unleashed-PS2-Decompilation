/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E370(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00176A80(void);
extern "C" void func_00176AD0(void);
extern "C" void func_00185AB0(void);
extern "C" void func_001D7EC0(void);
extern "C" void Message_MsgGetPathContainerAndIndex_MakeSharedPtr(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001FA490(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_002A8830(void) {
    addiu sp, sp, -0x110
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xBC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xAC(sp)
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    addiu a1, sp, 0xB0
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a2, sp, 0xA0
    lui a1, 0x7D
    addiu a0, sp, 0xE8
    addiu a1, a1, -0x2F58
    jal func_000DCC90
    daddiu s0, zero, 0x1
    addiu a0, sp, 0x108
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0xE8
    lw v1, 0x108(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L002A8924
    addiu a0, sp, 0xE8
    lw a0, 0x18(v1)
    beql a0, zero, L002A88F4
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L002A88FC
    lw a0, 0x0(v0)
L002A88F4:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L002A88FC:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x1790(v0)
    bnez v0, L002A8920
    nop
    lw v0, 0x108(sp)
    jal func_00176A80
    addiu a0, v0, 0x18
    andi s0, v0, 0xFF
L002A8920:
    addiu a0, sp, 0xE8
L002A8924:
    jal func_000D2760
    addiu a1, zero, -0x1
    beql s0, zero, L002A8944
    lui v0, 0xBF80
    lui v0, 0x3F80
    mtc1 v0, $f20
    b L002A894C
    addiu a0, sp, 0x80
L002A8944:
    mtc1 v0, $f20
    addiu a0, sp, 0x80
L002A894C:
    jal func_0016E610
    daddu a1, s1, zero
    addiu a0, sp, 0xB0
    jal func_001F9300
    addiu a1, sp, 0x80
    mul.s $f1, $f20, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L002A897C
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002A897C:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L002A899C
    sw v0, 0x8C(sp)
    addiu v0, zero, 0x1
    b L002A89A0
    sb v0, 0x68(s2)
L002A899C:
    sb zero, 0x68(s2)
L002A89A0:
    addiu a0, sp, 0x70
    daddu a1, s1, zero
    jal func_0016E610
    sb zero, 0x69(s2)
    lw a0, 0x114(s1)
    addiu a1, sp, 0x104
    addiu a2, sp, 0x100
    jal func_00167510
    addiu a3, zero, 0x108
    beql v0, zero, L002A89DC
    lwc1 $f12, -0x4D44(gp)
    jal func_00167660
    lw a0, 0x104(sp)
    lwc1 $f1, 0x100(sp)
    mul.s $f12, $f1, $f0
L002A89DC:
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    lbu v0, 0x68(s2)
    bnel v0, zero, L002A8A14
    daddu a0, s1, zero
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x90
    daddu a0, s1, zero
L002A8A14:
    addiu a1, sp, 0x10C
    jal func_001D7EC0
    addiu a2, sp, 0x90
    beql v0, zero, L002A8BC0
    lw a1, -0x6B1C(gp)
    jal Message_MsgGetPathContainerAndIndex_MakeSharedPtr
    addiu a0, sp, 0xF8
    lw v1, 0xF8(sp)
    lw v0, 0xFC(sp)
    sw v1, 0xE0(sp)
    beqz v0, L002A8A54
    sw v0, 0xE4(sp)
    lw v1, 0xE4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002A8A54:
    lw a3, 0x10C(sp)
    lui a1, 0x7D
    daddu a0, s1, zero
    addiu a1, a1, -0x2F50
    addiu a2, zero, 0x4E
    jal func_0016E8B0
    addiu t0, sp, 0xE0
    lw s4, 0xE4(sp)
    beqz s4, L002A8ABC
    andi s3, v0, 0xFF
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002A8ABC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002A8ABC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002A8ABC:
    beql s3, zero, L002A8B70
    lw s3, 0xFC(sp)
    lw v1, 0xF8(sp)
    lw v0, 0x10(v1)
    sw v0, 0x6C(s2)
    lw s3, 0x14(v1)
    lw v0, 0x70(s2)
    beql s3, v0, L002A8B48
    lw v0, 0xF8(sp)
    beql s3, zero, L002A8AF8
    lw s4, 0x70(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s3)
    lw s4, 0x70(s2)
L002A8AF8:
    beql s4, zero, L002A8B44
    sw s3, 0x70(s2)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002A8B40
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002A8B40
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002A8B40:
    sw s3, 0x70(s2)
L002A8B44:
    lw v0, 0xF8(sp)
L002A8B48:
    addiu a0, s2, 0x80
    lw v0, 0x18(v0)
    sw v0, 0x74(s2)
    lw v0, 0xF8(sp)
    jal func_001FA490
    addiu a1, v0, 0x20
    lw v0, 0xF8(sp)
    lw v0, 0x60(v0)
    sw v0, 0xC0(s2)
    lw s3, 0xFC(sp)
L002A8B70:
    beqz s3, L002A8C4C
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002A8C4C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002A8C4C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L002A8C4C
    nop
L002A8BC0:
    jal func_000DCC90
    addiu a0, sp, 0xD0
    daddu a1, s2, zero
    addiu a0, sp, 0xC8
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0xD0
    lw s0, 0xCC(sp)
    beql s0, zero, L002A8C2C
    addiu a0, sp, 0xD0
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002A8C28
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002A8C28
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002A8C28:
    addiu a0, sp, 0xD0
L002A8C2C:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    sw v1, 0xAC(sp)
    b L002A8CB4
    sw v1, 0xBC(sp)
L002A8C4C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s0, L002A8C70
    sw v0, 0x9C(sp)
    daddu a0, s1, zero
    jal func_0016E2C0
    addiu a1, zero, 0x7C
    b L002A8C80
    lui v0, 0x3FC0
L002A8C70:
    daddu a0, s1, zero
    jal func_0016E2C0
    addiu a1, zero, 0x7B
    lui v0, 0x3FC0
L002A8C80:
    mtc1 v0, $f12
    jal func_0016E370
    daddu a0, s1, zero
    jal func_00164070
    daddu a0, s2, zero
    lui v1, 0xBF80
    mtc1 v1, $f12
    jal func_00185AB0
    daddu a0, v0, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
L002A8CB4:
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

