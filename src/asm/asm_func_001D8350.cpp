/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0016EB80(void);
extern "C" void func_00178630(void);
extern "C" void func_00178650(void);
extern "C" void func_00183250(void);
extern "C" void func_001856E0(void);
extern "C" void func_00189010(void);
extern "C" void func_0018B310(void);
extern "C" void func_001DC800(void);
extern "C" void func_001E6A50(void);
extern "C" void Message_MsgGetForwardPathController_MakeSharedPtr(void);
extern "C" void Message_MsgGetForwardPathIsWallWalk_MakeSharedPtr(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
#pragma schedule off
extern "C" asm void func_001D8350(void) {
    addiu sp, sp, -0x120
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a1, zero
    sq s3, 0x40(sp)
    daddu s4, a3, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    daddu s0, a2, zero
    addiu a0, sp, 0x118
    jal Message_MsgGetForwardPathController_MakeSharedPtr
    swc1 $f20, 0x0(sp)
    lw v1, 0x118(sp)
    lw v0, 0x11C(sp)
    sw v1, 0x108(sp)
    beqz v0, L001D83B0
    sw v0, 0x10C(sp)
    lw v1, 0x10C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001D83B0:
    lw v0, 0xD0(s1)
    lui a1, 0x7C
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x6D2
    daddu a3, s5, zero
    addiu t0, sp, 0x108
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s3, 0x10C(sp)
    beqz s3, L001D841C
    andi s2, v0, 0xFF
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001D841C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001D841C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L001D841C:
    beql s2, zero, L001D8890
    lw s0, 0x11C(sp)
    jal Message_MsgGetForwardPathIsWallWalk_MakeSharedPtr
    addiu a0, sp, 0x110
    lw v1, 0x110(sp)
    lw v0, 0x114(sp)
    sw v1, 0x100(sp)
    beqz v0, L001D8450
    sw v0, 0x104(sp)
    lw v1, 0x104(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001D8450:
    lw v0, 0xD0(s1)
    lui a1, 0x7C
    daddu a3, s5, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x6D8
    addiu t0, sp, 0x100
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s2, 0x104(sp)
    beql s2, zero, L001D84C0
    lw v0, 0x110(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D84BC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D84BC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D84BC:
    lw v0, 0x110(sp)
L001D84C0:
    lbu v0, 0x10(v0)
    sb v0, 0xDD0(s1)
    sb s4, 0xDD1(s1)
    lw s2, 0x114(sp)
    beql s2, zero, L001D851C
    lw v1, 0x118(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D8518
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L001D8518
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L001D8518:
    lw v1, 0x118(sp)
L001D851C:
    lw v0, 0x10(v1)
    sw v0, 0xDC8(s1)
    lw s2, 0x14(v1)
    lw v0, 0xDCC(s1)
    beql s2, v0, L001D859C
    lw a0, 0xDC8(s1)
    beql s2, zero, L001D854C
    lw s3, 0xDCC(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s3, 0xDCC(s1)
L001D854C:
    beql s3, zero, L001D8598
    sw s2, 0xDCC(s1)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001D8594
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001D8594
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L001D8594:
    sw s2, 0xDCC(s1)
L001D8598:
    lw a0, 0xDC8(s1)
L001D859C:
    lui v0, 0x3F80
    mtc1 v0, $f12
    lw t9, 0x0(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    daddu a1, s0, zero
    lw a0, 0xDC8(s1)
    mov.s $f20, $f0
    lw t9, 0x0(a0)
    lw t9, 0x2C(t9)
    jalr ra, t9
    mov.s $f12, $f20
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xEC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xCC(sp)
    lw a0, 0xDC8(s1)
    daddu a1, zero, zero
    mov.s $f12, $f20
    addiu a2, sp, 0xE0
    addiu a3, sp, 0xD0
    lw t9, 0x0(a0)
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0xC0
    mov.s $f12, $f20
    jal func_001DC800
    daddu a0, s1, zero
    lbu v0, 0xDD0(s1)
    beqz v0, L001D8648
    daddiu s2, zero, 0x1
    daddu s2, zero, zero
L001D8648:
    jal func_001E6A50
    daddu a0, s1, zero
    beql v0, zero, L001D8664
    addiu a0, s1, 0x120
    sb zero, 0xDD0(s1)
    daddu s2, zero, zero
    addiu a0, s1, 0x120
L001D8664:
    jal func_00178630
    addiu a1, zero, 0xF
    beqz v0, L001D8684
    nop
    addiu a0, s1, 0x120
    addiu a1, zero, 0xF
    jal func_00178650
    daddu s2, zero, zero
L001D8684:
    beql s2, zero, L001D8808
    daddu a0, s1, zero
    addiu a0, sp, 0xB0
    jal func_00189010
    daddu a1, s1, zero
    daddu a2, s0, zero
    addiu a0, sp, 0xA0
    jal func_000ED2F0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_001F93C0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xB0
    jal func_001F9300
    addiu a1, sp, 0x90
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L001D86D8
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L001D86D8:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    beqz v1, L001D8804
    sw v0, 0xBC(sp)
    addiu a0, sp, 0x80
    jal func_00183250
    daddu a1, s1, zero
    addiu a0, sp, 0xD0
    jal func_001F9300
    addiu a1, sp, 0x80
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1f L001D8728
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L001D8728:
    lui v0, 0x85
    andi v1, v1, 0xFF
    addiu v0, v0, -0x5D40
    beqz v1, L001D8804
    sw v0, 0x8C(sp)
    lw v1, 0xDC8(s1)
    daddu a0, zero, zero
    daddu v0, zero, zero
    sw a0, 0xDC8(s1)
    lw s0, 0xDCC(s1)
    sw v1, 0xF8(sp)
    sw v0, 0xDCC(s1)
    beqz s0, L001D87A0
    sw s0, 0xFC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D87A0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D87A0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001D87A0:
    lw s0, 0x11C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    beqz s0, L001D87FC
    sw v0, 0xEC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D87FC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D87FC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001D87FC:
    b L001D88DC
    daddu v0, zero, zero
L001D8804:
    daddu a0, s1, zero
L001D8808:
    addiu a1, s1, 0xE9C
    jal func_0016EB80
    addiu a2, zero, 0x1
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0xE
    daddu a0, s1, zero
    jal func_0018B310
    sw zero, 0xEA4(s1)
    lw s0, 0x11C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    beqz s0, L001D8888
    sw v0, 0xEC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D8888
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D8888
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001D8888:
    b L001D88DC
    addiu v0, zero, 0x1
L001D8890:
    beql s0, zero, L001D88DC
    daddu v0, zero, zero
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D88D8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001D88D8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001D88D8:
    daddu v0, zero, zero
L001D88DC:
    ld ra, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

