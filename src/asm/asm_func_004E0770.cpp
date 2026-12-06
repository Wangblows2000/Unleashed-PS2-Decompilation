/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D2F60(void);
extern "C" void func_000D3110(void);
extern "C" void func_000D91A0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00119B60(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_call(void);
extern "C" void func_001ED970(void);
extern "C" void sq_getstring_Wrapper(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5C00(void);
extern "C" void MovieManager_Construct(void);
extern "C" void func_0023BE20(void);
extern "C" void func_0023BF70(void);
extern "C" void func_002CB510(void);
extern "C" void func_002CB6D0(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2130(void);
extern "C" void func_002E27B0(void);
extern "C" void func_002E4DA0(void);
extern "C" void func_002E4ED0(void);
extern "C" void func_0030A580(void);
extern "C" void func_0030A630(void);
extern "C" void func_0033F280(void);
extern "C" void func_00364F90(void);
extern "C" void func_0036CB20(void);
extern "C" void func_003A5F80(void);
extern "C" void func_003B5F90(void);
extern "C" void func_003FBD70(void);
extern "C" void func_003FC1F0(void);
extern "C" void func_003FC200(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E670(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CScenarioMovie_vfunc03(void) {
    addiu sp, sp, -0x100
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    lw v1, 0x50(a0)
    beqz v1, L004E0EA8
    mov.s $f20, $f12
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L004E07EC
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004E07DC
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x8A
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, -0x7790
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004E07DC:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004E07EC:
    jal func_0023BE20
    daddu a1, zero, zero
    beqz v0, L004E0810
    nop
    lw v0, 0xA4(s0)
    bnez v0, L004E0810
    nop
    addiu v0, zero, 0x1
    sw v0, 0xA4(s0)
L004E0810:
    jal func_003FBD70
    nop
    lhu a1, 0x60(s0)
    jal func_003FC1F0
    daddu a0, v0, zero
    beql v0, zero, L004E0A28
    lw v1, 0x64(s0)
    lw v1, 0x64(s0)
    bnez v1, L004E0A24
    nop
    addiu a0, s0, 0xA0
    jal func_002E4ED0
    addiu a1, zero, 0xB
    beqz v0, L004E0A24
    nop
    jal func_003FBD70
    nop
    lhu a1, 0x60(s0)
    jal func_003FC200
    daddu a0, v0, zero
    lui a1, 0x81
    addiu a0, sp, 0xD8
    jal func_000DCC90
    addiu a1, a1, 0x3E20
    addiu a0, sp, 0xFC
    addiu a1, s0, 0xA0
    jal func_002E4DA0
    addiu a2, sp, 0xD8
    lui a1, 0x81
    addiu a0, sp, 0xC8
    jal func_000DCC90
    addiu a1, a1, 0x3E38
    addiu a0, sp, 0xF8
    addiu a1, sp, 0xFC
    jal func_002E27B0
    addiu a2, sp, 0xC8
    jal func_002E2130
    addiu a0, sp, 0xF8
    lw a1, 0x94(s0)
    lui a3, 0x81
    daddu a2, v0, zero
    addiu a0, sp, 0xB8
    jal func_0030A580
    addiu a3, a3, 0x3E50
    addiu a0, sp, 0xB8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF8
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xFC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD8
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x81
    addiu a0, s0, 0xA0
    addiu a1, a1, 0x3E70
    jal func_002CB6D0
    daddu a2, zero, zero
    lui a1, 0x81
    addiu a0, s0, 0x9C
    addiu a1, a1, 0x3E78
    jal func_002CB510
    daddu a2, zero, zero
    lui a1, 0x81
    addiu a0, s0, 0x98
    addiu a1, a1, 0x3E80
    jal func_0033F280
    daddu a2, zero, zero
    lw a1, 0x94(s0)
    jal func_0030A630
    addiu a0, sp, 0xA8
    addiu a0, sp, 0xA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu v0, zero, 0x1
    addiu a0, sp, 0x64
    sw v0, 0x64(s0)
    jal SquirrelObject_Construct
    addiu s1, sp, 0x60
    jal SquirrelObject_Construct
    addiu a0, sp, 0x70
    lw v0, -0x5000(gp)
    jal func_001F5C00
    sw v0, 0x60(sp)
    daddu a1, v0, zero
    jal SquirrelObject_OperatorAssign
    addiu a0, s1, 0x4
    lui a2, 0x81
    addiu a0, sp, 0x98
    addiu a1, s1, 0x4
    jal func_001F5340
    addiu a2, a2, 0x3E88
    addiu a0, s1, 0x10
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x98
    addiu a0, sp, 0x98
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
    jal func_00119B60
    addiu a1, zero, 0x2
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x64
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L004E0EAC
    ld ra, 0x30(sp)
L004E0A24:
    lw v1, 0x64(s0)
L004E0A28:
    beql v1, zero, L004E0B08
    lw v1, 0x64(s0)
    lw v0, 0x98(s0)
    addiu a0, sp, 0x44
    addiu s1, sp, 0x40
    addiu v0, v0, 0x1
    sw v0, 0x98(s0)
    jal SquirrelObject_Construct
    swc1 $f20, 0x9C(s0)
    jal SquirrelObject_Construct
    addiu a0, sp, 0x50
    lw v0, -0x5000(gp)
    jal func_001F5C00
    sw v0, 0x40(sp)
    daddu a1, v0, zero
    jal SquirrelObject_OperatorAssign
    addiu a0, s1, 0x4
    lui a2, 0x81
    addiu a0, sp, 0x88
    addiu a1, s1, 0x4
    jal func_001F5340
    addiu a2, a2, 0x3E88
    addiu a0, s1, 0x10
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ldr a1, 0x54(sp)
    ldl a1, 0x5B(sp)
    jal sq_pushobject
    lw a0, 0x40(sp)
    ld a1, 0x48(sp)
    jal sq_pushobject
    lw a0, 0x40(sp)
    lw a0, 0x40(sp)
    addiu a1, zero, 0x1
    daddu a2, a1, zero
    jal sq_call
    daddu a3, a1, zero
    daddu v0, zero, zero
    lw a1, 0x40(sp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getstring_Wrapper
    dsra32 a0, a0, 24
    lw a0, 0x40(sp)
    jal func_00119B60
    addiu a1, zero, 0x2
    addiu a0, sp, 0x50
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x44
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v1, 0x64(s0)
L004E0B08:
    beqz v1, L004E0EA8
    nop
    lw v1, 0xA4(s0)
    beqz v1, L004E0EA8
    nop
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L004E0B74
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004E0B64
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x8A
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, -0x7790
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004E0B64:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004E0B74:
    jal func_0023BF70
    daddu a1, zero, zero
    bnel v0, zero, L004E0BF0
    lw v0, -0x530C(gp)
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L004E0BDC
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004E0BCC
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x8A
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, -0x7790
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004E0BCC:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004E0BDC:
    jal func_0023BE20
    daddu a1, zero, zero
    bnez v0, L004E0EA8
    nop
    lw v0, -0x530C(gp)
L004E0BF0:
    bnel v0, zero, L004E0C44
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E0C34
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E0C34:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E0C44:
    jal func_000D3110
    addiu a1, zero, 0x2
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E0CB4
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E0CA4
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E0CA4:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E0CB4:
    jal func_000D3110
    addiu a1, zero, 0x3
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E0D24
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E0D14
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E0D14:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E0D24:
    jal func_000D3110
    addiu a1, zero, 0x4
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E0D94
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E0D84
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E0D84:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E0D94:
    jal func_000D3110
    addiu a1, zero, 0x5
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E0E04
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E0DF4
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E0DF4:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E0E04:
    jal func_000D3110
    addiu a1, zero, 0x6
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, 0x5C(s0)
    bnel v0, zero, L004E0E5C
    lw a0, -0x5028(gp)
    jal func_00364F90
    nop
    lw a1, 0x60(s0)
    daddu a0, v0, zero
    jal func_0036CB20
    addiu a2, zero, 0x1
    jal func_0040E580
    nop
    lw a1, 0x60(s0)
    daddu a0, v0, zero
    jal func_0040E670
    addiu a2, zero, 0x1
    lw a0, -0x5028(gp)
L004E0E5C:
    jal func_001ED970
    nop
    daddu a0, v0, zero
    jal func_003B5F90
    daddu a1, zero, zero
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003A5F80
    daddu a0, v0, zero
    lw a0, -0x5288(gp)
    jal func_000D91A0
    addiu a1, zero, 0x1E
    lui a0, 0x88
    lui v1, 0x88
    lw a0, -0x3CCC(a0)
    sw a0, -0x3CD4(v1)
    lhu v1, 0x4(s0)
    ori v1, v1, 0x1
    sh v1, 0x4(s0)
L004E0EA8:
    ld ra, 0x30(sp)
L004E0EAC:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on
/* CScenarioMovie_vfunc03 was func_004E0770 (address 0x004E0770); evidence: analysis/naming/names.csv */
