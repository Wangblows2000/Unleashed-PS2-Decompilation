/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C1140(void);
extern "C" void func_002C16C0(void);
extern "C" void func_002C1740(void);
extern "C" void func_002C17D0(void);
extern "C" void func_002C2510(void);
extern "C" void func_003365F0(void);
extern "C" void func_00339A70(void);
extern "C" void func_00339D50(void);
extern "C" void func_00339F40(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0033A1B0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00339A70
    daddu s0, a0, zero
    lbu a1, 0x4C(s0)
    addiu v0, zero, -0x3
    lui a0, 0x88
    daddiu v1, zero, 0x2
    addiu a0, a0, -0x850
    and v0, a1, v0
    or v0, v0, v1
    jal func_0010D300
    sb v0, 0x4C(s0)
    beql v0, zero, L0033A25C
    lui a0, 0x88
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0033A248
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0033A238
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x69B0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0033A238:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0033A248:
    lw a0, 0x8(v0)
    jal func_002C1740
    addiu a1, zero, 0x1
    b L0033A2D4
    addiu v0, zero, 0x6
L0033A25C:
    jal func_0010D340
    addiu a0, a0, -0x850
    bnez v0, L0033A2D0
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0033A2C4
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0033A2B4
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x69B0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0033A2B4:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0033A2C4:
    lw a0, 0x8(v0)
    jal func_002C1740
    daddu a1, zero, zero
L0033A2D0:
    addiu v0, zero, 0x6
L0033A2D4:
    sw zero, 0x24(sp)
    sw v0, 0x28(sp)
    addiu v0, zero, 0x3E8
    sw v0, 0x2C(sp)
    addiu v0, zero, 0xBE
    sw v0, 0x34(sp)
    addiu v0, zero, 0x47
    sw v0, 0x20(sp)
    lw v0, -0x4D0C(gp)
    bnez v0, L0033A348
    sw zero, 0x30(sp)
    lb v0, -0x5344(gp)
    bnez v0, L0033A33C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x69B0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0033A33C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
L0033A348:
    lw v0, -0x4D0C(gp)
    lw a0, 0x8(v0)
    jal func_002C1140
    addiu a1, sp, 0x20
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L0033A380
    daddu a0, s0, zero
    jal func_00339D50
    daddu a0, s0, zero
    b L0033A388
    nop
L0033A380:
    jal func_00339F40
    nop
L0033A388:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beqz v0, L0033A3DC
    nop
    lui a1, 0x7D
    addiu a0, s0, 0x1A4
    jal func_002178B0
    addiu a1, a1, 0x50A0
    lui a1, 0x7D
    addiu a0, s0, 0x1A4
    jal func_002178B0
    addiu a1, a1, 0x50B0
    lui a1, 0x7D
    addiu a0, s0, 0x1A4
    jal func_002178B0
    addiu a1, a1, 0x50E0
    lui a1, 0x7D
    addiu a0, s0, 0x1A4
    jal func_002178B0
    addiu a1, a1, 0x50F0
L0033A3DC:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L0033A5F8
    ld ra, 0x10(sp)
    lbu v0, -0x64E8(gp)
    beql v0, zero, L0033A418
    daddiu v0, zero, 0x1
    lw v0, -0x5028(gp)
    lw v0, 0x38(v0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    beql v0, zero, L0033A418
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L0033A418:
    beql v0, zero, L0033A4D4
    lw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0033A478
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0033A468
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x69B0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0033A468:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0033A478:
    lw a0, 0x8(v0)
    jal func_002C1740
    daddu a1, zero, zero
    lui a1, 0x7D
    addiu a0, s0, 0x18C
    jal func_00217920
    addiu a1, a1, 0x52F8
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a1, s0, 0x18C
    addiu a0, sp, 0x48
    addiu a2, a2, 0x52F8
    addiu a3, a3, 0x4FB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    b L0033A5F4
    nop
L0033A4D4:
    bnel v0, zero, L0033A528
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0033A518
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x69B0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0033A518:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0033A528:
    jal func_002C16C0
    lw a0, 0x8(v0)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0033A588
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0033A578
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x69B0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0033A578:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0033A588:
    addiu a1, zero, 0x48
    lw a0, 0x8(v0)
    jal func_002C17D0
    addiu a2, zero, 0xF
    lui a1, 0x7D
    addiu a0, s0, 0x18C
    jal func_00217920
    addiu a1, a1, 0x5310
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x40
    addiu a1, s0, 0x18C
    addiu a2, a2, 0x5310
    addiu a3, a3, 0x4FB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x40(sp)
    lbu v1, -0x64A8(gp)
    beqz v1, L0033A5F4
    nop
    jal func_003365F0
    daddu a0, s0, zero
L0033A5F4:
    ld ra, 0x10(sp)
L0033A5F8:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

