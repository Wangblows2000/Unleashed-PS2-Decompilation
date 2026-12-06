/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217A50(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00459A80(void);
extern "C" void func_0045AFE0(void);
extern "C" void func_0045BA60(void);
extern "C" void func_0045D7B0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0045D080(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v0, 0x4(a0)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    beqz v0, L0045D0B8
    daddu s1, a0, zero
    jal func_0045BA60
    nop
    b L0045D30C
    nop
L0045D0B8:
    jal func_00459A80
    nop
    jal func_0045AFE0
    daddu a0, s1, zero
    lbu v1, -0x5D0C(gp)
    bnel v1, zero, L0045D1CC
    lbu v1, 0x4(s1)
    lbu a0, 0x4(s1)
    dsll32 v1, a0, 29
    dsrl32 v1, v1, 31
    beqz v1, L0045D1C8
    nop
    andi v1, zero, 0x1
    addiu v0, zero, -0x9
    and v0, a0, v0
    sll v1, v1, 3
    or v0, v0, v1
    lui a1, 0x80
    sb v0, 0x4(s1)
    lui a2, 0x80
    lw v0, 0x108(s1)
    addiu a1, a1, -0x43B0
    lw a0, 0xF0(v0)
    jal func_00217440
    addiu a2, a2, -0x4420
    bnel v0, zero, L0045D164
    lw v0, 0x108(s1)
    lw v0, 0x108(s1)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x48
    addiu a2, a2, -0x43B0
    addiu a3, a3, -0x4420
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    lw v0, 0x108(s1)
L0045D164:
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x43B8
    lw a0, 0xF0(v0)
    jal func_00217440
    addiu a2, a2, -0x4420
    bnel v0, zero, L0045D1C4
    sw zero, 0x44(s1)
    lw v0, 0x108(s1)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x40
    addiu a2, a2, -0x43B8
    addiu a3, a3, -0x4420
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x40(sp)
    sw zero, 0x44(s1)
L0045D1C4:
    sw zero, 0x40(s1)
L0045D1C8:
    lbu v1, 0x4(s1)
L0045D1CC:
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnez v1, L0045D30C
    nop
    lw v0, -0x52B0(gp)
    bnel v0, zero, L0045D234
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0045D224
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
    addiu a2, a2, 0x7CC0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0045D224:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0045D234:
    jal func_000E19A0
    nop
    lw v1, 0x8(v0)
    andi v1, v1, 0x1
    beqz v1, L0045D30C
    nop
    lui v0, 0x3
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    lw s0, 0x6C(s1)
    bltzl s0, L0045D304
    daddu a0, s1, zero
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0045D2C8
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0045D2B8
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
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0045D2B8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0045D2C8:
    beql v1, zero, L0045D2FC
    addiu v0, zero, -0x1
    lbu v0, 0x0(v1)
    beqz v0, L0045D2F8
    nop
    lw a0, 0x4(v1)
    beqz a0, L0045D2F8
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0045D2F8:
    addiu v0, zero, -0x1
L0045D2FC:
    sw v0, 0x6C(s1)
    daddu a0, s1, zero
L0045D304:
    jal func_0045D7B0
    nop
L0045D30C:
    lui v1, 0x76
    lui a0, 0x76
    lwc1 $f2, 0x58F8(v1)
    daddu s0, zero, zero
    lwc1 $f1, 0x58FC(a0)
    lui v1, 0x76
    lwc1 $f0, 0x5900(v1)
    swc1 $f2, 0x50(sp)
    swc1 $f1, 0x54(sp)
    b L0045D370
    swc1 $f0, 0x58(sp)
L0045D338:
    lw a0, 0xF0(v0)
    jal func_00217A50
    daddu a1, s2, zero
    bnel v0, zero, L0045D370
    addiu s0, s0, 0x1
    lw v0, 0x108(s1)
    lui a2, 0x80
    daddu a1, s2, zero
    lw a0, 0xF0(v0)
    jal func_00217440
    addiu a2, a2, -0x4420
    beql v0, zero, L0045D424
    ld ra, 0x30(sp)
    addiu s0, s0, 0x1
L0045D370:
    sll v1, s0, 2
    addu v1, v1, sp
    lw s2, 0x50(v1)
    bnel s2, zero, L0045D338
    lw v0, 0x108(s1)
    lw s0, 0x70(s1)
    bltz s0, L0045D420
    nop
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0045D3E8
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0045D3D8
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
    addiu a2, a2, 0x7CF0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0045D3D8:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0045D3E8:
    beql a0, zero, L0045D41C
    addiu v1, zero, -0x1
    lbu v1, 0x0(a0)
    beqz v1, L0045D418
    nop
    lw a0, 0x4(a0)
    beqz a0, L0045D418
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0045D418:
    addiu v1, zero, -0x1
L0045D41C:
    sw v1, 0x70(s1)
L0045D420:
    ld ra, 0x30(sp)
L0045D424:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

