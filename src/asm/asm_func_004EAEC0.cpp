/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void DisplayerBase_Construct2(void);
extern "C" void HeapStack_Push(void);
extern "C" void HeapStack_Pop(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E1900(void);
extern "C" void TObject_Construct(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000E5580(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216E60(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_00218430(void);
extern "C" void func_00222DC0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_002B9650(void);
extern "C" void func_002B9660(void);
extern "C" void func_002B99D0(void);
extern "C" void func_002B9BA0(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2AA0(void);
extern "C" void func_002E4C90(void);
extern "C" void func_002E4EB0(void);
extern "C" void WorldControlUi_InitAreaEntries(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004EAEC0(void) {
    addiu sp, sp, -0x120
    lui a1, 0x81
    sd ra, 0x90(sp)
    addiu a1, a1, 0x47D0
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    addiu a0, sp, 0x100
    sq s1, 0x10(sp)
    jal func_000DCC90
    sq s0, 0x0(sp)
    addiu a0, sp, 0x11C
    addiu a1, s4, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x100
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x11C
    lui s6, 0x81
    daddu s0, v0, zero
    addiu s6, s6, 0x4810
    addiu a0, sp, 0xF0
    jal func_000DCC90
    daddu a1, s6, zero
    addiu a0, sp, 0x118
    addiu a1, s4, 0xC
    jal func_002E4C90
    addiu a2, sp, 0xF0
    addiu a0, sp, 0xF0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x118
    lui s7, 0x81
    daddu s3, v0, zero
    addiu s7, s7, 0x4850
    addiu a0, sp, 0xE0
    jal func_000DCC90
    daddu a1, s7, zero
    addiu a0, sp, 0x114
    addiu a1, s4, 0xC
    jal func_002E4C90
    addiu a2, sp, 0xE0
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x114
    lui fp, 0x81
    daddu s2, v0, zero
    addiu fp, fp, 0x4880
    addiu a0, sp, 0xD0
    jal func_000DCC90
    daddu a1, fp, zero
    addiu a0, sp, 0x110
    addiu a1, s4, 0xC
    jal func_002E4C90
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xD0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x110
    lhu v1, 0x7B4(s4)
    daddu s5, v0, zero
    addiu v0, zero, 0xDF6
    beq v1, v0, L004EB420
    addiu a0, zero, 0x1
    addiu v0, zero, 0xDE2
    beql v1, v0, L004EB2BC
    dsll32 v0, a0, 24
    addiu v0, zero, 0xDD2
    beql v1, v0, L004EB194
    dsll32 v0, a0, 24
    addiu v0, zero, 0xDBF
    beql v1, v0, L004EB080
    dsll32 v0, a0, 24
    beql v1, zero, L004EB020
    lw v0, 0x694(s4)
    b L004EB684
    addiu a0, sp, 0x110
L004EB020:
    bnel v0, zero, L004EB048
    addiu a0, s4, 0x698
    jal func_000D6BD0
    addiu a0, zero, 0x10
    beql v0, zero, L004EB044
    sw v0, 0x694(s4)
    jal func_00222DC0
    daddu a0, v0, zero
    sw v0, 0x694(s4)
L004EB044:
    addiu a0, s4, 0x698
L004EB048:
    jal func_00216E60
    nop
    bnel v0, zero, L004EB15C
    addiu a0, s4, 0x88
    daddu a0, s0, zero
    addiu a1, zero, 0x753
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0xDBF
    daddu a0, zero, zero
    sh v0, 0x7B4(s4)
    dsll32 v0, a0, 24
L004EB080:
    dsra32 v0, v0, 24
    beql v0, zero, L004EB0B8
    addiu a0, sp, 0x110
    jal func_000FD610
    daddu a0, s0, zero
    sltu v0, zero, v0
    beqz v0, L004EB0AC
    nop
    jal func_000FD720
    daddu a0, s0, zero
    sltu v0, zero, v0
L004EB0AC:
    bnel v0, zero, L004EB0EC
    lw s1, 0x694(s4)
    addiu a0, sp, 0x110
L004EB0B8:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x114
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EB6B8
    addiu v0, zero, 0x1
L004EB0EC:
    jal HeapStack_Push
    addiu a0, zero, 0x6
    daddu a1, s0, zero
    jal LoadNcpFilesFromArchive
    daddu a0, s1, zero
    jal HeapStack_Pop
    nop
    lui a1, 0x81
    daddu a0, s1, zero
    jal func_00222FE0
    addiu a1, a1, 0x48B0
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0x698
    jal func_00216F00
    addiu a0, s4, 0x698
    jal func_00217140
    addiu a0, s4, 0x698
    jal func_00217220
    addiu a0, s4, 0x698
    jal func_00218430
    addiu a0, s4, 0x698
    addiu v0, s4, 0x698
    sw v0, 0x3D4(s4)
    sw v0, 0x40C(s4)
    sw v0, 0x43C(s4)
    sw v0, 0x46C(s4)
    addiu a0, s4, 0x88
L004EB15C:
    jal func_00216E60
    nop
    bnel v0, zero, L004EB284
    addiu a0, s4, 0x6B0
    daddu a0, s3, zero
    addiu a1, zero, 0x752
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0xDD2
    daddu a0, zero, zero
    sh v0, 0x7B4(s4)
    dsll32 v0, a0, 24
L004EB194:
    dsra32 v0, v0, 24
    beql v0, zero, L004EB1CC
    addiu a0, sp, 0x110
    jal func_000FD610
    daddu a0, s3, zero
    sltu v0, zero, v0
    beqz v0, L004EB1C0
    nop
    jal func_000FD720
    daddu a0, s3, zero
    sltu v0, zero, v0
L004EB1C0:
    bnel v0, zero, L004EB200
    daddu s1, zero, zero
    addiu a0, sp, 0x110
L004EB1CC:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x114
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EB6B8
    addiu v0, zero, 0x1
L004EB200:
    lw s0, 0x694(s4)
L004EB204:
    jal HeapStack_Push
    addiu a0, zero, 0x6
    daddu a0, s0, zero
    jal LoadNcpFilesFromArchive
    daddu a1, s3, zero
    jal HeapStack_Pop
    nop
    sll v0, s1, 3
    lui a1, 0x81
    subu v0, v0, s1
    daddu a0, s0, zero
    sll v0, v0, 4
    addiu a1, a1, 0x48D0
    addu v0, s4, v0
    jal func_00222FE0
    addiu s0, v0, 0x88
    daddu a1, v0, zero
    jal func_00216E00
    daddu a0, s0, zero
    jal func_00216F00
    daddu a0, s0, zero
    jal func_00217140
    daddu a0, s0, zero
    jal func_00217220
    daddu a0, s0, zero
    jal func_00218430
    daddu a0, s0, zero
    addiu s1, s1, 0x1
    slti v0, s1, 0x8
    bnel v0, zero, L004EB204
    lw s0, 0x694(s4)
    addiu a0, s4, 0x6B0
L004EB284:
    jal func_00216E60
    nop
    bnel v0, zero, L004EB384
    lw v0, -0x52B0(gp)
    daddu a0, s2, zero
    addiu a1, zero, 0x751
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0xDE2
    daddu a0, zero, zero
    sh v0, 0x7B4(s4)
    dsll32 v0, a0, 24
L004EB2BC:
    dsra32 v0, v0, 24
    beql v0, zero, L004EB2F4
    addiu a0, sp, 0x110
    jal func_000FD610
    daddu a0, s2, zero
    sltu v0, zero, v0
    beqz v0, L004EB2E8
    nop
    jal func_000FD720
    daddu a0, s2, zero
    sltu v0, zero, v0
L004EB2E8:
    bnel v0, zero, L004EB328
    lw s0, 0x694(s4)
    addiu a0, sp, 0x110
L004EB2F4:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x114
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EB6B8
    addiu v0, zero, 0x1
L004EB328:
    jal HeapStack_Push
    addiu a0, zero, 0x6
    daddu a1, s2, zero
    jal LoadNcpFilesFromArchive
    daddu a0, s0, zero
    jal HeapStack_Pop
    nop
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_00222FE0
    addiu a1, a1, 0x48F0
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0x6B0
    jal func_00216F00
    addiu a0, s4, 0x6B0
    jal func_00217140
    addiu a0, s4, 0x6B0
    jal func_00217220
    addiu a0, s4, 0x6B0
    jal func_00218430
    addiu a0, s4, 0x6B0
    lw v0, -0x52B0(gp)
L004EB384:
    bnel v0, zero, L004EB3D8
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004EB3C8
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
    addiu a2, a2, -0x76E0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004EB3C8:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004EB3D8:
    jal func_000E1900
    daddu a1, zero, zero
    addiu v1, zero, 0x2
    bne v0, v1, L004EB504
    sw v0, 0x4(s4)
    jal func_00216E60
    addiu a0, s4, 0x6F8
    bnel v0, zero, L004EB508
    lw a0, 0x52C(s4)
    daddu a0, s5, zero
    addiu a1, zero, 0x750
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0xDF6
    daddu a0, zero, zero
    sh v0, 0x7B4(s4)
L004EB420:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    beql v0, zero, L004EB45C
    addiu a0, sp, 0x110
    jal func_000FD610
    daddu a0, s5, zero
    sltu v0, zero, v0
    beqz v0, L004EB450
    nop
    jal func_000FD720
    daddu a0, s5, zero
    sltu v0, zero, v0
L004EB450:
    bnel v0, zero, L004EB490
    lw s0, 0x694(s4)
    addiu a0, sp, 0x110
L004EB45C:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x114
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EB6B8
    addiu v0, zero, 0x1
L004EB490:
    jal HeapStack_Push
    addiu a0, zero, 0x6
    daddu a1, s5, zero
    jal LoadNcpFilesFromArchive
    daddu a0, s0, zero
    jal HeapStack_Pop
    nop
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_00222FE0
    addiu a1, a1, 0x4900
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0x6F8
    jal func_00216F00
    addiu a0, s4, 0x6F8
    jal func_00217140
    addiu a0, s4, 0x6F8
    jal func_00217220
    addiu a0, s4, 0x6F8
    jal func_00218430
    addiu a0, s4, 0x6F8
    lw a0, 0x52C(s4)
    jal func_002B9650
    addiu a1, s4, 0x6F8
    lw a0, 0x52C(s4)
    lui a1, 0x81
    jal func_002B9660
    addiu a1, a1, 0x4910
L004EB504:
    lw a0, 0x52C(s4)
L004EB508:
    jal func_002B99D0
    addiu a1, zero, 0x1
    lw a0, 0x52C(s4)
    lw t9, 0x1C(a0)
    lw t9, 0x38(t9)
    jalr ra, t9
    nop
    lui v0, 0x4120
    mtc1 v0, $f12
    jal func_002B9BA0
    lw a0, 0x52C(s4)
    lw a0, 0x7A8(s4)
    bnel a0, zero, L004EB600
    addiu v1, s4, 0x6C8
    jal func_000D6BD0
    addiu a0, zero, 0x58
    beqz v0, L004EB5F8
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004EB5A8
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004EB598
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
    addiu a2, a2, -0x76C0
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L004EB598:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004EB5A8:
    jal func_000E5540
    addiu a1, zero, 0xC
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s0, zero
    lui v0, 0x86
    addiu a0, s0, 0x20
    addiu v0, v0, -0x2E20
    jal DisplayerBase_Construct2
    sw v0, 0x1C(s0)
    addiu v1, s4, 0x6C8
    addiu v0, zero, 0x3
    sw v1, 0x4C(s0)
    daddu a0, s0, zero
    sw v0, 0x50(s0)
    addiu a1, zero, 0x4
    sw zero, 0x54(s0)
    lw v0, -0x5774(gp)
    jal func_000E5580
    sw v0, 0x0(s0)
L004EB5F8:
    b L004EB60C
    sw s0, 0x7A8(s4)
L004EB600:
    addiu v0, zero, 0x3
    sw v1, 0x4C(a0)
    sw v0, 0x50(a0)
L004EB60C:
    jal WorldControlUi_InitAreaEntries
    daddu a0, s4, zero
    daddu a1, s6, zero
    jal func_000DCC90
    addiu a0, sp, 0xC0
    addiu a0, s4, 0xC
    jal func_002E4EB0
    addiu a1, sp, 0xC0
    addiu a0, sp, 0xC0
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a1, s7, zero
    jal func_000DCC90
    addiu a0, sp, 0xB0
    addiu a0, s4, 0xC
    jal func_002E4EB0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a1, fp, zero
    jal func_000DCC90
    addiu a0, sp, 0xA0
    addiu a0, s4, 0xC
    jal func_002E4EB0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
L004EB684:
    addiu a1, zero, -0x1
    jal func_002E1CD0
    sh zero, 0x7B4(s4)
    addiu a0, sp, 0x114
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu v0, zero, 0x3
L004EB6B8:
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
    addiu sp, sp, 0x120
}
#pragma schedule on

