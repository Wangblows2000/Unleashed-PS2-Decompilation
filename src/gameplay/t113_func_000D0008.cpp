#include "common.h"
// crt0 entry (_start-style): clears GPR/HI/LO/SA/FPR files, zeroes bss, sets gp/sp via syscalls 0x3C/0x3D; not expressible in C.
#pragma schedule off
extern "C" void func_00662758(void);
extern "C" void func_006584E0(void);
extern "C" void func_004FF610(void);
extern "C" void func_0067CC08(void);
extern "C" asm void func_000D0008(void) {
    padduw at, zero, zero
    padduw v0, zero, zero
    padduw v1, zero, zero
    padduw a0, zero, zero
    padduw a1, zero, zero
    padduw a2, zero, zero
    padduw a3, zero, zero
    padduw t0, zero, zero
    padduw t1, zero, zero
    padduw t2, zero, zero
    padduw t3, zero, zero
    padduw t4, zero, zero
    padduw t5, zero, zero
    padduw t6, zero, zero
    padduw t7, zero, zero
    padduw s0, zero, zero
    padduw s1, zero, zero
    padduw s2, zero, zero
    padduw s3, zero, zero
    padduw s4, zero, zero
    padduw s5, zero, zero
    padduw s6, zero, zero
    padduw s7, zero, zero
    padduw t8, zero, zero
    padduw t9, zero, zero
    padduw gp, zero, zero
    padduw sp, zero, zero
    padduw fp, zero, zero
    padduw ra, zero, zero
    mthi zero
    mthi1 zero
    mtlo zero
    mtlo1 zero
    mtsah zero, 0x0
    mtc1 zero, f0
    mtc1 zero, f1
    mtc1 zero, f2
    mtc1 zero, f3
    mtc1 zero, f4
    mtc1 zero, f5
    mtc1 zero, f6
    mtc1 zero, f7
    mtc1 zero, f8
    mtc1 zero, f9
    mtc1 zero, f10
    mtc1 zero, f11
    mtc1 zero, f12
    mtc1 zero, f13
    mtc1 zero, f14
    mtc1 zero, f15
    mtc1 zero, f16
    mtc1 zero, f17
    mtc1 zero, f18
    mtc1 zero, f19
    mtc1 zero, f20
    mtc1 zero, f21
    mtc1 zero, f22
    mtc1 zero, f23
    mtc1 zero, f24
    mtc1 zero, f25
    mtc1 zero, f26
    mtc1 zero, f27
    mtc1 zero, f28
    mtc1 zero, f29
    mtc1 zero, f30
    mtc1 zero, f31
    adda.s f0, f1
    sync.p 
    ctc1 zero, $31
    lui v0, 0x87
    lui v1, 0x9A
    addiu v0, v0, 0x2C00
    addiu v1, v1, 0x6980
L1:
    andi a0, v0, 0xF
    beqz a0, LD014C
    nop 
    sb zero, 0x0(v0)
    addiu v0, v0, 0x1
    nop 
    j L1
    nop 
LD014C:
    lui a0, 0xFFFF
    ori a0, a0, 0xFFF0
    and a0, v1, a0
L2:
    beq v0, a0, L3
    nop 
    sq zero, 0x0(v0)
    addiu v0, v0, 0x10
    nop 
    nop 
    j L2
    nop 
L3:
    beq v0, v1, LD0198
    nop 
    sb zero, 0x0(v0)
    addiu v0, v0, 0x1
    nop 
    nop 
    j L3
    nop 
LD0198:
    lui a0, 0x87
    lui a1, 0x0
    lui a2, 0xD
    lui a3, 0x8A
    lui t0, 0xD
    addiu a0, a0, 0x7F70
    addiu a1, a1, -0x1
    addiu a2, a2, 0x0
    addiu a3, a3, 0x4D80
    addiu t0, t0, 0x220
    or gp, a0, zero
    addiu v1, zero, 0x3C
    syscall 0
    or sp, v0, zero
    lui a0, 0x9A
    lui a1, 0x0
    addiu a0, a0, 0x6980
    addiu a1, a1, -0x1
    addiu v1, zero, 0x3D
    syscall 0
    jal func_00662758
    nop 
    jal func_006584E0
    or a0, zero, zero
    ei 
    lui v0, 0x8A
    addiu v0, v0, 0x4D80
    lw a0, 0x0(v0)
    jal func_004FF610
    addiu a1, v0, 0x4
    j func_0067CC08
    or a0, v0, zero
}
