/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void DisplayerBase_Construct2(void);
extern "C" void func_000D2990(void);
extern "C" void NNTexList_Construct(void);
extern "C" void func_000FD090(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00216C70(void);
extern "C" void func_0031B570(void);
extern "C" void func_0039D8C0(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void CVector_Construct66(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a1, 0x0(a0)
    daddu s0, a0, zero
    lw v0, 0x0(a2)
    addiu a1, s0, 0x4
    sw v0, 0x4(a0)
    lw v1, 0x4(a2)
    beqz v1, L003A6EC0
    sw v1, 0x8(a0)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003A6EC0:
    lw v0, 0x8(a2)
    sw v0, 0x8(a1)
    lw v1, 0xC(a2)
    beqz v1, L003A6EE0
    sw v1, 0xC(a1)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003A6EE0:
    lui v0, 0x85
    addiu s1, s0, 0x90
    sw zero, 0x7C(s0)
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x50
    jal func_001F94C0
    sw v0, 0xEC(s0)
    lui v0, 0x85
    addiu a0, s1, 0x60
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6C(s1)
    jal func_000FD090
    addiu a0, s0, 0x198
    jal func_00216C70
    addiu a0, s0, 0x1C4
    jal func_000FD090
    addiu a0, s0, 0x1DC
    jal func_00216C70
    addiu a0, s0, 0x208
    jal func_000FD090
    addiu a0, s0, 0x220
    jal func_00216C70
    addiu a0, s0, 0x24C
    addiu a0, s0, 0x268
    jal func_000FD090
    sw zero, 0x264(s0)
    jal func_000FD090
    addiu a0, s0, 0x294
    jal func_00216C70
    addiu a0, s0, 0x2C0
    sw zero, 0x2D8(s0)
    addiu a0, s0, 0x2E4
    sw zero, 0x2DC(s0)
    jal func_000FD090
    sw zero, 0x2E0(s0)
    sw zero, 0x310(s0)
    addiu a0, s0, 0x320
    sw zero, 0x314(s0)
    sw zero, 0x318(s0)
    jal func_000FD090
    sw zero, 0x31C(s0)
    addiu a0, s0, 0x350
    jal func_000FD090
    sw zero, 0x34C(s0)
    jal func_000FD090
    addiu a0, s0, 0x37C
    jal func_00216C70
    addiu a0, s0, 0x3A8
    jal func_000FD090
    addiu a0, s0, 0x3C0
    jal func_00216C70
    addiu a0, s0, 0x3EC
    jal func_000FD090
    addiu a0, s0, 0x404
    jal func_00216C70
    addiu a0, s0, 0x430
    jal func_000FD090
    addiu a0, s0, 0x448
    jal func_00216C70
    addiu a0, s0, 0x474
    jal func_000FD090
    addiu a0, s0, 0x48C
    jal func_00216C70
    addiu a0, s0, 0x4B8
    jal func_000FD090
    addiu a0, s0, 0x4D0
    jal func_00216C70
    addiu a0, s0, 0x4FC
    addiu a0, s0, 0x518
    jal func_000FD090
    sw zero, 0x514(s0)
    jal func_000FD090
    addiu a0, s0, 0x544
    jal func_00216C70
    addiu a0, s0, 0x570
    addiu a0, s0, 0x58C
    jal func_000FD090
    sw zero, 0x588(s0)
    jal func_000FD090
    addiu a0, s0, 0x5B8
    jal func_00216C70
    addiu a0, s0, 0x5E4
    jal func_000FD090
    addiu a0, s0, 0x5FC
    jal func_00216C70
    addiu a0, s0, 0x628
    jal func_000FD090
    addiu a0, s0, 0x640
    jal func_00216C70
    addiu a0, s0, 0x66C
    jal func_000FD090
    addiu a0, s0, 0x684
    jal func_00216C70
    addiu a0, s0, 0x6B0
    addiu a0, s0, 0x6CC
    jal func_000FD090
    sw zero, 0x6C8(s0)
    jal func_000FD090
    addiu a0, s0, 0x6F8
    jal func_00216C70
    addiu a0, s0, 0x724
    addiu a0, s0, 0x740
    jal func_000FD090
    sw zero, 0x73C(s0)
    jal func_000FD090
    addiu a0, s0, 0x76C
    jal func_000FD090
    addiu a0, s0, 0x798
    jal func_00216C70
    addiu a0, s0, 0x7C4
    jal func_00216C70
    addiu a0, s0, 0x7DC
    jal func_00216C70
    addiu a0, s0, 0x7F4
    jal func_00216C70
    addiu a0, s0, 0x80C
    jal func_00216C70
    addiu a0, s0, 0x824
    jal func_00216C70
    addiu a0, s0, 0x83C
    jal func_00216C70
    addiu a0, s0, 0x854
    jal DisplayerBase_Construct2
    addiu a0, s0, 0x880
    jal DisplayerBase_Construct2
    addiu a0, s0, 0x8AC
    lui v0, 0x85
    addiu s2, s0, 0xA40
    sw zero, 0xA28(s0)
    addiu v0, v0, -0x5D40
    addiu a0, s2, 0x20
    jal func_001F94C0
    sw v0, 0xA6C(s0)
    addiu s1, s2, 0x40
    jal func_00216C70
    daddu a0, s1, zero
    jal func_00216C70
    addiu a0, s1, 0x18
    jal func_00216C70
    addiu a0, s1, 0x30
    jal func_00216C70
    addiu a0, s1, 0x48
    addiu s1, s2, 0xE4
    jal func_00216C70
    daddu a0, s1, zero
    jal func_00216C70
    addiu a0, s1, 0x18
    jal func_00216C70
    addiu a0, s1, 0x30
    jal func_00216C70
    addiu a0, s1, 0x48
    jal func_00216C70
    addiu a0, s2, 0x180
    jal func_0031B570
    addiu a0, s0, 0xBF4
    jal NNTexList_Construct
    addiu a0, s0, 0xD40
    jal NNTexList_Construct
    addiu a0, s0, 0xD58
    addiu v0, zero, -0x1
    daddu a0, s2, zero
    sw v0, 0x12CC(s0)
    daddu a1, zero, zero
    sh zero, 0x14(s0)
    addiu a2, zero, 0x1B0
    sh zero, 0x16(s0)
    lw v0, -0x5028(gp)
    sw zero, 0x17C(v0)
    sw zero, 0x180(v0)
    sw zero, 0x28(s0)
    sw zero, -0x4B2C(gp)
    sb zero, 0xBFC(s0)
    sw zero, 0xBF0(s0)
    jal func_0067ECC8
    sw zero, 0xBF8(s0)
    addiu v0, s0, 0xAB0
    addiu v1, s0, 0xA98
    sw v0, 0x874(s0)
    daddu a0, s0, zero
    sw v1, 0x870(s0)
    addiu v0, s0, 0xAC8
    sw v0, 0x878(s0)
    addiu v1, s0, 0xA80
    addiu v0, s0, 0xBC0
    sw v1, 0x86C(s0)
    jal func_0039D8C0
    sw v0, 0x87C(s0)
    addiu a0, s0, 0xC60
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x3
    addiu a0, s0, 0x18
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0xC
    addiu a0, s0, 0x2C
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x50
    addiu a0, s0, 0x80
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x10
    addiu a0, s0, 0x90
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0xD0
    addiu a0, s0, 0x160
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x24
    addiu a0, s0, 0x184
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x10
    addiu a0, s0, 0x194
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x4
    addiu a0, s0, 0x8D8
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x150
    addiu a0, s0, 0xD34
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0xC
    addiu a0, s0, 0x12C0
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0xC
    addiu a0, s0, 0xC18
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x10
    addiu a0, s0, 0xC28
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x10
    addiu a0, s0, 0xC38
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x10
    addiu v0, zero, -0x1
    lui a3, 0x76
    sw v0, 0xC50(s0)
    addiu a0, s0, 0x8AC
    sw v0, 0xC58(s0)
    addiu a2, zero, 0x2
    lw a1, 0x0(s0)
    addiu a3, a3, 0x1590
    jal func_000D2990
    addiu t0, zero, 0x64
    lw v0, -0x5368(gp)
    bnel v0, zero, L003A7330
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L003A7320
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
L003A7320:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L003A7330:
    lw v0, 0x28(v0)
    xori v0, v0, 0x4
    sltiu v0, v0, 0x1
    beql v0, zero, L003A7368
    lw a1, 0x0(s0)
    lw a1, 0x0(s0)
    lui a3, 0x76
    addiu a0, s0, 0x880
    addiu a2, zero, 0x10
    addiu a3, a3, 0x15A0
    jal func_000D2990
    addiu t0, zero, 0x64
    b L003A7384
    daddu v0, s0, zero
L003A7368:
    lui a3, 0x76
    addiu a0, s0, 0x880
    addiu a2, zero, 0xB
    addiu a3, a3, 0x15B0
    jal func_000D2990
    addiu t0, zero, 0x64
    daddu v0, s0, zero
L003A7384:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* CVector_Construct66 was func_003A6E80 (address 0x003A6E80); evidence: analysis/naming/names.csv */
