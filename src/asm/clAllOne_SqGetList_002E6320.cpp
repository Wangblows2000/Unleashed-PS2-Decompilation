/* ASM FALLBACK: ldl/ldr unaligned by-value struct loads not reproducible in C */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000F98C0(void);
extern "C" void func_000FEA60(void);
extern "C" void sq_pushstring(void);
extern "C" void func_001174D0(void);
extern "C" void func_00119AD0(void);
extern "C" void func_00119B60(void);
extern "C" void func_00119B70(void);
extern "C" void func_0011A930(void);
extern "C" void sq_pushobject(void);
extern "C" void func_0011AB60(void);
extern "C" void sq_throwerror(void);
extern "C" void func_0015BE80(void);
extern "C" void func_0015C020(void);
extern "C" void func_0015C0A0(void);
extern "C" void func_001F42A0(void);
extern "C" void func_001F4670(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_CopyConstruct(void);
extern "C" void SquirrelObject_ConstructFromHandle(void);
extern "C" void func_001F48E0(void);
extern "C" void func_001F5B80(void);
extern "C" void func_002E6640(void);
#pragma schedule off
extern "C" asm void clAllOne_SqGetList(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    daddu s0, a2, zero
    jal func_00119AD0
    daddu a0, s0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L002E6400
    addiu v1, zero, 0x2
    addiu a0, sp, 0xA0
    jal func_001F5B80
    daddu a1, zero, zero
    lw v0, 0x0(s1)
    lw v0, 0x10(v0)
    b L002E63CC
    sw v0, 0xBC(sp)
L002E6374:
    andi v0, v0, 0x1
    beqz v0, L002E6388
    addiu a0, v1, 0xC
    b L002E638C
    lw s0, 0x8(a0)
L002E6388:
    addiu s0, a0, 0x1
L002E638C:
    ldr a1, 0xA4(sp)
    ldl a1, 0xAB(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lw a0, -0x5000(gp)
    daddu a1, s0, zero
    jal sq_pushstring
    addiu a2, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_001174D0
    addiu a1, zero, -0x2
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    jal func_000FEA60
    addiu a0, sp, 0xBC
L002E63CC:
    lw v0, 0x0(s1)
    lw v1, 0xBC(sp)
    addiu v0, v0, 0x8
    bnel v1, v0, L002E6374
    lw v0, 0xC(v1)
    daddu a0, s2, zero
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xA0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002E65FC
    daddu v0, zero, zero
L002E6400:
    bnel v0, v1, L002E65B4
    lui a1, 0x7D
    slti v0, v0, 0x2
    bnel v0, zero, L002E6430
    lw v1, 0x64(sp)
    jal func_0011AB60
    addiu a0, sp, 0x60
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0011A930
    addiu a2, sp, 0x60
    lw v1, 0x64(sp)
L002E6430:
    lw v0, 0x60(sp)
    sw v1, 0x6C(sp)
    sw v0, 0x68(sp)
    ld a1, 0x68(sp)
    jal SquirrelObject_ConstructFromHandle
    addiu a0, sp, 0x90
    ldr a1, 0x94(sp)
    ldl a1, 0x9B(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a2, -0x5000(gp)
    dsll32 a1, v0, 24
    addiu a0, sp, 0x50
    dsra32 a1, a1, 24
    jal func_001F4670
    addiu a3, zero, -0x1
    jal func_00119B70
    lw a0, -0x5000(gp)
    addiu a0, sp, 0x50
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x80
    jal func_000F98C0
    addiu a1, sp, 0x50
    jal func_002E6640
    addiu a0, sp, 0x80
    lw v0, 0x80(sp)
    andi v0, v0, 0x1
    beql v0, zero, L002E64B0
    addiu a0, sp, 0x81
    lw a0, 0x88(sp)
L002E64B0:
    jal func_0015BE80
    addiu a1, sp, 0xB8
    daddu s0, v0, zero
    addiu a0, sp, 0x70
    jal func_001F5B80
    daddu a1, zero, zero
    lw v0, 0x0(s1)
    lw v0, 0x10(v0)
    b L002E6560
    sw v0, 0xB4(sp)
L002E64D8:
    andi v0, v0, 0x1
    beqz v0, L002E64EC
    addiu a0, v1, 0xC
    b L002E64F0
    lw a1, 0x8(a0)
L002E64EC:
    addiu a1, a0, 0x1
L002E64F0:
    jal func_0015C0A0
    daddu a0, s0, zero
    beql v0, zero, L002E6558
    addiu a0, sp, 0xB4
    lw v0, 0xB4(sp)
    addiu v1, v0, 0xC
    lw v0, 0xC(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002E651C
    addiu s3, v1, 0x1
    lw s3, 0x8(v1)
L002E651C:
    ldr a1, 0x74(sp)
    ldl a1, 0x7B(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    lw a0, -0x5000(gp)
    daddu a1, s3, zero
    jal sq_pushstring
    addiu a2, zero, -0x1
    lw a0, -0x5000(gp)
    jal func_001174D0
    addiu a1, zero, -0x2
    lw a0, -0x5000(gp)
    jal func_00119B60
    addiu a1, zero, 0x1
    addiu a0, sp, 0xB4
L002E6558:
    jal func_000FEA60
    nop
L002E6560:
    lw v0, 0x0(s1)
    lw v1, 0xB4(sp)
    addiu v0, v0, 0x8
    bnel v1, v0, L002E64D8
    lw v0, 0xC(v1)
    jal func_0015C020
    daddu a0, s0, zero
    daddu a0, s2, zero
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x70
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002E65FC
    daddu v0, zero, zero
L002E65B4:
    daddu a0, s0, zero
    jal sq_throwerror
    addiu a1, a1, 0x1B0
    daddu s0, v0, zero
    addiu a0, s2, 0x4
    lui v0, 0x85
    addiu v0, v0, -0xBF0
    jal func_0011AB60
    sw v0, 0x0(s2)
    lw a0, -0x5000(gp)
    dsll32 a1, s0, 0
    jal func_001F42A0
    dsra32 a1, a1, 0
    daddu a0, s2, zero
    jal func_001F48E0
    addiu a1, zero, -0x1
    jal func_00119B70
    lw a0, -0x5000(gp)
L002E65FC:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on
/* clAllOne_SqGetList was func_002E6320 (address 0x002E6320); evidence: analysis/naming/names.csv */
