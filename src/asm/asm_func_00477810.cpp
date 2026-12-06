/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void BasicString_AssignCStr(void);
extern "C" void func_00100740(void);
extern "C" void func_002173B0(void);
extern "C" void func_002178B0(void);
extern "C" void func_00218440(void);
extern "C" void func_00219030(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00436440(void);
extern "C" void func_00436490(void);
#pragma schedule off
extern "C" asm void func_00477810(void) {
    addiu sp, sp, -0x80
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    addiu a0, s2, 0x10
    jal func_00218440
    swc1 $f20, 0x0(sp)
    lui a1, 0x80
    addiu a0, s2, 0x28
    jal func_00100740
    addiu a1, a1, -0x21B0
    beql v0, zero, L00477A60
    daddu s1, zero, zero
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002173B0
    addiu a1, a1, -0x21A8
    beqz v0, L00477A5C
    nop
    lui a1, 0x80
    addiu a0, s2, 0x28
    jal func_00100740
    addiu a1, a1, -0x2198
    bnel v0, zero, L004778D0
    lui a1, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x78
    addiu a1, s2, 0x10
    addiu a2, a2, -0x21A8
    addiu a3, a3, -0x2190
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lui a1, 0x80
    addiu a0, s2, 0x28
    jal BasicString_AssignCStr
    addiu a1, a1, -0x2190
    b L00477A5C
    nop
L004778D0:
    addiu a0, s2, 0x28
    jal func_00100740
    addiu a1, a1, -0x2190
    beqz v0, L00477A5C
    nop
    lui a1, 0x80
    addiu a0, s2, 0x28
    jal func_00100740
    addiu a1, a1, -0x2188
    bnel v0, zero, L00477924
    lui a1, 0x80
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002178B0
    addiu a1, a1, -0x21A8
    lui a1, 0x80
    addiu a0, s2, 0x28
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
    b L00477A5C
    nop
L00477924:
    addiu a0, s2, 0x28
    jal func_00100740
    addiu a1, a1, -0x2180
    bnel v0, zero, L00477A28
    lui a1, 0x80
    lbu v0, 0x90(s2)
    bnez v0, L00477A00
    nop
    lw v0, 0x8C(s2)
    slti at, v0, 0x3
    beqz at, L00477A00
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x70
    addiu a1, s2, 0x10
    addiu a2, a2, -0x21A8
    addiu a3, a3, -0x2190
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    lui a1, 0x80
    addiu a0, s2, 0x28
    jal BasicString_AssignCStr
    addiu a1, a1, -0x2190
    lw v1, 0x8C(s2)
    lui v0, 0x80
    addiu v0, v0, -0x2230
    sll v1, v1, 3
    addu v0, v0, v1
    lwc1 $f12, 0x0(v0)
    jal func_00436440
    addiu a0, zero, 0x2
    lw v1, 0x8C(s2)
    lui v0, 0x80
    addiu v0, v0, -0x222C
    addiu a0, zero, 0x2
    sll v1, v1, 3
    addu v0, v0, v1
    lwc1 $f12, 0x0(v0)
    jal func_00436490
    mov.s $f20, $f0
    lui a1, 0x80
    addiu a0, s2, 0x10
    mov.s $f12, $f20
    addiu a1, a1, -0x21A8
    jal func_00219030
    mov.s $f13, $f0
    b L00477A5C
    nop
L00477A00:
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002178B0
    addiu a1, a1, -0x21A8
    lui a1, 0x80
    addiu a0, s2, 0x28
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
    b L00477A5C
    nop
L00477A28:
    addiu a0, s2, 0x28
    jal func_00100740
    addiu a1, a1, -0x2178
    bnez v0, L00477A5C
    nop
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002178B0
    addiu a1, a1, -0x21A8
    lui a1, 0x80
    addiu a0, s2, 0x28
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
L00477A5C:
    daddu s1, zero, zero
L00477A60:
    sll v0, s1, 1
L00477A64:
    lui a1, 0x80
    addu v0, v0, s1
    addiu a1, a1, -0x21B0
    sll v0, v0, 2
    addu v0, s2, v0
    addiu s0, v0, 0x40
    jal func_00100740
    daddu a0, s0, zero
    beql v0, zero, L00477BF8
    addiu s1, s1, 0x1
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00100740
    addiu a1, a1, -0x2198
    bnel v0, zero, L00477B14
    lui a1, 0x80
    lui v0, 0x76
    sll v1, s1, 2
    addiu v0, v0, 0x6570
    addu s3, v0, v1
    lw a1, 0x0(s3)
    jal func_002173B0
    addiu a0, s2, 0x10
    beqz v0, L00477BF4
    nop
    lw a2, 0x0(s3)
    lui a3, 0x80
    addiu a0, sp, 0x68
    addiu a1, s2, 0x10
    addiu a3, a3, -0x2190
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lui a1, 0x80
    daddu a0, s0, zero
    jal BasicString_AssignCStr
    addiu a1, a1, -0x2190
    b L00477BF4
    nop
L00477B14:
    daddu a0, s0, zero
    jal func_00100740
    addiu a1, a1, -0x2190
    beqz v0, L00477BF4
    nop
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00100740
    addiu a1, a1, -0x2170
    beqz v0, L00477BF4
    nop
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00100740
    addiu a1, a1, -0x2188
    bnel v0, zero, L00477BA0
    lui a1, 0x80
    lui v0, 0x76
    sll v1, s1, 2
    addiu v0, v0, 0x6570
    addu s3, v0, v1
    lw a1, 0x0(s3)
    jal func_002173B0
    addiu a0, s2, 0x10
    beqz v0, L00477BF4
    nop
    lw a1, 0x0(s3)
    jal func_002178B0
    addiu a0, s2, 0x10
    lui a1, 0x80
    daddu a0, s0, zero
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
    b L00477BF4
    nop
L00477BA0:
    daddu a0, s0, zero
    jal func_00100740
    addiu a1, a1, -0x2178
    bnez v0, L00477BF4
    nop
    lui v0, 0x76
    sll v1, s1, 2
    addiu v0, v0, 0x6570
    addu s3, v0, v1
    lw a1, 0x0(s3)
    jal func_002173B0
    addiu a0, s2, 0x10
    beqz v0, L00477BF4
    nop
    lw a1, 0x0(s3)
    jal func_002178B0
    addiu a0, s2, 0x10
    lui a1, 0x80
    daddu a0, s0, zero
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
L00477BF4:
    addiu s1, s1, 0x1
L00477BF8:
    slti v0, s1, 0x3
    bnel v0, zero, L00477A64
    sll v0, s1, 1
    lui a1, 0x80
    addiu a0, s2, 0x64
    jal func_00100740
    addiu a1, a1, -0x21B0
    beqz v0, L00477CA8
    nop
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002173B0
    addiu a1, a1, -0x2168
    beqz v0, L00477CA8
    nop
    lui a1, 0x80
    addiu a0, s2, 0x64
    jal func_00100740
    addiu a1, a1, -0x2170
    bnel v0, zero, L00477C74
    lui a1, 0x80
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002178B0
    addiu a1, a1, -0x2168
    lui a1, 0x80
    addiu a0, s2, 0x64
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
    b L00477CA8
    nop
L00477C74:
    addiu a0, s2, 0x64
    jal func_00100740
    addiu a1, a1, -0x2180
    bnez v0, L00477CA8
    nop
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002178B0
    addiu a1, a1, -0x2168
    lui a1, 0x80
    addiu a0, s2, 0x64
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
L00477CA8:
    lui a1, 0x80
    addiu a0, s2, 0x70
    jal func_00100740
    addiu a1, a1, -0x21B0
    beqz v0, L00477D10
    nop
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002173B0
    addiu a1, a1, -0x2180
    beqz v0, L00477D10
    nop
    lui a1, 0x80
    addiu a0, s2, 0x70
    jal func_00100740
    addiu a1, a1, -0x2198
    bnez v0, L00477D10
    nop
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002178B0
    addiu a1, a1, -0x2180
    lui a1, 0x80
    addiu a0, s2, 0x70
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
L00477D10:
    lui a1, 0x80
    addiu a0, s2, 0x7C
    jal func_00100740
    addiu a1, a1, -0x21B0
    beql v0, zero, L00477D7C
    ld ra, 0x50(sp)
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002173B0
    addiu a1, a1, -0x2160
    beqz v0, L00477D78
    nop
    lui a1, 0x80
    addiu a0, s2, 0x7C
    jal func_00100740
    addiu a1, a1, -0x2198
    bnez v0, L00477D78
    nop
    lui a1, 0x80
    addiu a0, s2, 0x10
    jal func_002178B0
    addiu a1, a1, -0x2160
    lui a1, 0x80
    addiu a0, s2, 0x7C
    jal BasicString_AssignCStr
    addiu a1, a1, -0x21B0
L00477D78:
    ld ra, 0x50(sp)
L00477D7C:
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

