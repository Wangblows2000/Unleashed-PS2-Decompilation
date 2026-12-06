/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void TObject_Destruct(void);
#pragma schedule off
extern "C" asm void CEnemiesNutsPool_Destruct(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L002ECB1C
    daddu s0, a1, zero
    lui v1, 0x85
    addiu v0, s1, 0x110
    addiu v1, v1, 0x3C00
    sw v1, 0x1C(s1)
    beqz v0, L002EBF40
    sw zero, -0x4CB4(gp)
    addiu v0, s1, 0x114
    beql v0, zero, L002EBF44
    addiu v0, s1, 0x108
    lw s2, 0x114(s1)
    beqz s2, L002EBF40
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EBF40
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EBF40
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EBF40:
    addiu v0, s1, 0x108
L002EBF44:
    beql v0, zero, L002EBFA8
    addiu v0, s1, 0x100
    addiu v0, s1, 0x10C
    beqz v0, L002EBFA4
    nop
    lw s2, 0x10C(s1)
    beqz s2, L002EBFA4
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EBFA4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EBFA4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EBFA4:
    addiu v0, s1, 0x100
L002EBFA8:
    beql v0, zero, L002EC00C
    addiu v0, s1, 0xF8
    addiu v0, s1, 0x104
    beqz v0, L002EC008
    nop
    lw s2, 0x104(s1)
    beqz s2, L002EC008
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC008
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC008
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC008:
    addiu v0, s1, 0xF8
L002EC00C:
    beql v0, zero, L002EC070
    addiu v0, s1, 0xF0
    addiu v0, s1, 0xFC
    beqz v0, L002EC06C
    nop
    lw s2, 0xFC(s1)
    beqz s2, L002EC06C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC06C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC06C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC06C:
    addiu v0, s1, 0xF0
L002EC070:
    beql v0, zero, L002EC0D4
    addiu v0, s1, 0xE8
    addiu v0, s1, 0xF4
    beqz v0, L002EC0D0
    nop
    lw s2, 0xF4(s1)
    beqz s2, L002EC0D0
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC0D0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC0D0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC0D0:
    addiu v0, s1, 0xE8
L002EC0D4:
    beql v0, zero, L002EC138
    addiu v0, s1, 0xE0
    addiu v0, s1, 0xEC
    beqz v0, L002EC134
    nop
    lw s2, 0xEC(s1)
    beqz s2, L002EC134
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC134
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC134
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC134:
    addiu v0, s1, 0xE0
L002EC138:
    beql v0, zero, L002EC19C
    addiu v0, s1, 0xD8
    addiu v0, s1, 0xE4
    beqz v0, L002EC198
    nop
    lw s2, 0xE4(s1)
    beqz s2, L002EC198
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC198
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC198
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC198:
    addiu v0, s1, 0xD8
L002EC19C:
    beql v0, zero, L002EC200
    addiu v0, s1, 0xD0
    addiu v0, s1, 0xDC
    beqz v0, L002EC1FC
    nop
    lw s2, 0xDC(s1)
    beqz s2, L002EC1FC
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC1FC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC1FC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC1FC:
    addiu v0, s1, 0xD0
L002EC200:
    beql v0, zero, L002EC264
    addiu v0, s1, 0xC8
    addiu v0, s1, 0xD4
    beqz v0, L002EC260
    nop
    lw s2, 0xD4(s1)
    beqz s2, L002EC260
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC260
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC260
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC260:
    addiu v0, s1, 0xC8
L002EC264:
    beql v0, zero, L002EC2C8
    addiu v0, s1, 0xC0
    addiu v0, s1, 0xCC
    beqz v0, L002EC2C4
    nop
    lw s2, 0xCC(s1)
    beqz s2, L002EC2C4
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC2C4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC2C4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC2C4:
    addiu v0, s1, 0xC0
L002EC2C8:
    beql v0, zero, L002EC32C
    addiu v0, s1, 0xB8
    addiu v0, s1, 0xC4
    beqz v0, L002EC328
    nop
    lw s2, 0xC4(s1)
    beqz s2, L002EC328
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC328
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC328
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC328:
    addiu v0, s1, 0xB8
L002EC32C:
    beql v0, zero, L002EC390
    addiu v0, s1, 0xB0
    addiu v0, s1, 0xBC
    beqz v0, L002EC38C
    nop
    lw s2, 0xBC(s1)
    beqz s2, L002EC38C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC38C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC38C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC38C:
    addiu v0, s1, 0xB0
L002EC390:
    beql v0, zero, L002EC3F4
    addiu v0, s1, 0xA8
    addiu v0, s1, 0xB4
    beqz v0, L002EC3F0
    nop
    lw s2, 0xB4(s1)
    beqz s2, L002EC3F0
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC3F0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC3F0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC3F0:
    addiu v0, s1, 0xA8
L002EC3F4:
    beql v0, zero, L002EC458
    addiu v0, s1, 0xA0
    addiu v0, s1, 0xAC
    beqz v0, L002EC454
    nop
    lw s2, 0xAC(s1)
    beqz s2, L002EC454
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC454
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC454
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC454:
    addiu v0, s1, 0xA0
L002EC458:
    beql v0, zero, L002EC4BC
    addiu v0, s1, 0x98
    addiu v0, s1, 0xA4
    beqz v0, L002EC4B8
    nop
    lw s2, 0xA4(s1)
    beqz s2, L002EC4B8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC4B8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC4B8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC4B8:
    addiu v0, s1, 0x98
L002EC4BC:
    beql v0, zero, L002EC520
    addiu v0, s1, 0x90
    addiu v0, s1, 0x9C
    beqz v0, L002EC51C
    nop
    lw s2, 0x9C(s1)
    beqz s2, L002EC51C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC51C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC51C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC51C:
    addiu v0, s1, 0x90
L002EC520:
    beql v0, zero, L002EC584
    addiu v0, s1, 0x88
    addiu v0, s1, 0x94
    beqz v0, L002EC580
    nop
    lw s2, 0x94(s1)
    beqz s2, L002EC580
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC580
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC580
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC580:
    addiu v0, s1, 0x88
L002EC584:
    beql v0, zero, L002EC5E8
    addiu v0, s1, 0x80
    addiu v0, s1, 0x8C
    beqz v0, L002EC5E4
    nop
    lw s2, 0x8C(s1)
    beqz s2, L002EC5E4
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC5E4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC5E4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC5E4:
    addiu v0, s1, 0x80
L002EC5E8:
    beql v0, zero, L002EC64C
    addiu v0, s1, 0x78
    addiu v0, s1, 0x84
    beqz v0, L002EC648
    nop
    lw s2, 0x84(s1)
    beqz s2, L002EC648
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC648
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC648
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC648:
    addiu v0, s1, 0x78
L002EC64C:
    beql v0, zero, L002EC6B0
    addiu v0, s1, 0x70
    addiu v0, s1, 0x7C
    beqz v0, L002EC6AC
    nop
    lw s2, 0x7C(s1)
    beqz s2, L002EC6AC
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC6AC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC6AC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC6AC:
    addiu v0, s1, 0x70
L002EC6B0:
    beql v0, zero, L002EC714
    addiu v0, s1, 0x68
    addiu v0, s1, 0x74
    beqz v0, L002EC710
    nop
    lw s2, 0x74(s1)
    beqz s2, L002EC710
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC710
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC710
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC710:
    addiu v0, s1, 0x68
L002EC714:
    beql v0, zero, L002EC778
    addiu v0, s1, 0x60
    addiu v0, s1, 0x6C
    beqz v0, L002EC774
    nop
    lw s2, 0x6C(s1)
    beqz s2, L002EC774
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC774
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC774
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC774:
    addiu v0, s1, 0x60
L002EC778:
    beql v0, zero, L002EC7DC
    addiu v0, s1, 0x58
    addiu v0, s1, 0x64
    beqz v0, L002EC7D8
    nop
    lw s2, 0x64(s1)
    beqz s2, L002EC7D8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC7D8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC7D8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC7D8:
    addiu v0, s1, 0x58
L002EC7DC:
    beql v0, zero, L002EC840
    addiu v0, s1, 0x50
    addiu v0, s1, 0x5C
    beqz v0, L002EC83C
    nop
    lw s2, 0x5C(s1)
    beqz s2, L002EC83C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC83C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC83C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC83C:
    addiu v0, s1, 0x50
L002EC840:
    beql v0, zero, L002EC8A4
    addiu v0, s1, 0x48
    addiu v0, s1, 0x54
    beqz v0, L002EC8A0
    nop
    lw s2, 0x54(s1)
    beqz s2, L002EC8A0
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC8A0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC8A0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC8A0:
    addiu v0, s1, 0x48
L002EC8A4:
    beql v0, zero, L002EC908
    addiu v0, s1, 0x40
    addiu v0, s1, 0x4C
    beqz v0, L002EC904
    nop
    lw s2, 0x4C(s1)
    beqz s2, L002EC904
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC904
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC904
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC904:
    addiu v0, s1, 0x40
L002EC908:
    beql v0, zero, L002EC96C
    addiu v0, s1, 0x38
    addiu v0, s1, 0x44
    beqz v0, L002EC968
    nop
    lw s2, 0x44(s1)
    beqz s2, L002EC968
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC968
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC968
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC968:
    addiu v0, s1, 0x38
L002EC96C:
    beql v0, zero, L002EC9D0
    addiu v0, s1, 0x30
    addiu v0, s1, 0x3C
    beqz v0, L002EC9CC
    nop
    lw s2, 0x3C(s1)
    beqz s2, L002EC9CC
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC9CC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002EC9CC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002EC9CC:
    addiu v0, s1, 0x30
L002EC9D0:
    beql v0, zero, L002ECA34
    addiu v0, s1, 0x28
    addiu v0, s1, 0x34
    beqz v0, L002ECA30
    nop
    lw s2, 0x34(s1)
    beqz s2, L002ECA30
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002ECA30
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002ECA30
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002ECA30:
    addiu v0, s1, 0x28
L002ECA34:
    beql v0, zero, L002ECA98
    addiu v0, s1, 0x20
    addiu v0, s1, 0x2C
    beqz v0, L002ECA94
    nop
    lw s2, 0x2C(s1)
    beqz s2, L002ECA94
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002ECA94
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002ECA94
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002ECA94:
    addiu v0, s1, 0x20
L002ECA98:
    beql v0, zero, L002ECAFC
    daddu a0, s1, zero
    addiu v0, s1, 0x24
    beqz v0, L002ECAF8
    nop
    lw s2, 0x24(s1)
    beqz s2, L002ECAF8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002ECAF8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002ECAF8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002ECAF8:
    daddu a0, s1, zero
L002ECAFC:
    jal TObject_Destruct
    daddu a1, zero, zero
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blezl v0, L002ECB20
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L002ECB1C:
    daddu v0, s1, zero
L002ECB20:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* CEnemiesNutsPool_Destruct was func_002EBEB0 (address 0x002EBEB0); evidence: analysis/naming/names.csv */
