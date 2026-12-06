/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void DisplayerBase_Construct2(void);
extern "C" void Heap_Alloc(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000E2BC0(void);
extern "C" void TObject_Construct(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000E5580(void);
extern "C" void func_00222DC0(void);
extern "C" void func_0031B570(void);
extern "C" void func_003457F0(void);
extern "C" void func_00364F90(void);
extern "C" void func_003654E0(void);
extern "C" void func_0036A100(void);
extern "C" void func_0036A120(void);
extern "C" void CsdCursor_Construct(void);
extern "C" void __construct_array(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004A9990(void) {
    addiu sp, sp, -0x70
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_000E2BC0
    daddu s0, a0, zero
    jal func_0031B570
    addiu a0, s0, 0x124
    jal func_00222DC0
    addiu a0, s0, 0x128
    lui v0, 0x4400
    sw zero, 0x48(sp)
    sw v0, 0x40(sp)
    addiu v1, sp, 0x50
    lui v0, 0x43E0
    sw zero, 0x4C(sp)
    sw v0, 0x44(sp)
    daddu a0, zero, zero
L004A99DC:
    sll v0, a0, 2
    addu v0, v1, v0
    addiu a0, a0, 0x1
    sw zero, 0x0(v0)
    sltiu v0, a0, 0x3
    bnez v0, L004A99DC
    nop
    addiu a0, s0, 0x138
    jal CsdCursor_Construct
    addiu a1, sp, 0x40
    addiu a0, sp, 0x50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x10
    lui a2, 0x10
    addiu a0, s0, 0x18C
    addiu a1, a1, -0x2F70
    addiu a2, a2, -0x2F40
    addiu a3, zero, 0x2C
    jal __construct_array
    addiu t0, zero, 0x3
    lui a1, 0x21
    lui a2, 0x21
    addiu a0, s0, 0x210
    addiu a1, a1, 0x6C70
    addiu a2, a2, 0x6D00
    addiu a3, zero, 0x18
    jal __construct_array
    addiu t0, zero, 0x3
    addiu s1, s0, 0x268
    lui a1, 0x4B
    lui a2, 0x4B
    addiu a1, a1, -0x62C0
    daddu a0, s1, zero
    addiu a2, a2, -0x6320
    addiu a3, zero, 0x30
    jal __construct_array
    addiu t0, zero, 0xE
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L004A9AF4
    daddu s2, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004A9ADC
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004A9ACC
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
    addiu a2, a2, -0x7C40
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L004A9ACC:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004A9ADC:
    jal func_000E5540
    addiu a1, zero, 0xD
    daddu a0, s2, zero
    jal func_003457F0
    daddu a1, v0, zero
    daddu s2, v0, zero
L004A9AF4:
    sw s2, 0x2EC(s1)
    addiu v0, zero, 0x1
    sb v0, 0x94(s2)
    sw v0, 0xA4(s2)
    jal func_00364F90
    sw zero, 0x2E0(s1)
    jal func_0036A120
    daddu a0, v0, zero
    andi v0, v0, 0xFFFF
    daddu a1, zero, zero
    addiu v0, v0, 0xF
    daddu a2, zero, zero
    sll a0, v0, 1
    jal Heap_Alloc
    daddu a3, zero, zero
    sw v0, 0x2B0(s1)
    lui a0, 0x8A
    sw zero, 0x58C(s0)
    lui v0, 0x8A
    sw zero, 0x590(s0)
    addiu a0, a0, 0x4618
    lwc1 $f2, 0x4618(v0)
    addiu v1, zero, -0x1
    lwc1 $f1, 0x4(a0)
    lwc1 $f0, 0x8(a0)
    swc1 $f2, 0x60(sp)
    swc1 $f1, 0x64(sp)
    swc1 $f0, 0x68(sp)
    lwc1 $f2, 0x60(sp)
    lwc1 $f1, 0x64(sp)
    lwc1 $f0, 0x68(sp)
    swc1 $f2, 0x598(s0)
    swc1 $f1, 0x59C(s0)
    swc1 $f0, 0x5A0(s0)
    swc1 $f2, 0x5A4(s0)
    swc1 $f1, 0x5A8(s0)
    swc1 $f0, 0x5AC(s0)
    sb zero, 0x188(s0)
    sw v1, 0x584(s0)
    jal func_00364F90
    sw v1, 0x588(s0)
    jal func_003654E0
    daddu a0, v0, zero
    addiu v0, v0, -0x10
    daddu s2, zero, zero
    sw v0, 0x57C(s0)
    daddu s1, zero, zero
    sll v0, s1, 2
L004A9BB4:
    addu v0, s0, v0
    jal func_00364F90
    sw s2, 0x558(v0)
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s1, zero
    andi v0, v0, 0xFFFF
    addiu s1, s1, 0x1
    addu s2, s2, v0
    sltiu v0, s1, 0x8
    bnel v0, zero, L004A9BB4
    sll v0, s1, 2
    jal func_00364F90
    nop
    jal func_0036A120
    daddu a0, v0, zero
    andi v0, v0, 0xFFFF
    addiu a0, zero, 0x58
    addiu v0, v0, 0xF
    jal func_000D6BD0
    sw v0, 0x578(s0)
    beqz v0, L004A9CBC
    daddu s2, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004A9C68
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004A9C58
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
    addiu a2, a2, -0x7C40
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L004A9C58:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004A9C68:
    lw s1, 0x590(s0)
    jal func_000E5540
    addiu a1, zero, 0xC
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s2, zero
    lui v0, 0x86
    addiu a0, s2, 0x20
    addiu v0, v0, -0x4360
    jal DisplayerBase_Construct2
    sw v0, 0x1C(s2)
    addiu v1, s0, 0x228
    addiu v0, zero, 0x2
    sw v1, 0x4C(s2)
    daddu a0, s2, zero
    sw v0, 0x50(s2)
    addiu a1, zero, 0x4
    sw s1, 0x54(s2)
    lw v0, -0x5880(gp)
    jal func_000E5580
    sw v0, 0x0(s2)
L004A9CBC:
    sw s2, 0x58C(s0)
    daddu v0, s0, zero
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

