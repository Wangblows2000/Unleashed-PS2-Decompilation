/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C50D0(void);
extern "C" void func_00426890(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00426180(void) {
    addiu sp, sp, -0x60
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    addiu a0, sp, 0x50
    jal func_001F9D00
    addiu a1, s0, 0xC0
    lw t9, 0x1C(s0)
    lw t9, 0x94(t9)
    jalr ra, t9
    daddu a0, s0, zero
    jal func_00693480
    daddu a0, v0, zero
    lw t9, 0x1C(s0)
    daddu s2, v0, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    daddu a0, s0, zero
    jal func_00693480
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    beq s3, v1, L00426300
    daddu s1, v0, zero
    beql s3, zero, L004261FC
    daddu s3, zero, zero
    b L00426868
    nop
L004261FC:
    sll v1, s3, 3
L00426200:
    addu v1, s0, v1
    lw a0, 0x1F8(v1)
    b L0042622C
    daddu a1, zero, zero
L00426210:
    addu v1, s0, v1
    addiu s2, v1, 0x1F8
    lw v1, 0x1F8(v1)
    bnel a0, v1, L0042622C
    addiu a1, a1, 0x1
    b L0042623C
    nop
L0042622C:
    slti v1, a1, 0x2
    bnel v1, zero, L00426210
    sll v1, a1, 3
    daddu s2, zero, zero
L0042623C:
    beql s2, zero, L004262EC
    addiu s3, s3, 0x1
    lw s1, 0x4(s2)
    addiu v1, zero, -0x1
    beql s1, v1, L004262E0
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004262AC
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0042629C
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
    addiu a2, a2, 0x7810
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0042629C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004262AC:
    beqz a0, L004262DC
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004262DC
    nop
    lw a0, 0x4(a0)
    beqz a0, L004262DC
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004262DC:
    addiu v1, zero, -0x1
L004262E0:
    sw v1, 0x4(s2)
    sw v1, 0x0(s2)
    addiu s3, s3, 0x1
L004262EC:
    slti v1, s3, 0x2
    bnel v1, zero, L00426200
    sll v1, s3, 3
    b L00426868
    nop
L00426300:
    beql s2, zero, L004263A0
    daddu v1, zero, zero
    lbu v1, 0x8(s2)
    andi v1, v1, 0x1
    beql v1, zero, L00426358
    lw a0, 0x4(s2)
    lw a0, 0x0(s2)
    b L00426340
    daddu a1, zero, zero
L00426324:
    addu v1, s0, v1
    addiu a2, v1, 0x1F8
    lw v1, 0x1F8(v1)
    bnel a0, v1, L00426340
    addiu a1, a1, 0x1
    b L00426350
    nop
L00426340:
    slti v1, a1, 0x2
    bnel v1, zero, L00426324
    sll v1, a1, 3
    daddu a2, zero, zero
L00426350:
    b L0042638C
    nop
L00426358:
    b L0042637C
    daddu a1, zero, zero
L00426360:
    addu v1, s0, v1
    addiu a2, v1, 0x1F8
    lw v1, 0x1F8(v1)
    bnel a0, v1, L0042637C
    addiu a1, a1, 0x1
    b L0042638C
    nop
L0042637C:
    slti v1, a1, 0x2
    bnel v1, zero, L00426360
    sll v1, a1, 3
    daddu a2, zero, zero
L0042638C:
    beqz a2, L0042639C
    nop
    b L004263A0
    addiu v1, zero, 0x1
L0042639C:
    daddu v1, zero, zero
L004263A0:
    beqz v1, L0042648C
    nop
    beqz s2, L004263F8
    daddu a2, zero, zero
    lbu v1, 0x8(s2)
    andi v1, v1, 0x1
    beqz v1, L004263F8
    nop
    lw a0, 0x0(s2)
    b L004263E8
    daddu a1, zero, zero
L004263CC:
    addu v1, s0, v1
    addiu a2, v1, 0x1F8
    lw v1, 0x1F8(v1)
    bnel a0, v1, L004263E8
    addiu a1, a1, 0x1
    b L004263F8
    nop
L004263E8:
    slti v1, a1, 0x2
    bnel v1, zero, L004263CC
    sll v1, a1, 3
    daddu a2, zero, zero
L004263F8:
    beqz a2, L004265B4
    nop
    lw v1, -0x4D0C(gp)
    bnez v1, L00426454
    lw s2, 0x4(a2)
    lb v1, -0x5344(gp)
    bnez v1, L00426448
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
    addiu a2, a2, 0x7810
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00426448:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
L00426454:
    lw a0, -0x4D0C(gp)
    beqz a0, L004265B4
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004265B4
    nop
    lw a0, 0x4(a0)
    beqz a0, L004265B4
    nop
    daddu a1, s2, zero
    jal func_002C50D0
    addiu a2, sp, 0x50
    b L004265B4
    nop
L0042648C:
    beqz s2, L004265B4
    nop
    lbu a0, 0x8(s2)
    andi v1, a0, 0x1
    beql v1, zero, L004264EC
    dsll32 v1, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s2)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a0, s0, 0x1F8
    dsrl32 t1, v0, 31
    jal func_00426890
    addiu a3, sp, 0x50
    lbu v1, 0x8(s2)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00426584
    lbu t1, 0x8(s2)
    b L004265B4
    nop
L004264EC:
    dsrl32 v1, v1, 31
    beql v1, zero, L00426574
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00426540
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s2)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, s0, 0x1F8
    jal func_00426890
    addiu a3, sp, 0x50
    b L004265B4
    nop
L00426540:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s2)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, s0, 0x1F8
    jal func_00426890
    addiu a3, sp, 0x50
    b L004265B4
    nop
L00426574:
    dsrl32 v1, v1, 31
    beqz v1, L004265B4
    nop
    lbu t1, 0x8(s2)
L00426584:
    lwc1 $f12, 0xC(s2)
    lw a2, 0x4(s2)
    addiu a0, s0, 0x1F8
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00426890
    dsrl32 t1, v0, 31
L004265B4:
    beql s1, zero, L00426654
    daddu v1, zero, zero
    lbu v1, 0x8(s1)
    andi v1, v1, 0x1
    beql v1, zero, L0042660C
    lw a0, 0x4(s1)
    lw a0, 0x0(s1)
    b L004265F4
    daddu a1, zero, zero
L004265D8:
    addu v1, s0, v1
    addiu a2, v1, 0x1F8
    lw v1, 0x1F8(v1)
    bnel a0, v1, L004265F4
    addiu a1, a1, 0x1
    b L00426604
    nop
L004265F4:
    slti v1, a1, 0x2
    bnel v1, zero, L004265D8
    sll v1, a1, 3
    daddu a2, zero, zero
L00426604:
    b L00426640
    nop
L0042660C:
    b L00426630
    daddu a1, zero, zero
L00426614:
    addu v1, s0, v1
    addiu a2, v1, 0x1F8
    lw v1, 0x1F8(v1)
    bnel a0, v1, L00426630
    addiu a1, a1, 0x1
    b L00426640
    nop
L00426630:
    slti v1, a1, 0x2
    bnel v1, zero, L00426614
    sll v1, a1, 3
    daddu a2, zero, zero
L00426640:
    beqz a2, L00426650
    nop
    b L00426654
    addiu v1, zero, 0x1
L00426650:
    daddu v1, zero, zero
L00426654:
    beqz v1, L00426740
    nop
    beqz s1, L004266AC
    daddu a2, zero, zero
    lbu v1, 0x8(s1)
    andi v1, v1, 0x1
    beqz v1, L004266AC
    nop
    lw a0, 0x0(s1)
    b L0042669C
    daddu a1, zero, zero
L00426680:
    addu v1, s0, v1
    addiu a2, v1, 0x1F8
    lw v1, 0x1F8(v1)
    bnel a0, v1, L0042669C
    addiu a1, a1, 0x1
    b L004266AC
    nop
L0042669C:
    slti v1, a1, 0x2
    bnel v1, zero, L00426680
    sll v1, a1, 3
    daddu a2, zero, zero
L004266AC:
    beqz a2, L00426868
    nop
    lw v1, -0x4D0C(gp)
    bnez v1, L00426708
    lw s0, 0x4(a2)
    lb v1, -0x5344(gp)
    bnez v1, L004266FC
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
    addiu a2, a2, 0x7810
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004266FC:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
L00426708:
    lw a0, -0x4D0C(gp)
    beqz a0, L00426868
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00426868
    nop
    lw a0, 0x4(a0)
    beqz a0, L00426868
    nop
    daddu a1, s0, zero
    jal func_002C50D0
    addiu a2, sp, 0x50
    b L00426868
    nop
L00426740:
    beqz s1, L00426868
    nop
    lbu a2, 0x8(s1)
    andi v1, a2, 0x1
    beql v1, zero, L004267A0
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s0, 0x1F8
    lw a2, 0x0(s1)
    lwc1 $f12, 0xC(s1)
    dsrl32 t1, v0, 31
    jal func_00426890
    addiu a3, sp, 0x50
    lbu v1, 0x8(s1)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00426838
    lbu t1, 0x8(s1)
    b L00426868
    nop
L004267A0:
    dsrl32 v1, v1, 31
    beql v1, zero, L00426828
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004267F4
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s0, 0x1F8
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00426890
    dsrl32 t1, v0, 31
    b L00426868
    nop
L004267F4:
    addiu a0, s0, 0x1F8
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x50
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s1)
    lwc1 $f12, 0xC(s1)
    jal func_00426890
    dsrl32 t1, v0, 31
    b L00426868
    nop
L00426828:
    dsrl32 v1, v1, 31
    beqz v1, L00426868
    nop
    lbu t1, 0x8(s1)
L00426838:
    lwc1 $f12, 0xC(s1)
    lw a2, 0x4(s1)
    addiu a0, s0, 0x1F8
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00426890
    dsrl32 t1, v0, 31
L00426868:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

