/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00125320(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00128410(void);
extern "C" void func_00129260(void);
extern "C" void func_0012A4A0(void);
extern "C" void func_0012AAD0(void);
extern "C" void func_0012D7C0(void);
extern "C" void func_0012D850(void);
extern "C" void func_0012D870(void);
extern "C" void func_0012D880(void);
extern "C" void func_0012DDA0(void);
extern "C" void func_0012E630(void);
extern "C" void func_0012F470(void);
extern "C" void func_00130030(void);
extern "C" void func_00130860(void);
extern "C" void func_00131080(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00138130(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void SQCompiler_Statement(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    b L0012A45C
    daddu s1, a0, zero
L00129F4C:
    lw a1, 0x1C(s1)
    lbu a2, 0x58(s1)
    jal func_00138130
    daddu a3, zero, zero
    lw v1, 0x0(s1)
    addiu v0, zero, 0x127
    beql v1, v0, L0012A380
    daddu a0, s1, zero
    addiu v0, zero, 0x125
    beql v1, v0, L0012A370
    daddu a0, s1, zero
    addiu v0, zero, 0x7B
    beql v1, v0, L0012A330
    lw a0, 0x4(s1)
    addiu v0, zero, 0x133
    beql v1, v0, L0012A320
    daddu a0, s1, zero
    addiu v0, zero, 0x11D
    beql v1, v0, L0012A310
    daddu a0, s1, zero
    addiu v0, zero, 0x123
    beql v1, v0, L0012A268
    lw v0, 0x4(s1)
    addiu v0, zero, 0x113
    beql v1, v0, L0012A1C0
    lw v0, 0x4(s1)
    addiu v0, zero, 0x124
    beql v1, v0, L0012A0B8
    addiu v0, zero, 0x11E
    addiu v0, zero, 0x11E
    beq v1, v0, L0012A0B4
    nop
    addiu v0, zero, 0x11B
    beql v1, v0, L0012A0A4
    daddu a0, s1, zero
    addiu v0, zero, 0x10C
    beql v1, v0, L0012A094
    daddu a0, s1, zero
    addiu v0, zero, 0x117
    beql v1, v0, L0012A084
    daddu a0, s1, zero
    addiu v0, zero, 0x114
    beql v1, v0, L0012A074
    daddu a0, s1, zero
    addiu v0, zero, 0x115
    beql v1, v0, L0012A064
    daddu a0, s1, zero
    addiu v0, zero, 0x112
    beql v1, v0, L0012A054
    daddu a0, s1, zero
    addiu v0, zero, 0x110
    beql v1, v0, L0012A044
    daddu a0, s1, zero
    addiu v0, zero, 0x3B
    beql v1, v0, L0012A034
    daddu a0, s1, zero
    b L0012A3BC
    daddu a0, s1, zero
L0012A034:
    jal func_00126AE0
    nop
    b L0012A3D0
    lw a0, 0x4(s1)
L0012A044:
    jal func_00131080
    nop
    b L0012A3CC
    nop
L0012A054:
    jal func_00130860
    nop
    b L0012A3CC
    nop
L0012A064:
    jal func_00130030
    nop
    b L0012A3CC
    nop
L0012A074:
    jal func_0012F470
    nop
    b L0012A3CC
    nop
L0012A084:
    jal func_0012E630
    nop
    b L0012A3CC
    nop
L0012A094:
    jal func_0012DDA0
    nop
    b L0012A3CC
    nop
L0012A0A4:
    jal func_0012D880
    nop
    b L0012A3CC
    nop
L0012A0B4:
    addiu v0, zero, 0x11E
L0012A0B8:
    bnel v1, v0, L0012A0C8
    lw v0, 0x4(s1)
    b L0012A0D4
    addiu s0, zero, 0x13
L0012A0C8:
    addiu v1, zero, 0x1
    addiu s0, zero, 0x31
    sb v1, 0x21(v0)
L0012A0D4:
    jal func_00126AE0
    daddu a0, s1, zero
    jal func_00125320
    daddu a0, s1, zero
    bnel v0, zero, L0012A164
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s1)
    addiu s2, v0, 0x1
    jal func_00128410
    daddu a0, s1, zero
    addiu v0, zero, 0x13
    bnel s0, v0, L0012A134
    lw v0, 0x4(s1)
    lw a0, 0x4(s1)
    lw a2, 0xC8(a0)
    blez a2, L0012A130
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0012A130:
    lw v0, 0x4(s1)
L0012A134:
    sw s2, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s1)
    lw a0, 0x4(s1)
    daddu a1, s0, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012A3CC
    nop
L0012A164:
    bnel s0, v0, L0012A194
    lw v0, 0x4(s1)
    lw a0, 0x4(s1)
    lw a2, 0xC8(a0)
    blez a2, L0012A190
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0012A190:
    lw v0, 0x4(s1)
L0012A194:
    addiu v1, zero, -0x1
    daddu a1, s0, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s1)
    jal func_00126930
    daddu t1, zero, zero
    b L0012A3CC
    nop
L0012A1C0:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L0012A1E4
    lw v0, 0x4(s1)
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s1)
L0012A1E4:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L0012A224
    lw a0, 0x4(s1)
    lw v0, 0x4(s1)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s1)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s1)
L0012A224:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s1)
    sw v0, 0x4C(sp)
    addiu a1, sp, 0x4C
    lw v0, 0x4(s1)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s1, zero
    b L0012A3CC
    nop
L0012A268:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L0012A28C
    lw v0, 0x4(s1)
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s1)
L0012A28C:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L0012A2CC
    lw a0, 0x4(s1)
    lw v0, 0x4(s1)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s1)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s1)
L0012A2CC:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s1)
    sw v0, 0x48(sp)
    addiu a1, sp, 0x48
    lw v0, 0x4(s1)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s1, zero
    b L0012A3CC
    nop
L0012A310:
    jal func_0012AAD0
    nop
    b L0012A3CC
    nop
L0012A320:
    jal func_0012A4A0
    nop
    b L0012A3CC
    nop
L0012A330:
    jal func_00137200
    nop
    daddu s0, v0, zero
    jal func_00126AE0
    daddu a0, s1, zero
    jal SQCompiler_Statement
    daddu a0, s1, zero
    addiu a0, sp, 0x40
    daddu a1, s1, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s1)
    jal func_00137210
    daddu a1, s0, zero
    b L0012A3CC
    nop
L0012A370:
    jal func_00129260
    nop
    b L0012A3CC
    nop
L0012A380:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s1, zero
    jal func_00137050
    lw a0, 0x4(s1)
    lw a0, 0x4(s1)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012A3CC
    nop
L0012A3BC:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s1)
L0012A3CC:
    lw a0, 0x4(s1)
L0012A3D0:
    jal func_00124960
    nop
    lw a1, 0x18(s1)
    addiu v1, zero, 0x7D
    beql a1, v1, L0012A460
    lw a0, 0x0(s1)
    addiu v1, zero, 0x3B
    beq a1, v1, L0012A45C
    nop
    lw a0, 0x0(s1)
    bnel a0, v1, L0012A410
    xori v1, a1, 0xA
    jal func_0013C050
    addiu a0, s1, 0x10
    b L0012A45C
    sw v0, 0x0(s1)
L0012A410:
    sltiu v1, v1, 0x1
    bnez v1, L0012A424
    nop
    xor v1, a0, zero
    sltiu v1, v1, 0x1
L0012A424:
    bnez v1, L0012A434
    nop
    xori v1, a0, 0x7D
    sltiu v1, v1, 0x1
L0012A434:
    bnez v1, L0012A444
    nop
    xori v1, a0, 0x3B
    sltiu v1, v1, 0x1
L0012A444:
    bnez v1, L0012A45C
    nop
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4BD0
L0012A45C:
    lw a0, 0x0(s1)
L0012A460:
    addiu v1, zero, 0x7D
    beql a0, v1, L0012A488
    ld ra, 0x30(sp)
    addiu v1, zero, 0x12D
    beq a0, v1, L0012A484
    nop
    addiu v1, zero, 0x12C
    bnel a0, v1, L00129F4C
    lw a0, 0x4(s1)
L0012A484:
    ld ra, 0x30(sp)
L0012A488:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on
/* SQCompiler_Statement was func_00129F30 (address 0x00129F30); evidence: analysis/naming/names.csv */
