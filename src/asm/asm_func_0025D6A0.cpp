/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_000FD260(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FDA60(void);
extern "C" void Vector_Insert(void);
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_getstring_Wrapper(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void StdVectorString_Reserve(void);
extern "C" void MovieManager_Construct(void);
extern "C" void func_0023BD30(void);
extern "C" void func_0023BDB0(void);
extern "C" void func_0023BE20(void);
extern "C" void func_00307EC0(void);
extern "C" void func_00307F60(void);
extern "C" void func_00307FF0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0025D6A0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L0025D710
    daddu s3, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L0025D704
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
    addiu a2, a2, 0x1000
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0025D704:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0025D710:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lhu v1, 0x54(s3)
    daddu s0, v0, zero
    addiu v0, zero, 0x1A3
    beq v1, v0, L0025DBC8
    addiu a0, zero, 0x1
    addiu v0, zero, 0x199
    beql v1, v0, L0025DB00
    dsll32 v0, a0, 24
    addiu v0, zero, 0x193
    beql v1, v0, L0025DA6C
    dsll32 v0, a0, 24
    addiu v0, zero, 0x18A
    beql v1, v0, L0025D930
    dsll32 v0, a0, 24
    addiu v0, zero, 0x17E
    beql v1, v0, L0025D798
    dsll32 v0, a0, 24
    beql v1, zero, L0025D76C
    lui a1, 0x7D
    b L0025DBE4
    sh zero, 0x54(s3)
L0025D76C:
    addiu a0, s3, 0x4
    addiu a1, a1, -0x5E00
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD260
    daddu t0, zero, zero
    b L0025D7B0
    addiu a0, s3, 0x4
L0025D78C:
    daddu a0, zero, zero
    sh v0, 0x54(s3)
    dsll32 v0, a0, 24
L0025D798:
    dsra32 v0, v0, 24
    bnez v0, L0025D7AC
    nop
    b L0025DBE8
    addiu v0, zero, 0x1
L0025D7AC:
    addiu a0, s3, 0x4
L0025D7B0:
    jal func_000FD610
    nop
    beql v0, zero, L0025D78C
    addiu v0, zero, 0x17E
    lw v0, -0x4C5C(gp)
    bnez v0, L0025D808
    nop
    lb v0, -0x5200(gp)
    bnel v0, zero, L0025D804
    addiu v0, gp, -0x51FC
    jal func_00307EC0
    addiu a0, gp, -0x51FC
    lui a1, 0x30
    lui a2, 0x88
    addiu a0, gp, -0x51FC
    addiu a1, a1, 0x7F00
    jal func_00539F80
    addiu a2, a2, 0x1040
    addiu v0, zero, 0x1
    sb v0, -0x5200(gp)
    addiu v0, gp, -0x51FC
L0025D804:
    sw v0, -0x4C5C(gp)
L0025D808:
    lui a1, 0x7D
    lw s1, -0x4C5C(gp)
    addiu a0, s3, 0x4
    jal func_000FDA60
    addiu a1, a1, -0x5DE0
    lw a2, 0x14(v0)
    addiu a0, sp, 0x90
    jal func_00307F60
    daddu a1, s1, zero
    lui a2, 0x7D
    addiu a0, sp, 0x80
    addiu a1, sp, 0x90
    jal func_001F5340
    addiu a2, a2, -0x5DD0
    jal SqObject_GetSize
    addiu a0, sp, 0x80
    daddu a1, v0, zero
    jal StdVectorString_Reserve
    addiu a0, s3, 0x68
    b L0025D8EC
    daddu s2, zero, zero
L0025D85C:
    addiu a1, sp, 0x80
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    ldr a1, 0x74(sp)
    ldl a1, 0x7B(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getstring_Wrapper
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s4, v0, zero
    daddu a1, s4, zero
    jal func_000DCC90
    addiu a0, sp, 0x60
    lw a1, 0x6C(s3)
    addiu a0, s3, 0x68
    lw v0, 0x70(s3)
    addiu a2, zero, 0x1
    addiu a3, sp, 0x60
    sll v1, a1, 1
    addu v1, v1, a1
    sll v1, v1, 2
    jal Vector_Insert
    addu a1, v0, v1
    addiu a0, sp, 0x60
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L0025D8EC:
    jal SqObject_GetSize
    addiu a0, sp, 0x80
    slt v0, s2, v0
    bnel v0, zero, L0025D85C
    addiu a0, sp, 0x70
    jal func_00307FF0
    daddu a0, s1, zero
    addiu a0, sp, 0x80
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu v0, zero, 0x18A
    daddu a0, zero, zero
    sh v0, 0x54(s3)
    dsll32 v0, a0, 24
L0025D930:
    dsra32 v0, v0, 24
    bnel v0, zero, L0025D948
    lw v1, 0x10(s0)
    b L0025DBE8
    addiu v0, zero, 0x1
L0025D944:
    lw v1, 0x10(s0)
L0025D948:
    andi v0, v1, 0x20
    beql v0, zero, L0025D98C
    andi v0, v1, 0x10
    lw v0, 0x6C(s3)
    addiu v1, v0, -0x1
    sw v1, 0xA8(sp)
    lw v0, 0x74(s3)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beqz at, L0025D97C
    sw v0, 0xAC(sp)
    b L0025D980
    addiu v0, sp, 0xA8
L0025D97C:
    addiu v0, sp, 0xAC
L0025D980:
    lw v0, 0x0(v0)
    b L0025DB8C
    sw v0, 0x74(s3)
L0025D98C:
    beql v0, zero, L0025D9C4
    lw v1, 0x8(s0)
    lw v1, 0x74(s3)
    lw v0, -0x6C08(gp)
    addiu v1, v1, -0x1
    slt at, v1, v0
    beqz at, L0025D9B4
    sw v1, 0xA4(sp)
    b L0025D9B8
    addiu v0, gp, -0x6C08
L0025D9B4:
    addiu v0, sp, 0xA4
L0025D9B8:
    lw v0, 0x0(v0)
    b L0025DB8C
    sw v0, 0x74(s3)
L0025D9C4:
    andi v0, v1, 0x1
    beql v0, zero, L0025DB84
    andi v0, v1, 0x2
    lw a0, 0x74(s3)
    lw v0, 0x70(s3)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x1
    beql v0, zero, L0025D9FC
    addiu s1, v1, 0x1
    lw s1, 0x8(v1)
L0025D9FC:
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L0025DA54
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0025DA44
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x88
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, 0x1030
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0025DA44:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L0025DA54:
    jal func_0023BD30
    daddu a1, s1, zero
    addiu v0, zero, 0x193
    daddu a0, zero, zero
    sh v0, 0x54(s3)
    dsll32 v0, a0, 24
L0025DA6C:
    dsra32 v0, v0, 24
    bnel v0, zero, L0025DB18
    lw v0, -0x4EC0(gp)
    b L0025DBE8
    addiu v0, zero, 0x1
L0025DA80:
    andi v0, v0, 0x2
    beql v0, zero, L0025DAF4
    addiu v0, zero, 0x199
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L0025DAE4
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0025DAD4
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x88
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, 0x1030
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0025DAD4:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L0025DAE4:
    jal func_0023BDB0
    daddu a1, zero, zero
    b L0025DB90
    lw v0, 0x74(s3)
L0025DAF4:
    daddu a0, zero, zero
    sh v0, 0x54(s3)
    dsll32 v0, a0, 24
L0025DB00:
    dsra32 v0, v0, 24
    bnez v0, L0025DB14
    nop
    b L0025DBE8
    addiu v0, zero, 0x1
L0025DB14:
    lw v0, -0x4EC0(gp)
L0025DB18:
    bnel v0, zero, L0025DB6C
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0025DB5C
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x88
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, 0x1030
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0025DB5C:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L0025DB6C:
    jal func_0023BE20
    daddu a1, zero, zero
    bnel v0, zero, L0025DA80
    lw v0, 0x8(s0)
    b L0025DB8C
    nop
L0025DB84:
    bnez v0, L0025DBE0
    nop
L0025DB8C:
    lw v0, 0x74(s3)
L0025DB90:
    lw v1, 0x78(s3)
    subu v0, v0, v1
    bgezl v0, L0025DBAC
    slti v0, v0, 0xA
    addiu v0, v1, -0x1
    b L0025DBBC
    sw v0, 0x78(s3)
L0025DBAC:
    bnel v0, zero, L0025DBC0
    addiu v0, zero, 0x1A3
    addiu v0, v1, 0x1
    sw v0, 0x78(s3)
L0025DBBC:
    addiu v0, zero, 0x1A3
L0025DBC0:
    daddu a0, zero, zero
    sh v0, 0x54(s3)
L0025DBC8:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnez v0, L0025D944
    nop
    b L0025DBE8
    addiu v0, zero, 0x1
L0025DBE0:
    sh zero, 0x54(s3)
L0025DBE4:
    addiu v0, zero, 0x3
L0025DBE8:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

