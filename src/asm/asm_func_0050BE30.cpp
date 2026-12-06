/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001ED970(void);
extern "C" void Mainframe_PlayAnimation(void);
extern "C" void CMemoryCard_Construct(void);
extern "C" void func_004F9340(void);
extern "C" void func_004FD200(void);
extern "C" void func_004FD360(void);
extern "C" void func_0050FCC0(void);
extern "C" void func_005104D0(void);
extern "C" void func_00513750(void);
extern "C" void func_00513780(void);
extern "C" void func_00513A00(void);
extern "C" void func_00513B40(void);
extern "C" void func_005152B0(void);
extern "C" void func_00515410(void);
extern "C" void func_00515440(void);
extern "C" void func_005154D0(void);
extern "C" void func_00515500(void);
extern "C" void func_00539F80(void);
extern "C" void func_006FF040(void);
extern "C" void func_006FF0E0(void);
extern "C" void func_006FF100(void);
#pragma schedule off
extern "C" asm void func_0050BE30(void) {
    addiu sp, sp, -0x70
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_001ED970
    lw a0, -0x5028(gp)
    lbu v1, 0x96(s4)
    sltiu at, v1, 0x9
    beqz at, L0050C560
    daddu s3, v0, zero
    lui a0, 0x81
    sll v1, v1, 2
    addiu a0, a0, 0x6700
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    lw v0, -0x4574(gp)
    bnel v0, zero, L0050BEE0
    lw a0, -0x4574(gp)
    lb v0, -0x5330(gp)
    bnez v0, L0050BED0
    nop
    lui a0, 0x87
    jal CMemoryCard_Construct
    addiu a0, a0, 0x59C0
    lui a0, 0x87
    lui a1, 0x50
    lui a2, 0x8A
    addiu a0, a0, 0x59C0
    addiu a1, a1, -0x6DE0
    jal func_00539F80
    addiu a2, a2, -0x3FA0
    addiu v0, zero, 0x1
    sb v0, -0x5330(gp)
L0050BED0:
    lui v0, 0x87
    addiu v0, v0, 0x59C0
    sw v0, -0x4574(gp)
    lw a0, -0x4574(gp)
L0050BEE0:
    daddu a1, zero, zero
    jal func_004F9340
    daddu a2, zero, zero
    daddu a0, s3, zero
    jal func_005152B0
    addiu a1, zero, 0x6
    lbu v1, 0x96(s4)
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
    jal func_00515410
    daddu a0, s3, zero
    beql v0, zero, L0050BF28
    daddu a0, s3, zero
    lbu v1, 0x96(s4)
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
L0050BF28:
    jal func_00515440
    nop
    beql v0, zero, L0050BF5C
    daddu a0, s3, zero
    lw a0, -0x4564(gp)
    jal func_004FD360
    daddu a1, zero, zero
    jal func_006FF040
    daddu a0, v0, zero
    lbu v1, 0x96(s4)
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
L0050BF5C:
    jal func_005154D0
    nop
    beql v0, zero, L0050BF74
    daddu a0, s3, zero
    b L0050C560
    sb zero, 0x96(s4)
L0050BF74:
    jal func_00515500
    nop
    beql v0, zero, L0050C564
    ld ra, 0x60(sp)
    b L0050C560
    sb zero, 0x96(s4)
    lw v0, -0x4574(gp)
    bnel v0, zero, L0050BFE4
    lw a0, -0x4574(gp)
    lb v0, -0x5330(gp)
    bnez v0, L0050BFD4
    nop
    lui a0, 0x87
    jal CMemoryCard_Construct
    addiu a0, a0, 0x59C0
    lui a0, 0x87
    lui a1, 0x50
    lui a2, 0x8A
    addiu a0, a0, 0x59C0
    addiu a1, a1, -0x6DE0
    jal func_00539F80
    addiu a2, a2, -0x3FA0
    addiu v0, zero, 0x1
    sb v0, -0x5330(gp)
L0050BFD4:
    lui v0, 0x87
    addiu v0, v0, 0x59C0
    sw v0, -0x4574(gp)
    lw a0, -0x4574(gp)
L0050BFE4:
    addiu a1, zero, 0x1
    jal func_004F9340
    daddu a2, zero, zero
    daddu a0, s3, zero
    jal func_005152B0
    addiu a1, zero, 0x6
    lbu v1, 0x96(s4)
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
    jal func_00515410
    daddu a0, s3, zero
    beql v0, zero, L0050C02C
    daddu a0, s3, zero
    lbu v1, 0x96(s4)
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
L0050C02C:
    jal func_00515440
    nop
    beql v0, zero, L0050C060
    daddu a0, s3, zero
    lw a0, -0x4564(gp)
    jal func_004FD360
    addiu a1, zero, 0x1
    jal func_006FF040
    daddu a0, v0, zero
    lbu v1, 0x96(s4)
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
L0050C060:
    jal func_005154D0
    nop
    beql v0, zero, L0050C07C
    daddu a0, s3, zero
    addiu v1, zero, 0x2
    b L0050C560
    sb v1, 0x96(s4)
L0050C07C:
    jal func_00515500
    nop
    beqz v0, L0050C560
    nop
    addiu v1, zero, 0x2
    b L0050C560
    sb v1, 0x96(s4)
    lw a0, -0x4564(gp)
    jal func_004FD360
    daddu a1, zero, zero
    lw a0, -0x4564(gp)
    daddu s2, v0, zero
    jal func_004FD360
    addiu a1, zero, 0x1
    daddu s1, v0, zero
    lbu v0, 0x11C(s2)
    beqz v0, L0050C164
    daddu s0, zero, zero
    daddu a0, s2, zero
    addiu a1, zero, 0x6
    jal func_006FF0E0
    addiu s0, zero, 0x1
    beql v0, zero, L0050C10C
    daddu a0, s2, zero
    jal func_006FF100
    daddu a0, s2, zero
    beql v0, zero, L0050C0F4
    lw v1, 0x118(s2)
    b L0050C164
    addiu s0, zero, 0x3
L0050C0F4:
    lw v0, 0x20(s2)
    slt v0, v1, v0
    bnel v0, zero, L0050C168
    lbu v0, 0x11C(s1)
    b L0050C164
    addiu s0, zero, 0x3
L0050C10C:
    jal func_006FF100
    nop
    beql v0, zero, L0050C138
    lbu v0, 0x11D(s2)
    lw v1, 0x118(s2)
    lw v0, 0x110(s2)
    slt v0, v1, v0
    bnez v0, L0050C164
    nop
    b L0050C164
    addiu s0, zero, 0x3
L0050C138:
    bnel v0, zero, L0050C148
    lw v1, 0x20(s2)
    b L0050C164
    addiu s0, zero, 0x2
L0050C148:
    lw v0, 0x110(s2)
    lw a0, 0x118(s2)
    addu v0, v1, v0
    slt v0, a0, v0
    bnez v0, L0050C164
    nop
    addiu s0, zero, 0x2
L0050C164:
    lbu v0, 0x11C(s1)
L0050C168:
    beqz v0, L0050C210
    daddu s5, zero, zero
    daddu a0, s1, zero
    addiu a1, zero, 0x6
    jal func_006FF0E0
    addiu s5, zero, 0x1
    beql v0, zero, L0050C1B8
    daddu a0, s1, zero
    jal func_006FF100
    daddu a0, s1, zero
    beql v0, zero, L0050C1A0
    lw v1, 0x118(s1)
    b L0050C210
    addiu s5, zero, 0x3
L0050C1A0:
    lw v0, 0x20(s1)
    slt v0, v1, v0
    bnez v0, L0050C210
    nop
    b L0050C210
    addiu s5, zero, 0x3
L0050C1B8:
    jal func_006FF100
    nop
    beql v0, zero, L0050C1E4
    lbu v0, 0x11D(s1)
    lw v1, 0x118(s1)
    lw v0, 0x110(s1)
    slt v0, v1, v0
    bnez v0, L0050C210
    nop
    b L0050C210
    addiu s5, zero, 0x3
L0050C1E4:
    bnel v0, zero, L0050C1F4
    lw v1, 0x20(s1)
    b L0050C210
    addiu s5, zero, 0x2
L0050C1F4:
    lw v0, 0x110(s1)
    lw a0, 0x118(s1)
    addu v0, v1, v0
    slt v0, a0, v0
    bnez v0, L0050C210
    nop
    addiu s5, zero, 0x2
L0050C210:
    bnel s0, s5, L0050C22C
    slt at, s5, s0
    slti at, s0, 0x2
    beqz at, L0050C240
    addiu s5, zero, -0x1
    b L0050C240
    daddu s5, zero, zero
L0050C22C:
    beql at, zero, L0050C23C
    daddu s0, s5, zero
    b L0050C240
    daddu s5, zero, zero
L0050C23C:
    addiu s5, zero, 0x1
L0050C240:
    addiu v0, zero, -0x1
    bnel s5, v0, L0050C260
    addiu v0, zero, 0x1
    daddu a0, s4, zero
    jal func_00513B40
    addiu a1, zero, 0x1
    b L0050C560
    nop
L0050C260:
    bnel s0, v0, L0050C374
    daddu a0, s4, zero
    bnel s5, zero, L0050C270
    daddu s2, s1, zero
L0050C270:
    lw v0, -0x4574(gp)
    bnel v0, zero, L0050C2C8
    lw a0, -0x4574(gp)
    lb v0, -0x5330(gp)
    bnez v0, L0050C2B8
    nop
    lui a0, 0x87
    jal CMemoryCard_Construct
    addiu a0, a0, 0x59C0
    lui a0, 0x87
    lui a1, 0x50
    lui a2, 0x8A
    addiu a0, a0, 0x59C0
    addiu a1, a1, -0x6DE0
    jal func_00539F80
    addiu a2, a2, -0x3FA0
    addiu v0, zero, 0x1
    sb v0, -0x5330(gp)
L0050C2B8:
    lui v0, 0x87
    addiu v0, v0, 0x59C0
    sw v0, -0x4574(gp)
    lw a0, -0x4574(gp)
L0050C2C8:
    daddu a1, s5, zero
    jal func_004F9340
    daddu a2, zero, zero
    daddu a0, s2, zero
    jal func_006FF0E0
    addiu a1, zero, 0x6
    beql v0, zero, L0050C314
    daddu a0, s2, zero
    lw a0, -0x4564(gp)
    jal func_004FD200
    daddu a1, zero, zero
    daddu a0, s3, zero
    addiu a1, zero, 0x4
    addiu a2, zero, 0x1
    addiu a3, zero, 0x7
    jal func_00513A00
    addiu t0, zero, -0x1
    b L0050C368
    lbu v1, 0x96(s4)
L0050C314:
    jal func_006FF100
    nop
    beql v0, zero, L0050C350
    daddu a0, s3, zero
    lw a0, -0x4564(gp)
    jal func_004FD200
    addiu a1, zero, 0x6
    daddu a0, s3, zero
    addiu a1, zero, 0x4
    addiu a2, zero, 0x1
    addiu a3, zero, 0x7
    jal func_00513A00
    addiu t0, zero, -0x1
    b L0050C364
    nop
L0050C350:
    addiu a1, zero, 0x11
    addiu a2, zero, 0x1
    addiu a3, zero, 0x7
    jal func_00513A00
    addiu t0, zero, -0x1
L0050C364:
    lbu v1, 0x96(s4)
L0050C368:
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
L0050C374:
    jal func_00513B40
    addiu a1, zero, 0x3
    lw v0, -0x4574(gp)
    bnel v0, zero, L0050C3D4
    lw a0, -0x4574(gp)
    lb v0, -0x5330(gp)
    bnez v0, L0050C3C4
    nop
    lui a0, 0x87
    jal CMemoryCard_Construct
    addiu a0, a0, 0x59C0
    lui a0, 0x87
    lui a1, 0x50
    lui a2, 0x8A
    addiu a0, a0, 0x59C0
    addiu a1, a1, -0x6DE0
    jal func_00539F80
    addiu a2, a2, -0x3FA0
    addiu v0, zero, 0x1
    sb v0, -0x5330(gp)
L0050C3C4:
    lui v0, 0x87
    addiu v0, v0, 0x59C0
    sw v0, -0x4574(gp)
    lw a0, -0x4574(gp)
L0050C3D4:
    daddu a1, s5, zero
    jal func_004F9340
    daddu a2, zero, zero
    b L0050C560
    nop
    jal func_0050FCC0
    daddu a0, s4, zero
    jal func_00513780
    daddu a0, s4, zero
    jal func_005104D0
    daddu a0, s4, zero
    jal func_00513750
    daddu a0, s3, zero
    bnez v0, L0050C560
    nop
    lbu v1, 0x96(s4)
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
    lb v1, 0x9E(s4)
    bnel v1, zero, L0050C560
    sb zero, 0x96(s4)
    lw a0, -0x4564(gp)
    jal func_004FD360
    addiu a1, zero, -0x1
    daddu s0, v0, zero
    addiu a1, zero, 0x6
    jal func_006FF0E0
    daddu a0, s0, zero
    beql v0, zero, L0050C464
    daddu a0, s0, zero
    daddu a0, s4, zero
    jal func_00513B40
    addiu a1, zero, 0x3
    b L0050C560
    nop
L0050C464:
    jal func_006FF100
    nop
    beql v0, zero, L0050C488
    daddu a0, s4, zero
    daddu a0, s4, zero
    jal func_00513B40
    addiu a1, zero, 0x4
    b L0050C560
    nop
L0050C488:
    jal func_00513B40
    addiu a1, zero, 0x18
    lui a1, 0x81
    daddu a0, s4, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    b L0050C560
    nop
    jal func_0050FCC0
    daddu a0, s4, zero
    jal func_00513780
    daddu a0, s4, zero
    jal func_005104D0
    daddu a0, s4, zero
    jal func_00513750
    daddu a0, s3, zero
    bnez v0, L0050C560
    nop
    lbu v1, 0x96(s4)
    addiu v1, v1, 0x1
    b L0050C560
    sb v1, 0x96(s4)
    lb v1, 0x9E(s4)
    bnel v1, zero, L0050C560
    sb zero, 0x96(s4)
    lw a0, -0x4564(gp)
    jal func_004FD360
    addiu a1, zero, -0x1
    daddu s0, v0, zero
    addiu a1, zero, 0x6
    jal func_006FF0E0
    daddu a0, s0, zero
    beql v0, zero, L0050C524
    daddu a0, s0, zero
    daddu a0, s4, zero
    jal func_00513B40
    addiu a1, zero, 0x3
    b L0050C560
    nop
L0050C524:
    jal func_006FF100
    nop
    beql v0, zero, L0050C548
    daddu a0, s4, zero
    daddu a0, s4, zero
    jal func_00513B40
    addiu a1, zero, 0x4
    b L0050C560
    nop
L0050C548:
    jal func_00513B40
    addiu a1, zero, 0x18
    lui a1, 0x81
    daddu a0, s4, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
L0050C560:
    ld ra, 0x60(sp)
L0050C564:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

