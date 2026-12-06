/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void DisplayerBase_Construct2(void);
extern "C" void func_000D2990(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void TObject_Construct(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_000FDBD0(void);
extern "C" void func_000FE1A0(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_call(void);
extern "C" void func_001ED9C0(void);
extern "C" void func_001F46B0(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5C00(void);
extern "C" void func_0029DFE0(void);
extern "C" void func_002A3540(void);
extern "C" void FreeCursor_Construct(void);
extern "C" void func_002B9640(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2130(void);
extern "C" void func_002E27B0(void);
extern "C" void func_002E4DA0(void);
extern "C" void func_002E4ED0(void);
extern "C" void func_0030A580(void);
extern "C" void func_0030A630(void);
extern "C" void func_0031B510(void);
extern "C" void func_0031B5B0(void);
extern "C" void func_0031B600(void);
extern "C" void func_0033DA20(void);
extern "C" void func_0033DB60(void);
extern "C" void func_00364F90(void);
extern "C" void func_003653E0(void);
extern "C" void func_003654E0(void);
extern "C" void func_00372820(void);
extern "C" void func_004620D0(void);
extern "C" void func_004632F0(void);
extern "C" void TWorld_Construct(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void AdventureScript_Update(void) {
    addiu sp, sp, -0x130
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x3C8(a0)
    addiu v0, v0, 0x1
    sw v0, 0x3C8(a0)
    swc1 $f12, 0x8(a0)
    lw v0, -0x52B0(gp)
    bnez v0, L0033DCF4
    daddu s1, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L0033DCE8
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x69F0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0033DCE8:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0033DCF4:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    daddu a1, v0, zero
    jal func_0031B5B0
    addiu a0, sp, 0x12C
    addiu a0, s1, 0xC
    jal func_0031B600
    addiu a1, sp, 0x12C
    addiu a0, sp, 0x12C
    jal func_0031B510
    addiu a1, zero, -0x1
    lhu v1, 0x4(s1)
    addiu v0, zero, 0x31C
    beq v1, v0, L0033E4C4
    addiu a0, zero, 0x1
    addiu v0, zero, 0x2D5
    beql v1, v0, L0033DED4
    dsll32 v0, a0, 24
    addiu v0, zero, 0x2C6
    beql v1, v0, L0033DE30
    dsll32 v0, a0, 24
    addiu v0, zero, 0x2AF
    beql v1, v0, L0033DDAC
    dsll32 v0, a0, 24
    beqz v1, L0033DD64
    nop
    b L0033E50C
    sh zero, 0x4(s1)
L0033DD64:
    jal func_004620D0
    nop
    addiu v1, zero, 0x1
    addiu v0, zero, 0x3
    sw v1, 0x400(s1)
    addiu a0, s1, 0x3CC
    sw v1, 0x404(s1)
    addiu a1, zero, 0x1273
    sw v0, 0x40C(s1)
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    b L0033DDC4
    addiu a0, s1, 0x3CC
L0033DDA0:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
    dsll32 v0, a0, 24
L0033DDAC:
    dsra32 v0, v0, 24
    bnez v0, L0033DDC0
    nop
    b L0033E510
    addiu v0, zero, 0x1
L0033DDC0:
    addiu a0, s1, 0x3CC
L0033DDC4:
    jal func_000FD610
    nop
    beql v0, zero, L0033DDA0
    addiu v0, zero, 0x2AF
    addiu a0, sp, 0x90
    jal func_000FE1A0
    addiu a1, s1, 0x3CC
    daddu a0, s1, zero
    jal func_0033DB60
    addiu a1, sp, 0x90
    addiu a0, sp, 0x90
    jal func_000FD0C0
    addiu a1, zero, -0x1
    jal func_000FD190
    addiu a0, s1, 0x3CC
    addiu a0, s1, 0x394
    addiu a1, zero, 0xB26
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    b L0033DE48
    addiu a0, s1, 0x394
L0033DE20:
    addiu v0, zero, 0x2C6
L0033DE24:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
    dsll32 v0, a0, 24
L0033DE30:
    dsra32 v0, v0, 24
    bnez v0, L0033DE44
    nop
    b L0033E510
    addiu v0, zero, 0x1
L0033DE44:
    addiu a0, s1, 0x394
L0033DE48:
    jal func_000FD610
    nop
    beql v0, zero, L0033DE24
    addiu v0, zero, 0x2C6
    jal func_000FD720
    addiu a0, s1, 0x394
    beqz v0, L0033DE20
    nop
    lui a1, 0x7D
    addiu a0, s1, 0x394
    jal func_000FDBD0
    addiu a1, a1, 0x56E8
    lw a1, 0x14(v0)
    jal func_002A3540
    addiu a0, s1, 0x24
    lui a1, 0x7D
    addiu a0, sp, 0x110
    addiu a1, a1, 0x5700
    jal func_000DCC90
    sw zero, 0x3C8(s1)
    addiu a0, sp, 0x128
    addiu a1, s1, 0x3C0
    jal func_002E4DA0
    addiu a2, sp, 0x110
    addiu a0, sp, 0x128
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0033DEEC
    addiu a0, s1, 0x3C0
L0033DEC8:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
    dsll32 v0, a0, 24
L0033DED4:
    dsra32 v0, v0, 24
    bnez v0, L0033DEE8
    nop
    b L0033E510
    addiu v0, zero, 0x1
L0033DEE8:
    addiu a0, s1, 0x3C0
L0033DEEC:
    jal func_002E4ED0
    addiu a1, zero, 0xB
    beql v0, zero, L0033DEC8
    addiu v0, zero, 0x2D5
    lui a1, 0x7D
    addiu a0, sp, 0x100
    jal func_000DCC90
    addiu a1, a1, 0x5700
    addiu a0, sp, 0x124
    addiu a1, s1, 0x3C0
    jal func_002E4DA0
    addiu a2, sp, 0x100
    lui a1, 0x7D
    addiu a0, sp, 0xF0
    jal func_000DCC90
    addiu a1, a1, 0x5718
    addiu a0, sp, 0x120
    addiu a1, sp, 0x124
    jal func_002E27B0
    addiu a2, sp, 0xF0
    lw s0, 0x3C4(s1)
    jal func_002E2130
    addiu a0, sp, 0x120
    lui a3, 0x7D
    daddu a1, s0, zero
    daddu a2, v0, zero
    addiu a0, sp, 0xE0
    jal func_0030A580
    addiu a3, a3, 0x5730
    addiu a0, sp, 0xE0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x120
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x124
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_0033DA20
    daddu a0, s1, zero
    lw a1, 0x3C4(s1)
    jal func_0030A630
    addiu a0, sp, 0xD0
    addiu a0, sp, 0xD0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x4C
    beqz v0, L0033E070
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L0033E024
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0033E014
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x69E0
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0033E014:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0033E024:
    jal func_000E5540
    addiu a1, zero, 0xE
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s0, zero
    lui v0, 0x85
    addiu a0, s0, 0x20
    addiu v0, v0, 0x48E0
    jal DisplayerBase_Construct2
    sw v0, 0x1C(s0)
    lw v0, -0x64A0(gp)
    lui a3, 0x76
    addiu a0, s0, 0x20
    daddu a1, s0, zero
    addiu a2, zero, 0xB
    addiu a3, a3, 0x1A0
    addiu t0, zero, 0x64
    jal func_000D2990
    sw v0, 0x0(s0)
L0033E070:
    sw s0, 0x18(s1)
L0033E074:
    addiu a0, sp, 0x74
L0033E078:
    jal SquirrelObject_Construct
    addiu s0, sp, 0x70
    jal SquirrelObject_Construct
    addiu a0, sp, 0x80
    lw v0, -0x5000(gp)
    jal func_001F5C00
    sw v0, 0x70(sp)
    daddu a1, v0, zero
    jal SquirrelObject_OperatorAssign
    addiu a0, s0, 0x4
    lui a2, 0x7D
    addiu a0, sp, 0xC0
    addiu a1, s0, 0x4
    jal func_001F5340
    addiu a2, a2, 0x5758
    addiu a0, s0, 0x10
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xC0
    addiu a0, sp, 0xC0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x84(sp)
    ldl a1, 0x8B(sp)
    jal sq_pushobject
    lw a0, 0x70(sp)
    ld a1, 0x78(sp)
    jal sq_pushobject
    lw a0, 0x70(sp)
    lw a0, 0x70(sp)
    addiu a1, zero, 0x1
    daddu a2, a1, zero
    jal sq_call
    daddu a3, a1, zero
    daddu v0, zero, zero
    lw a1, 0x70(sp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal func_001F46B0
    dsra32 a0, a0, 24
    addiu a0, sp, 0x80
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x74
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_00364F90
    nop
    jal func_003653E0
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    bne v0, v1, L0033E34C
    nop
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    bne v0, v1, L0033E188
    nop
    lw a0, 0x0(s1)
    lw t9, 0x0(a0)
    lw t9, 0x30(t9)
    jalr ra, t9
    nop
    lui a1, 0x7A
    daddu a0, v0, zero
    jal func_0029DFE0
    addiu a1, a1, 0x6CD8
L0033E188:
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0x55
    beql v0, v1, L0033E218
    lw v0, 0x1C(s1)
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0xA
    bne v0, v1, L0033E1DC
    nop
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00372820
    daddu a1, zero, zero
    bnez v0, L0033E214
    nop
L0033E1DC:
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0xB
    bne v0, v1, L0033E2F4
    nop
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00372820
    daddu a1, zero, zero
    beqz v0, L0033E2F4
    nop
L0033E214:
    lw v0, 0x1C(s1)
L0033E218:
    bnel v0, zero, L0033E2A8
    lw v0, 0x20(s1)
    addiu a0, zero, 0x50
    jal func_000D6BD0
    daddu s0, zero, zero
    beql v0, zero, L0033E284
    sw v0, 0x1C(s1)
    lui v1, 0x4400
    sw zero, 0x58(sp)
    sw v1, 0x50(sp)
    addiu a0, sp, 0x60
    lui v1, 0x43E0
    sw zero, 0x5C(sp)
    sw v1, 0x54(sp)
    daddu a1, zero, zero
L0033E254:
    sll v1, a1, 2
    addu v1, a0, v1
    addiu a1, a1, 0x1
    sw zero, 0x0(v1)
    sltiu v1, a1, 0x3
    bnez v1, L0033E254
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x50
    jal FreeCursor_Construct
    addiu s0, zero, 0x1
    sw v0, 0x1C(s1)
L0033E284:
    beql s0, zero, L0033E29C
    lw a0, 0x1C(s1)
    addiu a0, sp, 0x60
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x1C(s1)
L0033E29C:
    jal func_002B9640
    addiu a1, s1, 0xC
    lw v0, 0x20(s1)
L0033E2A8:
    bnel v0, zero, L0033E4BC
    addiu v0, zero, 0x31C
    jal func_000D6BD0
    addiu a0, zero, 0x24
    beql v0, zero, L0033E4B8
    sw v0, 0x20(s1)
    lw v1, 0x10(s1)
    lw v1, 0x0(v1)
    beql v1, zero, L0033E2D4
    daddu a1, zero, zero
    lw a1, 0x0(v1)
L0033E2D4:
    lw a3, 0x1C(s1)
    daddu a0, v0, zero
    addiu a2, s1, 0x400
    jal TWorld_Construct
    addiu t0, s1, 0x24
    sw v0, 0x20(s1)
    b L0033E4B8
    nop
L0033E2F4:
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0x58
    bne v0, v1, L0033E4B8
    nop
    lw v1, 0x20(s1)
    beql v1, zero, L0033E330
    lw v1, 0x1C(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x20(s1)
    lw v1, 0x1C(s1)
L0033E330:
    beqz v1, L0033E4B8
    nop
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    b L0033E4B8
    sw zero, 0x1C(s1)
L0033E34C:
    jal func_00364F90
    nop
    jal func_003653E0
    daddu a0, v0, zero
    addiu v1, zero, 0x7
    bne v0, v1, L0033E4B8
    nop
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    bne v0, v1, L0033E464
    nop
    lw v0, 0x1C(s1)
    bnel v0, zero, L0033E418
    lw v0, 0x20(s1)
    addiu a0, zero, 0x50
    jal func_000D6BD0
    daddu s0, zero, zero
    beql v0, zero, L0033E3F4
    sw v0, 0x1C(s1)
    lui v1, 0x4400
    sw zero, 0x38(sp)
    sw v1, 0x30(sp)
    addiu a0, sp, 0x40
    lui v1, 0x43E0
    sw zero, 0x3C(sp)
    sw v1, 0x34(sp)
    daddu a1, zero, zero
L0033E3C4:
    sll v1, a1, 2
    addu v1, a0, v1
    addiu a1, a1, 0x1
    sw zero, 0x0(v1)
    sltiu v1, a1, 0x3
    bnez v1, L0033E3C4
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x30
    jal FreeCursor_Construct
    addiu s0, zero, 0x1
    sw v0, 0x1C(s1)
L0033E3F4:
    beql s0, zero, L0033E40C
    lw a0, 0x1C(s1)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x1C(s1)
L0033E40C:
    jal func_002B9640
    addiu a1, s1, 0xC
    lw v0, 0x20(s1)
L0033E418:
    bnez v0, L0033E4B8
    nop
    jal func_000D6BD0
    addiu a0, zero, 0x24
    beql v0, zero, L0033E4B8
    sw v0, 0x20(s1)
    lw v1, 0x10(s1)
    lw v1, 0x0(v1)
    beql v1, zero, L0033E444
    daddu a1, zero, zero
    lw a1, 0x0(v1)
L0033E444:
    lw a3, 0x1C(s1)
    daddu a0, v0, zero
    addiu a2, s1, 0x400
    jal TWorld_Construct
    addiu t0, s1, 0x24
    sw v0, 0x20(s1)
    b L0033E4B8
    nop
L0033E464:
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    bne v0, v1, L0033E4B8
    nop
    lw v1, 0x1C(s1)
    beql v1, zero, L0033E4A0
    lw v1, 0x20(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x1C(s1)
    lw v1, 0x20(s1)
L0033E4A0:
    beqz v1, L0033E4B8
    nop
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x20(s1)
L0033E4B8:
    addiu v0, zero, 0x31C
L0033E4BC:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
L0033E4C4:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L0033E4DC
    lw v0, 0x404(s1)
    b L0033E510
    addiu v0, zero, 0x1
L0033E4DC:
    beql v0, zero, L0033E078
    addiu a0, sp, 0x74
    lw v0, 0x400(s1)
    bnez v0, L0033E074
    nop
    jal func_001ED9C0
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    jal func_004632F0
    daddu a1, zero, zero
    b L0033E074
    sw zero, 0x404(s1)
L0033E50C:
    addiu v0, zero, 0x3
L0033E510:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on
/* AdventureScript_Update was func_0033DC80 (address 0x0033DC80); evidence: analysis/naming/names.csv */
