/* ASM FALLBACK: no C attempt: contains ldl/ldr unaligned doubleword loads */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void DisplayerBase_Construct2(void);
extern "C" void func_000D2990(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E1950(void);
extern "C" void func_000E19A0(void);
extern "C" void func_000E1C60(void);
extern "C" void TObject_Construct(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FE1A0(void);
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
extern "C" void func_002E2030(void);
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
extern "C" void func_003FBD70(void);
extern "C" void func_003FBD80(void);
extern "C" void MovieSubtitle_RequestTimeFile(void);
extern "C" void func_003FC1F0(void);
extern "C" void func_003FC200(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E5A0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_003C7440(void) {
    addiu sp, sp, -0x120
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x20(a0)
    addiu v0, v0, 0x1
    sw v0, 0x20(a0)
    swc1 $f12, 0x8(a0)
    lw v0, -0x52B0(gp)
    bnez v0, L003C74B4
    daddu s1, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L003C74A8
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
    addiu a2, a2, 0x1130
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L003C74A8:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L003C74B4:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    daddu a1, v0, zero
    jal func_0031B5B0
    addiu a0, sp, 0x11C
    addiu a0, s1, 0xC
    jal func_0031B600
    addiu a1, sp, 0x11C
    addiu a0, sp, 0x11C
    jal func_0031B510
    addiu a1, zero, -0x1
    lhu v1, 0x4(s1)
    addiu v0, zero, 0x1D7
    beq v1, v0, L003C7A8C
    addiu a0, zero, 0x1
    addiu v0, zero, 0x1C3
    beql v1, v0, L003C7794
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1BA
    beql v1, v0, L003C7610
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1AF
    beql v1, v0, L003C7578
    dsll32 v0, a0, 24
    beqz v1, L003C7524
    nop
    b L003C7AA4
    sh zero, 0x4(s1)
L003C7524:
    jal func_0040E580
    nop
    jal func_0040E5A0
    daddu a0, v0, zero
    andi v0, v0, 0xFFFF
    beqz v0, L003C75BC
    nop
    jal func_003FBD70
    nop
    jal func_003FBD80
    daddu a0, v0, zero
    jal func_003FBD70
    daddu s0, zero, zero
    daddu a0, v0, zero
    jal MovieSubtitle_RequestTimeFile
    daddu a1, zero, zero
    b L003C758C
    nop
L003C756C:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
    dsll32 v0, a0, 24
L003C7578:
    dsra32 v0, v0, 24
    bnez v0, L003C758C
    nop
    b L003C7AA8
    addiu v0, zero, 0x1
L003C758C:
    jal func_003FBD70
    nop
    daddu a0, v0, zero
    jal func_003FC1F0
    daddu a1, s0, zero
    beql v0, zero, L003C756C
    addiu v0, zero, 0x1AF
    jal func_003FBD70
    nop
    daddu a0, v0, zero
    jal func_003FC200
    daddu a1, s0, zero
L003C75BC:
    lui a1, 0x7F
    sw zero, 0x20(s1)
    addiu a0, sp, 0xE8
    addiu a1, a1, 0x2700
    jal func_000DCC90
    sw zero, 0x24(s1)
    addiu a0, sp, 0x118
    addiu a1, s1, 0x18
    jal func_002E4DA0
    addiu a2, sp, 0xE8
    addiu a0, sp, 0x118
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xE8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003C7628
    addiu a0, s1, 0x18
L003C7604:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
    dsll32 v0, a0, 24
L003C7610:
    dsra32 v0, v0, 24
    bnez v0, L003C7624
    nop
    b L003C7AA8
    addiu v0, zero, 0x1
L003C7624:
    addiu a0, s1, 0x18
L003C7628:
    jal func_002E4ED0
    addiu a1, zero, 0xB
    beql v0, zero, L003C7604
    addiu v0, zero, 0x1BA
    lui a1, 0x7F
    addiu a0, sp, 0xD8
    jal func_000DCC90
    addiu a1, a1, 0x2700
    addiu a0, sp, 0x114
    addiu a1, s1, 0x18
    jal func_002E4DA0
    addiu a2, sp, 0xD8
    lui a1, 0x7F
    addiu a0, sp, 0xC8
    jal func_000DCC90
    addiu a1, a1, 0x2718
    addiu a0, sp, 0x110
    addiu a1, sp, 0x114
    jal func_002E27B0
    addiu a2, sp, 0xC8
    lw s0, 0x1C(s1)
    jal func_002E2130
    addiu a0, sp, 0x110
    lui a3, 0x7F
    daddu a1, s0, zero
    daddu a2, v0, zero
    addiu a0, sp, 0xB8
    jal func_0030A580
    addiu a3, a3, 0x2730
    addiu a0, sp, 0xB8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x114
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD8
    jal func_000D2760
    addiu a1, zero, -0x1
    jal MObject_SqRegisterClass
    nop
    lui a1, 0x7F
    addiu a0, s1, 0x18
    addiu a1, a1, 0x26C0
    jal func_002CB6D0
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0xC
    addiu a1, a1, 0x26C8
    jal func_002CB5F0
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x10
    addiu a1, a1, 0x26D0
    jal func_002CB580
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x8
    addiu a1, a1, 0x26D8
    jal func_002CB510
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x26E0
    jal func_0033F280
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x24
    addiu a1, a1, 0x26E8
    jal func_0033F280
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x28
    addiu a1, a1, 0x26F0
    jal func_0033F280
    daddu a2, zero, zero
    lw a1, 0x1C(s1)
    jal func_0030A630
    addiu a0, sp, 0xA8
    addiu a0, sp, 0xA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu v0, zero, 0x1C3
L003C7788:
    daddu a0, zero, zero
    sh v0, 0x4(s1)
    dsll32 v0, a0, 24
L003C7794:
    dsra32 v0, v0, 24
    bnel v0, zero, L003C77A8
    lw v0, -0x52B0(gp)
    b L003C7AA8
    addiu v0, zero, 0x1
L003C77A8:
    bnel v0, zero, L003C77FC
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L003C77EC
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
    addiu a2, a2, 0x1130
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L003C77EC:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L003C77FC:
    jal func_000E1C60
    daddu a1, zero, zero
    andi v0, v0, 0xFF
    beql v0, zero, L003C7880
    addiu a0, zero, 0x4C
    lw v0, -0x52B0(gp)
    bnel v0, zero, L003C7868
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L003C7858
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
    addiu a2, a2, 0x1130
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L003C7858:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L003C7868:
    jal func_000E1950
    daddu a1, zero, zero
    addiu v1, zero, 0x10
    bnel v0, v1, L003C7788
    addiu v0, zero, 0x1C3
    addiu a0, zero, 0x4C
L003C7880:
    jal func_000D6BD0
    nop
    beqz v0, L003C7934
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L003C78E8
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L003C78D8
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
    addiu a2, a2, 0x1120
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L003C78D8:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L003C78E8:
    jal func_000E5540
    addiu a1, zero, 0xE
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s0, zero
    lui v0, 0x85
    addiu a0, s0, 0x20
    addiu v0, v0, 0x6BC0
    jal DisplayerBase_Construct2
    sw v0, 0x1C(s0)
    lw v0, -0x6210(gp)
    lui a3, 0x76
    addiu a0, s0, 0x20
    daddu a1, s0, zero
    addiu a2, zero, 0xB
    addiu a3, a3, 0x1D20
    addiu t0, zero, 0x64
    jal func_000D2990
    sw v0, 0x0(s0)
L003C7934:
    lui a1, 0x7F
    addiu a0, sp, 0x98
    addiu a1, a1, 0x2700
    jal func_000DCC90
    sw s0, 0x14(s1)
    addiu a0, sp, 0x10C
    addiu a1, s1, 0x18
    jal func_002E4DA0
    addiu a2, sp, 0x98
    jal func_002E2030
    addiu a0, sp, 0x10C
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0x30
    addiu a0, sp, 0x10C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x30
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x64
L003C7994:
    jal SquirrelObject_Construct
    addiu s0, sp, 0x60
    jal SquirrelObject_Construct
    addiu a0, sp, 0x70
    lw v0, -0x5000(gp)
    jal func_001F5C00
    sw v0, 0x60(sp)
    daddu a1, v0, zero
    jal SquirrelObject_OperatorAssign
    addiu a0, s0, 0x4
    lui a2, 0x7F
    addiu a0, sp, 0x88
    addiu a1, s0, 0x4
    jal func_001F5340
    addiu a2, a2, 0x2750
    addiu a0, s0, 0x10
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x74(sp)
    ldl a1, 0x7B(sp)
    jal sq_pushobject
    lw a0, 0x60(sp)
    ld a1, 0x68(sp)
    jal sq_pushobject
    lw a0, 0x60(sp)
    lw a0, 0x60(sp)
    addiu a1, zero, 0x1
    daddu a2, a1, zero
    jal sq_call
    daddu a3, a1, zero
    daddu v0, zero, zero
    lw a1, 0x60(sp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getstring_Wrapper
    dsra32 a0, a0, 24
    lw a0, 0x60(sp)
    daddu s0, v0, zero
    jal func_00119B60
    addiu a1, zero, 0x2
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x64
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    daddu a1, s0, zero
    jal func_000DCC90
    addiu a0, sp, 0xF8
    lui a1, 0x7F
    addiu a0, sp, 0xF8
    jal func_00100740
    addiu a1, a1, 0x2758
    addiu a0, sp, 0xF8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x1D7
    daddu a0, zero, zero
    sh v0, 0x4(s1)
L003C7A8C:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L003C7994
    addiu a0, sp, 0x64
    b L003C7AA8
    addiu v0, zero, 0x1
L003C7AA4:
    addiu v0, zero, 0x3
L003C7AA8:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

