/* ASM FALLBACK: no C attempt: ldl/ldr unaligned stack load */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void DisplayerBase_Construct2(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void TObject_Construct(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_00100740(void);
extern "C" void func_00119B60(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_call(void);
extern "C" void sq_getstring_Wrapper(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5C00(void);
extern "C" void func_002CB510(void);
extern "C" void func_002CB580(void);
extern "C" void func_002CB5F0(void);
extern "C" void func_002CB6D0(void);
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
extern "C" void MObject_SqRegisterClass(void);
extern "C" void func_0033F280(void);
extern "C" void func_00364F90(void);
extern "C" void func_0036CC60(void);
extern "C" void func_003FBD70(void);
extern "C" void func_003FBD80(void);
extern "C" void MovieSubtitle_RequestTimeFile(void);
extern "C" void func_003FC1F0(void);
extern "C" void func_003FC200(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void MovieScript_Update(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x24(a0)
    addiu v0, v0, 0x1
    sw v0, 0x24(a0)
    swc1 $f12, 0x8(a0)
    lw v0, -0x52B0(gp)
    bnez v0, L003FB384
    daddu s1, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L003FB378
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x1608
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L003FB378:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L003FB384:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    daddu a1, v0, zero
    jal func_0031B5B0
    addiu a0, sp, 0xDC
    addiu a0, s1, 0xC
    jal func_0031B600
    addiu a1, sp, 0xDC
    addiu a0, sp, 0xDC
    jal func_0031B510
    addiu a1, zero, -0x1
    lhu v1, 0x4(s1)
    addiu v0, zero, 0x1E8
    beq v1, v0, L003FB7C4
    addiu a0, zero, 0x1
    addiu v0, zero, 0x1D4
    beql v1, v0, L003FB4CC
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1BE
    beql v1, v0, L003FB430
    dsll32 v0, a0, 24
    beqz v1, L003FB3E8
    nop
    b L003FB7DC
    sh zero, 0x4(s1)
L003FB3E8:
    jal func_003FBD70
    nop
    jal func_003FBD80
    daddu a0, v0, zero
    jal func_00364F90
    nop
    jal func_0036CC60
    daddu a0, v0, zero
    jal func_003FBD70
    andi s0, v0, 0xFFFF
    daddu a0, v0, zero
    jal MovieSubtitle_RequestTimeFile
    daddu a1, s0, zero
    b L003FB444
    nop
L003FB424:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
    dsll32 v0, a0, 24
L003FB430:
    dsra32 v0, v0, 24
    bnez v0, L003FB444
    nop
    b L003FB7E0
    addiu v0, zero, 0x1
L003FB444:
    jal func_003FBD70
    nop
    daddu a0, v0, zero
    jal func_003FC1F0
    daddu a1, s0, zero
    beql v0, zero, L003FB424
    addiu v0, zero, 0x1BE
    jal func_003FBD70
    nop
    daddu a0, v0, zero
    jal func_003FC200
    daddu a1, s0, zero
    addiu v0, zero, 0x3
    lui a1, 0x7F
    sw v0, 0x28(s1)
    addiu a0, sp, 0xA8
    addiu a1, a1, 0x5C40
    jal func_000DCC90
    sw zero, 0x24(s1)
    addiu a0, sp, 0xD8
    addiu a1, s1, 0x1C
    jal func_002E4DA0
    addiu a2, sp, 0xA8
    addiu a0, sp, 0xD8
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003FB4E4
    addiu a0, s1, 0x1C
L003FB4C0:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
    dsll32 v0, a0, 24
L003FB4CC:
    dsra32 v0, v0, 24
    bnez v0, L003FB4E0
    nop
    b L003FB7E0
    addiu v0, zero, 0x1
L003FB4E0:
    addiu a0, s1, 0x1C
L003FB4E4:
    jal func_002E4ED0
    addiu a1, zero, 0xB
    beql v0, zero, L003FB4C0
    addiu v0, zero, 0x1D4
    lui a1, 0x7F
    addiu a0, sp, 0x98
    jal func_000DCC90
    addiu a1, a1, 0x5C40
    addiu a0, sp, 0xD4
    addiu a1, s1, 0x1C
    jal func_002E4DA0
    addiu a2, sp, 0x98
    lui a1, 0x7F
    addiu a0, sp, 0x88
    jal func_000DCC90
    addiu a1, a1, 0x5C58
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xD4
    jal func_002E27B0
    addiu a2, sp, 0x88
    lw s0, 0x20(s1)
    jal func_002E2130
    addiu a0, sp, 0xD0
    lui a3, 0x7F
    daddu a1, s0, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x78
    jal func_0030A580
    addiu a3, a3, 0x5C70
    addiu a0, sp, 0x78
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD0
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD4
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    jal MObject_SqRegisterClass
    nop
    lui a1, 0x7F
    addiu a0, s1, 0x1C
    addiu a1, a1, 0x5C08
    jal func_002CB6D0
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0xC
    addiu a1, a1, 0x5C10
    jal func_002CB5F0
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x14
    addiu a1, a1, 0x5C18
    jal func_002CB580
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x8
    addiu a1, a1, 0x5C20
    jal func_002CB510
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x24
    addiu a1, a1, 0x5C28
    jal func_0033F280
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x28
    addiu a1, a1, 0x5C30
    jal func_0033F280
    daddu a2, zero, zero
    lw a1, 0x20(s1)
    jal func_0030A630
    addiu a0, sp, 0x68
    addiu a0, sp, 0x68
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x4C
    beqz v0, L003FB6C4
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L003FB694
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L003FB684
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x15F8
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L003FB684:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L003FB694:
    jal func_000E5540
    addiu a1, zero, 0xE
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s0, zero
    lui v0, 0x85
    addiu a0, s0, 0x20
    addiu v0, v0, 0x7950
    jal DisplayerBase_Construct2
    sw v0, 0x1C(s0)
    lw v0, -0x5F7C(gp)
    sw v0, 0x0(s0)
L003FB6C4:
    sw s0, 0x18(s1)
    addiu a0, sp, 0x34
L003FB6CC:
    jal SquirrelObject_Construct
    addiu s0, sp, 0x30
    jal SquirrelObject_Construct
    addiu a0, sp, 0x40
    lw v0, -0x5000(gp)
    jal func_001F5C00
    sw v0, 0x30(sp)
    daddu a1, v0, zero
    jal SquirrelObject_OperatorAssign
    addiu a0, s0, 0x4
    lui a2, 0x7F
    addiu a0, sp, 0x58
    addiu a1, s0, 0x4
    jal func_001F5340
    addiu a2, a2, 0x5C90
    addiu a0, s0, 0x10
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x58
    addiu a0, sp, 0x58
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x44(sp)
    ldl a1, 0x4B(sp)
    jal sq_pushobject
    lw a0, 0x30(sp)
    ld a1, 0x38(sp)
    jal sq_pushobject
    lw a0, 0x30(sp)
    lw a0, 0x30(sp)
    addiu a1, zero, 0x1
    daddu a2, a1, zero
    jal sq_call
    daddu a3, a1, zero
    daddu v0, zero, zero
    lw a1, 0x30(sp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getstring_Wrapper
    dsra32 a0, a0, 24
    lw a0, 0x30(sp)
    daddu s0, v0, zero
    jal func_00119B60
    addiu a1, zero, 0x2
    addiu a0, sp, 0x40
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x34
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a1, s0, zero
    jal func_000DCC90
    addiu a0, sp, 0xB8
    lui a1, 0x7F
    addiu a0, sp, 0xB8
    jal func_00100740
    addiu a1, a1, 0x5C98
    addiu a0, sp, 0xB8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x1E8
    daddu a0, zero, zero
    sh v0, 0x4(s1)
L003FB7C4:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L003FB6CC
    addiu a0, sp, 0x34
    b L003FB7E0
    addiu v0, zero, 0x1
L003FB7DC:
    addiu v0, zero, 0x3
L003FB7E0:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on
/* MovieScript_Update was func_003FB310 (address 0x003FB310); evidence: analysis/naming/names.csv */
