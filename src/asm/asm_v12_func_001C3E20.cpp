/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void BasicString_AssignCStr(void);
extern "C" void func_000E9D30(void);
extern "C" void func_000F98C0(void);
extern "C" void func_00100740(void);
extern "C" void func_00162200(void);
extern "C" void func_00162B50(void);
extern "C" void func_00163B50(void);
extern "C" void CStateMachineBase_CStateBase_Construct(void);
extern "C" void func_001640C0(void);
extern "C" void func_00164120(void);
extern "C" void func_0016B970(void);
extern "C" void func_0016BB10(void);
extern "C" void func_0016BBA0(void);
extern "C" void func_0016BD60(void);
extern "C" void func_0016BE90(void);
extern "C" void func_00184850(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_0018B860(void);
extern "C" void func_0018BAB0(void);
extern "C" void func_0018FD90(void);
extern "C" void func_001B7D00(void);
extern "C" void func_001B7DD0(void);
extern "C" void func_001B9CD0(void);
extern "C" void func_001B9D40(void);
extern "C" void func_001C3A00(void);
extern "C" void func_001C57E0(void);
extern "C" void func_001DC8B0(void);
extern "C" void func_001DCDD0(void);
extern "C" void func_001DCDE0(void);
extern "C" void func_001DCDF0(void);
extern "C" void func_001DCE00(void);
extern "C" void func_001DCE10(void);
extern "C" void func_001DCE20(void);
extern "C" void func_001DD5C0(void);
extern "C" void func_001E3440(void);
extern "C" void func_001E4360(void);
extern "C" void func_001E4610(void);
extern "C" void func_001E47D0(void);
extern "C" void func_001E47E0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_00360590(void);
extern "C" void func_003605B0(void);
extern "C" void func_003608A0(void);
extern "C" void func_003608C0(void);
extern "C" void func_00360D80(void);
extern "C" void func_00360DA0(void);
extern "C" void func_00396730(void);
extern "C" void func_00396740(void);
extern "C" void __dynamic_cast(void);
#pragma schedule off
extern "C" asm void func_001C3E20(void) {
    addiu sp, sp, -0x440
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    jal func_001C57E0
    sq s0, 0x0(sp)
    lw t9, 0x1C(s2)
    daddu s0, v0, zero
    daddu a0, s2, zero
    lw t9, 0x2CC(t9)
    jalr ra, t9
    daddu a1, s1, zero
    daddu a0, s0, zero
    jal func_001856D0
    addiu a1, zero, 0x20
    jal func_001DCDD0
    daddu a0, s0, zero
    daddu s6, v0, zero
    jal func_001DCDE0
    daddu a0, s0, zero
    daddu s7, v0, zero
    addiu a0, sp, 0x430
    jal func_001DCE20
    daddu a1, s0, zero
    jal func_001DD5C0
    daddu a0, s0, zero
    andi v0, v0, 0xFF
    addiu a0, sp, 0x270
    sq v0, 0xA0(sp)
    jal func_001DCDF0
    daddu a1, s0, zero
    jal func_001DCE00
    daddu a0, s0, zero
    lbu v1, 0x0(v0)
    daddu a0, s0, zero
    sb v1, 0x250(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x254(sp)
    lbu v1, 0x8(v0)
    sb v1, 0x258(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x25C(sp)
    lbu v1, 0x10(v0)
    sb v1, 0x260(sp)
    lwc1 $f0, 0x14(v0)
    jal func_001DCE10
    swc1 $f0, 0x264(sp)
    daddu fp, v0, zero
    jal func_0018FD90
    daddu a0, s0, zero
    andi s3, v0, 0xFF
    beql s3, zero, L001C3F24
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_0018BAB0
    addiu a1, zero, 0x1
    daddu a0, s0, zero
L001C3F24:
    jal func_001E47D0
    nop
    andi s5, v0, 0xFF
    jal func_001E47E0
    daddu a0, s0, zero
    beqz s5, L001C3F48
    sw v0, 0xBC(sp)
    jal func_001E4610
    daddu a0, s0, zero
L001C3F48:
    jal func_00164120
    addiu a0, s2, 0x178
    daddu a1, v0, zero
    jal func_000F98C0
    addiu a0, sp, 0x420
    lui a1, 0x7C
    addiu a0, sp, 0x420
    jal func_00100740
    addiu a1, a1, -0x6548
    bnez v0, L001C3F80
    nop
    lw a1, -0x6FAC(gp)
    jal BasicString_AssignCStr
    addiu a0, sp, 0x420
L001C3F80:
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x23C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DC(sp)
    lw a1, -0x6F60(gp)
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C4068
    lw a1, -0x6F5C(gp)
    addiu a0, sp, 0x3E0
    jal func_001640C0
    addiu a1, s2, 0x178
    lw a0, 0x3E0(sp)
    lui a2, 0x7B
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, 0x79E8
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_001B9CD0
    addiu a1, sp, 0x200
    lw s4, 0x3E4(sp)
    beql s4, zero, L001C4058
    lw a1, -0x6F60(gp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C4054
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C4054
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C4054:
    lw a1, -0x6F60(gp)
L001C4058:
    jal BasicString_AssignCStr
    addiu a0, sp, 0x420
    b L001C4450
    daddu a0, s2, zero
L001C4068:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C4110
    lw a1, -0x6FA4(gp)
    addiu a0, sp, 0x3D8
    jal func_001640C0
    addiu a1, s2, 0x178
    lw a0, 0x3D8(sp)
    lui a2, 0x7B
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, 0x76F8
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_001B7D00
    addiu a1, sp, 0x190
    lw s4, 0x3DC(sp)
    beql s4, zero, L001C4100
    lw a1, -0x6F5C(gp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C40FC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C40FC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C40FC:
    lw a1, -0x6F5C(gp)
L001C4100:
    jal BasicString_AssignCStr
    addiu a0, sp, 0x420
    b L001C444C
    nop
L001C4110:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C41C0
    lw a1, -0x6F58(gp)
    addiu a0, sp, 0x3D0
    jal func_001640C0
    addiu a1, s2, 0x178
    lw a0, 0x3D0(sp)
    lui a2, 0x7B
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x17A0
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    lw t9, 0x30(t9)
    jalr ra, t9
    addiu a1, sp, 0x180
    lw s4, 0x3D4(sp)
    beql s4, zero, L001C41B0
    lw a1, -0x6FA4(gp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C41AC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C41AC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C41AC:
    lw a1, -0x6FA4(gp)
L001C41B0:
    jal BasicString_AssignCStr
    addiu a0, sp, 0x420
    b L001C444C
    nop
L001C41C0:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C4268
    lw a1, -0x6F54(gp)
    addiu a0, sp, 0x3C8
    jal func_001640C0
    addiu a1, s2, 0x178
    lw a0, 0x3C8(sp)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x6670
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_00360D80
    addiu a1, sp, 0x160
    lw s4, 0x3CC(sp)
    beql s4, zero, L001C4258
    lw a1, -0x6F58(gp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C4254
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C4254
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C4254:
    lw a1, -0x6F58(gp)
L001C4258:
    jal BasicString_AssignCStr
    addiu a0, sp, 0x420
    b L001C444C
    nop
L001C4268:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C4310
    lw a1, -0x6F50(gp)
    addiu a0, sp, 0x3C0
    jal func_001640C0
    addiu a1, s2, 0x178
    lw a0, 0x3C0(sp)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x6610
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_00360590
    addiu a1, sp, 0x140
    lw s4, 0x3C4(sp)
    beql s4, zero, L001C4300
    lw a1, -0x6F54(gp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C42FC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C42FC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C42FC:
    lw a1, -0x6F54(gp)
L001C4300:
    jal BasicString_AssignCStr
    addiu a0, sp, 0x420
    b L001C444C
    nop
L001C4310:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C43B8
    lw a1, -0x6F4C(gp)
    addiu a0, sp, 0x3B8
    jal func_001640C0
    addiu a1, s2, 0x178
    lw a0, 0x3B8(sp)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x65B0
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_003608A0
    addiu a1, sp, 0x120
    lw s4, 0x3BC(sp)
    beql s4, zero, L001C43A8
    lw a1, -0x6F50(gp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C43A4
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C43A4
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C43A4:
    lw a1, -0x6F50(gp)
L001C43A8:
    jal BasicString_AssignCStr
    addiu a0, sp, 0x420
    b L001C444C
    nop
L001C43B8:
    jal func_00100740
    addiu a0, sp, 0x420
    bnez v0, L001C444C
    nop
    addiu a0, sp, 0x3B0
    jal func_001640C0
    addiu a1, s2, 0x178
    lw a0, 0x3B0(sp)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x6550
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_00396730
    addiu a1, sp, 0x100
    lw s4, 0x3B4(sp)
    beqz s4, L001C444C
    nop
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C444C
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C444C
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C444C:
    daddu a0, s2, zero
L001C4450:
    jal func_0016BB10
    nop
    jal func_00163B50
    addiu a0, s2, 0x178
    lw a1, -0x6F84(gp)
    jal func_000DCC90
    addiu a0, sp, 0x3A0
    lui v0, 0x3F80
    daddu a0, s2, zero
    mtc1 v0, $f12
    jal func_0016BBA0
    addiu a1, sp, 0x3A0
    addiu a0, sp, 0x3A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x6F88(gp)
    jal func_000DCC90
    addiu a0, sp, 0x390
    daddu a0, s2, zero
    jal func_0016B970
    addiu a1, sp, 0x390
    addiu a0, sp, 0x390
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x68
    beqz v0, L001C44F0
    daddu s4, v0, zero
    jal CStateMachineBase_CStateBase_Construct
    daddu a0, s4, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x4B50
    addiu v1, v1, -0x42E0
    sw v0, 0x0(s4)
    lui v0, 0x85
    sw v1, 0x0(s4)
    addiu v0, v0, -0x41C0
    sd zero, 0x60(s4)
    sw v0, 0x0(s4)
L001C44F0:
    addiu a0, zero, 0x20
    sw s4, 0x388(sp)
    jal func_000D6BD0
    sw zero, 0x38C(sp)
    beql v0, zero, L001C4534
    sw v0, 0x38C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x1CD0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s4, 0x18(v0)
    sw v0, 0x38C(sp)
L001C4534:
    bnel v0, zero, L001C457C
    addiu v0, sp, 0x388
    beqz s4, L001C4558
    nop
    lw t9, 0x0(s4)
    daddu a0, s4, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001C4558:
    lui v0, 0x85
    addiu a0, sp, 0x43C
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x43C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x43C(sp)
    addiu v0, sp, 0x388
L001C457C:
    daddu a1, s4, zero
    addiu a0, v0, 0x4
    jal func_000E9D30
    daddu a2, s4, zero
    lw v1, 0x388(sp)
    lw v0, 0x38C(sp)
    sw v1, 0x380(sp)
    beqz v0, L001C45B0
    sw v0, 0x384(sp)
    lw v1, 0x384(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001C45B0:
    mtc1 zero, $f12
    addiu a0, sp, 0x378
    addiu a1, s2, 0x178
    jal func_00162200
    addiu a2, sp, 0x380
    lw s4, 0x37C(sp)
    beql s4, zero, L001C4614
    lw s4, 0x384(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C4610
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C4610
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C4610:
    lw s4, 0x384(sp)
L001C4614:
    beql s4, zero, L001C4660
    lw s4, 0x38C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C465C
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C465C
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C465C:
    lw s4, 0x38C(sp)
L001C4660:
    beql s4, zero, L001C46AC
    daddu a0, s2, zero
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C46A8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001C46A8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001C46A8:
    daddu a0, s2, zero
L001C46AC:
    jal func_001C57E0
    nop
    daddu a0, v0, zero
    jal func_00184850
    daddu a1, s1, zero
    lq v0, 0xA0(sp)
    beqz v0, L001C46F8
    nop
    addiu a0, sp, 0xC0
    jal func_001FA490
    addiu a1, sp, 0x270
    daddu a2, s6, zero
    daddu a3, s7, zero
    daddu t2, fp, zero
    daddu a0, s0, zero
    addiu a1, sp, 0x430
    addiu t0, sp, 0xC0
    jal func_001DC8B0
    addiu t1, sp, 0x250
L001C46F8:
    beqz s3, L001C4708
    nop
    jal func_0018B860
    daddu a0, s0, zero
L001C4708:
    beql s5, zero, L001C4724
    lw a1, -0x6F60(gp)
    lw a1, 0xBC(sp)
    jal func_001E4360
    daddu a0, s0, zero
    b L001C4DD8
    nop
L001C4724:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C47E4
    lw a1, -0x6F5C(gp)
    addiu a0, sp, 0x368
    jal func_000F98C0
    addiu a1, sp, 0x420
    mtc1 zero, $f12
    addiu a0, sp, 0x418
    addiu a1, s2, 0x178
    addiu a2, sp, 0x368
    jal func_00162B50
    daddu a3, zero, zero
    addiu a0, sp, 0x368
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x418(sp)
    lui a2, 0x7B
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, 0x79E8
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_001B9D40
    addiu a1, sp, 0x200
    lw s3, 0x41C(sp)
    beqz s3, L001C4DD8
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001C4DD8
    nop
L001C47E4:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C48A4
    lw a1, -0x6FA4(gp)
    addiu a0, sp, 0x358
    jal func_000F98C0
    addiu a1, sp, 0x420
    mtc1 zero, $f12
    addiu a0, sp, 0x410
    addiu a1, s2, 0x178
    addiu a2, sp, 0x358
    jal func_00162B50
    daddu a3, zero, zero
    addiu a0, sp, 0x358
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x410(sp)
    lui a2, 0x7B
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, 0x76F8
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_001B7DD0
    addiu a1, sp, 0x190
    lw s3, 0x414(sp)
    beqz s3, L001C4DD8
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001C4DD8
    nop
L001C48A4:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C496C
    lw a1, -0x6F58(gp)
    addiu a0, sp, 0x348
    jal func_000F98C0
    addiu a1, sp, 0x420
    mtc1 zero, $f12
    addiu a0, sp, 0x408
    addiu a1, s2, 0x178
    addiu a2, sp, 0x348
    jal func_00162B50
    daddu a3, zero, zero
    addiu a0, sp, 0x348
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x408(sp)
    lui a2, 0x7B
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x17A0
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    lw t9, 0x34(t9)
    jalr ra, t9
    addiu a1, sp, 0x180
    lw s3, 0x40C(sp)
    beqz s3, L001C4DD8
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001C4DD8
    nop
L001C496C:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C4A2C
    lw a1, -0x6F54(gp)
    addiu a0, sp, 0x338
    jal func_000F98C0
    addiu a1, sp, 0x420
    mtc1 zero, $f12
    addiu a0, sp, 0x400
    addiu a1, s2, 0x178
    addiu a2, sp, 0x338
    jal func_00162B50
    daddu a3, zero, zero
    addiu a0, sp, 0x338
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x400(sp)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x6670
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_00360DA0
    addiu a1, sp, 0x160
    lw s3, 0x404(sp)
    beqz s3, L001C4DD8
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001C4DD8
    nop
L001C4A2C:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C4AEC
    lw a1, -0x6F50(gp)
    addiu a0, sp, 0x328
    jal func_000F98C0
    addiu a1, sp, 0x420
    mtc1 zero, $f12
    addiu a0, sp, 0x3F8
    addiu a1, s2, 0x178
    addiu a2, sp, 0x328
    jal func_00162B50
    daddu a3, zero, zero
    addiu a0, sp, 0x328
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x3F8(sp)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x6610
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_003605B0
    addiu a1, sp, 0x140
    lw s3, 0x3FC(sp)
    beqz s3, L001C4DD8
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001C4DD8
    nop
L001C4AEC:
    jal func_00100740
    addiu a0, sp, 0x420
    bnel v0, zero, L001C4BAC
    lw a1, -0x6F4C(gp)
    addiu a0, sp, 0x318
    jal func_000F98C0
    addiu a1, sp, 0x420
    mtc1 zero, $f12
    addiu a0, sp, 0x3F0
    addiu a1, s2, 0x178
    addiu a2, sp, 0x318
    jal func_00162B50
    daddu a3, zero, zero
    addiu a0, sp, 0x318
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x3F0(sp)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x65B0
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_003608C0
    addiu a1, sp, 0x120
    lw s3, 0x3F4(sp)
    beqz s3, L001C4DD8
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001C4DD8
    nop
L001C4BAC:
    jal func_00100740
    addiu a0, sp, 0x420
    bnez v0, L001C4C6C
    nop
    addiu a0, sp, 0x308
    jal func_000F98C0
    addiu a1, sp, 0x420
    mtc1 zero, $f12
    addiu a0, sp, 0x3E8
    addiu a1, s2, 0x178
    addiu a2, sp, 0x308
    jal func_00162B50
    daddu a3, zero, zero
    addiu a0, sp, 0x308
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x3E8(sp)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a1, zero, zero
    addiu a2, a2, -0x6550
    addiu a3, a3, -0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu a0, v0, zero
    jal func_00396740
    addiu a1, sp, 0x100
    lw s3, 0x3EC(sp)
    beqz s3, L001C4DD8
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DD8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001C4DD8
    nop
L001C4C6C:
    beql s1, zero, L001C4D60
    addiu a0, sp, 0x2E0
    lw a1, -0x6F44(gp)
    jal func_00100740
    addiu a0, sp, 0x420
    beql v0, zero, L001C4CDC
    lw a1, -0x6FAC(gp)
    lw a1, -0x6F40(gp)
    jal func_00100740
    addiu a0, sp, 0x420
    beqz v0, L001C4CD8
    nop
    lw a1, -0x6F70(gp)
    jal func_00100740
    addiu a0, sp, 0x420
    beqz v0, L001C4CD8
    nop
    lw a1, -0x6F74(gp)
    jal func_00100740
    addiu a0, sp, 0x420
    beqz v0, L001C4CD8
    nop
    lw a1, -0x6F94(gp)
    jal func_00100740
    addiu a0, sp, 0x420
    bnez v0, L001C4D5C
    nop
L001C4CD8:
    lw a1, -0x6FAC(gp)
L001C4CDC:
    jal func_000DCC90
    addiu a0, sp, 0x2F8
    mtc1 zero, $f12
    addiu a0, sp, 0x2F0
    addiu a1, s2, 0x178
    addiu a2, sp, 0x2F8
    jal func_00162B50
    daddu a3, zero, zero
    lw s3, 0x2F4(sp)
    beql s3, zero, L001C4D4C
    addiu a0, sp, 0x2F8
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4D48
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4D48
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L001C4D48:
    addiu a0, sp, 0x2F8
L001C4D4C:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001C4DD8
    nop
L001C4D5C:
    addiu a0, sp, 0x2E0
L001C4D60:
    jal func_000F98C0
    addiu a1, sp, 0x420
    mtc1 zero, $f12
    addiu a0, sp, 0x2D8
    addiu a1, s2, 0x178
    addiu a2, sp, 0x2E0
    jal func_00162B50
    daddu a3, zero, zero
    lw s3, 0x2DC(sp)
    beql s3, zero, L001C4DD0
    addiu a0, sp, 0x2E0
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DCC
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001C4DCC
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L001C4DCC:
    addiu a0, sp, 0x2E0
L001C4DD0:
    jal func_000D2760
    addiu a1, zero, -0x1
L001C4DD8:
    beql s1, zero, L001C4E10
    daddu a0, s2, zero
    jal func_001C57E0
    daddu a0, s2, zero
    daddu a0, v0, zero
    jal func_001856C0
    addiu a1, zero, 0x34
    beqz v0, L001C4E0C
    nop
    jal func_001C57E0
    daddu a0, s2, zero
    jal func_001E3440
    daddu a0, v0, zero
L001C4E0C:
    daddu a0, s2, zero
L001C4E10:
    jal func_001C57E0
    nop
    lw t9, 0x0(v0)
    lw t9, 0xC8(t9)
    jalr ra, t9
    daddu a0, v0, zero
    beql s1, zero, L001C4E5C
    lw a1, -0x6F1C(gp)
    lw a1, -0x6F1C(gp)
    jal func_000DCC90
    addiu a0, sp, 0x2C8
    daddu a0, s2, zero
    jal func_0016BE90
    addiu a1, sp, 0x2C8
    addiu a0, sp, 0x2C8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001C4E7C
    nop
L001C4E5C:
    jal func_000DCC90
    addiu a0, sp, 0x2B8
    daddu a0, s2, zero
    jal func_0016BD60
    addiu a1, sp, 0x2B8
    addiu a0, sp, 0x2B8
    jal func_000D2760
    addiu a1, zero, -0x1
L001C4E7C:
    beql s1, zero, L001C4E88
    daddu a2, zero, zero
    addiu a2, zero, 0x1
L001C4E88:
    lw a1, 0x114(s2)
    jal func_001C3A00
    daddu a0, s2, zero
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x20
    lui v0, 0x85
    addiu a0, sp, 0x420
    addiu v0, v0, -0x5D40
    addiu a1, zero, -0x1
    sw v0, 0x1DC(sp)
    sw v0, 0x1BC(sp)
    jal func_000D2760
    sw v0, 0x23C(sp)
    lw s0, 0x434(sp)
    beql s0, zero, L001C4F10
    ld ra, 0x90(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L001C4F0C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L001C4F0C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001C4F0C:
    ld ra, 0x90(sp)
L001C4F10:
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x440
}
#pragma schedule on

