/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void HeapStack_Push(void);
extern "C" void HeapStack_Pop(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_001ED9C0(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216E60(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_00218C80(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003457F0(void);
extern "C" void func_00345A40(void);
extern "C" void func_00364F90(void);
extern "C" void func_003653E0(void);
extern "C" void func_003654E0(void);
extern "C" void func_00365570(void);
extern "C" void func_00367400(void);
extern "C" void func_0036A100(void);
extern "C" void func_0036D030(void);
extern "C" void func_0036D190(void);
extern "C" void func_00372800(void);
extern "C" void func_00372820(void);
extern "C" void func_003ADEE0(void);
extern "C" void func_003ADF30(void);
extern "C" void func_003ADFA0(void);
extern "C" void func_003AEBA0(void);
extern "C" void func_003AEBB0(void);
extern "C" void func_003B2F80(void);
extern "C" void func_003B2FE0(void);
extern "C" void func_003B3050(void);
extern "C" void Mainframe_PlayAnimation(void);
extern "C" void func_003E5D80(void);
extern "C" void func_00463370(void);
extern "C" void func_00467F20(void);
extern "C" void func_00467FB0(void);
extern "C" void func_00468040(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DB70(void);
extern "C" void func_0053A030(void);
extern "C" void func_0067ECC8(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003E8900(void) {
    addiu sp, sp, -0x1D0
    addiu v0, zero, 0x2
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0xBF0(a0)
    beq v1, v0, L003E8934
    daddu s0, a0, zero
    b L003E9CD0
    daddu v0, zero, zero
L003E8934:
    lhu v1, 0x14(s0)
    addiu v0, zero, 0x1524
    beq v1, v0, L003E9CB4
    addiu a0, zero, 0x1
    addiu v0, zero, 0x1520
    beql v1, v0, L003E9A08
    dsll32 v0, a0, 24
    addiu v0, zero, 0x14D8
    beql v1, v0, L003E92B8
    dsll32 v0, a0, 24
    addiu v0, zero, 0x14CD
    beql v1, v0, L003E9240
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1467
    beql v1, v0, L003E902C
    dsll32 v0, a0, 24
    addiu v0, zero, 0x145B
    beql v1, v0, L003E8F14
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1450
    beql v1, v0, L003E8E74
    dsll32 v0, a0, 24
    addiu v0, zero, 0x141C
    beql v1, v0, L003E8B24
    dsll32 v0, a0, 24
    addiu v0, zero, 0x141B
    beql v1, v0, L003E8AC4
    dsll32 v0, a0, 24
    beql v1, zero, L003E89B4
    lw a0, -0x5028(gp)
    b L003E9CCC
    sh zero, 0x14(s0)
L003E89B4:
    jal func_001ED9C0
    nop
    daddu a0, v0, zero
    jal func_00463370
    daddu a1, zero, zero
    jal func_003AEBB0
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_00372800
    daddu a2, zero, zero
    jal func_00364F90
    nop
    jal func_003653E0
    daddu a0, v0, zero
    addiu v1, zero, 0x7
    beql v0, v1, L003E90D4
    addiu a0, s0, 0x8D8
    jal func_00216E60
    addiu a0, s0, 0x3EC
    bnel v0, zero, L003E8CF8
    lui a1, 0x7F
    jal func_000FD610
    addiu a0, s0, 0x3C0
    beql v0, zero, L003E8A40
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x3C0
    beqz v0, L003E8A3C
    nop
    b L003E8A40
    daddiu v0, zero, 0x1
L003E8A3C:
    daddu v0, zero, zero
L003E8A40:
    bnel v0, zero, L003E8A64
    addiu a0, s0, 0x404
    addiu a0, s0, 0x3C0
    addiu a1, zero, 0x12AD
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu a0, s0, 0x404
L003E8A64:
    jal func_000FD610
    nop
    beql v0, zero, L003E8A90
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x404
    beqz v0, L003E8A8C
    nop
    b L003E8A90
    daddiu v0, zero, 0x1
L003E8A8C:
    daddu v0, zero, zero
L003E8A90:
    bnel v0, zero, L003E8ADC
    addiu a0, s0, 0x3C0
    addiu a0, s0, 0x404
    addiu a1, zero, 0x12A3
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    b L003E8AD8
    nop
L003E8AB8:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L003E8AC4:
    dsra32 v0, v0, 24
    bnez v0, L003E8AD8
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E8AD8:
    addiu a0, s0, 0x3C0
L003E8ADC:
    jal func_000FD610
    nop
    beql v0, zero, L003E8B08
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x3C0
    beqz v0, L003E8B04
    nop
    b L003E8B08
    daddiu v0, zero, 0x1
L003E8B04:
    daddu v0, zero, zero
L003E8B08:
    beql v0, zero, L003E8AB8
    addiu v0, zero, 0x141B
    b L003E8B3C
    addiu a0, s0, 0x404
L003E8B18:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L003E8B24:
    dsra32 v0, v0, 24
    bnez v0, L003E8B38
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E8B38:
    addiu a0, s0, 0x404
L003E8B3C:
    jal func_000FD610
    nop
    beql v0, zero, L003E8B68
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x404
    beqz v0, L003E8B64
    nop
    b L003E8B68
    daddiu v0, zero, 0x1
L003E8B64:
    daddu v0, zero, zero
L003E8B68:
    beql v0, zero, L003E8B18
    addiu v0, zero, 0x141C
    lw a0, 0xC(s0)
    jal LoadNcpFilesFromArchive
    addiu a1, s0, 0x3C0
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x4FF8
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x3EC
    jal func_00216F00
    addiu a0, s0, 0x3EC
    jal func_00217140
    addiu a0, s0, 0x3EC
    jal func_00217220
    addiu a0, s0, 0x3EC
    lw a0, 0xC(s0)
    jal LoadNcpFilesFromArchive
    addiu a1, s0, 0x404
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x4FE8
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x430
    jal func_00216F00
    addiu a0, s0, 0x430
    jal func_00217140
    addiu a0, s0, 0x430
    jal func_00217220
    addiu a0, s0, 0x430
    jal func_00364F90
    addiu s1, zero, 0xA
    jal func_003654E0
    daddu a0, v0, zero
    daddu v1, s1, zero
    beql v0, v1, L003E8CA8
    addiu s1, zero, 0xC
    addiu v1, zero, 0xB
    beql v0, v1, L003E8CA8
    addiu s1, zero, 0xD
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D40
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D60
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1A0
    addiu a1, s0, 0x430
    addiu a2, a2, 0x4D40
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A0(sp)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x198
    addiu a1, s0, 0x430
    addiu a2, a2, 0x4D60
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x198
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x198(sp)
L003E8CA8:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4D80
    addiu a2, a2, 0x4E50
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x7F
    lui a2, 0x7F
    daddu a3, s1, zero
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4D80
    jal func_00218A70
    addiu a2, a2, 0x4E60
    lui a1, 0x7F
    daddu a0, s0, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x4980
    b L003E8E08
    daddu a0, s0, zero
L003E8CF8:
    lui a2, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4D80
    jal func_00218C80
    addiu a2, a2, 0x4E50
    lbu a0, 0x8D8(s0)
    addiu v1, zero, 0xA
    dsll32 a0, a0, 30
    dsrl32 a0, a0, 31
    bne v0, v1, L003E8D2C
    andi a0, a0, 0xFF
    beqz a0, L003E8E04
    nop
L003E8D2C:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x4980
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4D80
    addiu a2, a2, 0x4E50
    jal func_00218A70
    addiu a3, zero, 0xA
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4D80
    addiu a2, a2, 0x4E60
    jal func_00218A70
    addiu a3, zero, 0xA
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D40
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D60
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x190
    addiu a1, s0, 0x430
    addiu a2, a2, 0x4D40
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x190(sp)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x188
    addiu a1, s0, 0x430
    addiu a2, a2, 0x4D60
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x188
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x188(sp)
L003E8E04:
    daddu a0, s0, zero
L003E8E08:
    jal func_00467F20
    daddu a1, zero, zero
    daddu a0, s0, zero
    jal func_00467FB0
    daddu a1, zero, zero
    daddu a0, s0, zero
    jal func_00468040
    addiu a1, zero, 0x3
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D40
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D60
    jal func_00364F90
    nop
    jal func_0036D030
    daddu a0, v0, zero
    jal func_003ADF30
    daddu a0, s0, zero
    b L003E8E8C
    daddu a0, s0, zero
L003E8E68:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L003E8E74:
    dsra32 v0, v0, 24
    bnez v0, L003E8E88
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E8E88:
    daddu a0, s0, zero
L003E8E8C:
    jal func_003ADEE0
    nop
    beql v0, zero, L003E8E68
    addiu v0, zero, 0x1450
    jal func_003ADFA0
    daddu a0, s0, zero
    jal func_00216E60
    addiu a0, s0, 0x474
    bnel v0, zero, L003E8FBC
    addiu a0, s0, 0x4B8
    jal func_000FD610
    addiu a0, s0, 0x448
    beql v0, zero, L003E8EE0
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x448
    beqz v0, L003E8EDC
    nop
    b L003E8EE0
    daddiu v0, zero, 0x1
L003E8EDC:
    daddu v0, zero, zero
L003E8EE0:
    bnel v0, zero, L003E8F2C
    addiu a0, s0, 0x448
    addiu a0, s0, 0x448
    addiu a1, zero, 0x12A5
    addiu a2, zero, 0x9
    addiu a3, zero, 0x1
    jal func_000FD460
    daddu t0, zero, zero
    b L003E8F28
    nop
L003E8F08:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L003E8F14:
    dsra32 v0, v0, 24
    bnez v0, L003E8F28
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E8F28:
    addiu a0, s0, 0x448
L003E8F2C:
    jal func_000FD610
    nop
    beql v0, zero, L003E8F58
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x448
    beqz v0, L003E8F54
    nop
    b L003E8F58
    daddiu v0, zero, 0x1
L003E8F54:
    daddu v0, zero, zero
L003E8F58:
    beql v0, zero, L003E8F08
    addiu v0, zero, 0x145B
    jal HeapStack_Push
    addiu a0, zero, 0x6
    lw a0, 0xC(s0)
    jal LoadNcpFilesFromArchive
    addiu a1, s0, 0x448
    jal HeapStack_Pop
    nop
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x5008
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x474
    jal func_00216F00
    addiu a0, s0, 0x474
    jal func_00217140
    addiu a0, s0, 0x474
    jal func_00217220
    addiu a0, s0, 0x474
    jal func_000FD190
    addiu a0, s0, 0x448
    addiu a0, s0, 0x4B8
L003E8FBC:
    jal func_00216E60
    nop
    bnez v0, L003E90D0
    nop
    jal func_000FD610
    addiu a0, s0, 0x48C
    beql v0, zero, L003E8FF8
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x48C
    beqz v0, L003E8FF4
    nop
    b L003E8FF8
    daddiu v0, zero, 0x1
L003E8FF4:
    daddu v0, zero, zero
L003E8FF8:
    bnel v0, zero, L003E9044
    addiu a0, s0, 0x48C
    addiu a0, s0, 0x48C
    addiu a1, zero, 0x12AC
    addiu a2, zero, 0x9
    addiu a3, zero, 0x1
    jal func_000FD460
    daddu t0, zero, zero
    b L003E9040
    nop
L003E9020:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L003E902C:
    dsra32 v0, v0, 24
    bnez v0, L003E9040
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E9040:
    addiu a0, s0, 0x48C
L003E9044:
    jal func_000FD610
    nop
    beql v0, zero, L003E9070
    daddu v0, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x48C
    beqz v0, L003E906C
    nop
    b L003E9070
    daddiu v0, zero, 0x1
L003E906C:
    daddu v0, zero, zero
L003E9070:
    beql v0, zero, L003E9020
    addiu v0, zero, 0x1467
    jal HeapStack_Push
    addiu a0, zero, 0x6
    lw a0, 0xC(s0)
    jal LoadNcpFilesFromArchive
    addiu a1, s0, 0x48C
    jal HeapStack_Pop
    nop
    lw a0, 0xC(s0)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0x5020
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x4B8
    jal func_00216F00
    addiu a0, s0, 0x4B8
    jal func_00217140
    addiu a0, s0, 0x4B8
    jal func_00217220
    addiu a0, s0, 0x4B8
    jal func_000FD190
    addiu a0, s0, 0x48C
L003E90D0:
    addiu a0, s0, 0x8D8
L003E90D4:
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x150
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0xB
    beq v0, v1, L003E9214
    nop
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0xA
    beq v0, v1, L003E9214
    nop
    lui a1, 0x7F
    addiu a0, s0, 0x570
    jal func_002178B0
    addiu a1, a1, 0x4BF8
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4F20
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x150
    addiu a1, s0, 0x430
    addiu a2, a2, 0x4F20
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x150(sp)
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    addiu v0, zero, 0x2
    beql v1, v0, L003E91F8
    lui a1, 0x7F
    addiu v0, zero, 0x1
    beql v1, v0, L003E91D4
    lui a1, 0x7F
    beql v1, zero, L003E91B0
    lui a1, 0x7F
    b L003E9214
    nop
L003E91B0:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4F40
    b L003E9214
    nop
L003E91D4:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4F50
    b L003E9214
    nop
L003E91F8:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4F60
L003E9214:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_00372800
    addiu a2, zero, 0x1
    b L003E9254
    nop
L003E9234:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L003E9240:
    dsra32 v0, v0, 24
    bnez v0, L003E9254
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E9254:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00372820
    addiu a1, zero, 0x1
    beql v0, zero, L003E9234
    addiu v0, zero, 0x14CD
    jal func_00364F90
    nop
    jal func_00367400
    daddu a0, v0, zero
    addiu v1, zero, 0x3
    bne v0, v1, L003E9340
    nop
    jal func_00216E60
    addiu a0, s0, 0x2C0
    bnez v0, L003E932C
    nop
    jal func_003B2F80
    daddu a0, s0, zero
    b L003E92D0
    daddu a0, s0, zero
L003E92AC:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L003E92B8:
    dsra32 v0, v0, 24
    bnez v0, L003E92CC
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E92CC:
    daddu a0, s0, zero
L003E92D0:
    jal func_003B2FE0
    nop
    beql v0, zero, L003E92AC
    addiu v0, zero, 0x14D8
    daddu a0, s0, zero
    jal func_003B3050
    addiu a1, s0, 0x294
    lw v0, 0x264(s0)
    bnel v0, zero, L003E931C
    lw a0, 0x264(s0)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beql v0, zero, L003E9318
    sw v0, 0x264(s0)
    lw a1, 0x0(s0)
    jal func_003457F0
    daddu a0, v0, zero
    sw v0, 0x264(s0)
L003E9318:
    lw a0, 0x264(s0)
L003E931C:
    jal func_00345A40
    addiu a1, s0, 0x268
    jal func_000FD190
    addiu a0, s0, 0x294
L003E932C:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036D190
    addiu a1, zero, 0x1
L003E9340:
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0xB
    bnel v0, v1, L003E9744
    addiu v1, zero, 0xA
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1C8
    addiu a1, s0, 0x474
    addiu a2, a2, 0x4E30
    addiu a3, a3, 0x4E18
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1C8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1C8(sp)
    lui a1, 0x7F
    addiu a0, s0, 0x474
    jal func_00217920
    addiu a1, a1, 0x4E30
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1C0
    addiu a1, s0, 0x474
    addiu a2, a2, 0x4E98
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1C0(sp)
    lui a1, 0x7F
    addiu a0, s0, 0x474
    jal func_00217920
    addiu a1, a1, 0x4E98
    daddu s1, zero, zero
L003E93F0:
    lui a1, 0x7F
    addiu a2, s1, 0x1
    addiu a0, sp, 0x120
    jal func_00681230
    addiu a1, a1, 0x4DF0
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s1, zero
    andi s2, v0, 0xFFFF
    b L003E9448
    daddu s3, zero, zero
L003E9424:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal func_00365570
    daddu a2, s3, zero
    bnez v0, L003E9454
    nop
    addiu s3, s3, 0x1
L003E9448:
    sltu v0, s3, s2
    bnez v0, L003E9424
    nop
L003E9454:
    lui a3, 0x7F
    addiu a0, sp, 0x1B8
    addiu a1, s0, 0x474
    addiu a2, sp, 0x120
    addiu a3, a3, 0x4F18
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1B8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1B8(sp)
    addiu a0, s0, 0x474
    jal func_00217920
    addiu a1, sp, 0x120
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x8
    bnez v0, L003E93F0
    nop
    daddu s4, zero, zero
L003E94A8:
    lui a1, 0x7F
    addiu a2, s4, 0x1
    addiu a0, sp, 0xE0
    jal func_00681230
    addiu a1, a1, 0x4DF0
    jal func_00364F90
    daddu s3, zero, zero
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s4, zero
    andi s1, v0, 0xFFFF
    b L003E9504
    daddu s2, zero, zero
L003E94DC:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, s4, zero
    jal func_00365570
    daddu a2, s2, zero
    beql v0, zero, L003E9504
    addiu s2, s2, 0x1
    b L003E9514
    daddiu v0, zero, 0x1
L003E9504:
    sltu v0, s2, s1
    bnez v0, L003E94DC
    nop
    daddu v0, zero, zero
L003E9514:
    beql v0, zero, L003E9524
    andi s1, s3, 0xFF
    daddiu s3, zero, 0x1
    andi s1, s3, 0xFF
L003E9524:
    lui a2, 0x7F
    addiu a0, s0, 0x474
    addiu a1, sp, 0xE0
    addiu a2, a2, 0x4E00
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x7F
    daddu a3, s1, zero
    addiu a0, s0, 0x474
    addiu a1, sp, 0xE0
    jal func_00218A70
    addiu a2, a2, 0x4E08
    addiu s4, s4, 0x1
    sltiu v0, s4, 0x8
    bnez v0, L003E94A8
    nop
    addiu v1, zero, 0x2
    lui v0, 0x76
    sw v1, 0x194(s0)
    daddu s1, zero, zero
    lwc1 $f2, 0x2178(v0)
    lui v1, 0x76
    lwc1 $f1, 0x217C(v1)
    lui v0, 0x76
    lwc1 $f0, 0x2180(v0)
    swc1 $f2, 0x178(sp)
    swc1 $f1, 0x17C(sp)
    b L003E9630
    swc1 $f0, 0x180(sp)
L003E9598:
    addiu a0, sp, 0x170
    addiu a1, s0, 0x4B8
    daddu a2, s2, zero
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x170(sp)
    addiu a0, s0, 0x4B8
    jal func_00217920
    daddu a1, s2, zero
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 a3, v0, 24
    lui a2, 0x7F
    dsra32 a3, a3, 24
    addiu a0, s0, 0x4B8
    daddu a1, s2, zero
    jal func_00218A70
    addiu a2, a2, 0x4BC8
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 a3, v0, 24
    lui a2, 0x7F
    dsra32 a3, a3, 24
    daddu a1, s2, zero
    addiu a0, s0, 0x4B8
    jal func_00218A70
    addiu a2, a2, 0x4EA0
    addiu s1, s1, 0x1
L003E9630:
    sll v0, s1, 2
    addu v0, v0, sp
    addiu v0, v0, 0x178
    lw s2, 0x0(v0)
    bnel s2, zero, L003E9598
    lui a3, 0x7F
    jal func_003AEBA0
    daddu a0, s0, zero
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4F20
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x148
    addiu a1, s0, 0x430
    addiu a2, a2, 0x4F20
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x148
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x148(sp)
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    addiu v0, zero, 0x2
    beql v1, v0, L003E9720
    lui a1, 0x7F
    addiu v0, zero, 0x1
    beql v1, v0, L003E96FC
    lui a1, 0x7F
    beql v1, zero, L003E96D8
    lui a1, 0x7F
    b L003E99DC
    nop
L003E96D8:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4FB8
    b L003E99DC
    nop
L003E96FC:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4FC0
    b L003E99DC
    nop
L003E9720:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4FC8
    b L003E99DC
    nop
L003E9744:
    bne v0, v1, L003E99DC
    nop
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1B0
    addiu a1, s0, 0x474
    addiu a2, a2, 0x4E30
    addiu a3, a3, 0x4E80
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1B0(sp)
    lui a1, 0x7F
    addiu a0, s0, 0x474
    jal func_00217920
    addiu a1, a1, 0x4E30
    daddu s1, zero, zero
L003E9798:
    lui a1, 0x7F
    addiu a2, s1, 0x1
    addiu a0, sp, 0x100
    jal func_00681230
    addiu a1, a1, 0x4EC0
    lui a3, 0x7F
    addiu a0, sp, 0x1A8
    addiu a1, s0, 0x474
    addiu a2, sp, 0x100
    addiu a3, a3, 0x4F18
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1A8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A8(sp)
    addiu a0, s0, 0x474
    jal func_00217920
    addiu a1, sp, 0x100
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x4
    bnez v0, L003E9798
    nop
    jal func_003E5D80
    daddu a0, s0, zero
    addiu v1, zero, 0x1
    lui v0, 0x76
    sw v1, 0x194(s0)
    daddu s1, zero, zero
    lwc1 $f2, 0x2178(v0)
    lui v1, 0x76
    lwc1 $f1, 0x217C(v1)
    lui v0, 0x76
    lwc1 $f0, 0x2180(v0)
    swc1 $f2, 0x160(sp)
    swc1 $f1, 0x164(sp)
    b L003E98D0
    swc1 $f0, 0x168(sp)
L003E9838:
    addiu a0, sp, 0x158
    addiu a1, s0, 0x4B8
    daddu a2, s2, zero
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x158
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x158(sp)
    addiu a0, s0, 0x4B8
    jal func_00217920
    daddu a1, s2, zero
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 a3, v0, 24
    lui a2, 0x7F
    dsra32 a3, a3, 24
    addiu a0, s0, 0x4B8
    daddu a1, s2, zero
    jal func_00218A70
    addiu a2, a2, 0x4BC8
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 a3, v0, 24
    lui a2, 0x7F
    dsra32 a3, a3, 24
    daddu a1, s2, zero
    addiu a0, s0, 0x4B8
    jal func_00218A70
    addiu a2, a2, 0x4EA0
    addiu s1, s1, 0x1
L003E98D0:
    sll v0, s1, 2
    addu v0, v0, sp
    addiu v0, v0, 0x160
    lw s2, 0x0(v0)
    bnel s2, zero, L003E9838
    lui a3, 0x7F
    jal func_003AEBA0
    daddu a0, s0, zero
    lui a1, 0x7F
    addiu a0, s0, 0x430
    jal func_00217920
    addiu a1, a1, 0x4F20
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x140
    addiu a1, s0, 0x430
    addiu a2, a2, 0x4F20
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x140(sp)
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    addiu v0, zero, 0x2
    beql v1, v0, L003E99C0
    lui a1, 0x7F
    addiu v0, zero, 0x1
    beql v1, v0, L003E999C
    lui a1, 0x7F
    beql v1, zero, L003E9978
    lui a1, 0x7F
    b L003E99DC
    nop
L003E9978:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4FB8
    b L003E99DC
    nop
L003E999C:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4FC0
    b L003E99DC
    nop
L003E99C0:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, s0, 0x430
    addiu a1, a1, 0x4F20
    addiu a2, a2, 0x4F30
    jal func_00218D20
    addiu a3, a3, 0x4FC8
L003E99DC:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_00372800
    addiu a2, zero, 0x1
    b L003E9A1C
    nop
L003E99FC:
    daddu a0, zero, zero
    sh v0, 0x14(s0)
    dsll32 v0, a0, 24
L003E9A08:
    dsra32 v0, v0, 24
    bnez v0, L003E9A1C
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E9A1C:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00372820
    addiu a1, zero, 0x1
    beql v0, zero, L003E99FC
    addiu v0, zero, 0x1520
    addiu v1, sp, 0xA0
    beqz v1, L003E9A60
    addiu v0, zero, 0x3C
L003E9A44:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L003E9A44
    nop
L003E9A60:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f1, 0x2278(v0)
    ld a0, 0x2270(v1)
    lui v0, 0x76
    sd a0, 0xA0(sp)
    lwc1 $f2, 0x2280(v0)
    lui v1, 0x76
    swc1 $f1, 0xA8(sp)
    lwc1 $f0, 0x2284(v1)
    lui v0, 0x76
    lwc1 $f1, 0x2288(v0)
    swc1 $f2, 0xAC(sp)
    lui v1, 0x76
    swc1 $f0, 0xB0(sp)
    lui v0, 0x76
    lwc1 $f0, 0x2290(v0)
    swc1 $f1, 0xB4(sp)
    lui v0, 0x76
    lwc1 $f1, 0x2294(v0)
    swc1 $f0, 0xB8(sp)
    lui v0, 0x76
    lwc1 $f0, 0x2298(v0)
    swc1 $f1, 0xBC(sp)
    lwc1 $f1, 0x22A0(v1)
    swc1 $f0, 0xC0(sp)
    lui v0, 0x76
    lwc1 $f0, 0x22A4(v0)
    swc1 $f1, 0xC4(sp)
    lui v1, 0x76
    lwc1 $f1, 0x22A8(v1)
    swc1 $f0, 0xC8(sp)
    lui v0, 0x76
    lwc1 $f0, 0x22B0(v0)
    swc1 $f1, 0xCC(sp)
    lui v1, 0x76
    lwc1 $f1, 0x22B4(v1)
    swc1 $f0, 0xD0(sp)
    lui v0, 0x76
    lwc1 $f0, 0x22B8(v0)
    swc1 $f1, 0xD4(sp)
    addiu v1, sp, 0x60
    addiu v0, zero, 0x3C
    beqz v1, L003E9B30
    swc1 $f0, 0xD8(sp)
L003E9B14:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L003E9B14
    nop
L003E9B30:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f1, 0x22C8(v0)
    ld a0, 0x22C0(v1)
    lui v0, 0x76
    sd a0, 0x60(sp)
    lwc1 $f2, 0x22D0(v0)
    lui v1, 0x76
    swc1 $f1, 0x68(sp)
    lwc1 $f0, 0x22D4(v1)
    lui v0, 0x76
    lwc1 $f1, 0x22D8(v0)
    swc1 $f2, 0x6C(sp)
    lui v1, 0x76
    swc1 $f0, 0x70(sp)
    lui v0, 0x76
    lwc1 $f0, 0x22E0(v0)
    swc1 $f1, 0x74(sp)
    lui v0, 0x76
    lwc1 $f1, 0x22E4(v0)
    swc1 $f0, 0x78(sp)
    lui v0, 0x76
    lwc1 $f0, 0x22E8(v0)
    swc1 $f1, 0x7C(sp)
    lwc1 $f1, 0x22F0(v1)
    swc1 $f0, 0x80(sp)
    lui v0, 0x76
    lwc1 $f0, 0x22F4(v0)
    swc1 $f1, 0x84(sp)
    lui v1, 0x76
    lwc1 $f1, 0x22F8(v1)
    swc1 $f0, 0x88(sp)
    lui v0, 0x76
    lwc1 $f0, 0x2300(v0)
    swc1 $f1, 0x8C(sp)
    lui v1, 0x76
    lwc1 $f1, 0x2304(v1)
    swc1 $f0, 0x90(sp)
    lui v0, 0x76
    lwc1 $f0, 0x2308(v0)
    swc1 $f1, 0x94(sp)
    swc1 $f0, 0x98(sp)
    lw v1, 0x924(s0)
    slti at, v1, 0xA
    beql at, zero, L003E9C0C
    lw v0, -0x6000(gp)
    sll v0, v1, 1
    daddu a0, s0, zero
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0xA0
    b L003E9C30
    lw s4, 0x90C(s0)
L003E9C0C:
    daddu a0, s0, zero
    subu v1, v1, v0
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x60
    lw s4, 0x90C(s0)
L003E9C30:
    addiu a0, s0, 0x930
    addiu a1, zero, -0x1
    jal func_0067ECC8
    addiu a2, zero, 0x78
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s4, zero
    andi s1, v0, 0xFFFF
    daddu s3, zero, zero
    b L003E9C98
    daddu s2, zero, zero
L003E9C64:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, s4, zero
    jal func_00365570
    daddu a2, s2, zero
    beql v0, zero, L003E9C98
    addiu s2, s2, 0x1
    sll v0, s3, 2
    addu v0, s0, v0
    addiu s3, s3, 0x1
    sw s2, 0x930(v0)
    addiu s2, s2, 0x1
L003E9C98:
    sltu v0, s2, s1
    bnez v0, L003E9C64
    nop
    sw s3, 0x92C(s0)
    addiu v0, zero, 0x1524
    daddu a0, zero, zero
    sh v0, 0x14(s0)
L003E9CB4:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnez v0, L003E99DC
    nop
    b L003E9CD0
    addiu v0, zero, 0x1
L003E9CCC:
    addiu v0, zero, 0x3
L003E9CD0:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1D0
}
#pragma schedule on

