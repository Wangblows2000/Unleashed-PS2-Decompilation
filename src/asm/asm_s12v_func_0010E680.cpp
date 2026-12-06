/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void DisplayerBase_Construct2(void);
extern "C" void TObject_Construct(void);
extern "C" void func_000F0110(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FDA10(void);
extern "C" void func_000FE040(void);
extern "C" void func_000FE1A0(void);
extern "C" void CMessageManager_Construct(void);
extern "C" void func_00109F00(void);
extern "C" void CMessageActor_Construct(void);
extern "C" void func_0010D470(void);
extern "C" void func_0010EEB0(void);
extern "C" void func_0010F310(void);
extern "C" void func_00110290(void);
extern "C" void func_001103D0(void);
extern "C" void func_00110FE0(void);
extern "C" void func_00111F90(void);
extern "C" void func_002A3540(void);
extern "C" void func_002A3550(void);
extern "C" void func_002DAB00(void);
extern "C" void CNutsStage_Construct(void);
extern "C" void CNutsSeeThrough_Construct(void);
extern "C" void func_002F6960(void);
extern "C" void func_002F6AD0(void);
extern "C" void func_002F6B90(void);
extern "C" void func_00304370(void);
extern "C" void func_00362F90(void);
extern "C" void func_00363030(void);
extern "C" void CIdPostOffice_Construct(void);
extern "C" void func_00363880(void);
extern "C" void func_00363890(void);
extern "C" void func_00363C60(void);
extern "C" void func_00389480(void);
extern "C" void __construct_array(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CStageDisplay_Construct(void) {
    addiu sp, sp, -0x140
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal TObject_Construct
    daddu s0, a1, zero
    jal CMessageActor_Construct
    addiu a0, s3, 0x20
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5050
    addiu v0, v0, -0x5020
    sw v1, 0x1C(s3)
    addiu a0, s3, 0xAC
    sw v0, 0x48(s3)
    jal func_002F6B90
    sb zero, 0x4C(s3)
    jal func_002F6AD0
    addiu a0, s3, 0xC4
    lui a1, 0x22
    lui a2, 0x22
    addiu a0, s3, 0xF0
    addiu a1, a1, 0x5270
    addiu a2, a2, 0x52C0
    addiu a3, zero, 0x38
    jal __construct_array
    addiu t0, zero, 0x3
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x198
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x1C4
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x1F0
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x21C
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x248
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x274
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x2A0
    jal func_00111F90
    addiu a0, s3, 0x2CC
    jal CNutsStage_Construct
    addiu a0, s3, 0x2DC
    jal CNutsSeeThrough_Construct
    addiu a0, s3, 0x73C
    jal func_00362F90
    addiu a0, s3, 0x84C
    jal func_00362F90
    addiu a0, s3, 0x870
    jal CIdPostOffice_Construct
    addiu a0, s3, 0x894
    jal CIdPostOffice_Construct
    addiu a0, s3, 0x8AC
    jal func_00389480
    addiu a0, s3, 0x8C4
    jal func_00363C60
    addiu a0, s3, 0x944
    jal func_00363C60
    addiu a0, s3, 0x948
    lui a0, 0x7B
    daddu a1, s0, zero
    jal func_002DAB00
    addiu a0, a0, -0x6620
    lw v0, -0x7524(gp)
    daddu v1, zero, zero
    sw s3, -0x51DC(gp)
    sw v0, 0x0(s3)
    sw zero, 0x50(s3)
    sw zero, 0x54(s3)
    sw zero, 0x58(s3)
    sw zero, 0x5C(s3)
    sw zero, 0x60(s3)
    sw zero, 0x64(s3)
    sw zero, 0x94(s3)
    sw zero, 0x98(s3)
    sw zero, 0xA4(s3)
    sw zero, 0xA8(s3)
    sw zero, 0x9C(s3)
    sw zero, 0xA0(s3)
    sw zero, 0xC0(s3)
    sw zero, 0x9B4(s3)
    sw zero, -0x51D4(gp)
    sw zero, 0xEC(s3)
L0010E7E0:
    sll v0, v1, 2
    addu v0, s3, v0
    addiu v1, v1, 0x1
    sw zero, 0x78(v0)
    slti v0, v1, 0x4
    bnez v0, L0010E7E0
    nop
    daddu v1, zero, zero
L0010E800:
    sll v0, v1, 2
    addu v0, s3, v0
    addiu v1, v1, 0x1
    sw zero, 0x88(v0)
    slti v0, v1, 0x3
    bnez v0, L0010E800
    nop
    sw zero, 0x984(s3)
    daddu s0, s3, zero
    sw zero, 0x998(s3)
    lw v0, -0x5028(gp)
    beqz s3, L0010E838
    sw zero, 0x168(v0)
    addiu s0, s3, 0x20
L0010E838:
    lw v0, -0x51E8(gp)
    bnel v0, zero, L0010E890
    lw a0, -0x51E8(gp)
    lb v0, -0x5220(gp)
    bnez v0, L0010E880
    nop
    lui a0, 0x88
    jal CMessageManager_Construct
    addiu a0, a0, -0x3840
    lui a0, 0x88
    lui a1, 0x11
    lui a2, 0x88
    addiu a0, a0, -0x3840
    addiu a1, a1, -0x62A0
    jal func_00539F80
    addiu a2, a2, -0x730
    addiu v0, zero, 0x1
    sb v0, -0x5220(gp)
L0010E880:
    lui v0, 0x88
    addiu v0, v0, -0x3840
    sw v0, -0x51E8(gp)
    lw a0, -0x51E8(gp)
L0010E890:
    daddu a2, s0, zero
    jal func_00109F00
    addiu a1, zero, 0x1
    lw v0, -0x5288(gp)
    addiu a0, sp, 0x110
    jal func_000FE1A0
    addiu a1, v0, 0xCC
    addiu a0, sp, 0x110
    jal func_000FDA10
    addiu a1, zero, 0x5
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0xE0
    addiu a0, sp, 0xE0
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0xB0
    lw a1, 0xC4(sp)
    jal func_002A3540
    addiu a0, s3, 0x2DC
    lui a1, 0x7B
    addiu a0, sp, 0xE0
    jal func_000FE040
    addiu a1, a1, -0x6600
    bltzl v0, L0010E934
    daddu a0, s3, zero
    addiu a0, sp, 0xE0
    jal func_000FDA10
    daddu a1, v0, zero
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0x80
    lw a1, 0x94(sp)
    jal func_002A3550
    addiu a0, s3, 0x2DC
    addiu a0, sp, 0x80
    jal func_000FD0C0
    addiu a1, zero, -0x1
    daddu a0, s3, zero
L0010E934:
    jal func_0010EEB0
    nop
    lw v0, -0x51D8(gp)
    bnez v0, L0010E950
    nop
    jal func_00110290
    nop
L0010E950:
    lui a1, 0x7B
    addiu a0, sp, 0xE0
    jal func_000FE040
    addiu a1, a1, -0x65F0
    bltzl v0, L0010E9CC
    addiu a0, sp, 0xE0
    addiu a0, sp, 0xE0
    jal func_000FDA10
    daddu a1, v0, zero
    lw a1, 0x14(v0)
    jal func_002A3540
    addiu a0, s3, 0x73C
    b L0010E9B8
    daddu s1, zero, zero
L0010E988:
    beqz s3, L0010E994
    daddu s0, s3, zero
    addiu s0, s3, 0x20
L0010E994:
    addiu a0, s3, 0x73C
    jal func_002F6960
    daddu a1, s1, zero
    lh a1, 0x0(v0)
    daddu a2, s0, zero
    addiu a0, s3, 0x894
    jal func_00363890
    addiu a3, s3, 0x944
    addiu s1, s1, 0x1
L0010E9B8:
    lw v0, 0x748(s3)
    slt v0, s1, v0
    bnez v0, L0010E988
    nop
    addiu a0, sp, 0xE0
L0010E9CC:
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0x50
    lw a1, 0x64(sp)
    lw a2, 0x68(sp)
    jal func_00363030
    addiu a0, s3, 0x84C
    sw zero, 0x86C(s3)
    lw a1, 0x64(sp)
    lw a2, 0x68(sp)
    jal func_00363030
    addiu a0, s3, 0x870
    addiu v0, zero, 0x1
    daddu a1, s3, zero
    beqz s3, L0010EA18
    sw v0, 0x890(s3)
    addiu a1, s3, 0x20
L0010EA18:
    jal func_00363880
    addiu a0, s3, 0x894
    sw zero, 0x898(s3)
    beqz s3, L0010EA30
    daddu a1, s3, zero
    addiu a1, s3, 0x20
L0010EA30:
    jal func_00363880
    addiu a0, s3, 0x8AC
    addiu v0, zero, 0x1
    daddu a0, s3, zero
    jal func_001103D0
    sw v0, 0x8B0(s3)
    lui v0, 0x88
    lw v0, -0x82C(v0)
    sltu v0, zero, v0
    beqz v0, L0010EA60
    addiu s2, zero, 0x2
    addiu s2, zero, 0x1
L0010EA60:
    lui v0, 0x88
    addiu v1, zero, 0x1
    lw v0, -0x83C(v0)
    bnel v0, v1, L0010EAA4
    daddu a0, s3, zero
    lui a0, 0x88
    jal func_0010D470
    addiu a0, a0, -0x850
    beql v0, zero, L0010EAA0
    addiu s2, zero, 0x1
    lui v0, 0x88
    addiu v1, zero, 0x2E
    lw v0, -0x850(v0)
    bne v0, v1, L0010EAA0
    nop
    addiu s2, zero, 0x1
L0010EAA0:
    daddu a0, s3, zero
L0010EAA4:
    jal func_0010F310
    addiu a1, zero, 0x8
    b L0010EAF8
    daddu s0, zero, zero
L0010EAB4:
    jal func_000F0110
    daddu a1, s0, zero
    daddu s1, v0, zero
    addiu v0, zero, 0x9
    beql s1, v0, L0010EAF8
    addiu s0, s0, 0x1
    lui v0, 0x88
    lw v0, -0x828(v0)
    bnel v0, zero, L0010EAEC
    daddu a1, s1, zero
    daddu a0, s3, zero
    jal func_0010F310
    daddu a1, s1, zero
    daddu a1, s1, zero
L0010EAEC:
    jal func_00110FE0
    daddu a0, s3, zero
    addiu s0, s0, 0x1
L0010EAF8:
    slt v0, s0, s2
    bnel v0, zero, L0010EAB4
    lw a0, -0x5288(gp)
    lui v0, 0x88
    lw v1, -0x84C(v0)
    addiu v0, zero, 0x6
    beq v1, v0, L0010EB50
    daddu a0, zero, zero
    addiu v0, zero, 0x4
    beql v1, v0, L0010EB54
    addiu a0, zero, 0x2
    addiu v0, zero, 0x5
    beql v1, v0, L0010EB54
    addiu a0, zero, 0x6
    addiu v0, zero, 0x3
    beq v1, v0, L0010EB44
    nop
    b L0010EB54
    nop
L0010EB44:
    addiu a0, zero, 0x6
    b L0010EB54
    nop
L0010EB50:
    addiu a0, zero, 0x8
L0010EB54:
    jal func_00304370
    nop
    addiu a0, sp, 0x50
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xE0
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
    jal func_000FD0C0
    addiu a1, zero, -0x1
    daddu v0, s3, zero
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on
/* CStageDisplay_Construct was func_0010E680 (address 0x0010E680); evidence: analysis/naming/names.csv */
