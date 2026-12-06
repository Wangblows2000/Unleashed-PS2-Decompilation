/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void CVector_Destruct(void);
extern "C" void func_000E52E0(void);
extern "C" void func_000E5920(void);
extern "C" void func_000E62E0(void);
extern "C" void func_000E7490(void);
extern "C" void func_000E77B0(void);
extern "C" void func_000E77C0(void);
extern "C" void func_000E7D50(void);
extern "C" void func_000E7F90(void);
extern "C" void func_000E7FA0(void);
extern "C" void func_000E7FB0(void);
extern "C" void func_000E80E0(void);
extern "C" void func_000E8D80(void);
extern "C" void func_000EA5E0(void);
extern "C" void func_000EB880(void);
extern "C" void func_000EBA80(void);
extern "C" void func_000EBD50(void);
extern "C" void CVector_Construct2(void);
extern "C" void func_000ECB60(void);
extern "C" void func_000ECB70(void);
extern "C" void func_000ECB80(void);
extern "C" void func_000ECBA0(void);
extern "C" void func_000ECBC0(void);
extern "C" void func_000ECC20(void);
extern "C" void Message_MsgSetPosition_Destruct(void);
extern "C" void Message_MsgSetRotation_Destruct(void);
extern "C" void Message_MsgSetRotation_Construct(void);
extern "C" void Message_MsgSetPosition_Construct(void);
extern "C" void func_000ECE90(void);
extern "C" void func_000ECEF0(void);
extern "C" void func_000ECF30(void);
extern "C" void func_000ECF40(void);
extern "C" void func_000ECFA0(void);
extern "C" void func_000ED050(void);
extern "C" void func_000ED090(void);
extern "C" void func_000ED0C0(void);
extern "C" void func_000F0130(void);
extern "C" void func_000F01E0(void);
extern "C" void SendMsgResetForRestartStageBeforeSet(void);
extern "C" void SendMsgResetForRestartStage(void);
extern "C" void SendMsgSetStartTransform(void);
extern "C" void func_000F6230(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010CF30(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D330(void);
extern "C" void func_0010D340(void);
extern "C" void func_0010D350(void);
extern "C" void func_0010D470(void);
extern "C" void func_00110D40(void);
extern "C" void func_001ECBE0(void);
extern "C" void func_001ECFD0(void);
extern "C" void func_001ED750(void);
extern "C" void func_001ED790(void);
extern "C" void func_001ED9C0(void);
extern "C" void func_001EDF80(void);
extern "C" void func_001F6F50(void);
extern "C" void func_001F7740(void);
extern "C" void func_001F7960(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_0025A300(void);
extern "C" void func_00291170(void);
extern "C" void func_002C07B0(void);
extern "C" void func_002C0B40(void);
extern "C" void func_002C0B90(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C0F70(void);
extern "C" void func_002C0F80(void);
extern "C" void func_002C1070(void);
extern "C" void func_002C5520(void);
extern "C" void func_00324B40(void);
extern "C" void func_00364F90(void);
extern "C" void func_003695C0(void);
extern "C" void func_00369F60(void);
extern "C" void func_004632F0(void);
#pragma schedule off
extern "C" asm void func_000EBE40(void) {
    addiu sp, sp, -0x230
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    jal func_000E77B0
    sq s0, 0x0(sp)
    jal func_001ED9C0
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_004632F0
    daddu a1, zero, zero
    jal func_000E80E0
    daddu a0, s4, zero
    jal func_000E5920
    nop
    jal func_000E52E0
    daddu a0, v0, zero
    lw a0, 0x8(s4)
    lw t9, 0x10(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    lui a0, 0x88
    addiu s3, zero, 0x2
    jal func_0010D300
    addiu a0, a0, -0x850
    bnez v0, L000EBEEC
    nop
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    bnez v0, L000EBEEC
    nop
    lui a0, 0x88
    jal func_000E7D50
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bne v0, v1, L000EBF1C
    nop
L000EBEEC:
    lui a0, 0x88
    jal func_0010D470
    addiu a0, a0, -0x850
    beql v0, zero, L000EBF1C
    addiu s3, zero, 0x1
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bne v0, v1, L000EBF1C
    nop
    addiu s3, zero, 0x1
L000EBF1C:
    lui a0, 0x88
    jal func_000EB880
    addiu a0, a0, -0x850
    beql v0, zero, L000EBFF4
    daddu s2, zero, zero
    lui a0, 0x88
    jal func_000E77C0
    addiu a0, a0, -0x850
    jal func_000E77B0
    daddu s2, v0, zero
    daddu s1, v0, zero
    daddu a0, s4, zero
    jal func_000F0130
    daddu a1, s2, zero
    daddu s0, v0, zero
    daddu a0, s4, zero
    jal func_000F01E0
    daddu a1, s2, zero
    addiu a0, sp, 0xB0
    jal func_000ED090
    daddu a1, v0, zero
    daddu a1, s1, zero
    daddu a2, s2, zero
    daddu a3, s0, zero
    daddu t0, v0, zero
    addiu a0, s4, 0x6EC
    jal func_0025A300
    daddu t1, zero, zero
    b L000EC004
    addiu v0, zero, 0x1
L000EBF94:
    addu v0, v0, s2
    sll v0, v0, 4
    addu v0, s4, v0
    jal func_000E77B0
    lw s1, 0x1A8(v0)
    daddu s0, v0, zero
    daddu a0, s4, zero
    jal func_000F0130
    daddu a1, s1, zero
    daddu s5, v0, zero
    daddu a0, s4, zero
    jal func_000F01E0
    daddu a1, s1, zero
    addiu a0, sp, 0x70
    jal func_000ED090
    daddu a1, v0, zero
    daddu a1, s0, zero
    daddu a2, s1, zero
    daddu a3, s5, zero
    daddu t0, v0, zero
    addiu a0, s4, 0x6EC
    jal func_0025A300
    daddu t1, zero, zero
    addiu s2, s2, 0x1
L000EBFF4:
    slt v0, s2, s3
    bnel v0, zero, L000EBF94
    sll v0, s2, 1
    addiu v0, zero, 0x1
L000EC004:
    lui a0, 0x88
    addiu a0, a0, -0x850
    jal func_0010D330
    sw v0, 0x22C(sp)
    beql v0, zero, L000EC10C
    addiu a0, sp, 0x200
    addiu a0, sp, 0x220
    jal SendMsgResetForRestartStageBeforeSet
    addiu a1, sp, 0x22C
    addiu a0, sp, 0x218
    jal func_000ED050
    addiu a1, sp, 0x220
    jal func_000E77B0
    nop
    jal func_001ECFD0
    daddu a0, v0, zero
    jal func_000E77B0
    daddu s0, v0, zero
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED750
    addiu a2, zero, 0x1
    lui a1, 0x7A
    daddu a0, s0, zero
    daddu a3, v0, zero
    addiu a1, a1, 0x72A0
    addiu a2, zero, 0xE04
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x218
    addiu a0, sp, 0x218
    jal func_000ECFA0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x220
    jal func_000ECF40
    addiu a1, zero, -0x1
    addiu a0, sp, 0x210
    jal SendMsgResetForRestartStageBeforeSet
    addiu a1, sp, 0x22C
    addiu a0, sp, 0x208
    jal func_000ED050
    addiu a1, sp, 0x210
    jal func_000E77B0
    nop
    jal func_001ECFD0
    daddu a0, v0, zero
    jal func_000E77B0
    daddu s0, v0, zero
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    jal func_001ED750
    daddu a2, a1, zero
    lui a1, 0x7A
    daddu a0, s0, zero
    daddu a3, v0, zero
    addiu a1, a1, 0x72A0
    addiu a2, zero, 0xE05
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x208
    addiu a0, sp, 0x208
    jal func_000ECFA0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x210
    jal func_000ECF40
    addiu a1, zero, -0x1
    b L000EC17C
    nop
L000EC10C:
    jal SendMsgResetForRestartStageBeforeSet
    addiu a1, sp, 0x22C
    addiu a0, sp, 0x1F8
    jal func_000ED050
    addiu a1, sp, 0x200
    jal func_000E77B0
    nop
    jal func_001ECFD0
    daddu a0, v0, zero
    jal func_000E77B0
    daddu s0, v0, zero
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7A
    daddu a0, s0, zero
    daddu a3, v0, zero
    addiu a1, a1, 0x72A0
    addiu a2, zero, 0xE07
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x1F8
    addiu a0, sp, 0x1F8
    jal func_000ECFA0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x200
    jal func_000ECF40
    addiu a1, zero, -0x1
L000EC17C:
    lui a0, 0x88
    jal func_000ECF30
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2
    bnel v0, v1, L000EC238
    daddu s0, zero, zero
    lui a0, 0x88
    jal func_000E77C0
    addiu a0, a0, -0x850
    jal func_001F7740
    sw v0, -0x5280(gp)
    lui a0, 0x88
    daddu s0, v0, zero
    jal func_000E77C0
    addiu a0, a0, -0x850
    daddu a0, s0, zero
    jal func_001F7960
    daddu a1, v0, zero
    lui a0, 0x88
    daddu s0, v0, zero
    jal func_000E77C0
    addiu a0, a0, -0x850
    daddu a0, s4, zero
    jal func_000F01E0
    daddu a1, v0, zero
    daddu a0, s0, zero
    jal func_001F6F50
    daddu a1, v0, zero
    b L000EC244
    nop
L000EC1F4:
    addu v0, v0, s0
    sll v0, v0, 4
    addu v0, s4, v0
    lw s1, 0x1A8(v0)
    jal func_001F7740
    sw s1, -0x5280(gp)
    daddu a0, v0, zero
    jal func_001F7960
    daddu a1, s1, zero
    daddu a1, s1, zero
    daddu a0, s4, zero
    jal func_000F01E0
    daddu s1, v0, zero
    daddu a0, s1, zero
    jal func_001F6F50
    daddu a1, v0, zero
    addiu s0, s0, 0x1
L000EC238:
    slt v0, s0, s3
    bnel v0, zero, L000EC1F4
    sll v0, s0, 1
L000EC244:
    lui a0, 0x88
    jal func_000EBA80
    addiu a0, a0, -0x850
    beql v0, zero, L000EC29C
    addiu a0, sp, 0x1C0
    daddu s0, zero, zero
    sll v0, s0, 1
L000EC260:
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, s4, v0
    lw a1, 0x728(v0)
    bltzl a1, L000EC28C
    addiu s0, s0, 0x1
    jal func_00110D40
    lw a0, 0x18(s4)
    addiu s0, s0, 0x1
L000EC28C:
    slti v0, s0, 0x3
    bnel v0, zero, L000EC260
    sll v0, s0, 1
    addiu a0, sp, 0x1C0
L000EC29C:
    jal CVector_Construct2
    nop
    jal func_000EBD50
    addiu a0, sp, 0x1B0
    daddu a0, s4, zero
    addiu a1, sp, 0x1C0
    jal func_000ED0C0
    addiu a2, sp, 0x1B0
    addiu a0, sp, 0x170
    jal func_001FA1B0
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x170
    jal func_001F9D70
    addiu a1, sp, 0x1C0
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    jal func_001EDF80
    addiu a1, sp, 0x170
    lui a0, 0x88
    jal func_000E7D50
    addiu a0, a0, -0x850
    bnel v0, zero, L000EC37C
    addiu a0, sp, 0x150
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x1C0
    jal SendMsgSetStartTransform
    addiu a2, sp, 0x1B0
    addiu a0, sp, 0x1E8
    jal func_000ECEF0
    addiu a1, sp, 0x1F0
    jal func_000E77B0
    nop
    jal func_001ECFD0
    daddu a0, v0, zero
    jal func_000E77B0
    daddu s0, v0, zero
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7A
    daddu a0, s0, zero
    daddu a3, v0, zero
    addiu a1, a1, 0x72A0
    addiu a2, zero, 0xE40
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x1E8
    addiu a0, sp, 0x1E8
    jal func_000ECFA0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1F0
    jal func_000ECE90
    addiu a1, zero, -0x1
    b L000EC404
    addiu a0, sp, 0x1E0
L000EC37C:
    jal Message_MsgSetPosition_Construct
    addiu a1, sp, 0x1C0
    addiu a0, sp, 0x130
    jal Message_MsgSetRotation_Construct
    addiu a1, sp, 0x1B0
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    lw t9, 0x1C(v0)
    daddu a0, v0, zero
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0x150
    jal func_000E77B0
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    lw t9, 0x1C(v0)
    daddu a0, v0, zero
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0x130
    addiu a0, sp, 0x130
    jal Message_MsgSetRotation_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x150
    jal Message_MsgSetPosition_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1E0
L000EC404:
    jal SendMsgResetForRestartStage
    addiu a1, sp, 0x22C
    addiu a0, sp, 0x1D8
    jal func_000ECC20
    addiu a1, sp, 0x1E0
    jal func_000E77B0
    nop
    jal func_001ECFD0
    daddu a0, v0, zero
    jal func_000E77B0
    daddu s0, v0, zero
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7A
    daddu a0, s0, zero
    daddu a3, v0, zero
    addiu a1, a1, 0x72A0
    addiu a2, zero, 0xE4A
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x1D8
    addiu a0, sp, 0x1D8
    jal func_000ECFA0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1E0
    jal func_000ECBC0
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    jal func_000E62E0
    daddu a1, zero, zero
    lw a0, 0x6F8(s4)
    jal func_00291170
    daddu a1, v0, zero
    lw a0, 0x4(s4)
    jal func_000E62E0
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_000F6230
    addiu a1, zero, 0x2AAA
    jal func_000E77B0
    nop
    jal func_001ECBE0
    daddu a0, v0, zero
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x58
    bne v0, v1, L000EC510
    nop
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beqz v0, L000EC4F8
    nop
    jal func_000E77B0
    nop
    jal func_000ECBA0
    daddu a0, v0, zero
    b L000EC520
    nop
L000EC4F8:
    jal func_000E77B0
    nop
    jal func_000ECB80
    daddu a0, v0, zero
    b L000EC520
    nop
L000EC510:
    jal func_000E77B0
    nop
    jal func_000ECBA0
    daddu a0, v0, zero
L000EC520:
    jal func_00364F90
    nop
    lui a0, 0x88
    daddu s0, v0, zero
    jal func_000E7490
    addiu a0, a0, -0x850
    daddu a0, s0, zero
    jal func_003695C0
    daddu a1, v0, zero
    lui a0, 0x88
    jal func_000EA5E0
    addiu a0, a0, -0x850
    jal func_00364F90
    lhu s0, 0x0(v0)
    daddu a0, s0, zero
    jal func_0010CF30
    daddu s0, v0, zero
    daddu a0, s0, zero
    jal func_00369F60
    daddu a1, v0, zero
    jal func_000ECB70
    daddu a0, zero, zero
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L000EC5B0
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_002C5520
    addiu a1, zero, 0x4
    b L000EC6BC
    nop
L000EC5B0:
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x3A
    bnel v0, v1, L000EC5E8
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_002C5520
    addiu a1, zero, 0x4
    b L000EC6BC
    nop
L000EC5E8:
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x58
    bnel v0, v1, L000EC620
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_002C5520
    addiu a1, zero, 0x4
    b L000EC6BC
    nop
L000EC620:
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000EC658
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_002C5520
    addiu a1, zero, 0x2
    b L000EC6BC
    nop
L000EC658:
    jal func_000E7D50
    addiu a0, a0, -0x850
    bnel v0, zero, L000EC68C
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_002C5520
    addiu a1, zero, 0x1
    b L000EC6BC
    nop
L000EC68C:
    jal func_000E7D50
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bne v0, v1, L000EC6BC
    nop
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_002C5520
    addiu a1, zero, 0x2
L000EC6BC:
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L000EC6FC
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_000ECB60
    nop
    b L000EC774
    nop
L000EC6FC:
    jal func_000E7D50
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bne v0, v1, L000EC750
    nop
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnez v0, L000EC750
    nop
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_000ECB60
    nop
    b L000EC774
    nop
L000EC750:
    jal func_000E7FB0
    nop
    jal func_000E7F90
    daddu a0, v0, zero
    daddu a0, v0, zero
    lui v0, 0x4120
    mtc1 v0, $f12
    jal func_000ECB60
    nop
L000EC774:
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    beql v0, zero, L000ECB14
    daddu a0, s4, zero
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    jal func_002C07B0
    daddu a0, v0, zero
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    lui a0, 0x88
    daddu s0, v0, zero
    jal func_000E7490
    addiu a0, a0, -0x850
    daddu a0, s0, zero
    jal func_002C0F70
    daddu a1, v0, zero
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x6
    bne v0, v1, L000EC824
    nop
    lui a0, 0x88
    jal func_0010D350
    addiu a0, a0, -0x850
    beqz v0, L000EC824
    nop
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x4
    jal func_002C0BE0
    daddu a2, zero, zero
    b L000ECAD0
    nop
L000EC824:
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L000EC860
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x3D
    jal func_002C0BE0
    daddu a2, zero, zero
    b L000ECAD0
    nop
L000EC860:
    jal func_000E7D50
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bnel v0, v1, L000EC9E8
    lui a0, 0x88
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x57
    bnel v0, v1, L000EC8B4
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x23
    jal func_002C0BE0
    daddu a2, zero, zero
    b L000ECAD0
    nop
L000EC8B4:
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L000EC8EC
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x22
    jal func_002C0BE0
    daddu a2, zero, zero
    b L000ECAD0
    nop
L000EC8EC:
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x54
    beq v0, v1, L000EC918
    nop
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x55
    bne v0, v1, L000EC940
    nop
L000EC918:
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x2
    jal func_002C0F80
    addiu a2, zero, 0x5A
    b L000ECAD0
    nop
L000EC940:
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x1
    jal func_002C0F80
    addiu a2, zero, 0x5A
    addiu v0, zero, 0x1
    sw zero, 0x114(sp)
    sw v0, 0x118(sp)
    addiu v0, zero, 0x12C
    sw zero, 0x120(sp)
    sw v0, 0x11C(sp)
    jal func_000E7FB0
    sw zero, 0x124(sp)
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, sp, 0x110
    addiu a2, zero, 0x2
    jal func_002C1070
    addiu a3, zero, 0x5A
    addiu v0, zero, 0x1
    sw zero, 0x104(sp)
    sw v0, 0xF4(sp)
    addiu v0, zero, 0x4
    sw v0, 0xF8(sp)
    addiu v0, zero, 0x12C
    sw v0, 0xFC(sp)
    addiu v0, zero, 0x1C2
    jal func_000E7FB0
    sw v0, 0x100(sp)
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, sp, 0xF0
    addiu a2, zero, 0x2
    jal func_002C1070
    addiu a3, zero, 0x5A
    b L000ECAD0
    nop
L000EC9E8:
    jal func_000E7D50
    addiu a0, a0, -0x850
    bnez v0, L000ECAD0
    nop
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beqz v0, L000ECAB0
    nop
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000ECA4C
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x24
    jal func_002C0BE0
    daddu a2, zero, zero
    b L000ECAD0
    nop
L000ECA4C:
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x58
    bne v0, v1, L000ECA88
    nop
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x26
    jal func_002C0BE0
    daddu a2, zero, zero
    b L000ECAD0
    nop
L000ECA88:
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x21
    jal func_002C0BE0
    daddu a2, zero, zero
    b L000ECAD0
    nop
L000ECAB0:
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_002C0F80
    addiu a2, zero, 0x5A
L000ECAD0:
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_002C0B90
    addiu a2, zero, 0x5
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x1
    jal func_002C0B40
    addiu a2, zero, 0x5
    daddu a0, s4, zero
L000ECB14:
    jal func_000E8D80
    addiu a1, zero, 0x8
    jal func_00324B40
    nop
    addiu a0, sp, 0x1C0
    addiu a1, zero, -0x1
    jal CVector_Destruct
    sb zero, 0x6C(s4)
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x230
}
#pragma schedule on

