/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010BD30(void);
extern "C" void func_001F11E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FF1D0(void);
extern "C" void func_00201C00(void);
extern "C" void func_00201D30(void);
extern "C" void Message_MsgIsBrokenForecast_MakeSharedPtr(void);
extern "C" void func_00213A90(void);
extern "C" void func_002A66B0(void);
#pragma schedule off
extern "C" asm void func_00213320(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a3, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, t0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    sb zero, 0x0(a2)
    daddu s0, a2, zero
    beqz s4, L00213658
    sb zero, 0x0(a1)
    lw t9, 0x0(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    lw t9, 0x0(s4)
    daddu s3, v0, zero
    lw t9, 0x18(t9)
    jalr ra, t9
    daddu a0, s4, zero
    daddu a0, s3, zero
    jal func_001FF1D0
    daddu a1, v0, zero
    bnel v0, zero, L002133A4
    lw t9, 0x0(s4)
    addiu v1, zero, 0x1
    b L00213658
    sb v1, 0x0(s1)
L002133A4:
    daddu a0, s4, zero
    lw t9, 0x28(t9)
    jalr ra, t9
    addiu a1, zero, 0x2002
    beql v0, zero, L0021365C
    ld ra, 0x60(sp)
    daddu a0, s4, zero
    addiu a1, zero, 0x2002
    jal func_00201D30
    addiu a2, sp, 0xB8
    lw a1, 0x94(s5)
    jal func_002A66B0
    lw a0, 0xB8(sp)
    beqz v0, L00213658
    nop
    jal func_00201C00
    daddu a0, s5, zero
    daddu a0, s4, zero
    jal func_00201C00
    daddu s4, v0, zero
    daddu s3, v0, zero
    daddu a1, s2, zero
    lw v0, 0x94(s5)
    addiu a0, sp, 0x80
    jal func_001F11E0
    sw v0, 0xB4(sp)
    lui v0, 0x85
    addiu a1, s5, 0x120
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    jal func_001F9760
    sw v0, 0x7C(sp)
    addiu v0, zero, 0x1
    addiu a0, sp, 0xA8
    sw v0, 0xB0(sp)
    addiu a1, sp, 0xB4
    addiu a2, sp, 0xB0
    addiu a3, sp, 0x80
    jal func_00213A90
    addiu t0, sp, 0x70
    lw v1, 0xA8(sp)
    lw v0, 0xAC(sp)
    sw v1, 0xA0(sp)
    beqz v0, L00213468
    sw v0, 0xA4(sp)
    lw v1, 0xA4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00213468:
    jal func_0010BB70
    daddu a0, s3, zero
    lui a1, 0x7C
    daddu a3, v0, zero
    daddu a0, s4, zero
    addiu a1, a1, 0x5000
    mtc1 zero, $f12
    addiu a2, zero, 0x756
    jal func_0010BD30
    addiu t0, sp, 0xA0
    lw s2, 0xA4(sp)
    beql s2, zero, L002134E0
    lw s2, 0xAC(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002134DC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002134DC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002134DC:
    lw s2, 0xAC(sp)
L002134E0:
    beql s2, zero, L0021352C
    addiu v0, zero, 0x1
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00213528
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00213528
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00213528:
    addiu v0, zero, 0x1
L0021352C:
    addiu a0, sp, 0x98
    sb v0, 0xBF(sp)
    addiu a1, sp, 0xBF
    addiu a2, sp, 0xB4
    jal Message_MsgIsBrokenForecast_MakeSharedPtr
    addiu a3, sp, 0xB0
    lw v1, 0x98(sp)
    lw v0, 0x9C(sp)
    sw v1, 0x90(sp)
    beqz v0, L00213568
    sw v0, 0x94(sp)
    lw v1, 0x94(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00213568:
    jal func_0010BB70
    daddu a0, s3, zero
    lui a1, 0x7C
    daddu a0, s4, zero
    addiu a1, a1, 0x5000
    addiu a2, zero, 0x75A
    daddu a3, v0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x90
    lw s3, 0x94(sp)
    beqz s3, L002135D8
    andi s2, v0, 0xFF
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L002135D8
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L002135D8
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002135D8:
    lw s3, 0x9C(sp)
    beqz s3, L00213624
    nop
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L00213624
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L00213624
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00213624:
    beql s2, zero, L00213640
    addiu v1, zero, 0x1
    lbu a0, 0xBF(sp)
    addiu v1, zero, 0x1
    bne a0, v1, L00213648
    nop
    addiu v1, zero, 0x1
L00213640:
    sb v1, 0x0(s0)
    sb v1, 0x0(s1)
L00213648:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
L00213658:
    ld ra, 0x60(sp)
L0021365C:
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

