/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void DisplayerBase_Construct2(void);
extern "C" void func_000D6BD0(void);
extern "C" void NNTexList_Construct(void);
extern "C" void func_000DB420(void);
extern "C" void func_000E5580(void);
extern "C" void func_000FD090(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FE160(void);
extern "C" void func_000FE1A0(void);
extern "C" void CMessageManager_Construct(void);
extern "C" void func_00109F00(void);
extern "C" void CPlayer_Construct(void);
extern "C" void func_001F94C0(void);
extern "C" void func_0024BB60(void);
extern "C" void func_0024BF30(void);
extern "C" void func_00252860(void);
extern "C" void CVector_Construct23(void);
extern "C" void func_00253650(void);
extern "C" void CVector_Construct24(void);
extern "C" void func_00253910(void);
extern "C" void CVector_Construct25(void);
extern "C" void NNhkMotionObject_Construct(void);
extern "C" void CVector_Construct27(void);
extern "C" void CVector_Construct30(void);
extern "C" void func_0029BB30(void);
extern "C" void CVector_Construct40(void);
extern "C" void CVector_Construct42(void);
extern "C" void func_002F14C0(void);
extern "C" void CNutsEvilMotion_Construct(void);
extern "C" void CVector_Construct50(void);
extern "C" void func_00303F30(void);
extern "C" void func_0034EEC0(void);
extern "C" void CVector_Construct61(void);
extern "C" void CLCube_ConstructByKind(void);
extern "C" void CNutsEvil_Construct(void);
extern "C" void func_003D9970(void);
extern "C" void CVector_Construct69(void);
extern "C" void func_003EAC80(void);
extern "C" void func_003EB510(void);
extern "C" void func_003EBA60(void);
extern "C" void func_003EBBA0(void);
extern "C" void func_003EBC30(void);
extern "C" void CVector_Construct70(void);
extern "C" void func_003ECB50(void);
extern "C" void func_003ECB70(void);
extern "C" void func_003ECCA0(void);
extern "C" void func_003ECD40(void);
extern "C" void func_003ECE70(void);
extern "C" void func_003ED2A0(void);
extern "C" void func_003ED470(void);
extern "C" void func_003ED590(void);
extern "C" void func_003ED630(void);
extern "C" void CVector_Construct72(void);
extern "C" void func_003EDBC0(void);
extern "C" void func_0042D110(void);
extern "C" void func_004E2CF0(void);
extern "C" void ClassLifeGaugeManage_Construct(void);
extern "C" void __construct_array(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CEvilSonic_Construct(void) {
    addiu sp, sp, -0x120
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, t0, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    jal CPlayer_Construct
    daddu s0, a3, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, 0x12A0
    addiu v1, v1, 0x12D0
    sw v0, 0x1C(s3)
    addiu a0, s3, 0x440
    lui v0, 0x85
    sw v1, 0x48(s3)
    addiu v0, v0, -0x5D40
    sb zero, 0x370(s3)
    jal func_001F94C0
    sw v0, 0x44C(s3)
    lui v0, 0x85
    addiu a0, s3, 0x450
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x45C(s3)
    lui v0, 0x85
    addiu a0, s3, 0x460
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x46C(s3)
    lui v0, 0x85
    addiu a0, s3, 0x470
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x47C(s3)
    jal func_000FD090
    addiu a0, s3, 0x480
    jal func_000FD090
    addiu a0, s3, 0x4AC
    jal func_000FD090
    addiu a0, s3, 0x4D8
    jal func_000FD090
    addiu a0, s3, 0x504
    jal func_000FD090
    addiu a0, s3, 0x530
    jal CVector_Construct23
    addiu a0, s3, 0x580
    jal func_0034EEC0
    addiu a0, s3, 0x5B0
    jal CVector_Construct27
    addiu a0, s3, 0x650
    lui a1, 0x28
    lui a2, 0x28
    addiu a0, s3, 0x6C0
    addiu a1, a1, -0x69E0
    addiu a2, a2, -0x6950
    addiu a3, zero, 0x40
    jal __construct_array
    addiu t0, zero, 0x2
    lui a1, 0x28
    lui a2, 0x28
    addiu a0, s3, 0x740
    addiu a1, a1, -0x37E0
    addiu a2, a2, -0x3730
    addiu a3, zero, 0x90
    jal __construct_array
    addiu t0, zero, 0x2
    jal NNhkMotionObject_Construct
    addiu a0, s3, 0x860
    jal NNTexList_Construct
    addiu a0, s3, 0x920
    jal func_0029BB30
    addiu a0, s3, 0x938
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x96C
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x998
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x9C4
    jal DisplayerBase_Construct2
    addiu a0, s3, 0x9F0
    jal DisplayerBase_Construct2
    addiu a0, s3, 0xA1C
    jal CVector_Construct30
    addiu a0, s3, 0xA50
    jal CNutsEvil_Construct
    addiu a0, s3, 0x1260
    lui v0, 0x85
    addiu a0, s3, 0x1480
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x148C(s3)
    lui v0, 0x85
    addiu a0, s3, 0x1490
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x149C(s3)
    lui v0, 0x85
    addiu a0, s3, 0x14A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x14AC(s3)
    lui v0, 0x85
    addiu a0, s3, 0x14C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x14CC(s3)
    jal CVector_Construct40
    addiu a0, s3, 0x14D0
    jal CVector_Construct40
    addiu a0, s3, 0x1680
    jal CVector_Construct40
    addiu a0, s3, 0x1830
    jal CVector_Construct42
    addiu a0, s3, 0x19E0
    lui a1, 0x2B
    lui a2, 0x2B
    addiu a0, s3, 0x1BA0
    addiu a1, a1, -0x1040
    addiu a2, a2, -0xFE0
    addiu a3, zero, 0x100
    jal __construct_array
    addiu t0, zero, 0x2
    lui v0, 0x85
    addiu a0, s3, 0x1DA0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DAC(s3)
    lui v0, 0x85
    addiu a0, s3, 0x1DB0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DBC(s3)
    jal func_003ECCA0
    addiu a0, s3, 0x1DC0
    lui v0, 0x85
    addiu a0, s3, 0x1DD0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DDC(s3)
    lui v0, 0x85
    addiu a0, s3, 0x1DE0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DEC(s3)
    lui v0, 0x85
    addiu a0, s3, 0x1DF0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DFC(s3)
    jal CVector_Construct25
    addiu a0, s3, 0x1E00
    lui a1, 0x2F
    lui a2, 0x2F
    addiu a0, s3, 0x1E60
    addiu a1, a1, 0x6EB0
    addiu a2, a2, 0x6F40
    addiu a3, zero, 0x90
    jal __construct_array
    addiu t0, zero, 0xC
    jal CVector_Construct50
    addiu a0, s3, 0x2520
    jal CVector_Construct50
    addiu a0, s3, 0x25B0
    jal func_00253650
    addiu a0, s3, 0x2640
    lui v0, 0x85
    addiu v1, s3, 0x26C0
    addiu v0, v0, -0x5D40
    addiu a0, v1, 0x20
    jal func_001F94C0
    sw v0, 0x26EC(s3)
    jal func_003D9970
    addiu a0, s3, 0x2700
    jal CVector_Construct69
    addiu a0, s3, 0x2710
    jal func_00303F30
    addiu a0, s3, 0x2740
    addiu a0, s3, 0x27B0
    jal CVector_Construct61
    sw zero, 0x279C(s3)
    addiu a0, s3, 0x2810
    daddu a1, zero, zero
    jal CLCube_ConstructByKind
    daddu a2, zero, zero
    jal func_00253910
    addiu a0, s3, 0x2818
    jal func_003EB510
    addiu a0, s3, 0x2820
    jal func_003EBC30
    addiu a0, s3, 0x2830
    jal func_003ED2A0
    addiu a0, s3, 0x2A90
    jal CVector_Construct24
    addiu a0, s3, 0x2AB0
    lui a1, 0x25
    lui a2, 0x24
    addiu a0, s3, 0x2BD0
    addiu a1, a1, 0x39C0
    addiu a2, a2, 0x5CE0
    addiu a3, zero, 0x20
    jal __construct_array
    addiu t0, zero, 0x10
    addiu a0, s3, 0x2DD4
    jal func_003ED590
    sw zero, 0x2DD0(s3)
    jal func_00252860
    addiu a0, s3, 0x2DEC
    jal func_003EAC80
    addiu a0, s3, 0x2E70
    addiu s4, s3, 0x2E80
L002457C4:
    jal func_003EBA60
    daddu a0, s4, zero
    addiu s4, s4, 0xC
    addiu v0, s3, 0x2E98
    sltu v0, s4, v0
    bnez v0, L002457C4
    nop
    jal func_003EBBA0
    addiu a0, s3, 0x2EC0
    jal CVector_Construct70
    addiu a0, s3, 0x2ED0
    jal func_003ECB50
    addiu a0, s3, 0x2EF0
    jal func_003ECB50
    addiu a0, s3, 0x2F00
    jal func_004E2CF0
    addiu a0, s3, 0x2F14
    jal ClassLifeGaugeManage_Construct
    addiu a0, s3, 0x2F40
    jal func_003ECE70
    addiu a0, s3, 0x33B0
    addiu s4, s3, 0x33C0
L0024581C:
    jal func_003ECD40
    daddu a0, s4, zero
    addiu s4, s4, 0xC
    addiu a0, s3, 0x33E4
    sltu v0, s4, a0
    bnez v0, L0024581C
    nop
    jal func_003ED470
    nop
    sw zero, 0x33FC(s3)
    lui a1, 0x24
    lui a2, 0x24
    sw zero, 0x3408(s3)
    addiu a0, s3, 0x3410
    addiu a1, a1, 0x5C70
    addiu a2, a2, 0x5C10
    addiu a3, zero, 0x50
    addiu t0, zero, 0x2
    jal __construct_array
    sw zero, 0x340C(s3)
    jal func_003ED630
    addiu a0, s3, 0x34B0
    jal CVector_Construct72
    addiu a0, s3, 0x3500
    jal func_003EDBC0
    addiu a0, s3, 0x3520
    lw v0, -0x6C50(gp)
    daddu a0, s3, zero
    addiu a1, zero, 0x5
    sw v0, 0x0(s3)
    jal func_000E5580
    sw s3, -0x4EAC(gp)
    addiu a0, s3, 0x480
    jal func_000FE160
    daddu a1, s2, zero
    addiu a0, s3, 0x4AC
    jal func_000FE160
    daddu a1, s1, zero
    addiu a0, s3, 0x4D8
    jal func_000FE160
    daddu a1, s0, zero
    daddu a1, s5, zero
    jal func_000FE160
    addiu a0, s3, 0x504
    sw zero, 0x3A4(s3)
    addiu v1, zero, 0x1
    sw zero, 0x3AC(s3)
    addiu v0, zero, 0x2
    sw zero, 0x3A8(s3)
    addiu a0, s3, 0x440
    sw zero, 0x3B8(s3)
    sw zero, 0x3C4(s3)
    sb zero, 0x37C(s3)
    sb zero, 0x37E(s3)
    sb zero, 0x37F(s3)
    sb zero, 0x380(s3)
    sb zero, 0x381(s3)
    sb zero, 0x39F(s3)
    sb zero, 0x386(s3)
    sb v1, 0x387(s3)
    sb zero, 0x385(s3)
    sb zero, 0x388(s3)
    sb zero, 0x389(s3)
    sb zero, 0x38A(s3)
    sb zero, 0x38D(s3)
    sb zero, 0x391(s3)
    sb zero, 0x393(s3)
    sb zero, 0x394(s3)
    sb zero, 0x398(s3)
    sb zero, 0x399(s3)
    sb v1, 0x39D(s3)
    sb zero, 0x39E(s3)
    sb v1, 0x3A1(s3)
    sb zero, 0x39C(s3)
    sb zero, 0x3A0(s3)
    sw zero, 0x3CC(s3)
    sw zero, 0x3D0(s3)
    sw v0, 0x3C0(s3)
    sw zero, 0x3C8(s3)
    sw zero, 0x3DC(s3)
    sw zero, 0x424(s3)
    jal func_001F94C0
    sw zero, 0x428(s3)
    sw zero, 0x408(s3)
    daddu a0, zero, zero
    sw zero, 0x574(s3)
    addiu a1, zero, -0x1
    sw zero, 0x410(s3)
    sw zero, 0x570(s3)
    sw zero, 0x414(s3)
L00245984:
    sll v0, a0, 2
    addu v1, s3, v0
    addiu a0, a0, 0x1
    sw a1, 0x2E98(v1)
    slti v0, a0, 0x2
    sw a1, 0x2EA0(v1)
    sw a1, 0x2EA8(v1)
    sw a1, 0x2EB0(v1)
    bnez v0, L00245984
    sw a1, 0x2EB8(v1)
    sb zero, 0x396(s3)
    lui v1, 0x3F80
    sb zero, 0x397(s3)
    lui v0, 0x3F00
    sw zero, 0x56C(s3)
    addiu a0, s3, 0x1DF0
    sb zero, 0x37D(s3)
    sb zero, 0x390(s3)
    sw zero, 0x430(s3)
    sw zero, 0x55C(s3)
    sw a1, 0x3B4(s3)
    sw zero, 0x378(s3)
    sb zero, 0x38E(s3)
    sw zero, 0x1480(s3)
    sw v1, 0x1484(s3)
    sw zero, 0x1488(s3)
    sw zero, 0x1490(s3)
    sw v1, 0x1494(s3)
    sw zero, 0x1498(s3)
    sw zero, 0x1DE0(s3)
    sw zero, 0x1DE4(s3)
    sw zero, 0x1DE8(s3)
    sw zero, 0x14B0(s3)
    sw v1, 0x400(s3)
    jal func_001F94C0
    sw v0, 0x3F8(s3)
    sw zero, 0x418(s3)
    addiu a0, zero, 0x14C
    sw s3, 0xA50(s3)
    jal func_000D6BD0
    sw zero, 0x560(s3)
    beql v0, zero, L00245A3C
    sw v0, 0x564(s3)
    jal CNutsEvilMotion_Construct
    daddu a0, v0, zero
    sw v0, 0x564(s3)
L00245A3C:
    daddu a1, s2, zero
    lui v0, 0x3F80
    addiu a0, sp, 0xF0
    sw v0, 0x3E8(s3)
    sw zero, 0x3F0(s3)
    sw zero, 0x14B4(s3)
    jal func_000FE1A0
    sw zero, 0x410(s3)
    daddu a1, s1, zero
    jal func_000FE1A0
    addiu a0, sp, 0xC0
    daddu a1, s0, zero
    jal func_000FE1A0
    addiu a0, sp, 0x90
    daddu a0, s3, zero
    addiu a1, sp, 0xF0
    addiu a2, sp, 0xC0
    jal func_0024BB60
    addiu a3, sp, 0x90
    addiu a0, sp, 0x90
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC0
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF0
    jal func_000FD0C0
    addiu a1, zero, -0x1
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_0024BF30
    daddu a2, zero, zero
    beqz s3, L00245AC8
    daddu s0, s3, zero
    addiu s0, s3, 0x20
L00245AC8:
    lw v0, -0x51E8(gp)
    bnel v0, zero, L00245B20
    lw a0, -0x51E8(gp)
    lb v0, -0x5220(gp)
    bnez v0, L00245B10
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
    addiu a2, a2, 0xFA0
    addiu v0, zero, 0x1
    sb v0, -0x5220(gp)
L00245B10:
    lui v0, 0x88
    addiu v0, v0, -0x3840
    sw v0, -0x51E8(gp)
    lw a0, -0x51E8(gp)
L00245B20:
    daddu a2, s0, zero
    jal func_00109F00
    addiu a1, zero, 0x1
    lui a2, 0x7A
    addiu a0, sp, 0x80
    addiu a1, s3, 0x14C0
    jal func_000DB420
    addiu a2, a2, 0x7090
    lui v0, 0x85
    lui a2, 0x88
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sw v0, 0x8C(sp)
    addiu a1, s3, 0x460
    addiu a2, a2, 0xF30
    jal func_000DB420
    sw zero, 0x374(s3)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, zero, 0x30
    sw v1, 0x7C(sp)
    sw zero, 0x470(s3)
    sw v0, 0x474(s3)
    jal func_000D6BD0
    sw zero, 0x478(s3)
    beql v0, zero, L00245B9C
    sw v0, 0x424(s3)
    jal func_002F14C0
    daddu a0, v0, zero
    sw v0, 0x424(s3)
L00245B9C:
    sb zero, 0x392(s3)
    sb zero, 0x2F10(s3)
    sb zero, 0x2F11(s3)
    sb zero, 0x2F12(s3)
    jal func_0042D110
    sb zero, 0x2F13(s3)
    sw zero, 0x8(v0)
    lui v0, 0x88
    lw v1, -0x850(v0)
    addiu v0, zero, 0x46
    bnel v1, v0, L00245BEC
    daddu v0, s3, zero
    lui v0, 0x423C
    lui a2, 0x7C
    addiu a0, s3, 0x2F00
    addiu a1, zero, 0x1
    mtc1 v0, $f12
    jal func_003ECB70
    addiu a2, a2, 0x2DD0
    daddu v0, s3, zero
L00245BEC:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on
/* CEvilSonic_Construct was func_00245460 (address 0x00245460); evidence: analysis/naming/names.csv */
