/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_001ED970(void);
extern "C" void func_00217440(void);
extern "C" void func_00217600(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A10(void);
extern "C" void func_002194A0(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_003448A0(void);
extern "C" void func_00346C30(void);
extern "C" void func_0034E140(void);
extern "C" void Mainframe_PlayAnimation(void);
extern "C" void KeyNavi_PlayClose(void);
extern "C" void func_003E83D0(void);
extern "C" void func_00445C80(void);
extern "C" void func_00445DB0(void);
extern "C" void func_00445F00(void);
extern "C" void CMemoryCard_Construct(void);
extern "C" void func_004F9350(void);
extern "C" void func_004F9430(void);
extern "C" void func_004FA230(void);
extern "C" void func_004FA7A0(void);
extern "C" void func_004FD360(void);
extern "C" void func_0050E840(void);
extern "C" void func_0050EB40(void);
extern "C" void func_0050EF10(void);
extern "C" void func_0050F2C0(void);
extern "C" void func_0050F4A0(void);
extern "C" void func_0050F980(void);
extern "C" void func_0050FCC0(void);
extern "C" void func_005104D0(void);
extern "C" void func_00511250(void);
extern "C" void func_00511F80(void);
extern "C" void func_00512310(void);
extern "C" void func_005126A0(void);
extern "C" void func_00513750(void);
extern "C" void func_00513780(void);
extern "C" void func_00513A00(void);
extern "C" void func_00513B40(void);
extern "C" void func_00513FD0(void);
extern "C" void func_005142D0(void);
extern "C" void func_00514570(void);
extern "C" void func_00514790(void);
extern "C" void func_005150F0(void);
extern "C" void func_00515100(void);
extern "C" void func_00539F80(void);
extern "C" void func_006FF040(void);
extern "C" void func_006FF150(void);
extern "C" void func_006FF170(void);
#pragma schedule off
extern "C" asm void func_0050CB80(void) {
    addiu sp, sp, -0x100
    addiu v0, zero, 0xC
    sd ra, 0x50(sp)
    addiu v1, sp, 0xF0
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    beqz v1, L0050CBC8
    sq s0, 0x0(sp)
L0050CBAC:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0050CBAC
    nop
L0050CBC8:
    lui v0, 0x81
    lui v1, 0x81
    lw a2, 0x5D98(v0)
    lw a1, 0x5DB0(v1)
    lui v0, 0x81
    sw a2, 0xF0(sp)
    lw a0, 0x5DC8(v0)
    addiu v1, sp, 0xE0
    sw a1, 0xF4(sp)
    addiu v0, zero, 0xC
    beqz v1, L0050CC14
    sw a0, 0xF8(sp)
L0050CBF8:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0050CBF8
    nop
L0050CC14:
    lui v0, 0x81
    lui v1, 0x81
    lw a0, 0x5E58(v0)
    lw v1, 0x5E70(v1)
    lui v0, 0x81
    sw a0, 0xE0(sp)
    lw v0, 0x5E88(v0)
    sw v0, 0xE8(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L0050CC88
    sw v1, 0xE4(sp)
    lb v0, -0x533C(gp)
    bnez v0, L0050CC7C
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, -0x3F90
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0050CC7C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0050CC88:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lw a0, -0x5028(gp)
    jal func_001ED970
    daddu s0, v0, zero
    daddu s2, v0, zero
    lw v0, -0x4574(gp)
    bnel v0, zero, L0050CCF8
    lbu v0, 0x96(s3)
    lb v0, -0x5330(gp)
    bnez v0, L0050CCE8
    nop
    lui a0, 0x87
    jal CMemoryCard_Construct
    addiu a0, a0, 0x59C0
    lui a0, 0x87
    lui a1, 0x50
    lui a2, 0x8A
    addiu a0, a0, 0x59C0
    addiu a1, a1, -0x6DE0
    jal func_00539F80
    addiu a2, a2, -0x3FA0
    addiu v0, zero, 0x1
    sb v0, -0x5330(gp)
L0050CCE8:
    lui v0, 0x87
    addiu v0, v0, 0x59C0
    sw v0, -0x4574(gp)
    lbu v0, 0x96(s3)
L0050CCF8:
    sltiu at, v0, 0x8
    beqz at, L0050D934
    lw s1, -0x4574(gp)
    lui v1, 0x81
    sll v0, v0, 2
    addiu v1, v1, 0x6750
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lw a0, -0x4564(gp)
    jal func_004FD360
    addiu a1, zero, -0x1
    lbu v0, 0x11C(v0)
    daddu a0, s3, zero
    sb v0, 0x15C(s3)
    lb v0, 0x9F(s3)
    sb v0, 0x9D(s3)
    lbu a2, 0x9C(s3)
    jal func_005126A0
    addiu a1, zero, 0x1
    lb v0, 0x9C(s3)
    daddu a0, s3, zero
    addiu a1, zero, 0x2
    addiu v0, v0, 0x1
    jal func_005126A0
    andi a2, v0, 0xFF
    lb v0, 0x9C(s3)
    daddu a0, s3, zero
    addiu a1, zero, 0x3
    addiu v0, v0, 0x2
    jal func_005126A0
    andi a2, v0, 0xFF
    lb v0, 0x9C(s3)
    sltiu v0, v0, 0x3
    bnel v0, zero, L0050CDA4
    lui v0, 0x81
    lui v0, 0x81
    lw a1, 0x5E28(v0)
    jal func_002178B0
    addiu a0, s3, 0x6B0
    b L0050CDB4
    lb v0, 0x9C(s3)
L0050CDA4:
    lw a1, 0x5E28(v0)
    jal func_00217920
    addiu a0, s3, 0x6B0
    lb v0, 0x9C(s3)
L0050CDB4:
    bgtzl v0, L0050CDD4
    lui v0, 0x81
    lui v0, 0x81
    lw a1, 0x5E10(v0)
    jal func_002178B0
    addiu a0, s3, 0x6B0
    b L0050CDE4
    daddu a0, s3, zero
L0050CDD4:
    lw a1, 0x5E10(v0)
    jal func_00217920
    addiu a0, s3, 0x6B0
    daddu a0, s3, zero
L0050CDE4:
    jal func_0050E840
    nop
    lbu v0, 0x96(s3)
    addiu v0, v0, 0x1
    b L0050D934
    sb v0, 0x96(s3)
    jal func_0050FCC0
    daddu a0, s3, zero
    bnel v0, zero, L0050D938
    daddu a0, s3, zero
    lbu v0, 0x96(s3)
    addiu v0, v0, 0x1
    b L0050D934
    sb v0, 0x96(s3)
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    daddu a2, zero, zero
    daddu a3, zero, zero
    jal func_004F9430
    daddu t0, zero, zero
    beql v0, zero, L0050CEB4
    lw v1, 0x10(s0)
    addiu a1, zero, -0x1
    daddu a0, s1, zero
    jal func_004FA230
    daddu a2, a1, zero
    andi v1, v0, 0xFF
    lbu v0, 0x15C(s3)
    beq v0, v1, L0050CEB0
    nop
    sb v1, 0x15C(s3)
    sb zero, 0x15D(s3)
    lbu v0, 0x15C(s3)
    beql v0, zero, L0050CE84
    lw a0, -0x4564(gp)
    daddu a0, s3, zero
    jal func_00513B40
    addiu a1, zero, 0x2
    b L0050D934
    nop
L0050CE84:
    jal func_004FD360
    addiu a1, zero, -0x1
    jal func_006FF040
    daddu a0, v0, zero
    jal func_0034E140
    nop
    lw a0, 0x6C8(s3)
    jal func_00346C30
    daddu a1, zero, zero
    b L0050D934
    nop
L0050CEB0:
    lw v1, 0x10(s0)
L0050CEB4:
    andi v0, v1, 0x10
    beql v0, zero, L0050CF2C
    andi v0, v1, 0x20
    lb v0, 0x9D(s3)
    addiu v0, v0, -0x1
    sb v0, 0x9D(s3)
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bgezl v0, L0050CF1C
    daddu a0, s3, zero
    sb zero, 0x9D(s3)
    lb v0, 0x9C(s3)
    addiu v0, v0, -0x1
    sb v0, 0x9C(s3)
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bgezl v0, L0050CF04
    daddu a0, s3, zero
    b L0050CFA8
    sb zero, 0x9C(s3)
L0050CF04:
    jal func_00445F00
    nop
    jal func_00512310
    daddu a0, s3, zero
    b L0050CFAC
    lb v0, 0x9D(s3)
L0050CF1C:
    jal func_00445F00
    nop
    b L0050CFA8
    nop
L0050CF2C:
    beqz v0, L0050CFA8
    nop
    lb v0, 0x9D(s3)
    addiu v0, v0, 0x1
    sb v0, 0x9D(s3)
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    sltiu at, v0, 0x3
    bnel at, zero, L0050CFA0
    daddu a0, s3, zero
    addiu v0, zero, 0x2
    sb v0, 0x9D(s3)
    lb v0, 0x9C(s3)
    addiu v0, v0, 0x1
    sb v0, 0x9C(s3)
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    sltiu at, v0, 0x4
    bnel at, zero, L0050CF88
    daddu a0, s3, zero
    addiu v0, zero, 0x3
    b L0050CFA8
    sb v0, 0x9C(s3)
L0050CF88:
    jal func_00445F00
    nop
    jal func_00511F80
    daddu a0, s3, zero
    b L0050CFA8
    nop
L0050CFA0:
    jal func_00445F00
    nop
L0050CFA8:
    lb v0, 0x9D(s3)
L0050CFAC:
    sb v0, 0x9F(s3)
    lw v1, 0x8(s0)
    andi v0, v1, 0x1
    beql v0, zero, L0050D1F0
    andi v0, v1, 0x2
    lb v1, 0x9F(s3)
    lb v0, 0x9C(s3)
    addu a2, v0, v1
    sltiu at, a2, 0x6
    beqz at, L0050D0AC
    nop
    bltz v1, L0050D0AC
    nop
    lw a1, 0xA0(s3)
    addiu v0, zero, 0xF
    lw a0, 0xA4(s3)
    lbu v1, 0x94(s3)
    bne v1, v0, L0050D010
    addu a0, a1, a0
    bnel a2, a0, L0050D014
    daddu a0, s3, zero
    jal func_00445DB0
    daddu a0, s3, zero
    b L0050D1E0
    daddu a0, s1, zero
L0050D010:
    daddu a0, s3, zero
L0050D014:
    jal func_00445C80
    nop
    lb v0, 0x9D(s3)
    lui a3, 0x81
    addiu a0, sp, 0xC0
    addiu a1, s3, 0x6B0
    addiu a3, a3, 0x66D8
    sll v0, v0, 2
    addu v0, v0, sp
    lw a2, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    lb v0, 0x9D(s3)
    lui a3, 0x81
    addiu a0, sp, 0xB8
    addiu a1, s3, 0x6B0
    addiu a3, a3, 0x66D8
    sll v0, v0, 2
    addu v0, v0, sp
    lw a2, 0xE0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    lbu v0, 0x96(s3)
    addiu v0, v0, 0x1
    b L0050D1DC
    sb v0, 0x96(s3)
L0050D0AC:
    lui v0, 0x81
    lui a2, 0x81
    lw s0, 0x5E10(v0)
    addiu a0, s3, 0x6B0
    addiu a2, a2, 0x6728
    jal func_00217440
    daddu a1, s0, zero
    beql v0, zero, L0050D140
    lui v0, 0x81
    lb v0, 0x9C(s3)
    addiu v0, v0, -0x1
    sb v0, 0x9C(s3)
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bgezl v0, L0050D0F4
    daddu a0, s3, zero
    b L0050D104
    sb zero, 0x9C(s3)
L0050D0F4:
    jal func_00445C80
    nop
    jal func_00512310
    daddu a0, s3, zero
L0050D104:
    lui a3, 0x81
    daddu a2, s0, zero
    addiu a0, sp, 0xB0
    addiu a1, s3, 0x6B0
    addiu a3, a3, 0x66D8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    b L0050D1D4
    lbu v0, 0x96(s3)
L0050D140:
    lui a2, 0x81
    lw s0, 0x5E28(v0)
    addiu a0, s3, 0x6B0
    addiu a2, a2, 0x6728
    jal func_00217440
    daddu a1, s0, zero
    beqz v0, L0050D1D0
    nop
    lb v0, 0x9C(s3)
    addiu v0, v0, 0x1
    sb v0, 0x9C(s3)
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    sltiu at, v0, 0x4
    bnel at, zero, L0050D18C
    daddu a0, s3, zero
    addiu v0, zero, 0x3
    b L0050D19C
    sb v0, 0x9C(s3)
L0050D18C:
    jal func_00445C80
    nop
    jal func_00511F80
    daddu a0, s3, zero
L0050D19C:
    lui a3, 0x81
    daddu a2, s0, zero
    addiu a0, sp, 0xA8
    addiu a1, s3, 0x6B0
    addiu a3, a3, 0x66D8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
L0050D1D0:
    lbu v0, 0x96(s3)
L0050D1D4:
    addiu v0, v0, 0x1
    sb v0, 0x96(s3)
L0050D1DC:
    daddu a0, s1, zero
L0050D1E0:
    jal func_004F9350
    nop
    b L0050D934
    nop
L0050D1F0:
    beqz v0, L0050D934
    nop
    lbu v1, 0x94(s3)
    addiu v0, zero, 0xE
    bnel v1, v0, L0050D268
    addiu v0, zero, 0xF
    lw v0, 0x98(s3)
    bnel v0, zero, L0050D248
    daddu a0, s2, zero
    jal func_00445DB0
    daddu a0, s3, zero
    jal func_0050F980
    daddu a0, s3, zero
    lui a1, 0x81
    daddu a0, s3, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s3, zero
    addiu v0, zero, 0x4
    b L0050D678
    sb v0, 0x96(s3)
L0050D248:
    addiu a1, zero, 0xC
    addiu a2, zero, 0x1
    addiu a3, zero, 0x7
    jal func_00513A00
    addiu t0, zero, -0x1
    addiu v0, zero, 0x6
    b L0050D678
    sb v0, 0x96(s3)
L0050D268:
    bnel v1, v0, L0050D67C
    daddu a0, s1, zero
    jal func_00445DB0
    daddu a0, s3, zero
    sb zero, 0x15D(s3)
    daddu a0, s3, zero
    lw v0, 0xA0(s3)
    addiu a1, zero, 0x15
    sb v0, 0x9C(s3)
    lw v0, 0xA4(s3)
    sb v0, 0x9F(s3)
    lw v0, 0xA4(s3)
    jal func_00513B40
    sb v0, 0x9D(s3)
    jal func_0050EB40
    daddu a0, s3, zero
    jal func_0050F2C0
    daddu a0, s3, zero
    daddu s2, zero, zero
    lb v0, 0x9F(s3)
L0050D2B8:
    bnel s2, v0, L0050D364
    sll s4, s2, 2
    sll s4, s2, 2
    lui a3, 0x81
    addu v0, s4, sp
    addiu a0, sp, 0xA0
    lw s0, 0xF0(v0)
    addiu a1, s3, 0x6B0
    addiu a3, a3, 0x6728
    addiu t0, zero, 0x1
    jal func_002194A0
    daddu a2, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    addu v0, s4, sp
    lui a3, 0x81
    lw s4, 0xE0(v0)
    addiu a0, sp, 0x98
    addiu a1, s3, 0x6B0
    addiu a3, a3, 0x6728
    addiu t0, zero, 0x1
    jal func_002194A0
    daddu a2, s4, zero
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    daddu a1, s0, zero
    mtc1 zero, $f12
    jal func_00217600
    addiu a0, s3, 0x6B0
    daddu a1, s4, zero
    mtc1 zero, $f12
    jal func_00217600
    addiu a0, s3, 0x6B0
    b L0050D400
    addiu s2, s2, 0x1
L0050D364:
    lui a3, 0x81
    addu v0, s4, sp
    addiu a0, sp, 0x90
    lw s0, 0xF0(v0)
    addiu a1, s3, 0x6B0
    addiu a3, a3, 0x6730
    addiu t0, zero, 0x1
    jal func_002194A0
    daddu a2, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    addu v0, s4, sp
    lui a3, 0x81
    lw s4, 0xE0(v0)
    addiu a0, sp, 0x88
    addiu a1, s3, 0x6B0
    addiu a3, a3, 0x6730
    addiu t0, zero, 0x1
    jal func_002194A0
    daddu a2, s4, zero
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    daddu a1, s0, zero
    mtc1 zero, $f12
    jal func_00217600
    addiu a0, s3, 0x6B0
    daddu a1, s4, zero
    mtc1 zero, $f12
    jal func_00217600
    addiu a0, s3, 0x6B0
    addiu s2, s2, 0x1
L0050D400:
    sltiu v0, s2, 0x3
    bnel v0, zero, L0050D2B8
    lb v0, 0x9F(s3)
    lw a0, 0x6C8(s3)
    jal func_00346C30
    daddu a1, zero, zero
    daddu s2, zero, zero
    sll s0, s2, 2
L0050D420:
    addiu a0, sp, 0xD8
    addu v0, s0, sp
    lw a2, 0xF0(v0)
    jal func_00218A10
    addiu a1, s3, 0x6B0
    jal func_002864C0
    addiu a0, sp, 0xD8
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x78
    jal func_00287870
    addiu a2, a2, 0x6738
    jal func_002864C0
    addiu a0, sp, 0x78
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x80
    lwc1 $f1, 0x80(sp)
    lui v0, 0x85
    lwc1 $f0, 0x84(sp)
    addiu v0, v0, 0x380
    sw v0, 0x78(sp)
    addiu a0, sp, 0x78
    swc1 $f1, 0xD0(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xD4(sp)
    jal func_002864C0
    addiu a0, sp, 0xD8
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x68
    jal func_00287870
    addiu a2, a2, 0x6740
    jal func_002864C0
    addiu a0, sp, 0x68
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x70
    lwc1 $f1, 0x70(sp)
    lui v0, 0x85
    lwc1 $f0, 0x74(sp)
    addiu v0, v0, 0x380
    sw v0, 0x68(sp)
    addiu a0, sp, 0x68
    swc1 $f1, 0xC8(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xCC(sp)
    lb v0, 0x9C(s3)
    addu v1, s3, s0
    lw a0, 0x6C8(s3)
    addiu s0, v1, 0xAC
    daddu a1, zero, zero
    addiu a3, sp, 0xD0
    addu a2, v0, s2
    jal func_00514790
    addiu t0, sp, 0xC8
    sw v0, 0x0(s0)
    daddu a1, v0, zero
    jal func_00513FD0
    daddu a0, s3, zero
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    addiu s2, s2, 0x1
    sltiu v0, s2, 0x3
    bnel v0, zero, L0050D420
    sll s0, s2, 2
    lui v0, 0x3F80
    lw a0, 0x6C8(s3)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0xAC(s3)
    lui v0, 0x3F80
    lw a0, 0x6C8(s3)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0xB0(s3)
    lui v0, 0x3F80
    lw a0, 0x6C8(s3)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0xB4(s3)
    lbu a2, 0x9C(s3)
    daddu a0, s3, zero
    jal func_005126A0
    addiu a1, zero, 0x1
    lb v0, 0x9C(s3)
    daddu a0, s3, zero
    addiu a1, zero, 0x2
    addiu v0, v0, 0x1
    jal func_005126A0
    andi a2, v0, 0xFF
    lb v0, 0x9C(s3)
    daddu a0, s3, zero
    addiu a1, zero, 0x3
    addiu v0, v0, 0x2
    jal func_005126A0
    andi a2, v0, 0xFF
    daddu a0, s3, zero
    jal func_00515100
    addiu a1, s3, 0x104
    daddu a0, s3, zero
    jal func_00515100
    addiu a1, s3, 0x114
    daddu a0, s3, zero
    jal func_00515100
    addiu a1, s3, 0x124
    daddu a0, s3, zero
    jal func_005150F0
    addiu a1, s3, 0x134
    mtc1 zero, $f12
    lw a0, 0x6C8(s3)
    jal func_003448A0
    lw a1, 0xB8(s3)
    daddu s0, zero, zero
    lw a0, -0x4564(gp)
L0050D604:
    jal func_004FD360
    addiu a1, zero, -0x1
    lb v1, 0x9C(s3)
    daddu a0, v0, zero
    jal func_006FF170
    addu a1, v1, s0
    bnel v0, zero, L0050D640
    addiu s0, s0, 0x1
    sll v0, s0, 2
    addu v0, s3, v0
    lw a1, 0xAC(v0)
    mtc1 zero, $f12
    jal func_003448A0
    lw a0, 0x6C8(s3)
    addiu s0, s0, 0x1
L0050D640:
    sltiu v0, s0, 0x3
    bnel v0, zero, L0050D604
    lw a0, -0x4564(gp)
    lui v0, 0x81
    lw a1, 0x5DE0(v0)
    jal func_002178B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x5EA0(v0)
    jal func_002178B0
    addiu a0, s3, 0x6B0
    lbu v0, 0x96(s3)
    addiu v0, v0, 0x1
    sb v0, 0x96(s3)
L0050D678:
    daddu a0, s1, zero
L0050D67C:
    jal func_004F9350
    nop
    b L0050D934
    nop
    lb v0, 0x9F(s3)
    sll v0, v0, 2
    addu v0, v0, sp
    lw a1, 0xF0(v0)
    jal func_00514570
    addiu a0, s3, 0x6B0
    beqz v0, L0050D934
    nop
    lw a0, -0x4564(gp)
    jal func_004FD360
    addiu a1, zero, -0x1
    lb a1, 0x9C(s3)
    daddu s1, v0, zero
    lb a0, 0x9F(s3)
    addiu v0, zero, 0xE
    lbu v1, 0x94(s3)
    bne v1, v0, L0050D7C4
    addu s0, a1, a0
    daddu a0, s1, zero
    jal func_006FF170
    daddu a1, s0, zero
    beql v0, zero, L0050D724
    daddu a0, s1, zero
    lw v1, 0x98(s3)
    addiu v0, zero, 0x1
    beq v1, v0, L0050D720
    nop
    daddu a0, s3, zero
    jal func_00513B40
    addiu a1, zero, 0x10
    daddu a0, s3, zero
    jal func_005142D0
    addiu a1, zero, 0x2
    jal func_0050EB40
    daddu a0, s3, zero
    b L0050D934
    nop
L0050D720:
    daddu a0, s1, zero
L0050D724:
    jal func_006FF170
    daddu a1, s0, zero
    beql v0, zero, L0050D760
    daddu a0, s1, zero
    daddu a0, s3, zero
    jal func_00513B40
    addiu a1, zero, 0x12
    daddu a0, s3, zero
    jal func_005142D0
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    jal func_0050EF10
    addiu a1, zero, 0x8
    b L0050D934
    nop
L0050D760:
    jal func_006FF150
    daddu a1, s0, zero
    beql v0, zero, L0050D79C
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_00513B40
    addiu a1, zero, 0x13
    daddu a0, s3, zero
    jal func_005142D0
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    jal func_0050EF10
    addiu a1, zero, 0x9
    b L0050D934
    nop
L0050D79C:
    jal func_00513B40
    addiu a1, zero, 0x11
    daddu a0, s3, zero
    jal func_005142D0
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    jal func_0050EF10
    addiu a1, zero, 0x7
    b L0050D934
    nop
L0050D7C4:
    addiu v0, zero, 0xF
    bne v1, v0, L0050D934
    nop
    daddu a0, s1, zero
    jal func_006FF170
    daddu a1, s0, zero
    beql v0, zero, L0050D808
    daddu a0, s1, zero
    addiu v0, s0, 0x9
    daddu a0, s3, zero
    sw v0, 0xA8(s3)
    jal func_00513B40
    addiu a1, zero, 0x16
    jal func_0050F4A0
    daddu a0, s3, zero
    b L0050D934
    nop
L0050D808:
    jal func_006FF150
    daddu a1, s0, zero
    beql v0, zero, L0050D84C
    addiu v0, s0, 0x3
    addiu v0, s0, 0x3
    daddu a0, s3, zero
    sw v0, 0xA8(s3)
    jal func_00513B40
    addiu a1, zero, 0x13
    daddu a0, s3, zero
    jal func_005142D0
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    jal func_0050EF10
    addiu a1, zero, 0x9
    b L0050D934
    nop
L0050D84C:
    daddu a0, s3, zero
    sw v0, 0xA8(s3)
    jal func_00513B40
    addiu a1, zero, 0x16
    jal func_0050F4A0
    daddu a0, s3, zero
    b L0050D934
    nop
    jal func_005104D0
    daddu a0, s3, zero
    andi v0, v0, 0xFF
    bnez v0, L0050D934
    nop
    lbu v0, 0x96(s3)
    addiu v0, v0, 0x1
    b L0050D934
    sb v0, 0x96(s3)
    daddu a0, s3, zero
    jal func_00513B40
    addiu a1, zero, 0x19
    b L0050D934
    nop
    jal func_0050FCC0
    daddu a0, s3, zero
    jal func_00513780
    daddu a0, s3, zero
    jal func_005104D0
    daddu a0, s3, zero
    jal func_00513750
    daddu a0, s2, zero
    bnez v0, L0050D934
    nop
    lbu v0, 0x96(s3)
    addiu v0, v0, 0x1
    b L0050D934
    sb v0, 0x96(s3)
    lb v0, 0x9E(s3)
    bnel v0, zero, L0050D924
    daddu a0, s3, zero
    jal func_0050F980
    daddu a0, s3, zero
    lui a1, 0x81
    daddu a0, s3, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_00513B40
    addiu a1, zero, 0x18
    jal func_004FA7A0
    daddu a0, zero, zero
    b L0050D934
    nop
L0050D924:
    jal func_003E83D0
    nop
    addiu v0, zero, 0x2
    sb v0, 0x96(s3)
L0050D934:
    daddu a0, s3, zero
L0050D938:
    jal func_00511250
    nop
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

