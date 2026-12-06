/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void func_00118C60(void);
extern "C" void func_00118E10(void);
extern "C" void func_00135B70(void);
extern "C" void func_00139080(void);
extern "C" void func_001390A0(void);
extern "C" void SQFunctionProto_Construct(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0013FE70(void);
#pragma schedule off
extern "C" asm void func_00140FD0(void) {
    addiu sp, sp, -0x1A0
    lui v0, 0x100
    sd ra, 0x90(sp)
    ori v0, v0, 0x1
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, a3, zero
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    daddu a0, s2, zero
    addiu a1, sp, 0x17C
    sw v0, 0x130(sp)
    addiu a2, zero, 0x4
    sw v0, 0x128(sp)
    sw v0, 0x120(sp)
    sw zero, 0x134(sp)
    sw zero, 0x12C(sp)
    jalr ra, s1
    sw zero, 0x124(sp)
    addiu v1, zero, 0x4
    beql v0, v1, L0014105C
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L0014105C:
    bnel v0, zero, L0014106C
    lw v1, 0x17C(sp)
    b L00141090
    daddu v0, zero, zero
L0014106C:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L00141090
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L00141090:
    bnel v0, zero, L00141158
    daddu a0, s3, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001410D8
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001410D4
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001410D4:
    lw v1, 0x128(sp)
L001410D8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141114
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141110
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141110:
    lw v1, 0x130(sp)
L00141114:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014114C
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014114C:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141158:
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_0013FE70
    addiu a3, sp, 0x130
    bnel v0, zero, L00141230
    daddu a0, s3, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001411B0
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001411AC
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001411AC:
    lw v1, 0x128(sp)
L001411B0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001411EC
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001411E8
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001411E8:
    lw v1, 0x130(sp)
L001411EC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141224
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141224:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141230:
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_0013FE70
    addiu a3, sp, 0x128
    bnel v0, zero, L00141308
    daddu a0, s2, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141288
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141284
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141284:
    lw v1, 0x128(sp)
L00141288:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001412C4
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001412C0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001412C0:
    lw v1, 0x130(sp)
L001412C4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001412FC
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001412FC:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141308:
    addiu a1, sp, 0x178
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00141334
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00141334:
    bnel v0, zero, L00141344
    lw v1, 0x178(sp)
    b L00141368
    daddu v0, zero, zero
L00141344:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L00141368
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L00141368:
    bnel v0, zero, L00141430
    daddu a0, s2, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001413B0
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001413AC
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001413AC:
    lw v1, 0x128(sp)
L001413B0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001413EC
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001413E8
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001413E8:
    lw v1, 0x130(sp)
L001413EC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141424
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141424:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141430:
    addiu a1, sp, 0x19C
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L0014145C
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L0014145C:
    bnel v0, zero, L00141524
    daddu a0, s2, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001414A4
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001414A0
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001414A0:
    lw v1, 0x128(sp)
L001414A4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001414E0
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001414DC
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001414DC:
    lw v1, 0x130(sp)
L001414E0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141518
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141518:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141524:
    addiu a1, sp, 0x198
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00141550
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00141550:
    bnel v0, zero, L00141618
    daddu a0, s2, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141598
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141594
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141594:
    lw v1, 0x128(sp)
L00141598:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001415D4
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001415D0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001415D0:
    lw v1, 0x130(sp)
L001415D4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014160C
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014160C:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141618:
    addiu a1, sp, 0x194
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00141644
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00141644:
    bnel v0, zero, L0014170C
    daddu a0, s2, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014168C
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141688
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141688:
    lw v1, 0x128(sp)
L0014168C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001416C8
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001416C4
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001416C4:
    lw v1, 0x130(sp)
L001416C8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141700
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141700:
    daddu v0, zero, zero
    b L001440EC
    nop
L0014170C:
    addiu a1, sp, 0x190
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00141738
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00141738:
    bnel v0, zero, L00141800
    daddu a0, s2, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141780
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014177C
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014177C:
    lw v1, 0x128(sp)
L00141780:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001417BC
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001417B8
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001417B8:
    lw v1, 0x130(sp)
L001417BC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001417F4
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001417F4:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141800:
    addiu a1, sp, 0x18C
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L0014182C
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L0014182C:
    bnel v0, zero, L001418F4
    daddu a0, s2, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141874
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141870
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141870:
    lw v1, 0x128(sp)
L00141874:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001418B0
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001418AC
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001418AC:
    lw v1, 0x130(sp)
L001418B0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001418E8
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001418E8:
    daddu v0, zero, zero
    b L001440EC
    nop
L001418F4:
    addiu a1, sp, 0x188
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00141920
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00141920:
    bnel v0, zero, L001419E8
    daddu a0, s2, zero
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141968
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141964
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141964:
    lw v1, 0x128(sp)
L00141968:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001419A4
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001419A0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001419A0:
    lw v1, 0x130(sp)
L001419A4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001419DC
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001419DC:
    daddu v0, zero, zero
    b L001440EC
    nop
L001419E8:
    addiu a1, sp, 0x184
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00141A14
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00141A14:
    bnel v0, zero, L00141ADC
    lw v0, 0x190(sp)
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141A5C
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141A58
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141A58:
    lw v1, 0x128(sp)
L00141A5C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141A98
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141A94
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141A94:
    lw v1, 0x130(sp)
L00141A98:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141AD0
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141AD0:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141ADC:
    lw fp, 0x18C(sp)
    lw s5, 0x194(sp)
    sq v0, 0xC0(sp)
    lw v0, 0x184(sp)
    sll v1, fp, 3
    lw s4, 0x19C(sp)
    lw s7, 0x188(sp)
    sq v0, 0xB0(sp)
    lw v0, 0x198(sp)
    sq v0, 0xA0(sp)
    lq v0, 0xC0(sp)
    addu a0, v0, s5
    sll v0, a0, 2
    addu a1, v0, a0
    lq v0, 0xA0(sp)
    sll a1, a1, 2
    sll a0, v0, 3
    sll v0, s4, 3
    addu a1, a1, v0
    addiu v0, s7, -0x1
    addiu a1, a1, 0x60
    sll v0, v0, 3
    addu a1, a1, v0
    lq v0, 0xB0(sp)
    addu a0, a1, a0
    sll v0, v0, 3
    addu v0, a0, v0
    jal func_0013EAD0
    addu a0, v0, v1
    daddu s0, v0, zero
    addiu a0, zero, 0x60
    jal func_0010B540
    daddu a1, s0, zero
    beql v0, zero, L00141B74
    sll v0, s7, 3
    jal SQFunctionProto_Construct
    daddu a0, v0, zero
    sll v0, s7, 3
L00141B74:
    sw s7, 0x54(s0)
    addu v0, s0, v0
    sll t0, s4, 3
    addiu v1, v0, 0x58
    lq v0, 0xA0(sp)
    sw v1, 0x38(s0)
    sw s4, 0x34(s0)
    sll v1, fp, 3
    sll a2, v0, 3
    lw a3, 0x38(s0)
    lq v0, 0xB0(sp)
    daddu s4, zero, zero
    sll a1, v0, 3
    sll v0, s5, 2
    addu v0, v0, s5
    sll a0, v0, 2
    addu v0, a3, t0
    sw v0, 0x40(s0)
    lq v0, 0xA0(sp)
    sw v0, 0x3C(s0)
    lw v0, 0x40(s0)
    addu v0, v0, a2
    sw v0, 0x48(s0)
    lq v0, 0xB0(sp)
    sw v0, 0x44(s0)
    lw v0, 0x48(s0)
    addu v0, v0, a1
    sw v0, 0x50(s0)
    sw s5, 0x4C(s0)
    lw v0, 0x50(s0)
    addu v0, v0, a0
    sw v0, 0x30(s0)
    sw fp, 0x2C(s0)
    lw v0, 0x30(s0)
    addu v0, v0, v1
    sw v0, 0x28(s0)
    lq v0, 0xC0(sp)
    b L00141C34
    sw v0, 0x24(s0)
L00141C10:
    sll v1, s4, 3
    addiu a0, zero, 0x8
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00141C34
    addiu s4, s4, 0x1
    jal func_00118E10
    daddu a0, v0, zero
    addiu s4, s4, 0x1
L00141C34:
    lw v0, 0x34(s0)
    slt v0, s4, v0
    bnel v0, zero, L00141C10
    lw v0, 0x38(s0)
    b L00141C70
    daddu s4, zero, zero
L00141C4C:
    sll v1, s4, 3
    addiu a0, zero, 0x8
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00141C70
    addiu s4, s4, 0x1
    jal func_00118E10
    daddu a0, v0, zero
    addiu s4, s4, 0x1
L00141C70:
    lw v0, 0x3C(s0)
    slt v0, s4, v0
    bnel v0, zero, L00141C4C
    lw v0, 0x40(s0)
    b L00141CAC
    daddu s4, zero, zero
L00141C88:
    sll v1, s4, 3
    addiu a0, zero, 0x8
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00141CAC
    addiu s4, s4, 0x1
    jal func_00118E10
    daddu a0, v0, zero
    addiu s4, s4, 0x1
L00141CAC:
    lw v0, 0x44(s0)
    slt v0, s4, v0
    bnel v0, zero, L00141C88
    lw v0, 0x48(s0)
    b L00141CF0
    daddu s4, zero, zero
L00141CC4:
    lw v0, 0x50(s0)
    addu v1, v1, s4
    addiu a0, zero, 0x14
    sll v1, v1, 2
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00141CF0
    addiu s4, s4, 0x1
    jal func_001390A0
    daddu a0, v0, zero
    addiu s4, s4, 0x1
L00141CF0:
    lw v0, 0x4C(s0)
    slt v0, s4, v0
    bnel v0, zero, L00141CC4
    sll v1, s4, 2
    b L00141D34
    daddu s4, zero, zero
L00141D08:
    lw v0, 0x28(s0)
    addu v1, v1, s4
    addiu a0, zero, 0x14
    sll v1, v1, 2
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00141D34
    addiu s4, s4, 0x1
    jal func_00139080
    daddu a0, v0, zero
    addiu s4, s4, 0x1
L00141D34:
    lw v0, 0x24(s0)
    slt v0, s4, v0
    bnel v0, zero, L00141D08
    sll v1, s4, 2
    lui v0, 0x800
    sw s0, 0x11C(sp)
    ori v1, v0, 0x2000
    and v0, v1, v0
    beqz v0, L00141D68
    sw v1, 0x118(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L00141D68:
    lwc1 $f1, 0x10(s0)
    lw a0, 0xC(s0)
    lwc1 $f0, 0x134(sp)
    lui v0, 0x800
    swc1 $f1, 0x174(sp)
    swc1 $f0, 0x10(s0)
    lw v1, 0x130(sp)
    and v0, v1, v0
    beqz v0, L00141DA0
    sw v1, 0xC(s0)
    lw v1, 0x10(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00141DA0:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00141DD8
    lwc1 $f1, 0x18(s0)
    lw a0, 0x174(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00141DD4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141DD4:
    lwc1 $f1, 0x18(s0)
L00141DD8:
    lw a0, 0x14(s0)
    lwc1 $f0, 0x12C(sp)
    lui v0, 0x800
    swc1 $f1, 0x170(sp)
    swc1 $f0, 0x18(s0)
    lw v1, 0x128(sp)
    and v0, v1, v0
    beqz v0, L00141E0C
    sw v1, 0x14(s0)
    lw v1, 0x18(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00141E0C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00141E44
    daddu a0, s2, zero
    lw a0, 0x170(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00141E40
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141E40:
    daddu a0, s2, zero
L00141E44:
    addiu a1, sp, 0x16C
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00141E70
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00141E70:
    bnel v0, zero, L00141E80
    lw v1, 0x16C(sp)
    b L00141EA4
    daddu v0, zero, zero
L00141E80:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L00141EA4
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L00141EA4:
    bnel v0, zero, L0014212C
    daddu s4, zero, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141EE8
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00141EE4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141EE4:
    lw v1, 0x120(sp)
L00141EE8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141F24
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141F20
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141F20:
    lw v1, 0x128(sp)
L00141F24:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141F60
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141F5C
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141F5C:
    lw v1, 0x130(sp)
L00141F60:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00141F98
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141F98:
    daddu v0, zero, zero
    b L001440EC
    nop
L00141FA4:
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_0013FE70
    addiu a3, sp, 0x120
    bnel v0, zero, L001420B4
    lw v1, 0x38(s0)
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00141FF8
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00141FF4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00141FF4:
    lw v1, 0x120(sp)
L00141FF8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142034
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142030
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142030:
    lw v1, 0x128(sp)
L00142034:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142070
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014206C
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014206C:
    lw v1, 0x130(sp)
L00142070:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001420A8
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001420A8:
    daddu v0, zero, zero
    b L001440EC
    nop
L001420B4:
    sll a0, s4, 3
    lwc1 $f0, 0x124(sp)
    lui v0, 0x800
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, 0x120(sp)
    swc1 $f1, 0x168(sp)
    and v0, v1, v0
    beqz v0, L001420F4
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001420F4:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014212C
    addiu s4, s4, 0x1
    lw a0, 0x168(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00142128
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142128:
    addiu s4, s4, 0x1
L0014212C:
    lw v0, 0x19C(sp)
    slt v0, s4, v0
    bnel v0, zero, L00141FA4
    daddu a0, s3, zero
    daddu a0, s2, zero
    addiu a1, sp, 0x164
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L0014216C
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L0014216C:
    bnel v0, zero, L0014217C
    lw v1, 0x164(sp)
    b L001421A0
    daddu v0, zero, zero
L0014217C:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L001421A0
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L001421A0:
    bnel v0, zero, L00142428
    daddu s4, zero, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001421E4
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001421E0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001421E0:
    lw v1, 0x120(sp)
L001421E4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142220
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014221C
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014221C:
    lw v1, 0x128(sp)
L00142220:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014225C
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142258
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142258:
    lw v1, 0x130(sp)
L0014225C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142294
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142294:
    daddu v0, zero, zero
    b L001440EC
    nop
L001422A0:
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_0013FE70
    addiu a3, sp, 0x120
    bnel v0, zero, L001423B0
    lw v1, 0x40(s0)
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001422F4
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001422F0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001422F0:
    lw v1, 0x120(sp)
L001422F4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142330
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014232C
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014232C:
    lw v1, 0x128(sp)
L00142330:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014236C
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142368
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142368:
    lw v1, 0x130(sp)
L0014236C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001423A4
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001423A4:
    daddu v0, zero, zero
    b L001440EC
    nop
L001423B0:
    sll a0, s4, 3
    lwc1 $f0, 0x124(sp)
    lui v0, 0x800
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, 0x120(sp)
    swc1 $f1, 0x160(sp)
    and v0, v1, v0
    beqz v0, L001423F0
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001423F0:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00142428
    addiu s4, s4, 0x1
    lw a0, 0x160(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00142424
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142424:
    addiu s4, s4, 0x1
L00142428:
    lw v0, 0x198(sp)
    slt v0, s4, v0
    bnel v0, zero, L001422A0
    daddu a0, s3, zero
    daddu a0, s2, zero
    addiu a1, sp, 0x15C
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00142468
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00142468:
    bnel v0, zero, L00142478
    lw v1, 0x15C(sp)
    b L0014249C
    daddu v0, zero, zero
L00142478:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L0014249C
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L0014249C:
    bnel v0, zero, L00142B84
    daddu s5, zero, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001424E0
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001424DC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001424DC:
    lw v1, 0x120(sp)
L001424E0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014251C
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142518
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142518:
    lw v1, 0x128(sp)
L0014251C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142558
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142554
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142554:
    lw v1, 0x130(sp)
L00142558:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142590
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142590:
    daddu v0, zero, zero
    b L001440EC
    nop
L0014259C:
    daddu a0, s2, zero
    ori v0, v0, 0x1
    addiu a1, sp, 0x180
    sw v0, 0x110(sp)
    addiu a2, zero, 0x4
    jalr ra, s1
    sw zero, 0x114(sp)
    addiu v1, zero, 0x4
    beql v0, v1, L001425D8
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L001425D8:
    bnel v0, zero, L00142714
    daddu a0, s3, zero
    lw v1, 0x110(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142620
    lw v1, 0x118(sp)
    lw v1, 0x114(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014261C
    sw v0, 0x4(v1)
    lw a0, 0x114(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014261C:
    lw v1, 0x118(sp)
L00142620:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142658
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00142654
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142654:
    lw v1, 0x120(sp)
L00142658:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142694
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142690
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142690:
    lw v1, 0x128(sp)
L00142694:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001426D0
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001426CC
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001426CC:
    lw v1, 0x130(sp)
L001426D0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142708
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142708:
    daddu v0, zero, zero
    b L001440EC
    nop
L00142714:
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_0013FE70
    addiu a3, sp, 0x120
    bnel v0, zero, L00142860
    daddu a0, s3, zero
    lw v1, 0x110(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014276C
    lw v1, 0x118(sp)
    lw v1, 0x114(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142768
    sw v0, 0x4(v1)
    lw a0, 0x114(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142768:
    lw v1, 0x118(sp)
L0014276C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001427A4
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001427A0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001427A0:
    lw v1, 0x120(sp)
L001427A4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001427E0
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001427DC
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001427DC:
    lw v1, 0x128(sp)
L001427E0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014281C
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142818
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142818:
    lw v1, 0x130(sp)
L0014281C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142854
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142854:
    daddu v0, zero, zero
    b L001440EC
    nop
L00142860:
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_0013FE70
    addiu a3, sp, 0x110
    bnel v0, zero, L001429AC
    lw s7, 0x180(sp)
    lw v1, 0x110(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001428B8
    lw v1, 0x118(sp)
    lw v1, 0x114(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001428B4
    sw v0, 0x4(v1)
    lw a0, 0x114(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001428B4:
    lw v1, 0x118(sp)
L001428B8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001428F0
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001428EC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001428EC:
    lw v1, 0x120(sp)
L001428F0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014292C
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142928
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142928:
    lw v1, 0x128(sp)
L0014292C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142968
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142964
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142964:
    lw v1, 0x130(sp)
L00142968:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001429A0
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001429A0:
    daddu v0, zero, zero
    b L001440EC
    nop
L001429AC:
    addiu a0, sp, 0xD4
    jal func_00118E10
    addiu s4, sp, 0xD0
    jal func_00118E10
    addiu a0, sp, 0xDC
    addiu a0, sp, 0xD4
    jal func_00118C60
    addiu a1, sp, 0x110
    addiu a0, s4, 0xC
    jal func_00118C60
    addiu a1, sp, 0x120
    sw s7, 0xD0(sp)
    sll v0, s5, 2
    lw v1, 0x50(s0)
    addu v0, v0, s5
    sll a0, v0, 2
    lui v0, 0x800
    addu s4, v1, a0
    sw s7, 0x0(s4)
    lwc1 $f1, 0x8(s4)
    lw a0, 0x4(s4)
    lwc1 $f0, 0xD8(sp)
    swc1 $f1, 0x140(sp)
    swc1 $f0, 0x8(s4)
    lw v1, 0xD4(sp)
    and v0, v1, v0
    beqz v0, L00142A2C
    sw v1, 0x4(s4)
    lw v1, 0x8(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00142A2C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00142A64
    lwc1 $f1, 0x10(s4)
    lw a0, 0x140(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00142A60
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142A60:
    lwc1 $f1, 0x10(s4)
L00142A64:
    lw a0, 0xC(s4)
    lwc1 $f0, 0xE0(sp)
    lui v0, 0x800
    swc1 $f1, 0x13C(sp)
    swc1 $f0, 0x10(s4)
    lw v1, 0xDC(sp)
    and v0, v1, v0
    beqz v0, L00142A98
    sw v1, 0xC(s4)
    lw v1, 0x10(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00142A98:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00142AD0
    lw v1, 0xDC(sp)
    lw a0, 0x13C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00142ACC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142ACC:
    lw v1, 0xDC(sp)
L00142AD0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142B0C
    lw v1, 0xD4(sp)
    lw v1, 0xE0(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142B08
    sw v0, 0x4(v1)
    lw a0, 0xE0(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142B08:
    lw v1, 0xD4(sp)
L00142B0C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142B48
    lw v1, 0x110(sp)
    lw v1, 0xD8(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142B44
    sw v0, 0x4(v1)
    lw a0, 0xD8(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142B44:
    lw v1, 0x110(sp)
L00142B48:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142B84
    addiu s5, s5, 0x1
    lw v1, 0x114(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142B80
    sw v0, 0x4(v1)
    lw a0, 0x114(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142B80:
    addiu s5, s5, 0x1
L00142B84:
    lw v0, 0x194(sp)
    slt v0, s5, v0
    bnel v0, zero, L0014259C
    lui v0, 0x100
    daddu a0, s2, zero
    addiu a1, sp, 0x158
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00142BC4
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00142BC4:
    bnel v0, zero, L00142BD4
    lw v1, 0x158(sp)
    b L00142BF8
    daddu v0, zero, zero
L00142BD4:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L00142BF8
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L00142BF8:
    bnel v0, zero, L00143368
    daddu s5, zero, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142C3C
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00142C38
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142C38:
    lw v1, 0x120(sp)
L00142C3C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142C78
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142C74
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142C74:
    lw v1, 0x128(sp)
L00142C78:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142CB4
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142CB0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142CB0:
    lw v1, 0x130(sp)
L00142CB4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142CEC
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142CEC:
    daddu v0, zero, zero
    b L001440EC
    nop
L00142CF8:
    daddu a0, s3, zero
    ori v0, v0, 0x1
    daddu a1, s2, zero
    sw v0, 0xF0(sp)
    daddu a2, s1, zero
    addiu a3, sp, 0xF0
    sw zero, 0xF4(sp)
    sw zero, 0xF8(sp)
    jal func_0013FE70
    sw zero, 0xFC(sp)
    bnel v0, zero, L00142E5C
    daddu a0, s2, zero
    lw v1, 0xF0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142D68
    lw v1, 0x118(sp)
    lw v1, 0xF4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142D64
    sw v0, 0x4(v1)
    lw a0, 0xF4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142D64:
    lw v1, 0x118(sp)
L00142D68:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142DA0
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00142D9C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142D9C:
    lw v1, 0x120(sp)
L00142DA0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142DDC
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142DD8
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142DD8:
    lw v1, 0x128(sp)
L00142DDC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142E18
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142E14
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142E14:
    lw v1, 0x130(sp)
L00142E18:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142E50
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142E50:
    daddu v0, zero, zero
    b L001440EC
    nop
L00142E5C:
    addiu a1, sp, 0x100
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00142E88
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00142E88:
    bnel v0, zero, L00142FC4
    daddu a0, s2, zero
    lw v1, 0xF0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142ED0
    lw v1, 0x118(sp)
    lw v1, 0xF4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142ECC
    sw v0, 0x4(v1)
    lw a0, 0xF4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142ECC:
    lw v1, 0x118(sp)
L00142ED0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142F08
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00142F04
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142F04:
    lw v1, 0x120(sp)
L00142F08:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142F44
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142F40
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142F40:
    lw v1, 0x128(sp)
L00142F44:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00142F80
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142F7C
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142F7C:
    lw v1, 0x130(sp)
L00142F80:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00142FB8
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00142FB8:
    daddu v0, zero, zero
    b L001440EC
    nop
L00142FC4:
    addiu a1, sp, 0xF8
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00142FF0
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00142FF0:
    bnel v0, zero, L0014312C
    daddu a0, s2, zero
    lw v1, 0xF0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143038
    lw v1, 0x118(sp)
    lw v1, 0xF4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143034
    sw v0, 0x4(v1)
    lw a0, 0xF4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143034:
    lw v1, 0x118(sp)
L00143038:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143070
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014306C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014306C:
    lw v1, 0x120(sp)
L00143070:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001430AC
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001430A8
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001430A8:
    lw v1, 0x128(sp)
L001430AC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001430E8
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001430E4
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001430E4:
    lw v1, 0x130(sp)
L001430E8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143120
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143120:
    daddu v0, zero, zero
    b L001440EC
    nop
L0014312C:
    addiu a1, sp, 0xFC
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00143158
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00143158:
    bnel v0, zero, L00143294
    sll v0, s5, 2
    lw v1, 0xF0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001431A0
    lw v1, 0x118(sp)
    lw v1, 0xF4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014319C
    sw v0, 0x4(v1)
    lw a0, 0xF4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014319C:
    lw v1, 0x118(sp)
L001431A0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001431D8
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001431D4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001431D4:
    lw v1, 0x120(sp)
L001431D8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143214
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143210
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143210:
    lw v1, 0x128(sp)
L00143214:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143250
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014324C
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014324C:
    lw v1, 0x130(sp)
L00143250:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143288
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143288:
    daddu v0, zero, zero
    b L001440EC
    nop
L00143294:
    lw v1, 0x28(s0)
    addu v0, v0, s5
    sll a0, v0, 2
    addu s4, v1, a0
    lui v0, 0x800
    lwc1 $f1, 0x4(s4)
    lw a0, 0x0(s4)
    lwc1 $f0, 0xF4(sp)
    swc1 $f1, 0x138(sp)
    swc1 $f0, 0x4(s4)
    lw v1, 0xF0(sp)
    and v0, v1, v0
    beqz v0, L001432DC
    sw v1, 0x0(s4)
    lw v1, 0x4(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001432DC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00143314
    lw v1, 0xF8(sp)
    lw a0, 0x138(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143310
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143310:
    lw v1, 0xF8(sp)
L00143314:
    lui v0, 0x800
    sw v1, 0x8(s4)
    lw v1, 0xFC(sp)
    sw v1, 0xC(s4)
    lw v1, 0x100(sp)
    sw v1, 0x10(s4)
    lw v1, 0xF0(sp)
    and v0, v1, v0
    beql v0, zero, L00143368
    addiu s5, s5, 0x1
    lw v1, 0xF4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143364
    sw v0, 0x4(v1)
    lw a0, 0xF4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143364:
    addiu s5, s5, 0x1
L00143368:
    lw v0, 0x190(sp)
    slt v0, s5, v0
    bnel v0, zero, L00142CF8
    lui v0, 0x100
    daddu a0, s2, zero
    addiu a1, sp, 0x154
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L001433A8
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L001433A8:
    bnel v0, zero, L001433B8
    lw v1, 0x154(sp)
    b L001433DC
    daddu v0, zero, zero
L001433B8:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L001433DC
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L001433DC:
    bnel v0, zero, L001434DC
    lw v0, 0x18C(sp)
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143420
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014341C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014341C:
    lw v1, 0x120(sp)
L00143420:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014345C
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143458
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143458:
    lw v1, 0x128(sp)
L0014345C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143498
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143494
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143494:
    lw v1, 0x130(sp)
L00143498:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001434D0
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001434D0:
    daddu v0, zero, zero
    b L001440EC
    nop
L001434DC:
    sll s4, v0, 3
    beqz s4, L00143514
    lw a1, 0x30(s0)
    daddu a0, s2, zero
    jalr ra, s1
    daddu a2, s4, zero
    beql s4, v0, L00143518
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    b L00143518
    daddu v0, zero, zero
L00143514:
    daddiu v0, zero, 0x1
L00143518:
    bnel v0, zero, L00143618
    daddu a0, s2, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014355C
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143558
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143558:
    lw v1, 0x120(sp)
L0014355C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143598
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143594
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143594:
    lw v1, 0x128(sp)
L00143598:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001435D4
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001435D0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001435D0:
    lw v1, 0x130(sp)
L001435D4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014360C
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014360C:
    daddu v0, zero, zero
    b L001440EC
    nop
L00143618:
    addiu a1, sp, 0x150
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00143644
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00143644:
    bnel v0, zero, L00143654
    lw v1, 0x150(sp)
    b L00143678
    daddu v0, zero, zero
L00143654:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L00143678
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L00143678:
    bnel v0, zero, L00143778
    lw v0, 0x188(sp)
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001436BC
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001436B8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001436B8:
    lw v1, 0x120(sp)
L001436BC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001436F8
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001436F4
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001436F4:
    lw v1, 0x128(sp)
L001436F8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143734
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143730
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143730:
    lw v1, 0x130(sp)
L00143734:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014376C
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014376C:
    daddu v0, zero, zero
    b L001440EC
    nop
L00143778:
    sll s4, v0, 3
    beql s4, zero, L001437B8
    daddiu v0, zero, 0x1
    daddu a0, s2, zero
    addiu a1, s0, 0x58
    jalr ra, s1
    daddu a2, s4, zero
    beq s4, v0, L001437B4
    nop
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    b L001437B8
    daddu v0, zero, zero
L001437B4:
    daddiu v0, zero, 0x1
L001437B8:
    bnel v0, zero, L001438B8
    daddu a0, s2, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001437FC
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001437F8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001437F8:
    lw v1, 0x120(sp)
L001437FC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143838
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143834
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143834:
    lw v1, 0x128(sp)
L00143838:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143874
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143870
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143870:
    lw v1, 0x130(sp)
L00143874:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001438AC
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001438AC:
    daddu v0, zero, zero
    b L001440EC
    nop
L001438B8:
    addiu a1, sp, 0x14C
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L001438E4
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L001438E4:
    bnel v0, zero, L001438F4
    lw v1, 0x14C(sp)
    b L00143918
    daddu v0, zero, zero
L001438F4:
    lui v0, 0x5041
    ori v0, v0, 0x5254
    beql v1, v0, L00143918
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x4350
    daddu v0, zero, zero
L00143918:
    bnel v0, zero, L00143BA0
    daddu s4, zero, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014395C
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143958
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143958:
    lw v1, 0x120(sp)
L0014395C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143998
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143994
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143994:
    lw v1, 0x128(sp)
L00143998:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001439D4
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001439D0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001439D0:
    lw v1, 0x130(sp)
L001439D4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143A0C
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143A0C:
    daddu v0, zero, zero
    b L001440EC
    nop
L00143A18:
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_00140FD0
    addiu a3, sp, 0x120
    bnel v0, zero, L00143B28
    lw v1, 0x48(s0)
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143A6C
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143A68
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143A68:
    lw v1, 0x120(sp)
L00143A6C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143AA8
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143AA4
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143AA4:
    lw v1, 0x128(sp)
L00143AA8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143AE4
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143AE0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143AE0:
    lw v1, 0x130(sp)
L00143AE4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143B1C
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143B1C:
    daddu v0, zero, zero
    b L001440EC
    nop
L00143B28:
    sll a0, s4, 3
    lwc1 $f0, 0x124(sp)
    lui v0, 0x800
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, 0x120(sp)
    swc1 $f1, 0x148(sp)
    and v0, v1, v0
    beqz v0, L00143B68
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00143B68:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00143BA0
    addiu s4, s4, 0x1
    lw a0, 0x148(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143B9C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143B9C:
    addiu s4, s4, 0x1
L00143BA0:
    lw v0, 0x184(sp)
    slt v0, s4, v0
    bnel v0, zero, L00143A18
    daddu a0, s3, zero
    daddu a0, s2, zero
    addiu a1, s0, 0x1C
    jalr ra, s1
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00143BE0
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00143BE0:
    bnel v0, zero, L00143CE0
    daddu a0, s2, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143C24
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143C20
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143C20:
    lw v1, 0x120(sp)
L00143C24:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143C60
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143C5C
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143C5C:
    lw v1, 0x128(sp)
L00143C60:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143C9C
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143C98
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143C98:
    lw v1, 0x130(sp)
L00143C9C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143CD4
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143CD4:
    daddu v0, zero, zero
    b L001440EC
    nop
L00143CE0:
    addiu a1, s0, 0x20
    jalr ra, s1
    addiu a2, zero, 0x1
    addiu v1, zero, 0x1
    beql v0, v1, L00143D0C
    andi v0, v1, 0xFF
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00143D0C:
    bnel v0, zero, L00143E0C
    daddu a0, s2, zero
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143D50
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143D4C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143D4C:
    lw v1, 0x120(sp)
L00143D50:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143D8C
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143D88
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143D88:
    lw v1, 0x128(sp)
L00143D8C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143DC8
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143DC4
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143DC4:
    lw v1, 0x130(sp)
L00143DC8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143E00
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143E00:
    daddu v0, zero, zero
    b L001440EC
    nop
L00143E0C:
    addiu a1, s0, 0x21
    jalr ra, s1
    addiu a2, zero, 0x1
    addiu v1, zero, 0x1
    beql v0, v1, L00143E38
    andi v0, v1, 0xFF
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00143E38:
    bnel v0, zero, L00143F38
    lui v0, 0x800
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143E7C
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143E78
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143E78:
    lw v1, 0x120(sp)
L00143E7C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143EB8
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143EB4
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143EB4:
    lw v1, 0x128(sp)
L00143EB8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00143EF4
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143EF0
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143EF0:
    lw v1, 0x130(sp)
L00143EF4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    daddu v0, zero, zero
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00143F2C
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143F2C:
    daddu v0, zero, zero
    b L001440EC
    nop
L00143F38:
    sw s0, 0x10C(sp)
    ori v1, v0, 0x2000
    and v0, v1, v0
    beqz v0, L00143F58
    sw v1, 0x108(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L00143F58:
    lwc1 $f1, 0x4(s6)
    lw a0, 0x0(s6)
    lwc1 $f0, 0x10C(sp)
    lw v1, 0x108(sp)
    lui v0, 0x800
    swc1 $f1, 0x144(sp)
    swc1 $f0, 0x4(s6)
    and v0, v1, v0
    beqz v0, L00143F90
    sw v1, 0x0(s6)
    lw v1, 0x4(s6)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00143F90:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00143FC8
    lw v1, 0x108(sp)
    lw a0, 0x144(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143FC4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143FC4:
    lw v1, 0x108(sp)
L00143FC8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00144000
    lw v1, 0x118(sp)
    lw a0, 0x10C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00143FFC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00143FFC:
    lw v1, 0x118(sp)
L00144000:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00144038
    lw v1, 0x120(sp)
    lw a0, 0x11C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00144034
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00144034:
    lw v1, 0x120(sp)
L00144038:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00144074
    lw v1, 0x128(sp)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00144070
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00144070:
    lw v1, 0x128(sp)
L00144074:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440B0
    lw v1, 0x130(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001440AC
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001440AC:
    lw v1, 0x130(sp)
L001440B0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001440EC
    addiu v0, zero, 0x1
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001440E8
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001440E8:
    addiu v0, zero, 0x1
L001440EC:
    ld ra, 0x90(sp)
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
    addiu sp, sp, 0x1A0
}
#pragma schedule on

