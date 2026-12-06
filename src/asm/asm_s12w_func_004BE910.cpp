/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A10(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_00344200(void);
extern "C" void func_003444B0(void);
extern "C" void func_00346C30(void);
extern "C" void func_003E85F0(void);
extern "C" void func_00446050(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_0047DB70(void);
extern "C" void func_005145D0(void);
extern "C" void func_00514790(void);
#pragma schedule off
extern "C" asm void func_004BE910(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw v1, 0x50(a0)
    beqz v1, L004BEE20
    daddu s0, a2, zero
    sw s0, 0x168(v1)
    addiu a0, zero, -0x1
    lw v0, 0x50(s2)
    sltu v1, zero, a3
    sw a0, 0x170(v0)
    lw v0, 0x50(s2)
    sb v1, 0x182(v0)
    lw v1, 0x50(s2)
    lbu v0, 0x180(v1)
    bnel v0, zero, L004BEA0C
    lw a0, 0x50(s2)
    lui v0, 0x80
    addiu a0, v1, 0x724
    lw s3, 0x3288(v0)
    jal func_00217920
    daddu a1, s3, zero
    lui v0, 0x80
    lw v1, 0x50(s2)
    lw s4, 0x32A0(v0)
    addiu a0, v1, 0x724
    jal func_00217920
    daddu a1, s4, zero
    lw v0, 0x50(s2)
    lui a3, 0x80
    daddu a2, s3, zero
    addiu a0, sp, 0x90
    addiu a3, a3, 0x3340
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x724
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    lw v0, 0x50(s2)
    lui a3, 0x80
    daddu a2, s4, zero
    addiu a0, sp, 0x88
    addiu a3, a3, 0x3340
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x724
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lw a0, 0x50(s2)
L004BEA0C:
    addiu v0, zero, 0x1
    lbu v1, 0x182(a0)
    bnel v1, v0, L004BEB8C
    lui v0, 0x80
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    addiu a3, zero, 0x2
    dsra32 v0, v0, 24
    beql v0, a3, L004BEAE0
    lui v0, 0x80
    addiu a3, zero, 0x1
    beql v0, a3, L004BEAA0
    lui v0, 0x80
    beql v0, zero, L004BEA5C
    lui v0, 0x80
    b L004BEB18
    nop
L004BEA5C:
    lw v1, 0x50(s2)
    lw s3, 0x32D0(v0)
    lui a2, 0x80
    addiu a2, a2, 0x3350
    daddu a3, zero, zero
    addiu a0, v1, 0x724
    jal func_00218A70
    daddu a1, s3, zero
    lw v0, 0x50(s2)
    lui a2, 0x80
    daddu a1, s3, zero
    addiu a2, a2, 0x3358
    daddu a3, zero, zero
    jal func_00218A70
    addiu a0, v0, 0x724
    b L004BEB18
    nop
L004BEAA0:
    lw v1, 0x50(s2)
    lw s3, 0x32D0(v0)
    lui a2, 0x80
    addiu a2, a2, 0x3350
    addiu a0, v1, 0x724
    jal func_00218A70
    daddu a1, s3, zero
    lw v0, 0x50(s2)
    lui a2, 0x80
    daddu a1, s3, zero
    addiu a2, a2, 0x3358
    addiu a3, zero, 0x1
    jal func_00218A70
    addiu a0, v0, 0x724
    b L004BEB18
    nop
L004BEAE0:
    lw v1, 0x50(s2)
    lw s3, 0x32D0(v0)
    lui a2, 0x80
    addiu a2, a2, 0x3350
    addiu a0, v1, 0x724
    jal func_00218A70
    daddu a1, s3, zero
    lw v0, 0x50(s2)
    lui a2, 0x80
    daddu a1, s3, zero
    addiu a2, a2, 0x3358
    addiu a3, zero, 0x2
    jal func_00218A70
    addiu a0, v0, 0x724
L004BEB18:
    lui v0, 0x80
    lw v1, 0x50(s2)
    lw s3, 0x32D0(v0)
    addiu a0, v1, 0x724
    jal func_00217920
    daddu a1, s3, zero
    lw v0, 0x50(s2)
    lui a3, 0x80
    daddu a2, s3, zero
    addiu a0, sp, 0x80
    addiu a3, a3, 0x3340
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x724
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lw v1, 0x50(s2)
    lui v0, 0x80
    lw a1, 0x32B8(v0)
    jal func_002178B0
    addiu a0, v1, 0x724
    jal func_003E85F0
    lw a0, 0x50(s2)
    b L004BEBB0
    daddu s3, zero, zero
L004BEB8C:
    lw a1, 0x32B8(v0)
    jal func_002178B0
    addiu a0, a0, 0x724
    lw v1, 0x50(s2)
    lui v0, 0x80
    lw a1, 0x32D0(v0)
    jal func_002178B0
    addiu a0, v1, 0x724
    daddu s3, zero, zero
L004BEBB0:
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    sltiu at, v0, 0x7
    beql at, zero, L004BEC28
    andi a3, s3, 0xFF
    lui v1, 0x80
    sll v0, v0, 2
    addiu v1, v1, 0x3390
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    b L004BEC24
    nop
    b L004BEC24
    daddiu s3, zero, 0x1
    b L004BEC24
    daddiu s3, zero, 0x1
    b L004BEC24
    daddiu s3, zero, 0x2
    b L004BEC24
    daddiu s3, zero, 0x3
    b L004BEC24
    daddiu s3, zero, 0x5
    daddiu s3, zero, 0x4
L004BEC24:
    andi a3, s3, 0xFF
L004BEC28:
    lui v0, 0x80
    lw s3, 0x32A0(v0)
    lui a2, 0x80
    addiu a2, a2, 0x3368
    lw v0, 0x50(s2)
    daddu a1, s3, zero
    jal func_00218A70
    addiu a0, v0, 0x724
    lw v0, 0x50(s2)
    sw s1, 0x17C(v0)
    lw v0, 0x50(s2)
    lw a0, 0x73C(v0)
    jal func_00346C30
    lw a1, 0x17C(v0)
    lw v0, 0x50(s2)
    addiu a0, sp, 0xA8
    daddu a2, s3, zero
    jal func_00218A10
    addiu a1, v0, 0x724
    jal func_002864C0
    addiu a0, sp, 0xA8
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0x70
    jal func_00287870
    addiu a2, a2, 0x3378
    jal func_002864C0
    addiu a0, sp, 0x70
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x78
    lwc1 $f1, 0x78(sp)
    lui v0, 0x85
    lwc1 $f0, 0x7C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x70(sp)
    addiu a0, sp, 0x70
    swc1 $f1, 0xA0(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xA4(sp)
    jal func_002864C0
    addiu a0, sp, 0xA8
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0x60
    jal func_00287870
    addiu a2, a2, 0x3380
    jal func_002864C0
    addiu a0, sp, 0x60
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x68
    lwc1 $f1, 0x68(sp)
    lui v0, 0x85
    lwc1 $f0, 0x6C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x60(sp)
    addiu a0, sp, 0x60
    swc1 $f1, 0x98(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x9C(sp)
    lw v0, 0x50(s2)
    daddu a2, s0, zero
    addiu a3, sp, 0xA0
    lw a1, 0x17C(v0)
    lw a0, 0x73C(v0)
    jal func_00514790
    addiu t0, sp, 0x98
    lw v1, 0x50(s2)
    jal func_0047D8A0
    sw v0, 0x174(v1)
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L004BED9C
    lw v1, 0x50(s2)
    lw v1, 0x50(s2)
    lui v0, 0x4204
    mtc1 v0, $f12
    lw a0, 0x73C(v1)
    jal func_003444B0
    lw a1, 0x174(v1)
    lw v1, 0x50(s2)
    lui v0, 0xC0C0
    mtc1 v0, $f12
    lw a0, 0x73C(v1)
    jal func_00344200
    lw a1, 0x174(v1)
    b L004BEDCC
    lw v1, 0x50(s2)
L004BED9C:
    lui v0, 0x41B0
    mtc1 v0, $f12
    lw a0, 0x73C(v1)
    jal func_003444B0
    lw a1, 0x174(v1)
    lw v1, 0x50(s2)
    lui v0, 0xC0B0
    mtc1 v0, $f12
    lw a0, 0x73C(v1)
    jal func_00344200
    lw a1, 0x174(v1)
    lw v1, 0x50(s2)
L004BEDCC:
    lbu v0, 0x180(v1)
    bnel v0, zero, L004BEDF4
    lw a0, 0x50(s2)
    lw a1, 0x73C(v1)
    lwc1 $f12, -0x7EE0(gp)
    lw a2, 0x174(v1)
    daddu a3, s3, zero
    jal func_005145D0
    addiu a0, v1, 0x724
    lw a0, 0x50(s2)
L004BEDF4:
    jal func_00446050
    nop
    lw v1, 0x50(s2)
    addiu a2, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    sb a2, 0x180(v1)
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
L004BEE20:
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

