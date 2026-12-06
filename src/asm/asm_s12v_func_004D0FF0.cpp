/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000ED300(void);
extern "C" void func_001099E0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010D340(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001ED750(void);
extern "C" void func_001F7D20(void);
extern "C" void func_001F9D00(void);
extern "C" void func_002A66B0(void);
extern "C" void func_002A6730(void);
extern "C" void GimExplosion_Construct(void);
extern "C" void GimSonicBoxPiece_Construct(void);
extern "C" void func_0044CE50(void);
extern "C" void func_004D0B40(void);
extern "C" void Message_MsgSetYouAreCatchObjectDeleted_MakeSharedPtr(void);
extern "C" void func_004DE0A0(void);
extern "C" void func_004E3900(void);
#pragma schedule off
extern "C" asm void func_004D0FF0(void) {
    addiu sp, sp, -0x100
    lui v0, 0x80
    sd ra, 0x50(sp)
    addiu v0, v0, 0x4542
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw a0, 0x1A0(a0)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lh v0, 0x0(v0)
    bnez v0, L004D1040
    daddu s0, a1, zero
    b L004D14F8
    daddu v0, zero, zero
L004D1040:
    lbu v0, 0x1E0(s1)
    xori v0, v0, 0x2
    sltiu v0, v0, 0x1
    beql v0, zero, L004D105C
    lw a0, -0x4DB4(gp)
    b L004D14F8
    daddu v0, zero, zero
L004D105C:
    jal func_002A66B0
    lw a1, 0x10(s0)
    beql v0, zero, L004D1074
    lw a1, 0x10(s0)
    b L004D14F8
    daddu v0, zero, zero
L004D1074:
    jal func_002A6730
    addiu a0, zero, 0x13
    bnel v0, zero, L004D10B0
    lw t0, 0x1A0(s1)
    lw a1, 0x10(s0)
    jal func_002A6730
    addiu a0, zero, 0x14
    bnez v0, L004D10AC
    nop
    lw a1, 0x10(s0)
    jal func_002A6730
    addiu a0, zero, 0x15
    beql v0, zero, L004D14F8
    addiu v0, zero, 0x1
L004D10AC:
    lw t0, 0x1A0(s1)
L004D10B0:
    lui v0, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu v0, v0, 0x4548
    addiu a0, sp, 0xF0
    sll v1, t0, 2
    addiu a1, a1, 0x45C8
    addu v1, v1, t0
    addiu a2, a2, 0x45D0
    sll v1, v1, 2
    addiu a3, sp, 0xFC
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jal func_0044CE50
    sw v0, 0xFC(sp)
    lw v1, 0xF0(sp)
    lw v0, 0xF4(sp)
    sw v1, 0xE8(sp)
    beqz v0, L004D1110
    sw v0, 0xEC(sp)
    lw v1, 0xEC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004D1110:
    lw a3, 0x0(s0)
    lui a1, 0x80
    addiu a0, s1, 0x20
    addiu a1, a1, 0x45B0
    addiu a2, zero, 0x3F3
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xE8
    lw s2, 0xEC(sp)
    beql s2, zero, L004D117C
    lw s2, 0xF4(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004D1178
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004D1178
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004D1178:
    lw s2, 0xF4(sp)
L004D117C:
    beql s2, zero, L004D11C8
    lbu v1, 0x1E0(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004D11C4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004D11C4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004D11C4:
    lbu v1, 0x1E0(s1)
L004D11C8:
    addiu v0, zero, 0x1
    bnel v1, v0, L004D12CC
    addiu a0, zero, 0x1A0
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    daddu s2, v0, zero
    jal Message_MsgSetYouAreCatchObjectDeleted_MakeSharedPtr
    addiu a0, sp, 0xE0
    lw v1, 0xE0(sp)
    lw v0, 0xE4(sp)
    sw v1, 0xD8(sp)
    beqz v0, L004D1214
    sw v0, 0xDC(sp)
    lw v1, 0xDC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004D1214:
    lui a1, 0x80
    daddu a3, s2, zero
    addiu a0, s1, 0x20
    addiu a1, a1, 0x45B0
    addiu a2, zero, 0x3FA
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xD8
    lw s2, 0xDC(sp)
    beql s2, zero, L004D1280
    lw s2, 0xE4(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004D127C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004D127C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004D127C:
    lw s2, 0xE4(sp)
L004D1280:
    beqz s2, L004D12C8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004D12C8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004D12C8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004D12C8:
    addiu a0, zero, 0x1A0
L004D12CC:
    daddu s4, zero, zero
    jal func_000D6BD0
    daddu s3, zero, zero
    daddu s2, v0, zero
    beqz s2, L004D134C
    nop
    lui v0, 0x4120
    addiu a1, s0, 0x30
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xA0
    addiu a1, s1, 0xC0
    jal func_001F9D00
    addiu s4, zero, 0x1
    lw a0, 0x1A0(s1)
    lui v0, 0x80
    addiu v0, v0, 0x4540
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lh a0, 0x0(v0)
    jal func_001F7D20
    daddu s3, s4, zero
    daddu a1, v0, zero
    daddu a0, s2, zero
    lui v0, 0x3F80
    addiu a2, sp, 0xA0
    mtc1 v0, $f12
    jal GimSonicBoxPiece_Construct
    addiu a3, sp, 0xB0
L004D134C:
    beqz s3, L004D1360
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
L004D1360:
    beql s4, zero, L004D1378
    daddu a0, s1, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    daddu a0, s1, zero
L004D1378:
    jal func_004D0B40
    addiu a1, zero, 0x2
    daddu a0, s1, zero
    jal func_001099E0
    addiu a1, zero, 0x1
    beql v0, zero, L004D1400
    addiu a0, zero, 0x190
    addiu a0, zero, 0x190
    jal func_000D6BD0
    daddu s0, zero, zero
    daddu s2, v0, zero
    beqz s2, L004D13E8
    nop
    addiu a0, sp, 0x90
    jal func_001F9D00
    addiu a1, s1, 0xC0
    lw a1, 0x1A0(s1)
    lui v0, 0x80
    addiu v0, v0, 0x4546
    daddu a0, s2, zero
    addiu a2, sp, 0x90
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 2
    addu v0, v0, v1
    lh a1, 0x0(v0)
    jal GimExplosion_Construct
    addiu s0, zero, 0x1
L004D13E8:
    beqz s0, L004D1464
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L004D1464
    sw v0, 0x9C(sp)
L004D1400:
    jal func_000D6BD0
    daddu s0, zero, zero
    daddu s2, v0, zero
    beqz s2, L004D1450
    nop
    addiu a0, sp, 0x80
    jal func_001F9D00
    addiu a1, s1, 0xC0
    lw a1, 0x1A0(s1)
    lui v0, 0x80
    addiu v0, v0, 0x4544
    daddu a0, s2, zero
    addiu a2, sp, 0x80
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 2
    addu v0, v0, v1
    lh a1, 0x0(v0)
    jal GimExplosion_Construct
    addiu s0, zero, 0x1
L004D1450:
    beqz s0, L004D1464
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
L004D1464:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L004D14E8
    addiu v0, zero, 0x2
    lw v0, 0x1A4(s1)
    beqz v0, L004D14E4
    nop
    addiu a0, sp, 0x70
    jal func_001F9D00
    addiu a1, s1, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x70
    sw v0, 0x6C(sp)
    addiu a2, sp, 0x60
    lui v0, 0x3F00
    sw zero, 0x60(sp)
    sw v0, 0x64(sp)
    jal func_000ED300
    sw zero, 0x68(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x1
    sw v0, 0x6C(sp)
    jal func_004DE0A0
    sw v0, 0x7C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
L004D14E4:
    addiu v0, zero, 0x2
L004D14E8:
    sb v0, 0x1E0(s1)
    jal func_004E3900
    sb zero, 0x1E1(s1)
    addiu v0, zero, 0x1
L004D14F8:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

