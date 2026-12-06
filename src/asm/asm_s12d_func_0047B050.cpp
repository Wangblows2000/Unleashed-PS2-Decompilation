/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void BasicString_AssignCStr(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E18A0(void);
extern "C" void func_00100740(void);
extern "C" void func_002173B0(void);
extern "C" void func_002178B0(void);
extern "C" void func_00218440(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00477810(void);
extern "C" void func_004780B0(void);
extern "C" void func_004782B0(void);
extern "C" void func_00478420(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0047B050(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lwc1 $f12, 0x190(s2)
    jal func_00477810
    addiu a0, s2, 0x514
    lbu v0, 0x5A8(s2)
    beql v0, zero, L0047B338
    lwc1 $f12, 0x190(s2)
    lw v0, 0x5C4(s2)
    bnel v0, zero, L0047B2E0
    addiu v1, zero, 0x1
    lwc1 $f1, 0x190(s2)
    lwc1 $f0, 0x5C0(s2)
    add.s $f1, $f0, $f1
    swc1 $f1, 0x5C0(s2)
    lwc1 $f0, -0x5BA8(gp)
    c.lt.s $f0, $f1
    bc1fl L0047B0E0
    lui v1, 0x76
    jal func_00478420
    addiu a0, s2, 0x514
    lui v0, 0x1D
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    sb zero, 0x5BC(s2)
    addiu v0, zero, 0x1
    sw zero, 0x5C0(s2)
    b L0047B334
    sw v0, 0x5C4(s2)
L0047B0E0:
    lui v0, 0x76
    lw a2, 0x6550(v1)
    lw a1, 0x6554(v0)
    lui v1, 0x76
    lw a0, 0x6558(v1)
    lui v0, 0x76
    or a1, a2, a1
    lw v1, 0x655C(v0)
    or a0, a0, a1
    lw v0, -0x52B0(gp)
    bnez v0, L0047B158
    or s0, v1, a0
    lb v0, -0x533C(gp)
    bnez v0, L0047B14C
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
    addiu a2, a2, 0x7F80
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0047B14C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0047B158:
    lw a0, -0x52B0(gp)
    daddu a1, zero, zero
    jal func_000E18A0
    daddu a2, zero, zero
    bgezl s0, L0047B178
    lw v0, 0x8(v0)
    b L0047B17C
    lw v0, 0x8(v0)
L0047B178:
    and v0, v0, s0
L0047B17C:
    beqz v0, L0047B334
    nop
    lui v0, 0x76
    lui v1, 0x76
    lw a0, 0x6554(v0)
    lw a3, 0x6550(v1)
    lui v0, 0x76
    lw a1, 0x655C(v0)
    lui v1, 0x76
    lw a2, 0x6558(v1)
    or v0, a3, a0
    lw a0, 0x5B8(s2)
    or a2, a2, v0
    lui v1, 0x76
    lw v0, -0x52B0(gp)
    addiu v1, v1, 0x6550
    sll a0, a0, 2
    addu a0, a0, s2
    lw a0, 0x5AC(a0)
    sll a0, a0, 2
    addu v1, v1, a0
    lw s0, 0x0(v1)
    bnez v0, L0047B224
    or s1, a1, a2
    lb v0, -0x533C(gp)
    bnez v0, L0047B218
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
    addiu a2, a2, 0x7F80
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0047B218:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0047B224:
    lw a0, -0x52B0(gp)
    daddu a1, zero, zero
    jal func_000E18A0
    daddu a2, zero, zero
    bgezl s1, L0047B244
    lw v0, 0x8(v0)
    b L0047B248
    lw v0, 0x8(v0)
L0047B244:
    and v0, v0, s1
L0047B248:
    and v0, v0, s1
    and v0, s0, v0
    bnel s0, v0, L0047B2AC
    addiu a0, s2, 0x514
    lui v0, 0x1C
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    jal func_004780B0
    addiu a0, s2, 0x514
    lw v0, 0x5B8(s2)
    addiu v0, v0, 0x1
    sw v0, 0x5B8(s2)
    slti v0, v0, 0x3
    bnez v0, L0047B334
    nop
    jal func_004782B0
    addiu a0, s2, 0x514
    addiu v0, zero, 0x1
    sb v0, 0x5BC(s2)
    sw zero, 0x5C0(s2)
    b L0047B334
    sw v0, 0x5C4(s2)
L0047B2AC:
    jal func_00478420
    nop
    lui v0, 0x1D
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    sb zero, 0x5BC(s2)
    addiu v0, zero, 0x1
    sw zero, 0x5C0(s2)
    b L0047B334
    sw v0, 0x5C4(s2)
L0047B2E0:
    bne v0, v1, L0047B334
    nop
    lwc1 $f1, 0x190(s2)
    lwc1 $f0, 0x5C0(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x5C0(s2)
    lbu v0, 0x5BC(s2)
    bnel v0, v1, L0047B320
    lwc1 $f1, 0x5C0(s2)
    lwc1 $f1, 0x5C0(s2)
    lwc1 $f0, -0x5BA4(gp)
    c.lt.s $f0, $f1
    bc1f L0047B334
    nop
    b L0047B334
    sb zero, 0x5A8(s2)
L0047B320:
    lwc1 $f0, -0x5BA0(gp)
    c.lt.s $f0, $f1
    bc1f L0047B334
    nop
    sb zero, 0x5A8(s2)
L0047B334:
    lwc1 $f12, 0x190(s2)
L0047B338:
    jal func_00218440
    addiu a0, s2, 0x5C8
    lui a1, 0x80
    addiu a0, s2, 0x5E0
    jal func_00100740
    addiu a1, a1, -0x21B0
    beql v0, zero, L0047B428
    ld ra, 0x30(sp)
    lui a1, 0x80
    addiu a0, s2, 0x5C8
    jal func_002173B0
    addiu a1, a1, -0x1FA0
    beqz v0, L0047B424
    nop
    lui a1, 0x80
    addiu a0, s2, 0x5E0
    jal func_00100740
    addiu a1, a1, -0x2190
    beqz v0, L0047B424
    nop
    lui a1, 0x80
    addiu a0, s2, 0x5E0
    jal func_00100740
    addiu a1, a1, -0x2198
    bnel v0, zero, L0047B3F0
    lui a1, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x48
    addiu a1, s2, 0x5C8
    addiu a2, a2, -0x1FA0
    addiu a3, a3, -0x2190
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    lui a1, 0x80
    addiu a0, s2, 0x5E0
    jal BasicString_AssignCStr
    addiu a1, a1, -0x2190
    b L0047B424
    nop
L0047B3F0:
    addiu a0, s2, 0x5E0
    jal func_00100740
    addiu a1, a1, -0x2188
    bnez v0, L0047B424
    nop
    lui a1, 0x80
    addiu a0, s2, 0x5C8
    jal func_002178B0
    addiu a1, a1, -0x1FA0
    lui a1, 0x80
    addiu a0, s2, 0x5E0
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
L0047B424:
    ld ra, 0x30(sp)
L0047B428:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

