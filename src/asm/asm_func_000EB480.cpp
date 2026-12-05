/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6480(void);
extern "C" void func_000D64A0(void);
extern "C" void func_000D6550(void);
extern "C" void func_000E7490(void);
extern "C" void func_000E77B0(void);
extern "C" void func_000E77C0(void);
extern "C" void func_000E7D50(void);
extern "C" void func_000E8D70(void);
extern "C" void func_000E8D80(void);
extern "C" void func_000EB850(void);
extern "C" void func_000EB880(void);
extern "C" void func_000EB890(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FDA10(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D330(void);
extern "C" void func_0010D470(void);
extern "C" void func_001ED970(void);
extern "C" void func_00364F90(void);
extern "C" void func_0036B960(void);
extern "C" void func_0036CE50(void);
extern "C" void func_00389B60(void);
extern "C" void func_0038A000(void);
extern "C" void func_003A9540(void);
#pragma schedule off
extern "C" asm void func_000EB480(void) {
    addiu sp, sp, -0x90
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x24(a0)
    bnez v0, L000EB764
    daddu s3, a0, zero
    lui a0, 0x88
    jal func_000EB890
    addiu a0, a0, -0x850
    bnel v0, zero, L000EB4D0
    daddu a0, s3, zero
    lui a0, 0x88
    jal func_000EB880
    addiu a0, a0, -0x850
    beql v0, zero, L000EB4E0
    lui a0, 0x88
    daddu a0, s3, zero
L000EB4D0:
    jal func_000E8D80
    addiu a1, zero, 0x5
    b L000EB834
    ld ra, 0x40(sp)
L000EB4E0:
    jal func_000E8D70
    addiu a0, a0, -0x850
    addiu a0, zero, 0x64
    addiu v1, zero, 0xA
    div v0, a0
    mfhi v0
    lui a0, 0x88
    div v0, v1
    mflo s1
    jal func_000E8D70
    addiu a0, a0, -0x850
    addiu v1, zero, 0xA
    lui a0, 0x88
    div v0, v1
    mfhi s0
    jal func_000E7D50
    addiu a0, a0, -0x850
    bnel v0, zero, L000EB5C0
    lui v0, 0x7A
    lui v0, 0x7A
    lui a0, 0x88
    lw s2, 0x7280(v0)
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x58
    bnel v0, v1, L000EB558
    lui v1, 0x7A
    lui v0, 0x7A
    b L000EB644
    lw s2, 0x7288(v0)
L000EB558:
    addiu v0, zero, 0x1
    addiu v1, v1, 0x7290
    sllv v0, v0, s0
    addu v1, v1, s1
    lbu v1, 0x0(v1)
    and v0, v1, v0
    bnel v0, zero, L000EB580
    lui a0, 0x88
    b L000EB644
    nop
L000EB580:
    jal func_000E8D70
    addiu a0, a0, -0x850
    addiu v1, zero, 0x4B
    beql v0, v1, L000EB644
    addiu s2, zero, 0xB4B
    addiu v1, zero, 0x41
    beql v0, v1, L000EB644
    addiu s2, zero, 0xB4A
    addiu v1, zero, 0x23
    beql v0, v1, L000EB644
    addiu s2, zero, 0xB49
    addiu v1, zero, 0xF
    beql v0, v1, L000EB644
    addiu s2, zero, 0xB48
    b L000EB644
    nop
L000EB5C0:
    lui a0, 0x88
    lw s2, 0x7284(v0)
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L000EB5E4
    lui v1, 0x7A
    lui v0, 0x7A
    b L000EB644
    lw s2, 0x728C(v0)
L000EB5E4:
    addiu v0, zero, 0x1
    addiu v1, v1, 0x7298
    sllv v0, v0, s0
    addu v1, v1, s1
    lbu v1, 0x0(v1)
    and v0, v1, v0
    bnel v0, zero, L000EB60C
    lui a0, 0x88
    b L000EB644
    nop
L000EB60C:
    jal func_000E8D70
    addiu a0, a0, -0x850
    addiu v1, zero, 0xAE
    beql v0, v1, L000EB644
    addiu s2, zero, 0xB41
    addiu v1, zero, 0x9B
    beql v0, v1, L000EB644
    addiu s2, zero, 0xB40
    addiu v1, zero, 0x91
    beql v0, v1, L000EB644
    addiu s2, zero, 0xB3F
    addiu v1, zero, 0x7D
    beql v0, v1, L000EB644
    addiu s2, zero, 0xB3E
L000EB644:
    lui a0, 0x88
    daddu s0, zero, zero
    jal func_0010D300
    addiu a0, a0, -0x850
    beqz v0, L000EB698
    nop
    lui a0, 0x88
    jal func_0010D470
    addiu a0, a0, -0x850
    bnez v0, L000EB698
    nop
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000EB690
    addiu s1, zero, 0xB
    b L000EB6C8
    addiu s1, zero, 0x8
L000EB690:
    b L000EB6C8
    addiu s0, zero, 0x1
L000EB698:
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L000EB6B8
    lui a0, 0x88
    addiu s1, zero, 0xB
    b L000EB6C8
    addiu s0, zero, 0x1
L000EB6B8:
    jal func_000E7D50
    addiu a0, a0, -0x850
    addiu s1, zero, 0xB
    addiu s0, zero, 0x1
L000EB6C8:
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000EB740
    daddu a1, s2, zero
    lui a0, 0x88
    jal func_000E77C0
    addiu a0, a0, -0x850
    bnez v0, L000EB73C
    nop
    jal func_000D6480
    addiu a0, zero, 0xB
    lui v0, 0x1F
    addiu a1, zero, 0x1
    ori a0, v0, 0x4000
    daddu a2, zero, zero
    jal func_000D6550
    daddu a3, zero, zero
    jal func_000D64A0
    sw v0, 0x7E8(s3)
    lw t0, 0x7E8(s3)
    daddu a1, s2, zero
    daddu a2, s1, zero
    daddu a3, s0, zero
    jal func_000FD460
    addiu a0, s3, 0x150
    b L000EB758
    lw v1, 0x24(s3)
L000EB73C:
    daddu a1, s2, zero
L000EB740:
    daddu a2, s1, zero
    daddu a3, s0, zero
    addiu a0, s3, 0x150
    jal func_000FD460
    daddu t0, zero, zero
    lw v1, 0x24(s3)
L000EB758:
    addiu v1, v1, 0x1
    b L000EB830
    sw v1, 0x24(s3)
L000EB764:
    jal func_000FD610
    addiu a0, s3, 0x150
    beqz v0, L000EB830
    nop
    daddu a0, s3, zero
    jal func_000E8D80
    addiu a1, zero, 0x5
    jal func_00364F90
    nop
    jal func_0036CE50
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L000EB7F8
    daddu a0, zero, zero
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x35
    bne v0, v1, L000EB7F4
    nop
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036B960
    addiu a1, zero, 0x10
    bnez v0, L000EB7F4
    nop
    lui a1, 0x7C
    addiu a0, sp, 0x50
    jal func_000EB850
    addiu a1, a1, 0x2DE0
    addiu a0, zero, 0x1F4
    jal func_0038A000
    addiu a1, sp, 0x50
    b L000EB804
    nop
L000EB7F4:
    daddu a0, zero, zero
L000EB7F8:
    addiu a1, s3, 0x150
    jal func_00389B60
    daddu a2, zero, zero
L000EB804:
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    addiu a0, s3, 0x150
    daddu s0, v0, zero
    jal func_000FDA10
    addiu a1, zero, 0x4
    daddu a0, s0, zero
    jal func_003A9540
    daddu a1, v0, zero
L000EB830:
    ld ra, 0x40(sp)
L000EB834:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

