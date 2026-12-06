/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000E52E0(void);
extern "C" void func_000E5920(void);
extern "C" void func_000E65B0(void);
extern "C" void func_000E77B0(void);
extern "C" void func_000E8710(void);
extern "C" void func_000E9A10(void);
extern "C" void func_000E9A80(void);
extern "C" void func_000E9BA0(void);
extern "C" void func_000E9C00(void);
extern "C" void func_000E9C70(void);
extern "C" void func_000EA170(void);
extern "C" void func_000EA2A0(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FE1A0(void);
extern "C" void func_000FE460(void);
extern "C" void func_000FE480(void);
extern "C" void func_000FE490(void);
extern "C" void func_001ED930(void);
extern "C" void func_001ED970(void);
extern "C" void func_00222DC0(void);
extern "C" void func_002C0660(void);
extern "C" void func_00364F90(void);
extern "C" void func_00365180(void);
extern "C" void func_003651B0(void);
extern "C" void func_00365270(void);
extern "C" void func_00368620(void);
extern "C" void func_003686A0(void);
extern "C" void func_0036B440(void);
extern "C" void func_0036F790(void);
extern "C" void CsdDisp_Construct(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E8D0(void);
extern "C" void func_00462120(void);
extern "C" void func_00462130(void);
extern "C" void func_004632F0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_00481F40(void);
extern "C" void func_004822E0(void);
extern "C" void func_00482860(void);
extern "C" void func_00482980(void);
extern "C" void func_00482A80(void);
extern "C" void func_00482AC0(void);
extern "C" void func_0050A290(void);
extern "C" void func_005142E0(void);
#pragma schedule off
extern "C" asm void func_00482370(void) {
    addiu sp, sp, -0xA0
    addiu v0, zero, 0x3
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x40(a0)
    beq v1, v0, L004826E8
    daddu s1, a0, zero
    addiu v0, zero, 0x2
    beq v1, v0, L004825B0
    nop
    addiu v0, zero, 0x1
    beq v1, v0, L00482424
    nop
    beqz v1, L004823C0
    nop
    b L00482844
    daddu v0, zero, zero
L004823C0:
    jal func_00481F40
    nop
    jal func_000E5920
    nop
    jal func_000E52E0
    daddu a0, v0, zero
    lw a0, 0x3C(s1)
    lw t9, 0x10(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    addiu v0, zero, 0x1
    sw v0, 0x44(s1)
    jal func_000FE460
    sw zero, 0x80(s1)
    jal func_0047D8A0
    daddu s0, v0, zero
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 a1, v0, 24
    daddu a0, s0, zero
    jal func_000FE480
    dsra32 a1, a1, 24
    b L00482840
    nop
L00482424:
    jal func_000FE460
    nop
    jal func_000FE490
    daddu a0, v0, zero
    beqz v0, L00482840
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beql v0, zero, L00482458
    sw v0, 0x50(s1)
    jal func_00482A80
    daddu a0, v0, zero
    sw v0, 0x50(s1)
L00482458:
    jal func_000D6BD0
    addiu a0, zero, 0x10
    beql v0, zero, L00482474
    daddu a1, v0, zero
    jal func_00222DC0
    daddu a0, v0, zero
    daddu a1, v0, zero
L00482474:
    lw v0, 0x50(s1)
    jal func_00482980
    addiu a0, v0, 0x8
    jal func_000D6BD0
    addiu a0, zero, 0x10
    beql v0, zero, L0048249C
    lw a0, 0x50(s1)
    jal func_000EA2A0
    daddu a0, v0, zero
    lw a0, 0x50(s1)
L0048249C:
    jal func_00482860
    daddu a1, v0, zero
    lw v0, 0x50(s1)
    daddu a1, zero, zero
    jal func_000EA170
    addiu a0, v0, 0x10
    addiu a0, zero, 0x54
    daddu s3, zero, zero
    jal func_000D6BD0
    daddu s2, zero, zero
    daddu s0, v0, zero
    beqz s0, L00482518
    nop
    lw v0, 0x50(s1)
    addiu a0, sp, 0x98
    jal func_000E9BA0
    addiu a1, v0, 0x8
    addiu a0, sp, 0x80
    jal func_000E9C70
    addiu s3, zero, 0x1
    lw a1, 0x50(s1)
    addiu a0, sp, 0x80
    jal func_000E9C00
    daddu s2, s3, zero
    daddu a0, v0, zero
    jal func_000E9A80
    addiu a1, sp, 0x98
    daddu a0, s0, zero
    jal CsdDisp_Construct
    daddu a1, v0, zero
    daddu s0, v0, zero
L00482518:
    beqz s2, L0048252C
    nop
    addiu a0, sp, 0x80
    jal func_000E9A10
    addiu a1, zero, -0x1
L0048252C:
    beql s3, zero, L00482544
    lw v0, 0x50(s1)
    addiu a0, sp, 0x98
    jal func_000E8710
    addiu a1, zero, -0x1
    lw v0, 0x50(s1)
L00482544:
    daddu a1, s0, zero
    jal func_000EA170
    addiu a0, v0, 0x10
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    jal func_001ED930
    daddu a1, s0, zero
    jal func_00364F90
    nop
    jal func_00365180
    daddu a0, v0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x5
    jal func_003651B0
    addiu a2, zero, 0x2
    addiu a0, s1, 0x54
    addiu a1, zero, 0x1273
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0x2
    b L00482840
    sw v0, 0x44(s1)
L004825B0:
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    daddu s0, v0, zero
    beqz s0, L00482840
    nop
    jal func_005142E0
    daddu a0, s0, zero
    beqz v0, L00482840
    nop
    jal func_000FD610
    addiu a0, s1, 0x54
    beqz v0, L00482840
    nop
    addiu a0, sp, 0x50
    jal func_000FE1A0
    addiu a1, s1, 0x54
    daddu a0, s1, zero
    jal func_004822E0
    addiu a1, sp, 0x50
    addiu a0, sp, 0x50
    jal func_000FD0C0
    addiu a1, zero, -0x1
    jal func_000FD190
    addiu a0, s1, 0x54
    jal func_000E65B0
    addiu a0, gp, -0x5364
    daddu a0, v0, zero
    jal func_002C0660
    addiu a1, zero, 0x1E
    xori v0, v0, 0x12
    sltiu v0, v0, 0x1
    beql v0, zero, L00482650
    addiu a0, gp, -0x5364
    daddu a0, s0, zero
    jal func_0050A290
    addiu a1, zero, 0x3
    b L004826B8
    nop
L00482650:
    jal func_000E65B0
    nop
    daddu a0, v0, zero
    jal func_002C0660
    addiu a1, zero, 0x1E
    xori v0, v0, 0x13
    sltiu v0, v0, 0x1
    beql v0, zero, L00482688
    addiu a0, gp, -0x5364
    daddu a0, s0, zero
    jal func_0050A290
    addiu a1, zero, 0x1
    b L004826B8
    nop
L00482688:
    jal func_000E65B0
    nop
    daddu a0, v0, zero
    jal func_002C0660
    addiu a1, zero, 0x1E
    xori v0, v0, 0x14
    sltiu v0, v0, 0x1
    beqz v0, L004826B8
    nop
    daddu a0, s0, zero
    jal func_0050A290
    addiu a1, zero, 0x2
L004826B8:
    jal func_00462130
    nop
    beql v0, zero, L004826E0
    addiu v0, zero, 0x3
    jal func_00462120
    nop
    daddu a0, v0, zero
    jal func_004632F0
    daddu a1, zero, zero
    addiu v0, zero, 0x3
L004826E0:
    b L00482840
    sw v0, 0x44(s1)
L004826E8:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x5
    jal func_00365270
    addiu a2, zero, 0x1
    andi v0, v0, 0xFF
    beqz v0, L00482804
    nop
    jal func_000E65B0
    addiu a0, gp, -0x5364
    daddu a0, v0, zero
    jal func_002C0660
    addiu a1, zero, 0x1E
    xori v0, v0, 0x12
    sltiu v0, v0, 0x1
    beqz v0, L00482738
    nop
    jal func_00482AC0
    daddu a0, s1, zero
L00482738:
    jal func_00364F90
    nop
    jal func_00365180
    daddu a0, v0, zero
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E8D0
    daddu a1, zero, zero
    daddu s0, v0, zero
    addiu v0, zero, 0xE
    beq s0, v0, L004827B8
    nop
    addiu v0, zero, 0x6
    beq s0, v0, L00482798
    nop
    addiu v0, zero, 0xD
    beql s0, v0, L00482844
    addiu v0, zero, 0x2
    addiu v0, zero, 0x4
    beq s0, v0, L004827F8
    nop
    b L004827E4
    nop
L00482798:
    jal func_00364F90
    nop
    dsll32 a1, s0, 16
    daddu a0, v0, zero
    jal func_003686A0
    dsra32 a1, a1, 16
    b L004827F8
    nop
L004827B8:
    jal func_00364F90
    nop
    jal func_0036B440
    daddu a0, v0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036F790
    daddu a1, zero, zero
    b L004827F8
    nop
L004827E4:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00368620
    daddu a1, s0, zero
L004827F8:
    addiu v0, zero, 0x2
    b L00482844
    nop
L00482804:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x6
    jal func_00365270
    addiu a2, zero, 0x3A
    andi v0, v0, 0xFF
    beqz v0, L00482840
    nop
    jal func_00364F90
    nop
    jal func_00365180
    daddu a0, v0, zero
    b L00482844
    addiu v0, zero, 0x7
L00482840:
    daddu v0, zero, zero
L00482844:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

