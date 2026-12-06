/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void DisplayerBase_Construct2(void);
extern "C" void NNTexList_Construct(void);
extern "C" void func_000DA520(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FDA10(void);
extern "C" void CMessageManager_Construct(void);
extern "C" void func_00109F00(void);
extern "C" void func_001F7D60(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001FA490(void);
extern "C" void CGameObject3D_Construct(void);
extern "C" void func_0023AD20(void);
extern "C" void NNOptMotionObject_Construct(void);
extern "C" void func_0039C850(void);
extern "C" void func_0039C910(void);
extern "C" void func_0048C6C0(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void CSonicBossBattery_Construct(void) {
    addiu sp, sp, -0x290
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a2, zero
    swc1 $f21, 0x4(sp)
    daddu s0, a0, zero
    swc1 $f20, 0x0(sp)
    lw v0, -0x5298(gp)
    mov.s $f21, $f12
    bnez v0, L0048B5D0
    mov.s $f20, $f13
    lb v0, -0x5328(gp)
    bnez v0, L0048B5C4
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, -0x7EC0
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0048B5C4:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
L0048B5D0:
    lw a0, -0x5298(gp)
    jal func_000E5540
    addiu a1, zero, 0x7
    daddu a1, v0, zero
    jal CGameObject3D_Construct
    daddu a0, s0, zero
    lui v1, 0x86
    lui v0, 0x86
    addiu v1, v1, -0x54E0
    addiu v0, v0, -0x54B0
    sw v1, 0x1C(s0)
    addiu a0, s0, 0x60
    sw v0, 0x48(s0)
    sw s2, 0x50(s0)
    swc1 $f21, 0x54(s0)
    swc1 $f20, 0x58(s0)
    jal NNOptMotionObject_Construct
    sw zero, 0x5C(s0)
    jal NNTexList_Construct
    addiu a0, s0, 0x1B0
    addiu a0, s0, 0x1CC
    jal DisplayerBase_Construct2
    sw zero, 0x1C8(s0)
    lui a1, 0x7C
    addiu a0, s0, 0x200
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lui a1, 0x7C
    addiu a0, s0, 0x240
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lui a1, 0x7C
    addiu a0, s0, 0x280
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu v1, zero, -0x1
    lui v0, 0x85
    sw v1, 0x2C0(s0)
    addiu v0, v0, -0x5D40
    sw v1, 0x2EC(s0)
    addiu a0, s0, 0x3F0
    sw zero, 0x3C4(s0)
    jal func_001F94C0
    sw v0, 0x3FC(s0)
    addiu v0, zero, 0x1
    addiu a0, s0, 0x2C4
    sw v0, 0x420(s0)
    daddu a1, zero, zero
    addiu a2, zero, 0x14
    jal func_0067ECC8
    sb zero, 0x424(s0)
    addiu a0, s0, 0x2D8
    addiu a1, zero, 0x1
    jal func_0067ECC8
    addiu a2, zero, 0x14
    bnel s2, zero, L0048B82C
    addiu v0, zero, 0x1
    jal func_001F7D60
    daddu a0, s1, zero
    daddu s2, v0, zero
    daddu a1, zero, zero
    jal func_000FDA10
    daddu a0, s2, zero
    daddu a0, v0, zero
    jal func_000FDA10
    daddu a1, zero, zero
    lw t9, 0x60(s0)
    lw a1, 0x14(v0)
    lw t9, 0x10(t9)
    jalr ra, t9
    addiu a0, s0, 0x60
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    daddu a2, v0, zero
    addiu a0, s0, 0x1B0
    jal func_000DA520
    addiu a1, s0, 0x60
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    lw v0, 0x14(v0)
    addiu a0, s0, 0x60
    addiu a1, zero, 0x2
    daddu a3, zero, zero
    jal func_0039C850
    addiu a2, v0, 0x1
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    daddu a1, zero, zero
    lw s1, 0x18(v0)
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    daddu a1, zero, zero
    lw a2, 0x14(v0)
    daddu a3, s1, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    daddu a1, zero, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw s1, 0x18(v0)
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw a2, 0x14(v0)
    daddu a3, s1, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    addiu a1, zero, 0x1
    lui a1, 0x7C
    addiu a0, sp, 0x250
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x250
    jal func_001F9EC0
    addiu a1, zero, 0x4000
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x180
    sw v0, 0x18C(sp)
    lui v0, 0x3FC0
    sw zero, 0x180(sp)
    sw v0, 0x188(sp)
    jal func_001F9D70
    sw zero, 0x184(sp)
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x250
    jal func_001FA490
    sw v0, 0x18C(sp)
    daddu a0, s0, zero
    jal func_0048C6C0
    addiu a1, sp, 0x140
    b L0048BDC8
    daddu s1, s0, zero
L0048B82C:
    bnel s2, v0, L0048BA3C
    addiu v0, zero, 0x2
    jal func_001F7D60
    daddu a0, s1, zero
    daddu s1, v0, zero
    daddu a1, zero, zero
    jal func_000FDA10
    daddu a0, s1, zero
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw t9, 0x60(s0)
    lw a1, 0x14(v0)
    lw t9, 0x10(t9)
    jalr ra, t9
    addiu a0, s0, 0x60
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    daddu a2, v0, zero
    addiu a0, s0, 0x1B0
    jal func_000DA520
    addiu a1, s0, 0x60
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    lw v0, 0x14(v0)
    addiu a0, s0, 0x60
    addiu a1, zero, 0x4
    daddu a3, zero, zero
    jal func_0039C850
    addiu a2, v0, 0x2
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    lw s2, 0x18(v0)
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    lw a2, 0x14(v0)
    daddu a3, s2, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    daddu a1, zero, zero
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x3
    lw s2, 0x18(v0)
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x3
    lw a2, 0x14(v0)
    daddu a3, s2, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    addiu a1, zero, 0x1
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x4
    lw s2, 0x18(v0)
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x4
    lw a2, 0x14(v0)
    daddu a3, s2, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    addiu a1, zero, 0x2
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x5
    daddu a0, s1, zero
    lw s1, 0x18(v0)
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x5
    lw a2, 0x14(v0)
    daddu a3, s1, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    addiu a1, zero, 0x3
    lui a1, 0x7C
    addiu a0, sp, 0x210
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x210
    jal func_001F9EC0
    addiu a1, zero, 0x4000
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x130
    sw v0, 0x13C(sp)
    lui v0, 0x3FC0
    sw zero, 0x130(sp)
    sw v0, 0x138(sp)
    jal func_001F9D70
    sw zero, 0x134(sp)
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    jal func_001FA490
    sw v0, 0x13C(sp)
    daddu a0, s0, zero
    jal func_0048C6C0
    addiu a1, sp, 0xF0
    b L0048BDC4
    nop
L0048BA3C:
    bnel s2, v0, L0048BBBC
    addiu v0, zero, 0x3
    jal func_001F7D60
    daddu a0, s1, zero
    daddu s2, v0, zero
    daddu a1, zero, zero
    jal func_000FDA10
    daddu a0, s2, zero
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    lw t9, 0x60(s0)
    lw a1, 0x14(v0)
    lw t9, 0x10(t9)
    jalr ra, t9
    addiu a0, s0, 0x60
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    daddu a2, v0, zero
    addiu a0, s0, 0x1B0
    jal func_000DA520
    addiu a1, s0, 0x60
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    lw v0, 0x14(v0)
    addiu a0, s0, 0x60
    addiu a1, zero, 0x2
    daddu a3, zero, zero
    jal func_0039C850
    addiu a2, v0, 0x1
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0xF
    lw s1, 0x18(v0)
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0xF
    lw a2, 0x14(v0)
    daddu a3, s1, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    daddu a1, zero, zero
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x10
    lw s1, 0x18(v0)
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x10
    lw a2, 0x14(v0)
    daddu a3, s1, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    addiu a1, zero, 0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1D0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x1D0
    jal func_001F9EC0
    addiu a1, zero, 0x4000
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xE0
    sw v0, 0xEC(sp)
    lui v0, 0x3FC0
    sw zero, 0xE0(sp)
    sw v0, 0xE8(sp)
    jal func_001F9D70
    sw zero, 0xE4(sp)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    jal func_001FA490
    sw v0, 0xEC(sp)
    daddu a0, s0, zero
    jal func_0048C6C0
    addiu a1, sp, 0xA0
    b L0048BDC4
    nop
L0048BBBC:
    bne s2, v0, L0048BDC4
    nop
    jal func_001F7D60
    daddu a0, s1, zero
    daddu s1, v0, zero
    daddu a1, zero, zero
    jal func_000FDA10
    daddu a0, s1, zero
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    lw t9, 0x60(s0)
    lw a1, 0x14(v0)
    lw t9, 0x10(t9)
    jalr ra, t9
    addiu a0, s0, 0x60
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x1
    daddu a2, v0, zero
    addiu a0, s0, 0x1B0
    jal func_000DA520
    addiu a1, s0, 0x60
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    lw v0, 0x14(v0)
    addiu a0, s0, 0x60
    addiu a1, zero, 0x4
    daddu a3, zero, zero
    jal func_0039C850
    addiu a2, v0, 0x2
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x11
    lw s2, 0x18(v0)
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x11
    lw a2, 0x14(v0)
    daddu a3, s2, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    daddu a1, zero, zero
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x12
    lw s2, 0x18(v0)
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x12
    lw a2, 0x14(v0)
    daddu a3, s2, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    addiu a1, zero, 0x1
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x13
    lw s2, 0x18(v0)
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x13
    lw a2, 0x14(v0)
    daddu a3, s2, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    addiu a1, zero, 0x2
    daddu a0, s1, zero
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x14
    daddu a0, s1, zero
    lw s1, 0x18(v0)
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x14
    lw a2, 0x14(v0)
    daddu a3, s1, zero
    addiu a0, s0, 0x60
    jal func_0039C910
    addiu a1, zero, 0x3
    lui a1, 0x7C
    addiu a0, sp, 0x190
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x190
    jal func_001F9EC0
    addiu a1, zero, 0x4000
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    sw v0, 0x9C(sp)
    lui v0, 0x3FC0
    sw zero, 0x90(sp)
    sw v0, 0x98(sp)
    jal func_001F9D70
    sw zero, 0x94(sp)
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x190
    jal func_001FA490
    sw v0, 0x9C(sp)
    daddu a0, s0, zero
    jal func_0048C6C0
    addiu a1, sp, 0x50
L0048BDC4:
    daddu s1, s0, zero
L0048BDC8:
    beql s0, zero, L0048BDD8
    lw v0, -0x51E8(gp)
    addiu s1, s0, 0x20
    lw v0, -0x51E8(gp)
L0048BDD8:
    bnel v0, zero, L0048BE2C
    lw a0, -0x51E8(gp)
    lb v0, -0x5220(gp)
    bnez v0, L0048BE1C
    nop
    lui a0, 0x88
    jal CMessageManager_Construct
    addiu a0, a0, -0x3840
    lui a0, 0x88
    lui a1, 0x11
    lui a2, 0x8A
    addiu a0, a0, -0x3840
    addiu a1, a1, -0x62A0
    jal func_00539F80
    addiu a2, a2, -0x7EB0
    addiu v0, zero, 0x1
    sb v0, -0x5220(gp)
L0048BE1C:
    lui v0, 0x88
    addiu v0, v0, -0x3840
    sw v0, -0x51E8(gp)
    lw a0, -0x51E8(gp)
L0048BE2C:
    daddu a2, s1, zero
    jal func_00109F00
    addiu a1, zero, 0x1
    jal func_0023AD20
    daddu a0, s0, zero
    daddu v0, s0, zero
    ld ra, 0x40(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x290
}
#pragma schedule on
/* CSonicBossBattery_Construct was func_0048B550 (address 0x0048B550); evidence: analysis/naming/names.csv */
