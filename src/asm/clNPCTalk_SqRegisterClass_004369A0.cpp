/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void sq_pushstring(void);
extern "C" void func_00116E70(void);
extern "C" void func_00117E60(void);
extern "C" void sq_setparamscheck(void);
extern "C" void func_00119B60(void);
extern "C" void func_00119B70(void);
extern "C" void sq_newslot(void);
extern "C" void sq_pushobject(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void CreateFunction(void);
extern "C" void clNPCTalk_RegisterClassType(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681140(void);
#pragma schedule off
extern "C" asm void clNPCTalk_SqRegisterClass(void) {
    addiu sp, sp, -0xC70
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    addiu a0, sp, 0x620
    sw a0, 0xC6C(sp)
    lw a1, 0xC6C(sp)
    sw a1, 0xC68(sp)
    lw a2, -0x5000(gp)
    sw a2, 0xB28(sp)
    lw a3, 0xB28(sp)
    lw v0, 0xC68(sp)
    sw a3, 0x0(v0)
    lui a2, 0x80
    addiu a2, a2, -0x6220
    lw a3, 0xC68(sp)
    sw a2, 0x4(a3)
    lw a1, 0xC68(sp)
    addiu a2, a1, 0x8
    daddu a0, a2, zero
    jal SquirrelObject_Construct
    nop
    lw v0, 0xC68(sp)
    sw zero, 0x14(v0)
    lw a2, 0xC6C(sp)
    lw v1, 0xC6C(sp)
    lw v0, 0xC6C(sp)
    addiu a1, sp, 0xB18
    daddu a0, a1, zero
    lw a2, 0x0(a2)
    daddu a1, a2, zero
    lw a2, 0x4(v1)
    lw a3, 0x14(v0)
    jal clNPCTalk_RegisterClassType
    nop
    lw v0, 0xC6C(sp)
    addiu a0, v0, 0x8
    addiu a1, sp, 0xB18
    jal SquirrelObject_OperatorAssign
    nop
    addiu a2, sp, 0xB18
    daddu a0, a2, zero
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    nop
    lw a0, -0x5000(gp)
    ldr a1, 0x62C(sp)
    ldl a1, 0x633(sp)
    jal sq_pushobject
    nop
    addiu fp, sp, 0xB08
    daddu a0, fp, zero
    lui a1, 0x44
    addiu a1, a1, -0x6CD0
    lui a2, 0x80
    addiu a2, a2, -0x6208
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal CreateFunction
    nop
    addiu a1, sp, 0xB08
    daddu a0, a1, zero
    addiu a2, zero, -0x1
    daddu a1, a2, zero
    jal SquirrelObject_Destruct
    nop
    lw a0, -0x5000(gp)
    addiu a1, zero, 0x1
    jal func_00119B60
    nop
    lui a0, 0x76
    addiu a0, a0, 0x4D10
    addiu a1, sp, 0xAF8
    ld a2, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd a2, 0x0(a1)
    swc1 $f0, 0x8(a1)
    addiu v0, sp, 0x62C
    addiu a1, sp, 0x9A0
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw a2, 0x620(sp)
    sw a2, 0xC64(sp)
    addiu a2, sp, 0xAF8
    addiu v0, sp, 0x990
    ld v1, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd v1, 0x0(v0)
    swc1 $f0, 0x8(v0)
    lw a0, 0xC64(sp)
    ld a1, 0x9A0(sp)
    jal sq_pushobject
    nop
    lw a1, 0xC64(sp)
    daddu a0, a1, zero
    lui a2, 0x80
    addiu a2, a2, -0x61F0
    daddu a1, a2, zero
    addiu a3, zero, -0x1
    daddu a2, a3, zero
    jal sq_pushstring
    nop
    addiu a1, sp, 0x990
    addiu a2, sp, 0x788
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC64(sp)
    daddu a0, v0, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    sw v0, 0xB80(sp)
    lw a1, 0xB80(sp)
    daddu a0, a1, zero
    addiu a2, sp, 0x788
    daddu a1, a2, zero
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a0, 0xC64(sp)
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu v0, sp, 0x5E0
    sw v0, 0xC60(sp)
    lui a1, 0xFFFE
    ori a0, a1, 0x7961
    sw a0, 0xC5C(sp)
    lui v0, 0x80
    lb a2, -0x61F8(v0)
    dsll32 v0, a2, 24
    dsra32 v0, v0, 24
    addiu s7, zero, 0x2A
    bne v0, s7, L00436C00
    nop
    sw zero, 0xC60(sp)
    b L00436C2C
    nop
L00436C00:
    addiu a1, sp, 0x5E0
    daddu a0, a1, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v0, v0, zero
L00436C2C:
    lw a0, 0xC60(sp)
    beqz a0, L00436C54
    nop
    lw a1, 0xC64(sp)
    daddu a0, a1, zero
    lw v0, 0xC5C(sp)
    daddu a1, v0, zero
    lw a2, 0xC60(sp)
    jal sq_setparamscheck
    nop
L00436C54:
    lw a2, 0xC64(sp)
    daddu a0, a2, zero
    addiu a3, zero, -0x3
    daddu a1, a3, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    lw a2, 0xC64(sp)
    daddu a0, a2, zero
    jal func_00119B70
    nop
    lui a1, 0x76
    addiu a1, a1, 0x4D20
    addiu v0, sp, 0xAE8
    ld a2, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a2, 0x0(v0)
    swc1 $f0, 0x8(v0)
    addiu v0, sp, 0x62C
    addiu a1, sp, 0x988
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw a2, 0x620(sp)
    sw a2, 0xC58(sp)
    addiu a3, sp, 0xAE8
    addiu v0, sp, 0x978
    ld v1, 0x0(a3)
    lwc1 $f0, 0x8(a3)
    sd v1, 0x0(v0)
    swc1 $f0, 0x8(v0)
    lw a0, 0xC58(sp)
    ld a1, 0x988(sp)
    jal sq_pushobject
    nop
    lw a2, 0xC58(sp)
    daddu a0, a2, zero
    lui a3, 0x80
    addiu a3, a3, -0x61E0
    daddu a1, a3, zero
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    addiu a1, sp, 0x978
    addiu a2, sp, 0x778
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw a0, 0xC58(sp)
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    sw v0, 0xB7C(sp)
    lw a1, 0xB7C(sp)
    daddu a0, a1, zero
    addiu v1, sp, 0x778
    daddu a1, v1, zero
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a0, 0xC58(sp)
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu v1, sp, 0x5A0
    sw v1, 0xC54(sp)
    lui a1, 0xFFFE
    ori a0, a1, 0x7961
    sw a0, 0xC50(sp)
    lui v0, 0x80
    lb a2, -0x61F8(v0)
    dsll32 v0, a2, 24
    dsra32 v0, v0, 24
    addiu a0, zero, 0x2A
    bne v0, a0, L00436DA0
    nop
    sw zero, 0xC54(sp)
    b L00436DCC
    nop
L00436DA0:
    addiu a1, sp, 0x5A0
    daddu a0, a1, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v0, v0, zero
L00436DCC:
    lw a1, 0xC54(sp)
    beqz a1, L00436DF4
    nop
    lw v0, 0xC58(sp)
    daddu a0, v0, zero
    lw a2, 0xC50(sp)
    daddu a1, a2, zero
    lw a2, 0xC54(sp)
    jal sq_setparamscheck
    nop
L00436DF4:
    lw a2, 0xC58(sp)
    daddu a0, a2, zero
    addiu a3, zero, -0x3
    daddu a1, a3, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    lw a2, 0xC58(sp)
    daddu a0, a2, zero
    jal func_00119B70
    nop
    lui a0, 0x76
    addiu a0, a0, 0x4D30
    addiu a1, sp, 0xAD8
    ld a2, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd a2, 0x0(a1)
    swc1 $f0, 0x8(a1)
    addiu v0, sp, 0x62C
    addiu a2, sp, 0x970
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x0(a2)
    swc1 $f0, 0x4(a2)
    lw a3, 0x620(sp)
    sw a3, 0xC4C(sp)
    addiu a2, sp, 0xAD8
    addiu v0, sp, 0x960
    ld v1, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd v1, 0x0(v0)
    swc1 $f0, 0x8(v0)
    lw a1, 0xC4C(sp)
    daddu a0, a1, zero
    ld a1, 0x970(sp)
    jal sq_pushobject
    nop
    lw a0, 0xC4C(sp)
    lui a1, 0x80
    addiu a1, a1, -0x61D0
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    addiu a1, sp, 0x960
    addiu a2, sp, 0x768
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw a0, 0xC4C(sp)
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    sw v0, 0xB78(sp)
    lw a1, 0xB78(sp)
    daddu a0, a1, zero
    addiu v1, sp, 0x768
    daddu a1, v1, zero
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a1, 0xC4C(sp)
    daddu a0, a1, zero
    lui a2, 0x44
    addiu a2, a2, -0x6FD0
    daddu a1, a2, zero
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu a2, sp, 0x560
    sw a2, 0xC48(sp)
    lui a1, 0xFFFE
    ori a0, a1, 0x7961
    sw a0, 0xC44(sp)
    lui v0, 0x80
    lb a2, -0x61F8(v0)
    dsll32 v0, a2, 24
    dsra32 v0, v0, 24
    addiu a1, zero, 0x2A
    bne v0, a1, L00436F44
    nop
    sw zero, 0xC48(sp)
    b L00436F70
    nop
L00436F44:
    addiu a2, sp, 0x560
    daddu a0, a2, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v0, v0, zero
L00436F70:
    lw a1, 0xC48(sp)
    beqz a1, L00436F98
    nop
    lw a2, 0xC4C(sp)
    daddu a0, a2, zero
    lw a3, 0xC44(sp)
    daddu a1, a3, zero
    lw a2, 0xC48(sp)
    jal sq_setparamscheck
    nop
L00436F98:
    lw a2, 0xC4C(sp)
    daddu a0, a2, zero
    addiu a3, zero, -0x3
    daddu a1, a3, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    lw a3, 0xC4C(sp)
    daddu a0, a3, zero
    jal func_00119B70
    nop
    lui a0, 0x76
    addiu a0, a0, 0x4D40
    addiu a1, sp, 0xAC8
    ld a2, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd a2, 0x0(a1)
    swc1 $f0, 0x8(a1)
    addiu v0, sp, 0x62C
    addiu a0, sp, 0x958
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x0(a0)
    swc1 $f0, 0x4(a0)
    lw a1, 0x620(sp)
    sw a1, 0xC40(sp)
    addiu a2, sp, 0xAC8
    addiu v0, sp, 0x948
    ld v1, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd v1, 0x0(v0)
    swc1 $f0, 0x8(v0)
    lw a0, 0xC40(sp)
    ld a1, 0x958(sp)
    jal sq_pushobject
    nop
    lw v1, 0xC40(sp)
    daddu a0, v1, zero
    lui a1, 0x80
    addiu a1, a1, -0x61C0
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    addiu a1, sp, 0x948
    addiu a2, sp, 0x758
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC40(sp)
    daddu a0, v0, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    sw v0, 0xB74(sp)
    lw a1, 0xB74(sp)
    daddu a0, a1, zero
    addiu v0, sp, 0x758
    daddu a1, v0, zero
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a0, 0xC40(sp)
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu v0, sp, 0x520
    sw v0, 0xC3C(sp)
    lui v0, 0xFFFE
    ori a1, v0, 0x7961
    sw a1, 0xC38(sp)
    lui v0, 0x80
    lb a2, -0x61F8(v0)
    dsll32 v0, a2, 24
    dsra32 v0, v0, 24
    addiu a0, zero, 0x2A
    bne v0, a0, L004370E8
    nop
    sw zero, 0xC3C(sp)
    b L0043710C
    nop
L004370E8:
    addiu a0, sp, 0x520
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt a2, v0, zero
L0043710C:
    lw a3, 0xC3C(sp)
    beqz a3, L00437138
    nop
    lw a1, 0xC40(sp)
    daddu a0, a1, zero
    lw a2, 0xC38(sp)
    daddu a1, a2, zero
    lw v0, 0xC3C(sp)
    daddu a2, v0, zero
    jal sq_setparamscheck
    nop
L00437138:
    lw a2, 0xC40(sp)
    daddu a0, a2, zero
    addiu v1, zero, -0x3
    daddu a1, v1, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    lw a1, 0xC40(sp)
    daddu a0, a1, zero
    jal func_00119B70
    nop
    daddu a2, v0, zero
    lui a2, 0x76
    addiu a2, a2, 0x4D50
    addiu a3, sp, 0xAB8
    ld v0, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd v0, 0x0(a3)
    swc1 $f0, 0x8(a3)
    addiu a0, sp, 0x62C
    addiu a1, sp, 0x940
    lwc1 $f1, 0x0(a0)
    lwc1 $f0, 0x4(a0)
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v0, 0x620(sp)
    sw v0, 0xC34(sp)
    addiu a2, sp, 0xAB8
    addiu a1, sp, 0x930
    ld v0, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd v0, 0x0(a1)
    swc1 $f0, 0x8(a1)
    lw a0, 0xC34(sp)
    ld a1, 0x940(sp)
    jal sq_pushobject
    nop
    lw fp, 0xC34(sp)
    daddu a0, fp, zero
    lui a1, 0x80
    addiu a1, a1, -0x61B0
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    daddu a3, v0, zero
    addiu a1, sp, 0x930
    addiu a2, sp, 0x748
    ld v0, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd v0, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw a0, 0xC34(sp)
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    sw v0, 0xB70(sp)
    lw a0, 0xB70(sp)
    addiu a1, sp, 0x748
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a1, 0xC34(sp)
    daddu a0, a1, zero
    lui a2, 0x44
    addiu a2, a2, -0x6FD0
    daddu a1, a2, zero
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu v1, sp, 0x4E0
    sw v1, 0xC30(sp)
    lui v0, 0xFFFE
    ori a0, v0, 0x7961
    sw a0, 0xC2C(sp)
    lui v0, 0x80
    lb a1, -0x61F8(v0)
    dsll32 a2, a1, 24
    dsra32 a2, a2, 24
    addiu a3, zero, 0x2A
    bne a2, a3, L00437288
    nop
    sw zero, 0xC30(sp)
    b L004372B0
    nop
L00437288:
    addiu v0, sp, 0x4E0
    daddu a0, v0, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v0, v0, zero
L004372B0:
    lw v0, 0xC30(sp)
    beqz v0, L004372D8
    nop
    lw a1, 0xC34(sp)
    daddu a0, a1, zero
    lw a2, 0xC2C(sp)
    daddu a1, a2, zero
    lw a2, 0xC30(sp)
    jal sq_setparamscheck
    nop
L004372D8:
    lw a0, 0xC34(sp)
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    lw v0, 0xC34(sp)
    daddu a0, v0, zero
    jal func_00119B70
    nop
    lui a0, 0x76
    addiu a0, a0, 0x4D60
    addiu a1, sp, 0xAA8
    ld a2, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd a2, 0x0(a1)
    swc1 $f0, 0x8(a1)
    addiu v0, sp, 0x62C
    addiu s7, sp, 0x928
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x0(s7)
    swc1 $f0, 0x4(s7)
    lw a1, 0x620(sp)
    sw a1, 0xC28(sp)
    addiu v0, sp, 0xAA8
    addiu a2, sp, 0x918
    ld a3, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC28(sp)
    daddu a0, v0, zero
    ld a1, 0x928(sp)
    jal sq_pushobject
    nop
    lw a0, 0xC28(sp)
    lui a1, 0x80
    addiu a1, a1, -0x61A8
    addiu v0, zero, -0x1
    daddu a2, v0, zero
    jal sq_pushstring
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x918
    addiu a2, sp, 0x738
    ld a3, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC28(sp)
    daddu a0, v0, zero
    addiu a2, zero, 0xC
    daddu a1, a2, zero
    jal func_00116E70
    nop
    sw v0, 0xB6C(sp)
    lw a1, 0xB6C(sp)
    daddu a0, a1, zero
    addiu v0, sp, 0x738
    daddu a1, v0, zero
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a1, 0xC28(sp)
    daddu a0, a1, zero
    lui a2, 0x44
    addiu a2, a2, -0x6FD0
    daddu a1, a2, zero
    addiu a3, zero, 0x1
    daddu a2, a3, zero
    jal func_00117E60
    nop
    addiu v1, sp, 0x4A0
    sw v1, 0xC24(sp)
    lui v0, 0xFFFE
    ori a0, v0, 0x7961
    sw a0, 0xC20(sp)
    lui v0, 0x80
    lb a2, -0x61F8(v0)
    dsll32 a3, a2, 24
    dsra32 a3, a3, 24
    addiu a2, zero, 0x2A
    bne a3, a2, L00437438
    nop
    sw zero, 0xC24(sp)
    b L00437464
    nop
L00437438:
    addiu v0, sp, 0x4A0
    daddu a0, v0, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    daddu a0, v0, zero
    slt a1, a0, zero
L00437464:
    lw v0, 0xC24(sp)
    beqz v0, L0043748C
    nop
    lw a1, 0xC28(sp)
    daddu a0, a1, zero
    lw v1, 0xC20(sp)
    daddu a1, v1, zero
    lw a2, 0xC24(sp)
    jal sq_setparamscheck
    nop
L0043748C:
    lw a0, 0xC28(sp)
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    lw v0, 0xC28(sp)
    daddu a0, v0, zero
    jal func_00119B70
    nop
    daddu v1, v0, zero
    lui a0, 0x76
    addiu a0, a0, 0x4D70
    addiu a1, sp, 0xA98
    ld a2, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd a2, 0x0(a1)
    swc1 $f0, 0x8(a1)
    addiu v0, sp, 0x62C
    addiu a0, sp, 0x910
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x0(a0)
    swc1 $f0, 0x4(a0)
    lw a1, 0x620(sp)
    sw a1, 0xC1C(sp)
    addiu v0, sp, 0xA98
    addiu a2, sp, 0x900
    ld a3, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC1C(sp)
    daddu a0, v0, zero
    ld a1, 0x910(sp)
    jal sq_pushobject
    nop
    lw a1, 0xC1C(sp)
    daddu a0, a1, zero
    lui v0, 0x80
    addiu v0, v0, -0x61A0
    daddu a1, v0, zero
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x900
    addiu a2, sp, 0x728
    ld a3, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC1C(sp)
    daddu a0, v0, zero
    addiu a2, zero, 0xC
    daddu a1, a2, zero
    jal func_00116E70
    nop
    sw v0, 0xB68(sp)
    lw a0, 0xB68(sp)
    addiu a1, sp, 0x728
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a2, 0xC1C(sp)
    daddu a0, a2, zero
    lui a3, 0x44
    addiu a3, a3, -0x6FD0
    daddu a1, a3, zero
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu v1, sp, 0x460
    sw v1, 0xC18(sp)
    lui v0, 0xFFFE
    ori a1, v0, 0x7961
    sw a1, 0xC14(sp)
    lui v0, 0x80
    lb a0, -0x61F8(v0)
    dsll32 a1, a0, 24
    dsra32 a1, a1, 24
    addiu a2, zero, 0x2A
    bne a1, a2, L004375E8
    nop
    sw zero, 0xC18(sp)
    b L00437614
    nop
L004375E8:
    addiu v0, sp, 0x460
    daddu a0, v0, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    daddu a0, v0, zero
    slt a1, a0, zero
L00437614:
    lw v0, 0xC18(sp)
    beqz v0, L0043763C
    nop
    lw a1, 0xC1C(sp)
    daddu a0, a1, zero
    lw v1, 0xC14(sp)
    daddu a1, v1, zero
    lw a2, 0xC18(sp)
    jal sq_setparamscheck
    nop
L0043763C:
    lw a1, 0xC1C(sp)
    daddu a0, a1, zero
    addiu a2, zero, -0x3
    daddu a1, a2, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    lw v0, 0xC1C(sp)
    daddu a0, v0, zero
    jal func_00119B70
    nop
    daddu a2, v0, zero
    lui a0, 0x76
    addiu a0, a0, 0x4D80
    addiu a1, sp, 0xA88
    ld a2, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd a2, 0x0(a1)
    swc1 $f0, 0x8(a1)
    addiu v0, sp, 0x62C
    addiu a1, sp, 0x8F8
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw a2, 0x620(sp)
    sw a2, 0xC10(sp)
    addiu v0, sp, 0xA88
    addiu a2, sp, 0x8E8
    ld a3, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC10(sp)
    daddu a0, v0, zero
    ld a1, 0x8F8(sp)
    jal sq_pushobject
    nop
    lw a1, 0xC10(sp)
    daddu a0, a1, zero
    lui a2, 0x80
    addiu a2, a2, -0x6190
    daddu a1, a2, zero
    addiu a3, zero, -0x1
    daddu a2, a3, zero
    jal sq_pushstring
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x8E8
    addiu a2, sp, 0x718
    ld a3, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC10(sp)
    daddu a0, v0, zero
    addiu a3, zero, 0xC
    daddu a1, a3, zero
    jal func_00116E70
    nop
    sw v0, 0xB64(sp)
    lw a0, 0xB64(sp)
    addiu a1, sp, 0x718
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a0, 0xC10(sp)
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu v1, sp, 0x420
    sw v1, 0xC0C(sp)
    lui v0, 0xFFFE
    ori a0, v0, 0x7961
    sw a0, 0xC08(sp)
    lui v0, 0x80
    lb v1, -0x61F8(v0)
    dsll32 a1, v1, 24
    dsra32 a1, a1, 24
    addiu a2, zero, 0x2A
    bne a1, a2, L0043779C
    nop
    sw zero, 0xC0C(sp)
    b L004377C4
    nop
L0043779C:
    addiu v0, sp, 0x420
    daddu a0, v0, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v0, v0, zero
L004377C4:
    lw v0, 0xC0C(sp)
    beqz v0, L004377EC
    nop
    lw a1, 0xC10(sp)
    daddu a0, a1, zero
    lw v0, 0xC08(sp)
    daddu a1, v0, zero
    lw a2, 0xC0C(sp)
    jal sq_setparamscheck
    nop
L004377EC:
    lw a0, 0xC10(sp)
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    lw v0, 0xC10(sp)
    daddu a0, v0, zero
    jal func_00119B70
    nop
    lui a1, 0x76
    addiu a1, a1, 0x4D90
    addiu v0, sp, 0xA78
    ld a2, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a2, 0x0(v0)
    swc1 $f0, 0x8(v0)
    addiu v0, sp, 0x62C
    addiu a0, sp, 0x8E0
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x0(a0)
    swc1 $f0, 0x4(a0)
    lw a0, 0x620(sp)
    sw a0, 0xC04(sp)
    addiu a1, sp, 0xA78
    addiu a2, sp, 0x8D0
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC04(sp)
    daddu a0, v0, zero
    ld a1, 0x8E0(sp)
    jal sq_pushobject
    nop
    daddu a2, v0, zero
    lw a3, 0xC04(sp)
    daddu a0, a3, zero
    lui a1, 0x80
    addiu a1, a1, -0x6180
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    addiu v0, sp, 0x8D0
    addiu a2, sp, 0x708
    ld v1, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd v1, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xC04(sp)
    daddu a0, v0, zero
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    daddu a2, v0, zero
    sw a2, 0xB60(sp)
    lw a2, 0xB60(sp)
    daddu a0, a2, zero
    addiu a3, sp, 0x708
    daddu a1, a3, zero
    addiu v0, zero, 0xC
    daddu a2, v0, zero
    jal func_0067EB10
    nop
    daddu a0, v0, zero
    lw a1, 0xC04(sp)
    daddu a0, a1, zero
    lui v0, 0x44
    addiu v0, v0, -0x6FD0
    daddu a1, v0, zero
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    daddu a1, v0, zero
    addiu v0, sp, 0x3E0
    sw v0, 0xC00(sp)
    lui v0, 0xFFFE
    ori a0, v0, 0x7961
    sw a0, 0xBFC(sp)
    lui v0, 0x80
    lb fp, -0x61F8(v0)
    dsll32 a1, fp, 24
    dsra32 a1, a1, 24
    addiu a2, zero, 0x2A
    bne a1, a2, L00437954
    nop
    sw zero, 0xC00(sp)
    b L00437984
    nop
L00437954:
    addiu a3, sp, 0x3E0
    daddu a0, a3, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui v0, 0x80
    addiu v0, v0, -0x61F8
    daddu a3, v0, zero
    jal func_00681140
    nop
    daddu a0, v0, zero
    slt a1, a0, zero
L00437984:
    lw v0, 0xC00(sp)
    beqz v0, L004379A4
    nop
    lw a0, 0xC04(sp)
    lw a1, 0xBFC(sp)
    lw a2, 0xC00(sp)
    jal sq_setparamscheck
    nop
L004379A4:
    lw a1, 0xC04(sp)
    daddu a0, a1, zero
    addiu a2, zero, -0x3
    daddu a1, a2, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    lw v0, 0xC04(sp)
    daddu a0, v0, zero
    jal func_00119B70
    nop
    daddu v1, v0, zero
    lui a0, 0x76
    addiu a0, a0, 0x4DA0
    addiu v0, sp, 0xA68
    ld a1, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd a1, 0x0(v0)
    swc1 $f0, 0x8(v0)
    addiu a2, sp, 0x62C
    addiu a3, sp, 0x8C8
    lwc1 $f1, 0x0(a2)
    lwc1 $f0, 0x4(a2)
    swc1 $f1, 0x0(a3)
    swc1 $f0, 0x4(a3)
    lw v0, 0x620(sp)
    sw v0, 0xBF8(sp)
    addiu a1, sp, 0xA68
    addiu a2, sp, 0x8B8
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xBF8(sp)
    daddu a0, v0, zero
    ld a1, 0x8C8(sp)
    jal sq_pushobject
    nop
    lw v0, 0xBF8(sp)
    daddu a0, v0, zero
    lui a1, 0x80
    addiu a1, a1, -0x6170
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x8B8
    addiu a0, sp, 0x6F8
    ld a1, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a1, 0x0(a0)
    swc1 $f0, 0x8(a0)
    lw a2, 0xBF8(sp)
    daddu a0, a2, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    sw v0, 0xB5C(sp)
    lw a0, 0xB5C(sp)
    addiu a1, sp, 0x6F8
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw s7, 0xBF8(sp)
    daddu a0, s7, zero
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    jal func_00117E60
    nop
    daddu a2, v0, zero
    addiu a3, sp, 0x3A0
    sw a3, 0xBF4(sp)
    lui v0, 0xFFFE
    ori v0, v0, 0x7961
    sw v0, 0xBF0(sp)
    lui v0, 0x80
    lb a0, -0x61F8(v0)
    dsll32 a1, a0, 24
    dsra32 a1, a1, 24
    addiu v0, zero, 0x2A
    bne a1, v0, L00437B08
    nop
    sw zero, 0xBF4(sp)
    b L00437B34
    nop
L00437B08:
    addiu a2, sp, 0x3A0
    daddu a0, a2, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt a2, v0, zero
L00437B34:
    lw v0, 0xBF4(sp)
    beqz v0, L00437B5C
    nop
    lw a1, 0xBF8(sp)
    daddu a0, a1, zero
    lw v0, 0xBF0(sp)
    daddu a1, v0, zero
    lw a2, 0xBF4(sp)
    jal sq_setparamscheck
    nop
L00437B5C:
    lw a1, 0xBF8(sp)
    daddu a0, a1, zero
    addiu a2, zero, -0x3
    daddu a1, a2, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a3, v0, zero
    lw v0, 0xBF8(sp)
    daddu a0, v0, zero
    jal func_00119B70
    nop
    daddu v1, v0, zero
    lui a0, 0x76
    addiu a0, a0, 0x4DB0
    addiu v0, sp, 0xA58
    ld a2, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd a2, 0x0(v0)
    swc1 $f0, 0x8(v0)
    addiu a3, sp, 0x62C
    addiu a2, sp, 0x8B0
    lwc1 $f1, 0x0(a3)
    lwc1 $f0, 0x4(a3)
    swc1 $f1, 0x0(a2)
    swc1 $f0, 0x4(a2)
    lw v0, 0x620(sp)
    sw v0, 0xBEC(sp)
    addiu a1, sp, 0xA58
    addiu a2, sp, 0x8A0
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw a0, 0xBEC(sp)
    ld a1, 0x8B0(sp)
    jal sq_pushobject
    nop
    daddu a1, v0, zero
    lw v0, 0xBEC(sp)
    daddu a0, v0, zero
    lui a1, 0x80
    addiu a1, a1, -0x6160
    addiu v1, zero, -0x1
    daddu a2, v1, zero
    jal sq_pushstring
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x8A0
    addiu a0, sp, 0x6E8
    ld a1, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a1, 0x0(a0)
    swc1 $f0, 0x8(a0)
    lw a2, 0xBEC(sp)
    daddu a0, a2, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    daddu v1, v0, zero
    sw v1, 0xB58(sp)
    lw a0, 0xB58(sp)
    addiu a1, sp, 0x6E8
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a0, 0xBEC(sp)
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    jal func_00117E60
    nop
    daddu a2, v0, zero
    addiu a3, sp, 0x360
    sw a3, 0xBE8(sp)
    lui v0, 0xFFFE
    ori v0, v0, 0x7961
    sw v0, 0xBE4(sp)
    lui v0, 0x80
    lb a1, -0x61F8(v0)
    dsll32 v0, a1, 24
    dsra32 v0, v0, 24
    addiu a2, zero, 0x2A
    bne v0, a2, L00437CC4
    nop
    sw zero, 0xBE8(sp)
    b L00437CF0
    nop
L00437CC4:
    addiu a2, sp, 0x360
    daddu a0, a2, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt a2, v0, zero
L00437CF0:
    lw v0, 0xBE8(sp)
    beqz v0, L00437D10
    nop
    lw a0, 0xBEC(sp)
    lw a1, 0xBE4(sp)
    lw a2, 0xBE8(sp)
    jal sq_setparamscheck
    nop
L00437D10:
    lw a2, 0xBEC(sp)
    daddu a0, a2, zero
    addiu a3, zero, -0x3
    daddu a1, a3, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    lw v0, 0xBEC(sp)
    daddu a0, v0, zero
    jal func_00119B70
    nop
    daddu v1, v0, zero
    lui a1, 0x76
    addiu a1, a1, 0x4DC0
    addiu v0, sp, 0xA48
    ld a0, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a0, 0x0(v0)
    swc1 $f0, 0x8(v0)
    addiu a1, sp, 0x62C
    addiu a2, sp, 0x898
    lwc1 $f1, 0x0(a1)
    lwc1 $f0, 0x4(a1)
    swc1 $f1, 0x0(a2)
    swc1 $f0, 0x4(a2)
    lw v0, 0x620(sp)
    sw v0, 0xBE0(sp)
    addiu a1, sp, 0xA48
    addiu a2, sp, 0x888
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw a0, 0xBE0(sp)
    ld a1, 0x898(sp)
    jal sq_pushobject
    nop
    daddu a1, v0, zero
    lw v0, 0xBE0(sp)
    daddu a0, v0, zero
    lui a1, 0x80
    addiu a1, a1, -0x6140
    addiu v1, zero, -0x1
    daddu a2, v1, zero
    jal sq_pushstring
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x888
    addiu a1, sp, 0x6D8
    ld a2, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a2, 0x0(a1)
    swc1 $f0, 0x8(a1)
    lw a2, 0xBE0(sp)
    daddu a0, a2, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    daddu a2, v0, zero
    sw a2, 0xB54(sp)
    lw a0, 0xB54(sp)
    addiu a1, sp, 0x6D8
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a1, 0xBE0(sp)
    daddu a0, a1, zero
    lui a2, 0x44
    addiu a2, a2, -0x6FD0
    daddu a1, a2, zero
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    jal func_00117E60
    nop
    daddu a2, v0, zero
    addiu a3, sp, 0x320
    sw a3, 0xBDC(sp)
    lui v0, 0xFFFE
    ori v0, v0, 0x7961
    sw v0, 0xBD8(sp)
    lui v0, 0x80
    lb a1, -0x61F8(v0)
    dsll32 a2, a1, 24
    dsra32 a2, a2, 24
    addiu a3, zero, 0x2A
    bne a2, a3, L00437E80
    nop
    sw zero, 0xBDC(sp)
    b L00437EAC
    nop
L00437E80:
    addiu a2, sp, 0x320
    daddu a0, a2, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt a3, v0, zero
L00437EAC:
    lw v0, 0xBDC(sp)
    beqz v0, L00437ECC
    nop
    lw a0, 0xBE0(sp)
    lw a1, 0xBD8(sp)
    lw a2, 0xBDC(sp)
    jal sq_setparamscheck
    nop
L00437ECC:
    lw a0, 0xBE0(sp)
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    lw v0, 0xBE0(sp)
    daddu a0, v0, zero
    jal func_00119B70
    nop
    daddu v1, v0, zero
    lui a0, 0x76
    addiu a0, a0, 0x4DD0
    addiu v0, sp, 0xA38
    ld v1, 0x0(a0)
    lwc1 $f0, 0x8(a0)
    sd v1, 0x0(v0)
    swc1 $f0, 0x8(v0)
    addiu a1, sp, 0x62C
    addiu a2, sp, 0x880
    lwc1 $f1, 0x0(a1)
    lwc1 $f0, 0x4(a1)
    swc1 $f1, 0x0(a2)
    swc1 $f0, 0x4(a2)
    lw v0, 0x620(sp)
    sw v0, 0xBD4(sp)
    addiu a1, sp, 0xA38
    addiu a2, sp, 0x870
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    lw v0, 0xBD4(sp)
    daddu a0, v0, zero
    ld a1, 0x880(sp)
    jal sq_pushobject
    nop
    lw v0, 0xBD4(sp)
    daddu a0, v0, zero
    lui a1, 0x80
    addiu a1, a1, -0x6130
    addiu v0, zero, -0x1
    daddu a2, v0, zero
    jal sq_pushstring
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x870
    addiu a0, sp, 0x6C8
    ld a1, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a1, 0x0(a0)
    swc1 $f0, 0x8(a0)
    lw a2, 0xBD4(sp)
    daddu a0, a2, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    sw v0, 0xB50(sp)
    lw a1, 0xB50(sp)
    daddu a0, a1, zero
    addiu v0, sp, 0x6C8
    daddu a1, v0, zero
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    lw a0, 0xBD4(sp)
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu a0, sp, 0x2E0
    sw a0, 0xBD0(sp)
    lui a2, 0xFFFE
    ori a1, a2, 0x7961
    sw a1, 0xBCC(sp)
    lui v0, 0x80
    lb a3, -0x61F8(v0)
    dsll32 v0, a3, 24
    dsra32 v0, v0, 24
    addiu a2, zero, 0x2A
    bne v0, a2, L00438028
    nop
    sw zero, 0xBD0(sp)
    b L00438054
    nop
L00438028:
    addiu a3, sp, 0x2E0
    daddu a0, a3, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui v0, 0x80
    addiu v0, v0, -0x61F8
    daddu a3, v0, zero
    jal func_00681140
    nop
    slt a2, v0, zero
L00438054:
    lw v1, 0xBD0(sp)
    beqz v1, L0043807C
    nop
    lw v0, 0xBD4(sp)
    daddu a0, v0, zero
    lw a1, 0xBCC(sp)
    lw a2, 0xBD0(sp)
    jal sq_setparamscheck
    nop
    daddu a2, v0, zero
L0043807C:
    lw a3, 0xBD4(sp)
    daddu a0, a3, zero
    addiu v0, zero, -0x3
    daddu a1, v0, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a0, v0, zero
    lw a1, 0xBD4(sp)
    daddu a0, a1, zero
    jal func_00119B70
    nop
    lui a2, 0x76
    addiu a2, a2, 0x4DE0
    addiu a1, sp, 0xA28
    ld v0, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd v0, 0x0(a1)
    swc1 $f0, 0x8(a1)
    addiu a0, sp, 0x62C
    addiu v0, sp, 0x868
    lwc1 $f1, 0x0(a0)
    lwc1 $f0, 0x4(a0)
    swc1 $f1, 0x0(v0)
    swc1 $f0, 0x4(v0)
    lw fp, 0x620(sp)
    addiu a1, sp, 0xA28
    addiu a2, sp, 0x858
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    daddu a0, fp, zero
    ld a1, 0x868(sp)
    jal sq_pushobject
    nop
    daddu a1, v0, zero
    daddu a0, fp, zero
    lui a2, 0x80
    addiu a2, a2, -0x6120
    daddu a1, a2, zero
    addiu v0, zero, -0x1
    daddu a2, v0, zero
    jal sq_pushstring
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x858
    addiu v0, sp, 0x6B8
    ld a0, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a0, 0x0(v0)
    swc1 $f0, 0x8(v0)
    daddu a0, fp, zero
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    daddu a2, v0, zero
    sw a2, 0xB4C(sp)
    lw v0, 0xB4C(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x6B8
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    daddu a2, v0, zero
    daddu a0, fp, zero
    lui v0, 0x44
    addiu v0, v0, -0x6FD0
    daddu a1, v0, zero
    addiu v1, zero, 0x1
    daddu a2, v1, zero
    jal func_00117E60
    nop
    daddu a0, v0, zero
    addiu v0, sp, 0x2A0
    sw v0, 0xBC8(sp)
    lui a2, 0xFFFE
    ori a1, a2, 0x7961
    sw a1, 0xBC4(sp)
    lui v0, 0x80
    lb a3, -0x61F8(v0)
    dsll32 v0, a3, 24
    dsra32 v0, v0, 24
    addiu a1, zero, 0x2A
    bne v0, a1, L004381E0
    nop
    sw zero, 0xBC8(sp)
    b L00438214
    nop
L004381E0:
    addiu a2, sp, 0x2A0
    daddu a0, a2, zero
    addiu a3, zero, 0x40
    daddu a1, a3, zero
    lui v0, 0x80
    addiu v0, v0, -0x5C10
    daddu a2, v0, zero
    lui v0, 0x80
    addiu v0, v0, -0x61F8
    daddu a3, v0, zero
    jal func_00681140
    nop
    slt a1, v0, zero
L00438214:
    lw a2, 0xBC8(sp)
    beqz a2, L00438240
    nop
    daddu a0, fp, zero
    lw a2, 0xBC4(sp)
    daddu a1, a2, zero
    lw v0, 0xBC8(sp)
    daddu a2, v0, zero
    jal sq_setparamscheck
    nop
    daddu a0, v0, zero
L00438240:
    daddu a0, fp, zero
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    daddu a0, fp, zero
    jal func_00119B70
    nop
    lui v0, 0x76
    addiu v0, v0, 0x4DF0
    addiu a0, sp, 0xA18
    ld a1, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a1, 0x0(a0)
    swc1 $f0, 0x8(a0)
    addiu a2, sp, 0x62C
    addiu v0, sp, 0x850
    lwc1 $f1, 0x0(a2)
    lwc1 $f0, 0x4(a2)
    swc1 $f1, 0x0(v0)
    swc1 $f0, 0x4(v0)
    lw s7, 0x620(sp)
    addiu a1, sp, 0xA18
    addiu v0, sp, 0x840
    ld a2, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a2, 0x0(v0)
    swc1 $f0, 0x8(v0)
    daddu a0, s7, zero
    ld a1, 0x850(sp)
    jal sq_pushobject
    nop
    daddu a3, v0, zero
    daddu a0, s7, zero
    lui v0, 0x80
    addiu v0, v0, -0x6110
    daddu a1, v0, zero
    addiu v0, zero, -0x1
    daddu a2, v0, zero
    jal sq_pushstring
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x840
    addiu v0, sp, 0x6A8
    ld a2, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a2, 0x0(v0)
    swc1 $f0, 0x8(v0)
    daddu a0, s7, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    daddu a2, v0, zero
    sw a2, 0xB48(sp)
    lw a3, 0xB48(sp)
    daddu a0, a3, zero
    addiu v0, sp, 0x6A8
    daddu a1, v0, zero
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    daddu a0, s7, zero
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    jal func_00117E60
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x260
    sw v0, 0xBC0(sp)
    lui a2, 0xFFFE
    ori a1, a2, 0x7961
    sw a1, 0xBBC(sp)
    lui v0, 0x80
    lb a3, -0x61F8(v0)
    dsll32 v0, a3, 24
    dsra32 v0, v0, 24
    addiu v1, zero, 0x2A
    bne v0, v1, L00438398
    nop
    sw zero, 0xBC0(sp)
    b L004383C4
    nop
L00438398:
    addiu a0, sp, 0x260
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    daddu a2, v0, zero
    slt v0, a2, zero
L004383C4:
    lw a1, 0xBC0(sp)
    beqz a1, L004383F0
    nop
    daddu a0, s7, zero
    lw a2, 0xBBC(sp)
    daddu a1, a2, zero
    lw a3, 0xBC0(sp)
    daddu a2, a3, zero
    jal sq_setparamscheck
    nop
    daddu a0, v0, zero
L004383F0:
    daddu a0, s7, zero
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a0, s7, zero
    jal func_00119B70
    nop
    daddu a1, v0, zero
    lui v1, 0x76
    addiu v1, v1, 0x4E00
    addiu a2, sp, 0xA08
    ld v0, 0x0(v1)
    lwc1 $f0, 0x8(v1)
    sd v0, 0x0(a2)
    swc1 $f0, 0x8(a2)
    addiu a0, sp, 0x62C
    addiu a1, sp, 0x838
    lwc1 $f1, 0x0(a0)
    lwc1 $f0, 0x4(a0)
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw a2, 0x620(sp)
    daddu s6, a2, zero
    addiu v0, sp, 0xA08
    addiu v1, sp, 0x828
    ld a0, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a0, 0x0(v1)
    swc1 $f0, 0x8(v1)
    daddu a0, s6, zero
    ld a1, 0x838(sp)
    jal sq_pushobject
    nop
    daddu a1, v0, zero
    daddu a0, s6, zero
    lui a2, 0x80
    addiu a2, a2, -0x60F8
    daddu a1, a2, zero
    addiu v0, zero, -0x1
    daddu a2, v0, zero
    jal sq_pushstring
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x828
    addiu v0, sp, 0x698
    ld a2, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a2, 0x0(v0)
    swc1 $f0, 0x8(v0)
    daddu a0, s6, zero
    addiu a3, zero, 0xC
    daddu a1, a3, zero
    jal func_00116E70
    nop
    sw v0, 0xB44(sp)
    lw v0, 0xB44(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x698
    addiu v0, zero, 0xC
    daddu a2, v0, zero
    jal func_0067EB10
    nop
    daddu a2, v0, zero
    daddu a0, s6, zero
    lui a2, 0x44
    addiu a2, a2, -0x6FD0
    daddu a1, a2, zero
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    jal func_00117E60
    nop
    daddu a2, v0, zero
    addiu a3, sp, 0x220
    sw a3, 0xBB8(sp)
    lui a2, 0xFFFE
    ori v0, a2, 0x7961
    sw v0, 0xBB4(sp)
    lui v0, 0x80
    lb v0, -0x61F8(v0)
    dsll32 a0, v0, 24
    dsra32 a0, a0, 24
    addiu a1, zero, 0x2A
    bne a0, a1, L00438550
    nop
    sw zero, 0xBB8(sp)
    b L00438580
    nop
L00438550:
    addiu a2, sp, 0x220
    daddu a0, a2, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    daddu a2, v0, zero
    slt v0, a2, zero
L00438580:
    lw v1, 0xBB8(sp)
    beqz v1, L004385A8
    nop
    daddu a0, s6, zero
    lw a1, 0xBB4(sp)
    lw v0, 0xBB8(sp)
    daddu a2, v0, zero
    jal sq_setparamscheck
    nop
    daddu a0, v0, zero
L004385A8:
    daddu a0, s6, zero
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    daddu a0, s6, zero
    jal func_00119B70
    nop
    lui a1, 0x76
    addiu a1, a1, 0x4E10
    addiu a2, sp, 0x9F8
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    addiu a0, sp, 0x62C
    addiu a1, sp, 0x820
    lwc1 $f1, 0x0(a0)
    lwc1 $f0, 0x4(a0)
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v0, 0x620(sp)
    daddu s5, v0, zero
    addiu a1, sp, 0x9F8
    addiu v1, sp, 0x810
    ld a2, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a2, 0x0(v1)
    swc1 $f0, 0x8(v1)
    daddu a0, s5, zero
    ld a1, 0x820(sp)
    jal sq_pushobject
    nop
    daddu a0, s5, zero
    lui a1, 0x80
    addiu a1, a1, -0x60E8
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x810
    addiu a2, sp, 0x688
    ld a0, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a0, 0x0(a2)
    swc1 $f0, 0x8(a2)
    daddu a0, s5, zero
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    daddu a2, v0, zero
    sw a2, 0xB40(sp)
    lw v0, 0xB40(sp)
    daddu a0, v0, zero
    addiu a1, sp, 0x688
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    daddu a0, s5, zero
    lui a2, 0x44
    addiu a2, a2, -0x6FD0
    daddu a1, a2, zero
    addiu a3, zero, 0x1
    daddu a2, a3, zero
    jal func_00117E60
    nop
    addiu v0, sp, 0x1E0
    sw v0, 0xBB0(sp)
    lui a2, 0xFFFE
    ori a1, a2, 0x7961
    sw a1, 0xBAC(sp)
    lui v0, 0x80
    lb a3, -0x61F8(v0)
    dsll32 a2, a3, 24
    dsra32 a2, a2, 24
    addiu v0, zero, 0x2A
    bne a2, v0, L004386F0
    nop
    sw zero, 0xBB0(sp)
    b L00438720
    nop
L004386F0:
    addiu a2, sp, 0x1E0
    daddu a0, a2, zero
    addiu a3, zero, 0x40
    daddu a1, a3, zero
    lui v0, 0x80
    addiu v0, v0, -0x5C10
    daddu a2, v0, zero
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt a0, v0, zero
L00438720:
    lw a1, 0xBB0(sp)
    beqz a1, L0043874C
    nop
    daddu a0, s5, zero
    lw a2, 0xBAC(sp)
    daddu a1, a2, zero
    lw v0, 0xBB0(sp)
    daddu a2, v0, zero
    jal sq_setparamscheck
    nop
    daddu a0, v0, zero
L0043874C:
    daddu a0, s5, zero
    addiu a1, zero, -0x3
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a2, v0, zero
    daddu a0, s5, zero
    jal func_00119B70
    nop
    lui v1, 0x76
    addiu v1, v1, 0x4E20
    addiu a0, sp, 0x9E8
    ld v0, 0x0(v1)
    lwc1 $f0, 0x8(v1)
    sd v0, 0x0(a0)
    swc1 $f0, 0x8(a0)
    addiu v1, sp, 0x62C
    addiu a1, sp, 0x808
    lwc1 $f1, 0x0(v1)
    lwc1 $f0, 0x4(v1)
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw a2, 0x620(sp)
    daddu s4, a2, zero
    addiu v0, sp, 0x9E8
    addiu a1, sp, 0x7F8
    ld a2, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a2, 0x0(a1)
    swc1 $f0, 0x8(a1)
    daddu a0, s4, zero
    ld a1, 0x808(sp)
    jal sq_pushobject
    nop
    daddu a3, v0, zero
    daddu a0, s4, zero
    lui v0, 0x80
    addiu v0, v0, -0x60D0
    daddu a1, v0, zero
    addiu v0, zero, -0x1
    daddu a2, v0, zero
    jal sq_pushstring
    nop
    addiu a1, sp, 0x7F8
    addiu v0, sp, 0x678
    ld a2, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a2, 0x0(v0)
    swc1 $f0, 0x8(v0)
    daddu a0, s4, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    daddu a0, v0, zero
    sw a0, 0xB3C(sp)
    lw a1, 0xB3C(sp)
    daddu a0, a1, zero
    addiu a2, sp, 0x678
    daddu a1, a2, zero
    addiu v0, zero, 0xC
    daddu a2, v0, zero
    jal func_0067EB10
    nop
    daddu a0, s4, zero
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    jal func_00117E60
    nop
    daddu a2, v0, zero
    addiu v0, sp, 0x1A0
    sw v0, 0xBA8(sp)
    lui a1, 0xFFFE
    ori a0, a1, 0x7961
    sw a0, 0xBA4(sp)
    lui v0, 0x80
    lb a0, -0x61F8(v0)
    dsll32 a1, a0, 24
    dsra32 a1, a1, 24
    addiu a2, zero, 0x2A
    bne a1, a2, L004388A8
    nop
    sw zero, 0xBA8(sp)
    b L004388D8
    nop
L004388A8:
    addiu a3, sp, 0x1A0
    daddu a0, a3, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    daddu a1, v0, zero
    slt a2, a1, zero
L004388D8:
    lw v0, 0xBA8(sp)
    beqz v0, L00438900
    nop
    daddu a0, s4, zero
    lw v0, 0xBA4(sp)
    daddu a1, v0, zero
    lw a2, 0xBA8(sp)
    jal sq_setparamscheck
    nop
    daddu v1, v0, zero
L00438900:
    daddu a0, s4, zero
    addiu v0, zero, -0x3
    daddu a1, v0, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a1, v0, zero
    daddu a0, s4, zero
    jal func_00119B70
    nop
    daddu a2, v0, zero
    lui a2, 0x76
    addiu a2, a2, 0x4E30
    addiu a3, sp, 0x9D8
    ld v0, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd v0, 0x0(a3)
    swc1 $f0, 0x8(a3)
    addiu a0, sp, 0x62C
    addiu a1, sp, 0x7F0
    lwc1 $f1, 0x0(a0)
    lwc1 $f0, 0x4(a0)
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v0, 0x620(sp)
    daddu s3, v0, zero
    addiu a2, sp, 0x9D8
    addiu a1, sp, 0x7E0
    ld v0, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd v0, 0x0(a1)
    swc1 $f0, 0x8(a1)
    daddu a0, s3, zero
    ld a1, 0x7F0(sp)
    jal sq_pushobject
    nop
    daddu a0, v0, zero
    daddu a0, s3, zero
    lui v0, 0x80
    addiu v0, v0, -0x60B0
    daddu a1, v0, zero
    addiu fp, zero, -0x1
    daddu a2, fp, zero
    jal sq_pushstring
    nop
    daddu a1, v0, zero
    addiu a2, sp, 0x7E0
    addiu a3, sp, 0x668
    ld a1, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd a1, 0x0(a3)
    swc1 $f0, 0x8(a3)
    daddu a0, s3, zero
    addiu a2, zero, 0xC
    daddu a1, a2, zero
    jal func_00116E70
    nop
    sw v0, 0xB38(sp)
    lw a0, 0xB38(sp)
    addiu a1, sp, 0x668
    addiu v0, zero, 0xC
    daddu a2, v0, zero
    jal func_0067EB10
    nop
    daddu a0, v0, zero
    daddu a0, s3, zero
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu a1, sp, 0x160
    sw a1, 0xBA0(sp)
    lui a2, 0xFFFE
    ori a2, a2, 0x7961
    sw a2, 0xB9C(sp)
    lui v0, 0x80
    lb v0, -0x61F8(v0)
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    addiu a0, zero, 0x2A
    bne v1, a0, L00438A58
    nop
    sw zero, 0xBA0(sp)
    b L00438A80
    nop
L00438A58:
    addiu v0, sp, 0x160
    daddu a0, v0, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt a1, v0, zero
L00438A80:
    lw a2, 0xBA0(sp)
    beqz a2, L00438AA8
    nop
    daddu a0, s3, zero
    lw a3, 0xB9C(sp)
    daddu a1, a3, zero
    lw v0, 0xBA0(sp)
    daddu a2, v0, zero
    jal sq_setparamscheck
    nop
L00438AA8:
    daddu a0, s3, zero
    addiu v0, zero, -0x3
    daddu a1, v0, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a1, v0, zero
    daddu a0, s3, zero
    jal func_00119B70
    nop
    daddu a2, v0, zero
    lui a2, 0x76
    addiu a2, a2, 0x4E40
    addiu v0, sp, 0x9C8
    ld a0, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd a0, 0x0(v0)
    swc1 $f0, 0x8(v0)
    addiu a1, sp, 0x62C
    addiu a2, sp, 0x7D8
    lwc1 $f1, 0x0(a1)
    lwc1 $f0, 0x4(a1)
    swc1 $f1, 0x0(a2)
    swc1 $f0, 0x4(a2)
    lw v0, 0x620(sp)
    daddu s2, v0, zero
    addiu v0, sp, 0x9C8
    addiu a0, sp, 0x7C8
    ld a1, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a1, 0x0(a0)
    swc1 $f0, 0x8(a0)
    daddu a0, s2, zero
    ld a1, 0x7D8(sp)
    jal sq_pushobject
    nop
    daddu a2, v0, zero
    daddu a0, s2, zero
    lui v0, 0x80
    addiu v0, v0, -0x60A0
    daddu a1, v0, zero
    addiu s7, zero, -0x1
    daddu a2, s7, zero
    jal sq_pushstring
    nop
    daddu a1, v0, zero
    addiu v0, sp, 0x7C8
    addiu a2, sp, 0x658
    ld a3, 0x0(v0)
    lwc1 $f0, 0x8(v0)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    daddu a0, s2, zero
    addiu v0, zero, 0xC
    daddu a1, v0, zero
    jal func_00116E70
    nop
    sw v0, 0xB34(sp)
    lw a0, 0xB34(sp)
    addiu a1, sp, 0x658
    addiu v0, zero, 0xC
    daddu a2, v0, zero
    jal func_0067EB10
    nop
    daddu a2, v0, zero
    daddu a0, s2, zero
    lui v0, 0x44
    addiu v0, v0, -0x6FD0
    daddu a1, v0, zero
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    daddu a3, v0, zero
    addiu v0, sp, 0x120
    sw v0, 0xB98(sp)
    lui v0, 0xFFFE
    ori a2, v0, 0x7961
    sw a2, 0xB94(sp)
    lui v0, 0x80
    lb a1, -0x61F8(v0)
    dsll32 v0, a1, 24
    dsra32 v0, v0, 24
    addiu a2, zero, 0x2A
    bne v0, a2, L00438C08
    nop
    sw zero, 0xB98(sp)
    b L00438C30
    nop
L00438C08:
    addiu v0, sp, 0x120
    daddu a0, v0, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    slt v1, v0, zero
L00438C30:
    lw a0, 0xB98(sp)
    beqz a0, L00438C58
    nop
    daddu a0, s2, zero
    lw v0, 0xB94(sp)
    daddu a1, v0, zero
    lw a2, 0xB98(sp)
    jal sq_setparamscheck
    nop
    daddu a3, v0, zero
L00438C58:
    daddu a0, s2, zero
    addiu a2, zero, -0x3
    daddu a1, a2, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a0, s2, zero
    jal func_00119B70
    nop
    daddu a1, v0, zero
    lui a2, 0x76
    addiu a2, a2, 0x4E50
    addiu a3, sp, 0x9B8
    ld a0, 0x0(a2)
    lwc1 $f0, 0x8(a2)
    sd a0, 0x0(a3)
    swc1 $f0, 0x8(a3)
    addiu a1, sp, 0x62C
    addiu v0, sp, 0x7C0
    lwc1 $f1, 0x0(a1)
    lwc1 $f0, 0x4(a1)
    swc1 $f1, 0x0(v0)
    swc1 $f0, 0x4(v0)
    lw a1, 0x620(sp)
    daddu s1, a1, zero
    addiu v1, sp, 0x9B8
    addiu a2, sp, 0x7B0
    ld v0, 0x0(v1)
    lwc1 $f0, 0x8(v1)
    sd v0, 0x0(a2)
    swc1 $f0, 0x8(a2)
    daddu a0, s1, zero
    ld a1, 0x7C0(sp)
    jal sq_pushobject
    nop
    daddu a0, v0, zero
    daddu a0, s1, zero
    lui a1, 0x80
    addiu a1, a1, -0x6090
    addiu a2, zero, -0x1
    jal sq_pushstring
    nop
    addiu v1, sp, 0x7B0
    addiu a0, sp, 0x648
    ld a1, 0x0(v1)
    lwc1 $f0, 0x8(v1)
    sd a1, 0x0(a0)
    swc1 $f0, 0x8(a0)
    daddu a0, s1, zero
    addiu a2, zero, 0xC
    daddu a1, a2, zero
    jal func_00116E70
    nop
    sw v0, 0xB30(sp)
    lw a0, 0xB30(sp)
    addiu a1, sp, 0x648
    addiu v0, zero, 0xC
    daddu a2, v0, zero
    jal func_0067EB10
    nop
    daddu a2, v0, zero
    daddu a0, s1, zero
    lui a3, 0x44
    addiu a3, a3, -0x6FD0
    daddu a1, a3, zero
    addiu v0, zero, 0x1
    daddu a2, v0, zero
    jal func_00117E60
    nop
    addiu a1, sp, 0xE0
    sw a1, 0xB90(sp)
    lui a2, 0xFFFE
    ori v0, a2, 0x7961
    sw v0, 0xB8C(sp)
    lui v0, 0x80
    lb a2, -0x61F8(v0)
    dsll32 v0, a2, 24
    dsra32 v0, v0, 24
    addiu a2, zero, 0x2A
    bne v0, a2, L00438DA8
    nop
    sw zero, 0xB90(sp)
    b L00438DDC
    nop
L00438DA8:
    addiu a3, sp, 0xE0
    daddu a0, a3, zero
    addiu v0, zero, 0x40
    daddu a1, v0, zero
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui v0, 0x80
    addiu v0, v0, -0x61F8
    daddu a3, v0, zero
    jal func_00681140
    nop
    daddu a0, v0, zero
    slt a1, a0, zero
L00438DDC:
    lw a2, 0xB90(sp)
    beqz a2, L00438E04
    nop
    daddu a0, s1, zero
    lw v0, 0xB8C(sp)
    daddu a1, v0, zero
    lw a2, 0xB90(sp)
    jal sq_setparamscheck
    nop
    daddu a3, v0, zero
L00438E04:
    daddu a0, s1, zero
    addiu a2, zero, -0x3
    daddu a1, a2, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a0, s1, zero
    jal func_00119B70
    nop
    daddu v1, v0, zero
    lui a1, 0x76
    addiu a1, a1, 0x4E60
    addiu v0, sp, 0x9A8
    ld a0, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a0, 0x0(v0)
    swc1 $f0, 0x8(v0)
    addiu a1, sp, 0x62C
    addiu a2, sp, 0x7A8
    lwc1 $f1, 0x0(a1)
    lwc1 $f0, 0x4(a1)
    swc1 $f1, 0x0(a2)
    swc1 $f0, 0x4(a2)
    lw v0, 0x620(sp)
    daddu s0, v0, zero
    addiu a1, sp, 0x9A8
    addiu a2, sp, 0x798
    ld a3, 0x0(a1)
    lwc1 $f0, 0x8(a1)
    sd a3, 0x0(a2)
    swc1 $f0, 0x8(a2)
    daddu a0, s0, zero
    ld a1, 0x7A8(sp)
    jal sq_pushobject
    nop
    daddu a0, v0, zero
    daddu a0, s0, zero
    lui a1, 0x80
    addiu a1, a1, -0x6080
    addiu v0, zero, -0x1
    daddu a2, v0, zero
    jal sq_pushstring
    nop
    daddu a1, v0, zero
    addiu v1, sp, 0x798
    addiu a2, sp, 0x638
    ld v0, 0x0(v1)
    lwc1 $f0, 0x8(v1)
    sd v0, 0x0(a2)
    swc1 $f0, 0x8(a2)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_00116E70
    nop
    daddu a2, v0, zero
    sw a2, 0xB2C(sp)
    lw a2, 0xB2C(sp)
    daddu a0, a2, zero
    addiu v0, sp, 0x638
    daddu a1, v0, zero
    addiu a2, zero, 0xC
    jal func_0067EB10
    nop
    daddu a0, v0, zero
    daddu a0, s0, zero
    lui a1, 0x44
    addiu a1, a1, -0x6FD0
    addiu a2, zero, 0x1
    jal func_00117E60
    nop
    addiu a1, sp, 0xA0
    sw a1, 0xB88(sp)
    lui v0, 0xFFFE
    ori a2, v0, 0x7961
    sw a2, 0xB84(sp)
    lui v0, 0x80
    lb a2, -0x61F8(v0)
    dsll32 a3, a2, 24
    dsra32 a3, a3, 24
    addiu v0, zero, 0x2A
    bne a3, v0, L00438F58
    nop
    sw zero, 0xB88(sp)
    b L00438F84
    nop
L00438F58:
    addiu v0, sp, 0xA0
    daddu a0, v0, zero
    addiu a1, zero, 0x40
    lui a2, 0x80
    addiu a2, a2, -0x5C10
    lui a3, 0x80
    addiu a3, a3, -0x61F8
    jal func_00681140
    nop
    daddu a2, v0, zero
    slt v0, a2, zero
L00438F84:
    lw a2, 0xB88(sp)
    beqz a2, L00438FB0
    nop
    daddu a0, s0, zero
    lw a3, 0xB84(sp)
    daddu a1, a3, zero
    lw v0, 0xB88(sp)
    daddu a2, v0, zero
    jal sq_setparamscheck
    nop
    daddu a3, v0, zero
L00438FB0:
    daddu a0, s0, zero
    addiu v0, zero, -0x3
    daddu a1, v0, zero
    daddu a2, zero, zero
    jal sq_newslot
    nop
    daddu a0, v0, zero
    daddu a0, s0, zero
    jal func_00119B70
    nop
    daddu a1, v0, zero
    addiu a2, sp, 0x628
    daddu a0, a2, zero
    addiu v0, zero, -0x1
    daddu a1, v0, zero
    jal SquirrelObject_Destruct
    nop
    daddu a0, v0, zero
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0xC70
    jr ra
    nop
}
#pragma schedule on
/* clNPCTalk_SqRegisterClass was func_004369A0 (address 0x004369A0); evidence: analysis/naming/names.csv */
