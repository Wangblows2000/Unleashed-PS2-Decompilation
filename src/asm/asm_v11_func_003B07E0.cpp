/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00100740(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_00216E60(void);
extern "C" void func_00217220(void);
extern "C" void func_00217440(void);
extern "C" void func_00217920(void);
extern "C" void func_00218350(void);
extern "C" void func_002194A0(void);
extern "C" void func_00219E90(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void CVectorSq_Construct3(void);
extern "C" void func_003173C0(void);
extern "C" void func_00317410(void);
extern "C" void func_003432D0(void);
extern "C" void func_00343AC0(void);
extern "C" void func_00348790(void);
extern "C" void func_00348CD0(void);
extern "C" void func_00348F60(void);
extern "C" void func_003490D0(void);
extern "C" void func_003B0E40(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_003B07E0(void) {
    addiu sp, sp, -0x180
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    daddu s0, a1, zero
    lw v0, 0x50(a0)
    jal func_00216E60
    addiu a0, v0, 0x2C0
    beql v0, zero, L003B0E1C
    ld ra, 0x50(sp)
    bgez s0, L003B0824
    nop
    daddu s0, zero, zero
L003B0824:
    lui a1, 0x7F
    daddu a2, s0, zero
    addiu a0, sp, 0x60
    jal func_00681230
    addiu a1, a1, 0xEE8
    mtc1 zero, $f12
    addiu a0, sp, 0x178
    mov.s $f13, $f12
    jal CVectorSq_Construct3
    mov.s $f14, $f12
    addiu a0, sp, 0x148
    jal func_000DCC90
    addiu a1, sp, 0x60
    lw v0, 0x50(s1)
    addiu a0, sp, 0x168
    lw a1, 0x264(v0)
    jal func_003490D0
    addiu a2, sp, 0x148
    addiu a0, sp, 0x148
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7F
    addiu a0, sp, 0x168
    jal func_00100740
    addiu a1, a1, 0xEF0
    bnel v0, zero, L003B0A34
    lw s0, 0x50(s1)
    lw s0, 0x50(s1)
    jal func_00217220
    addiu a0, s0, 0x2C0
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    addiu a1, a1, 0xE50
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    addiu a1, a1, 0xE40
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    addiu a1, a1, 0xE90
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    addiu a1, a1, 0xEA0
    jal func_00218350
    daddu a2, zero, zero
    lw a0, 0x264(s0)
    beql a0, zero, L003B0904
    lw a0, -0x5028(gp)
    jal func_003432D0
    nop
    lw a0, -0x5028(gp)
L003B0904:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003B0958
    lui a2, 0x7F
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD0
    addiu a1, s0, 0x2C0
    addiu a2, a2, 0xE40
    addiu a3, a3, 0xEB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
    b L003B098C
    nop
L003B0958:
    lui a3, 0x7F
    addiu a0, sp, 0xC8
    addiu a1, s0, 0x2C0
    addiu a2, a2, 0xE40
    addiu a3, a3, 0xEB8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
L003B098C:
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    jal func_00217920
    addiu a1, a1, 0xE40
    lui v0, 0x76
    lw s0, 0x50(s1)
    lwc1 $f2, 0x17B8(v0)
    daddu s3, zero, zero
    lui v0, 0x76
    lwc1 $f1, 0x17BC(v0)
    swc1 $f2, 0xB8(sp)
    lui v0, 0x76
    lwc1 $f0, 0x17C0(v0)
    swc1 $f1, 0xBC(sp)
    b L003B0A18
    swc1 $f0, 0xC0(sp)
L003B09CC:
    jal func_00217440
    daddu a2, zero, zero
    bnel v0, zero, L003B0A18
    addiu s3, s3, 0x1
    addu v0, s2, sp
    lui a3, 0x7F
    lw a2, 0xB8(v0)
    addiu a1, s0, 0x2C0
    addiu a0, sp, 0xB0
    jal func_00219E90
    addiu a3, a3, 0xEC0
    addiu a0, sp, 0x178
    jal func_003173C0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0xB0
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    b L003B0BD0
    addiu a0, sp, 0x178
L003B0A18:
    sll s2, s3, 2
    addu v0, s2, sp
    lw a1, 0xB8(v0)
    bnel a1, zero, L003B09CC
    addiu a0, s0, 0x2C0
    b L003B0BCC
    nop
L003B0A34:
    jal func_00217220
    addiu a0, s0, 0x2C0
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    addiu a1, a1, 0xE50
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    addiu a1, a1, 0xE40
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    addiu a1, a1, 0xE90
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    addiu a1, a1, 0xEA0
    jal func_00218350
    daddu a2, zero, zero
    lw a0, 0x264(s0)
    beql a0, zero, L003B0AA4
    lw a0, -0x5028(gp)
    jal func_003432D0
    nop
    lw a0, -0x5028(gp)
L003B0AA4:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003B0AF8
    lui a2, 0x7F
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xA8
    addiu a1, s0, 0x2C0
    addiu a2, a2, 0xE50
    addiu a3, a3, 0xEB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    b L003B0B2C
    nop
L003B0AF8:
    lui a3, 0x7F
    addiu a0, sp, 0xA0
    addiu a1, s0, 0x2C0
    addiu a2, a2, 0xE50
    addiu a3, a3, 0xEB8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
L003B0B2C:
    lui a1, 0x7F
    addiu a0, s0, 0x2C0
    jal func_00217920
    addiu a1, a1, 0xE50
    lui v0, 0x76
    lw s0, 0x50(s1)
    lwc1 $f2, 0x17C8(v0)
    daddu s3, zero, zero
    lui v0, 0x76
    lwc1 $f1, 0x17CC(v0)
    swc1 $f2, 0x90(sp)
    lui v0, 0x76
    lwc1 $f0, 0x17D0(v0)
    swc1 $f1, 0x94(sp)
    b L003B0BB8
    swc1 $f0, 0x98(sp)
L003B0B6C:
    jal func_00217440
    daddu a2, zero, zero
    bnel v0, zero, L003B0BB8
    addiu s3, s3, 0x1
    addu v0, s2, sp
    lui a3, 0x7F
    lw a2, 0x90(v0)
    addiu a1, s0, 0x2C0
    addiu a0, sp, 0x88
    jal func_00219E90
    addiu a3, a3, 0xEC0
    addiu a0, sp, 0x178
    jal func_003173C0
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    b L003B0BCC
    nop
L003B0BB8:
    sll s2, s3, 2
    addu v0, s2, sp
    lw a1, 0x90(v0)
    bnel a1, zero, L003B0B6C
    addiu a0, s0, 0x2C0
L003B0BCC:
    addiu a0, sp, 0x178
L003B0BD0:
    jal func_00317410
    nop
    mov.s $f20, $f0
    addiu a0, sp, 0x138
    jal func_000DCC90
    addiu a1, sp, 0x60
    lui a1, 0x7F
    addiu a0, sp, 0x128
    jal func_000DCC90
    addiu a1, a1, 0xEF8
    lw v1, 0x50(s1)
    lui v0, 0x4380
    mov.s $f13, $f20
    addiu a1, sp, 0x138
    mtc1 v0, $f12
    addiu a2, sp, 0x128
    lw a0, 0x264(v1)
    jal func_00348790
    addiu a3, zero, 0x1
    addiu a0, sp, 0x128
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x138
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x50(s1)
    jal func_003B0E40
    addiu a1, sp, 0x60
    addiu a0, sp, 0x118
    jal func_000DCC90
    addiu a1, sp, 0x60
    lw v0, 0x50(s1)
    addiu a0, sp, 0x158
    lw a1, 0x264(v0)
    jal func_003490D0
    addiu a2, sp, 0x118
    addiu a0, sp, 0x118
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x158(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B0C80
    addiu a0, sp, 0x159
    lw a0, 0x160(sp)
L003B0C80:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0xF00
    beql v0, zero, L003B0D7C
    lw v0, -0x5368(gp)
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L003B0D1C
    addiu a0, sp, 0xE8
    addiu a0, sp, 0x108
    jal func_000DCC90
    addiu a1, sp, 0x60
    lw v0, 0x50(s1)
    lwc1 $f12, -0x63A8(gp)
    addiu a1, sp, 0x108
    lw a0, 0x264(v0)
    jal func_00348F60
    addiu a2, sp, 0x168
    addiu a0, sp, 0x108
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF8
    jal func_000DCC90
    addiu a1, sp, 0x60
    lw v0, 0x50(s1)
    lwc1 $f12, -0x63A4(gp)
    addiu a1, sp, 0xF8
    lw a0, 0x264(v0)
    jal func_00348CD0
    addiu a2, sp, 0x168
    addiu a0, sp, 0xF8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003B0D78
    nop
L003B0D1C:
    jal func_000DCC90
    addiu a1, sp, 0x60
    lw v0, 0x50(s1)
    lwc1 $f12, -0x63A0(gp)
    addiu a1, sp, 0xE8
    lw a0, 0x264(v0)
    jal func_00348F60
    addiu a2, sp, 0x168
    addiu a0, sp, 0xE8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD8
    jal func_000DCC90
    addiu a1, sp, 0x60
    lw v0, 0x50(s1)
    lwc1 $f12, -0x639C(gp)
    addiu a1, sp, 0xD8
    lw a0, 0x264(v0)
    jal func_00348CD0
    addiu a2, sp, 0x168
    addiu a0, sp, 0xD8
    jal func_000D2760
    addiu a1, zero, -0x1
L003B0D78:
    lw v0, -0x5368(gp)
L003B0D7C:
    bnel v0, zero, L003B0DD0
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L003B0DC0
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0xFB0
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L003B0DC0:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L003B0DD0:
    lw v0, 0x28(v0)
    xori v0, v0, 0x6
    sltiu v0, v0, 0x1
    beql v0, zero, L003B0DF8
    addiu a0, sp, 0x158
    lw v0, 0x50(s1)
    mtc1 zero, $f12
    jal func_00343AC0
    lw a0, 0x264(v0)
    addiu a0, sp, 0x158
L003B0DF8:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x168
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x178
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x50(sp)
L003B0E1C:
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x180
}
#pragma schedule on

