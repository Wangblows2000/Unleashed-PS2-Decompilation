/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0015E8F0(void);
extern "C" void func_0015F480(void);
extern "C" void func_0015F500(void);
extern "C" void func_0015F5A0(void);
extern "C" void func_0015F640(void);
extern "C" void func_0015F6E0(void);
extern "C" void func_0015F6F0(void);
extern "C" void func_0015F750(void);
extern "C" void func_0015F7B0(void);
extern "C" void func_0015F810(void);
extern "C" void func_0015F870(void);
extern "C" void func_0015F8D0(void);
extern "C" void func_0015F930(void);
extern "C" void func_0015F990(void);
extern "C" void func_00160900(void);
extern "C" void func_001C3A00(void);
#pragma schedule off
extern "C" asm void func_001C0A10(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    lw a3, -0x6FB4(gp)
    daddu a1, a2, zero
    addiu a0, s0, 0x150
    lui a2, 0x76
    jal func_00160900
    addiu a2, a2, -0x4D90
    lw t9, 0x1C(s1)
    lw t9, 0x2D0(t9)
    jalr ra, t9
    daddu a0, s1, zero
    daddu a1, v0, zero
    jal func_0015E8F0
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_0015F480
    daddu a1, zero, zero
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB0
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x1
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x57
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x58
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x59
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x63
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x5B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x5C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x5D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x5E
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x5F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x60
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x61
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x62
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x5A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xD
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xE
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xF
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x10
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x11
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x12
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x13
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x14
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x15
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x16
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x17
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x18
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x19
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x1A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x64
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x65
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x66
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x67
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x6F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x70
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x9D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x9C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x9E
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA0
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x9F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA1
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x2
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x6E
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x6D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x5
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x6
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x7
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x8
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x9
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x68
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x69
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x6A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x6B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x6C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x42
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x43
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x44
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x45
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x46
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x47
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x48
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x49
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x4A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x4B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x4C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x4D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x4E
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x4F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x37
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x38
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x39
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x3A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x3B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x3C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x3D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x1B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x1C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x1D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x1F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x20
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x21
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x22
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x23
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x24
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x25
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x26
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x27
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x28
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x29
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x2A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x2B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x2C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x2D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x2E
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x2F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x30
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x31
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x32
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x83
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x84
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x85
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x86
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x87
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x88
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x89
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x8A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x8B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x8C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x8D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x8E
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x8F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x90
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x91
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x92
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x93
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x94
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x95
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x3E
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x3F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x40
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x41
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x50
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x51
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x52
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x53
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x71
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x72
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x73
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x96
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x97
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x98
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x99
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x9A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x9B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x33
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x34
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x35
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x36
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA2
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA3
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA4
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x74
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x75
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x76
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x77
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x7A
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x7F
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x80
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x82
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA5
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA7
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x7C
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x7B
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x7E
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x7D
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xA8
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x3
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0x4
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB1
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB2
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB3
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB4
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB5
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB6
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB7
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB8
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xB9
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xBA
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xBB
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC2
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC3
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC4
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC5
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC6
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC7
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC8
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC9
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xBC
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xBD
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xBE
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xBF
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC0
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xC1
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xCA
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xCB
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xCC
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xCD
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xCE
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xCF
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xD0
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xD1
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xD2
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xD3
    daddu a0, s0, zero
    jal func_0015F480
    addiu a1, zero, 0xD4
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_001C3A00
    daddu a2, zero, zero
    lui v0, 0x3F00
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x1
    jal func_0015F640
    addiu a2, zero, 0x57
    lui v0, 0x3F00
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x1
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7CF0(gp)
    addiu a1, zero, 0x1
    daddu a0, s0, zero
    jal func_0015F640
    daddu a2, a1, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F640
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F640
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F640
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F640
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F640
    addiu a2, zero, 0x61
    lui v0, 0x3F00
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x57
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F640
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7CF0(gp)
    addiu a1, zero, 0x57
    daddu a0, s0, zero
    jal func_0015F640
    daddu a2, a1, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F640
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F640
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F640
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F640
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F8D0
    addiu a2, zero, 0x59
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F930
    addiu a2, zero, 0x5A
    lwc1 $f12, -0x7DBC(gp)
    daddu a0, s0, zero
    jal func_0015F750
    addiu a1, zero, 0x58
    lui v0, 0x3F00
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x58
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F640
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F640
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7CF0(gp)
    addiu a1, zero, 0x58
    daddu a0, s0, zero
    jal func_0015F640
    daddu a2, a1, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F640
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F640
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F640
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F8D0
    addiu a2, zero, 0x5C
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F930
    addiu a2, zero, 0x5D
    lwc1 $f12, -0x7DBC(gp)
    daddu a0, s0, zero
    jal func_0015F750
    addiu a1, zero, 0x5B
    lui v0, 0x3F00
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x5B
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F640
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F640
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F640
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7CF0(gp)
    addiu a1, zero, 0x5B
    daddu a0, s0, zero
    jal func_0015F640
    daddu a2, a1, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F640
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F640
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F8D0
    addiu a2, zero, 0x5F
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F930
    addiu a2, zero, 0x60
    lwc1 $f12, -0x7DBC(gp)
    daddu a0, s0, zero
    jal func_0015F750
    addiu a1, zero, 0x5B
    lui v0, 0x3F00
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x5E
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F640
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F640
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F640
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F640
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7CF0(gp)
    addiu a1, zero, 0x5E
    daddu a0, s0, zero
    jal func_0015F640
    daddu a2, a1, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F640
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F8D0
    addiu a2, zero, 0x62
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F930
    addiu a2, zero, 0x63
    lwc1 $f12, -0x7DBC(gp)
    daddu a0, s0, zero
    jal func_0015F750
    addiu a1, zero, 0x5B
    lui v0, 0x3F00
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x61
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F640
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F640
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F640
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F640
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7CF0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F640
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7CF0(gp)
    addiu a1, zero, 0x61
    daddu a0, s0, zero
    jal func_0015F640
    daddu a2, a1, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_0015F640
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_0015F640
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_0015F640
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_0015F640
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_0015F640
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_0015F640
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xD
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xD
    jal func_0015F640
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xD
    jal func_0015F640
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xD
    jal func_0015F640
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xD
    jal func_0015F640
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xD
    jal func_0015F640
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xD
    jal func_0015F640
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    daddu a1, zero, zero
    jal func_0015F5A0
    addiu a2, zero, 0xC
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F640
    addiu a2, zero, 0xC
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F640
    addiu a2, zero, 0xC
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F640
    addiu a2, zero, 0xC
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F640
    addiu a2, zero, 0xC
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F640
    addiu a2, zero, 0xC
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F640
    addiu a2, zero, 0xC
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    daddu a1, zero, zero
    jal func_0015F5A0
    addiu a2, zero, 0xD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F640
    addiu a2, zero, 0xD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F640
    addiu a2, zero, 0xD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F640
    addiu a2, zero, 0xD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F640
    addiu a2, zero, 0xD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F640
    addiu a2, zero, 0xD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F640
    addiu a2, zero, 0xD
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0xB0
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xB0
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xB0
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xB0
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xB0
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xB0
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xB0
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xB0
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0xE
    jal func_0015F7B0
    addiu a2, zero, 0xF
    daddu a0, s0, zero
    addiu a1, zero, 0xE
    jal func_0015F500
    addiu a2, zero, 0xF
    daddu a0, s0, zero
    addiu a1, zero, 0x10
    jal func_0015F7B0
    addiu a2, zero, 0x11
    daddu a0, s0, zero
    addiu a1, zero, 0x10
    jal func_0015F500
    addiu a2, zero, 0x11
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xF
    jal func_0015F5A0
    addiu a2, zero, 0x10
    daddu a0, s0, zero
    addiu a1, zero, 0x12
    jal func_0015F7B0
    addiu a2, zero, 0x13
    daddu a0, s0, zero
    addiu a1, zero, 0x12
    jal func_0015F500
    addiu a2, zero, 0x13
    daddu a0, s0, zero
    addiu a1, zero, 0x14
    jal func_0015F7B0
    addiu a2, zero, 0x15
    daddu a0, s0, zero
    addiu a1, zero, 0x14
    jal func_0015F500
    addiu a2, zero, 0x15
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x13
    jal func_0015F5A0
    addiu a2, zero, 0x14
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0xE
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x12
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0xF
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x13
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x10
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x14
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x11
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x15
    daddu a0, s0, zero
    addiu a1, zero, 0x16
    jal func_0015F7B0
    addiu a2, zero, 0x18
    daddu a0, s0, zero
    addiu a1, zero, 0x16
    jal func_0015F500
    addiu a2, zero, 0x18
    daddu a0, s0, zero
    addiu a1, zero, 0x17
    jal func_0015F7B0
    addiu a2, zero, 0x18
    daddu a0, s0, zero
    addiu a1, zero, 0x17
    jal func_0015F500
    addiu a2, zero, 0x18
    daddu a0, s0, zero
    addiu a1, zero, 0x18
    jal func_0015F7B0
    addiu a2, zero, 0x19
    daddu a0, s0, zero
    addiu a1, zero, 0x18
    jal func_0015F500
    addiu a2, zero, 0x19
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x19
    jal func_0015F5A0
    addiu a2, zero, 0x1A
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x16
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x17
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x18
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x19
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x1A
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x1A
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x2
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    jal func_0015F500
    addiu a2, zero, 0x2
    daddu a0, s0, zero
    addiu a1, zero, 0x4
    jal func_0015F500
    addiu a2, zero, 0x2
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F5A0
    addiu a2, zero, 0x5
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F5A0
    addiu a2, zero, 0x6
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F500
    daddu a2, zero, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F500
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F500
    addiu a2, zero, 0x57
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F500
    addiu a2, zero, 0x58
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F500
    addiu a2, zero, 0x5B
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F500
    addiu a2, zero, 0x5E
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    jal func_0015F500
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x3
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    jal func_0015F7B0
    addiu a2, zero, 0x4
    daddu a0, s0, zero
    addiu a1, zero, 0x4
    jal func_0015F500
    addiu a2, zero, 0xA
    lui v0, 0x3F00
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x5
    jal func_0015F5A0
    addiu a2, zero, 0x6
    daddu a0, s0, zero
    addiu a1, zero, 0x5
    jal func_0015F7B0
    addiu a2, zero, 0x6
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x6
    jal func_0015F5A0
    addiu a2, zero, 0x8
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5
    jal func_0015F5A0
    addiu a2, zero, 0x8
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x6
    jal func_0015F5A0
    addiu a2, zero, 0x9
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5
    jal func_0015F5A0
    addiu a2, zero, 0x9
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8
    jal func_0015F5A0
    daddu a2, zero, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x8
    jal func_0015F500
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, 0x8
    jal func_0015F500
    addiu a2, zero, 0x57
    daddu a0, s0, zero
    addiu a1, zero, 0x8
    jal func_0015F500
    addiu a2, zero, 0x58
    daddu a0, s0, zero
    addiu a1, zero, 0x8
    jal func_0015F500
    addiu a2, zero, 0x5B
    daddu a0, s0, zero
    addiu a1, zero, 0x8
    jal func_0015F500
    addiu a2, zero, 0x5E
    daddu a0, s0, zero
    addiu a1, zero, 0x8
    jal func_0015F500
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9
    jal func_0015F5A0
    daddu a2, zero, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x9
    jal func_0015F500
    addiu a2, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, 0x9
    jal func_0015F500
    addiu a2, zero, 0x57
    daddu a0, s0, zero
    addiu a1, zero, 0x9
    jal func_0015F500
    addiu a2, zero, 0x58
    daddu a0, s0, zero
    addiu a1, zero, 0x9
    jal func_0015F500
    addiu a2, zero, 0x5B
    daddu a0, s0, zero
    addiu a1, zero, 0x9
    jal func_0015F500
    addiu a2, zero, 0x5E
    daddu a0, s0, zero
    addiu a1, zero, 0x9
    jal func_0015F500
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x69
    jal func_0015F8D0
    addiu a2, zero, 0x6A
    daddu a0, s0, zero
    addiu a1, zero, 0x69
    jal func_0015F930
    addiu a2, zero, 0x6B
    lwc1 $f12, -0x7EC0(gp)
    daddu a0, s0, zero
    jal func_0015F750
    addiu a1, zero, 0x69
    daddu a0, s0, zero
    addiu a1, zero, 0x68
    jal func_0015F7B0
    addiu a2, zero, 0x69
    lui v0, 0x3E80
    daddu a0, s0, zero
    mtc1 v0, $f12
    jal func_0015F6F0
    addiu a1, zero, 0x68
    daddu a0, s0, zero
    addiu a1, zero, 0x69
    jal func_0015F500
    addiu a2, zero, 0x6C
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0xB
    daddu a0, s0, zero
    addiu a1, zero, 0x70
    jal func_0015F500
    addiu a2, zero, 0x5E
    daddu a0, s0, zero
    addiu a1, zero, 0x6F
    jal func_0015F500
    addiu a2, zero, 0x5E
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x70
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x6F
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x42
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x43
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x44
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x45
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x46
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x47
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x48
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x49
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x4A
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x4B
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x4C
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x4D
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x4E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4A
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4A
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4A
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4A
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4A
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4A
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4A
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4B
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4B
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4B
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4B
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4B
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4B
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4B
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4C
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4C
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4C
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4C
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4C
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4C
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4C
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4D
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4D
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4D
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4D
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4D
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4D
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4D
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F500
    addiu a2, zero, 0x72
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F500
    addiu a2, zero, 0x72
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F500
    addiu a2, zero, 0x72
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F500
    addiu a2, zero, 0x72
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F500
    addiu a2, zero, 0x72
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F500
    addiu a2, zero, 0x72
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x72
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x72
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x72
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x72
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x72
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x72
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x71
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x71
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x71
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x71
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x71
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x71
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x71
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x71
    jal func_0015F640
    addiu a2, zero, 0x72
    daddu a0, s0, zero
    addiu a1, zero, 0x74
    jal func_0015F7B0
    addiu a2, zero, 0x75
    daddu a0, s0, zero
    addiu a1, zero, 0x74
    jal func_0015F500
    addiu a2, zero, 0x75
    daddu a0, s0, zero
    addiu a1, zero, 0x7F
    jal func_0015F7B0
    addiu a2, zero, 0x80
    daddu a0, s0, zero
    addiu a1, zero, 0x7F
    jal func_0015F500
    addiu a2, zero, 0x80
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x7F
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x7B
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x7C
    daddu a0, s0, zero
    addiu a1, zero, 0x7B
    jal func_0015F500
    addiu a2, zero, 0x7D
    daddu a0, s0, zero
    addiu a1, zero, 0x7C
    jal func_0015F500
    addiu a2, zero, 0x7E
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x83
    daddu a0, s0, zero
    addiu a1, zero, 0x83
    jal func_0015F500
    addiu a2, zero, 0x84
    daddu a0, s0, zero
    addiu a1, zero, 0x84
    jal func_0015F7B0
    addiu a2, zero, 0x85
    daddu a0, s0, zero
    addiu a1, zero, 0x84
    jal func_0015F500
    addiu a2, zero, 0x85
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x85
    jal func_0015F5A0
    addiu a2, zero, 0x86
    daddu a0, s0, zero
    addiu a1, zero, 0x86
    jal func_0015F7B0
    addiu a2, zero, 0x6
    daddu a0, s0, zero
    addiu a1, zero, 0x83
    jal func_0015F500
    addiu a2, zero, 0x87
    daddu a0, s0, zero
    addiu a1, zero, 0x87
    jal func_0015F7B0
    addiu a2, zero, 0x88
    daddu a0, s0, zero
    addiu a1, zero, 0x87
    jal func_0015F500
    addiu a2, zero, 0x88
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x88
    jal func_0015F5A0
    addiu a2, zero, 0x89
    daddu a0, s0, zero
    addiu a1, zero, 0x89
    jal func_0015F7B0
    addiu a2, zero, 0x6
    daddu a0, s0, zero
    addiu a1, zero, 0x83
    jal func_0015F500
    addiu a2, zero, 0x8A
    daddu a0, s0, zero
    addiu a1, zero, 0x8A
    jal func_0015F7B0
    addiu a2, zero, 0x8B
    daddu a0, s0, zero
    addiu a1, zero, 0x8A
    jal func_0015F500
    addiu a2, zero, 0x8B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8B
    jal func_0015F5A0
    addiu a2, zero, 0x8C
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8B
    jal func_0015F5A0
    addiu a2, zero, 0x8D
    daddu a0, s0, zero
    addiu a1, zero, 0x8C
    jal func_0015F7B0
    addiu a2, zero, 0x6
    daddu a0, s0, zero
    addiu a1, zero, 0x8D
    jal func_0015F7B0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8D
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8D
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8D
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8D
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8D
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8D
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8D
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x83
    jal func_0015F500
    addiu a2, zero, 0x8E
    daddu a0, s0, zero
    addiu a1, zero, 0x8E
    jal func_0015F7B0
    addiu a2, zero, 0x8F
    daddu a0, s0, zero
    addiu a1, zero, 0x8E
    jal func_0015F500
    addiu a2, zero, 0x8F
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8F
    jal func_0015F5A0
    addiu a2, zero, 0x90
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x8F
    jal func_0015F5A0
    addiu a2, zero, 0x91
    daddu a0, s0, zero
    addiu a1, zero, 0x90
    jal func_0015F7B0
    addiu a2, zero, 0x6
    daddu a0, s0, zero
    addiu a1, zero, 0x91
    jal func_0015F7B0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x91
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x91
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x91
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x91
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x91
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x91
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x91
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x83
    jal func_0015F500
    addiu a2, zero, 0x92
    daddu a0, s0, zero
    addiu a1, zero, 0x92
    jal func_0015F7B0
    addiu a2, zero, 0x93
    daddu a0, s0, zero
    addiu a1, zero, 0x92
    jal func_0015F500
    addiu a2, zero, 0x93
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x93
    jal func_0015F5A0
    addiu a2, zero, 0x94
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x94
    jal func_0015F5A0
    addiu a2, zero, 0x95
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F500
    addiu a2, zero, 0xA3
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F500
    addiu a2, zero, 0x68
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA2
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F500
    addiu a2, zero, 0x68
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F5A0
    addiu a2, zero, 0xB7
    lwc1 $f12, -0x7EC0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7EC0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7EC0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7EC0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7EC0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7EC0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7EC0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA3
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x3E
    jal func_0015F7B0
    addiu a2, zero, 0x3F
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3E
    jal func_0015F5A0
    addiu a2, zero, 0x3F
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x3E
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x3F
    daddu a0, s0, zero
    addiu a1, zero, 0x9D
    jal func_0015F7B0
    addiu a2, zero, 0x9C
    daddu a0, s0, zero
    addiu a1, zero, 0x9D
    jal func_0015F500
    addiu a2, zero, 0x9C
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9C
    jal func_0015F5A0
    addiu a2, zero, 0x9E
    daddu a0, s0, zero
    addiu a1, zero, 0xA0
    jal func_0015F7B0
    addiu a2, zero, 0x9F
    daddu a0, s0, zero
    addiu a1, zero, 0xA0
    jal func_0015F500
    addiu a2, zero, 0x9F
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9F
    jal func_0015F5A0
    addiu a2, zero, 0xA1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x9E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0xA1
    lui v0, 0x4220
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0xA1
    jal func_0015F990
    addiu a2, zero, 0x1
    lui v0, 0x4220
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0xA1
    jal func_0015F990
    addiu a2, zero, 0x57
    lui v0, 0x4220
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0xA1
    jal func_0015F990
    addiu a2, zero, 0x58
    lui v0, 0x4220
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0xA1
    jal func_0015F990
    addiu a2, zero, 0x5B
    lui v0, 0x4220
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0xA1
    jal func_0015F990
    addiu a2, zero, 0x5E
    lui v0, 0x4220
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0xA1
    jal func_0015F990
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9E
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9E
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9E
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9E
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9E
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x9E
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA1
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA1
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA1
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA1
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA1
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xA1
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x64
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x65
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x66
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x67
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x37
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x37
    jal func_0015F5A0
    addiu a2, zero, 0x38
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x38
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x38
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x38
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x38
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x38
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x38
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x38
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x39
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x39
    jal func_0015F5A0
    addiu a2, zero, 0x3A
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x3B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3B
    jal func_0015F5A0
    addiu a2, zero, 0x3C
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x3D
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3D
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3D
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3D
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3D
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3D
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3D
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x3D
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0xB6
    daddu a0, s0, zero
    addiu a1, zero, 0xB6
    jal func_0015F7B0
    addiu a2, zero, 0x4
    daddu a0, s0, zero
    addiu a1, zero, 0xB6
    jal func_0015F500
    addiu a2, zero, 0x4
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x4
    jal func_0015F5A0
    addiu a2, zero, 0xB1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xB1
    jal func_0015F5A0
    addiu a2, zero, 0xB2
    daddu a0, s0, zero
    addiu a1, zero, 0xB1
    jal func_0015F7B0
    addiu a2, zero, 0xB2
    daddu a0, s0, zero
    addiu a1, zero, 0x4
    jal func_0015F500
    addiu a2, zero, 0x2
    daddu a0, s0, zero
    addiu a1, zero, 0xB5
    jal func_0015F500
    addiu a2, zero, 0xB7
    daddu a0, s0, zero
    addiu a1, zero, 0xB8
    jal func_0015F7B0
    addiu a2, zero, 0xB9
    daddu a0, s0, zero
    addiu a1, zero, 0xBA
    jal func_0015F7B0
    addiu a2, zero, 0xB7
    daddu a0, s0, zero
    addiu a1, zero, 0xB7
    jal func_0015F500
    addiu a2, zero, 0xB4
    daddu a0, s0, zero
    addiu a1, zero, 0x69
    jal func_0015F500
    addiu a2, zero, 0xBB
    daddu a0, s0, zero
    addiu a1, zero, 0xBB
    jal func_0015F500
    addiu a2, zero, 0xB7
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x6E
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x6D
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x6E
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x6D
    jal func_0015F5A0
    daddu a2, zero, zero
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0xA4
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBC
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBC
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBC
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBC
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBC
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBC
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBC
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x1B
    jal func_0015F7B0
    addiu a2, zero, 0x1C
    daddu a0, s0, zero
    addiu a1, zero, 0x1B
    jal func_0015F500
    addiu a2, zero, 0x1C
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1C
    jal func_0015F5A0
    addiu a2, zero, 0x1D
    daddu a0, s0, zero
    addiu a1, zero, 0x1D
    jal func_0015F7B0
    addiu a2, zero, 0x2
    daddu a0, s0, zero
    addiu a1, zero, 0x1D
    jal func_0015F500
    addiu a2, zero, 0x2
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x1D
    daddu a0, s0, zero
    addiu a1, zero, 0x1F
    jal func_0015F7B0
    addiu a2, zero, 0x20
    daddu a0, s0, zero
    addiu a1, zero, 0x1F
    jal func_0015F500
    addiu a2, zero, 0x20
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x20
    jal func_0015F5A0
    addiu a2, zero, 0x21
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x21
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x25
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x25
    jal func_0015F5A0
    addiu a2, zero, 0x6
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x26
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0x27
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x29
    daddu a0, s0, zero
    addiu a1, zero, 0x2B
    jal func_0015F7B0
    addiu a2, zero, 0x2C
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x2B
    jal func_0015F5A0
    addiu a2, zero, 0x2D
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x2C
    jal func_0015F5A0
    addiu a2, zero, 0x2D
    daddu a0, s0, zero
    addiu a1, zero, 0x2D
    jal func_0015F7B0
    addiu a2, zero, 0x2E
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0x2E
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F8D0
    addiu a2, zero, 0xBE
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F930
    addiu a2, zero, 0xBF
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0xBD
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0xBE
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    jal func_0015F6F0
    addiu a1, zero, 0xBF
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0xBD
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0xBE
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0xBF
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBE
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBF
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC1
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0xC1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F5A0
    addiu a2, zero, 0xBD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F5A0
    addiu a2, zero, 0xBD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F5A0
    addiu a2, zero, 0xBD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F5A0
    addiu a2, zero, 0xBD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F5A0
    addiu a2, zero, 0xBD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F5A0
    addiu a2, zero, 0xBD
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xBD
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F5A0
    addiu a2, zero, 0xC0
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x6F18(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC0
    jal func_0015F810
    addiu a2, zero, 0xBD
    lwc1 $f1, -0x6F18(gp)
    daddu a0, s0, zero
    lwc1 $f0, -0x6F14(gp)
    addiu a1, zero, 0xBD
    addiu a2, zero, 0xC0
    jal func_0015F870
    mul.s $f12, $f1, $f0
    daddu a0, s0, zero
    addiu a1, zero, 0xC2
    jal func_0015F500
    addiu a2, zero, 0xC4
    lwc1 $f12, -0x7DA4(gp)
    addiu a1, zero, 0xC2
    daddu a0, s0, zero
    jal func_0015F640
    daddu a2, a1, zero
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC4
    jal func_0015F5A0
    addiu a2, zero, 0xC3
    lwc1 $f12, -0x7DA4(gp)
    addiu a1, zero, 0xC4
    daddu a0, s0, zero
    jal func_0015F640
    daddu a2, a1, zero
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC4
    jal func_0015F5A0
    addiu a2, zero, 0xC5
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC4
    jal func_0015F5A0
    addiu a2, zero, 0xC6
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC5
    jal func_0015F5A0
    addiu a2, zero, 0xC4
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC6
    jal func_0015F5A0
    addiu a2, zero, 0xC4
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC5
    jal func_0015F5A0
    addiu a2, zero, 0xC6
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC6
    jal func_0015F5A0
    addiu a2, zero, 0xC5
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC4
    jal func_0015F5A0
    addiu a2, zero, 0xC7
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC5
    jal func_0015F5A0
    addiu a2, zero, 0xC7
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC6
    jal func_0015F5A0
    addiu a2, zero, 0xC7
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC7
    jal func_0015F5A0
    addiu a2, zero, 0xC4
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC7
    jal func_0015F5A0
    addiu a2, zero, 0xC5
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC7
    jal func_0015F5A0
    addiu a2, zero, 0xC6
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC7
    jal func_0015F5A0
    addiu a2, zero, 0xC8
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC8
    jal func_0015F5A0
    addiu a2, zero, 0xC9
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC9
    jal func_0015F5A0
    addiu a2, zero, 0xC4
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC9
    jal func_0015F5A0
    addiu a2, zero, 0xC5
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC9
    jal func_0015F5A0
    addiu a2, zero, 0xC6
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC7
    jal func_0015F5A0
    addiu a2, zero, 0xC9
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC7
    jal func_0015F5A0
    addiu a2, zero, 0xC9
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xC7
    jal func_0015F5A0
    addiu a2, zero, 0xC9
    daddu a0, s0, zero
    addiu a1, zero, 0xC4
    jal func_0015F8D0
    addiu a2, zero, 0xC5
    daddu a0, s0, zero
    addiu a1, zero, 0xC4
    jal func_0015F930
    addiu a2, zero, 0xC6
    daddu a0, s0, zero
    addiu a1, zero, 0xC7
    jal func_0015F7B0
    addiu a2, zero, 0xC8
    daddu a0, s0, zero
    addiu a1, zero, 0xC9
    jal func_0015F7B0
    addiu a2, zero, 0xC4
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    daddu a1, zero, zero
    jal func_0015F5A0
    addiu a2, zero, 0x50
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F5A0
    addiu a2, zero, 0x50
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F5A0
    addiu a2, zero, 0x50
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F5A0
    addiu a2, zero, 0x50
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F5A0
    addiu a2, zero, 0x50
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F5A0
    addiu a2, zero, 0x50
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F5A0
    addiu a2, zero, 0x50
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x50
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x50
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x50
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x50
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x50
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x50
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x50
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lui v0, 0x41F0
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x50
    jal func_0015F990
    addiu a2, zero, 0x1
    lui v0, 0x41F0
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x50
    jal func_0015F990
    addiu a2, zero, 0x57
    lui v0, 0x41F0
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x50
    jal func_0015F990
    addiu a2, zero, 0x58
    lui v0, 0x41F0
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x50
    jal func_0015F990
    addiu a2, zero, 0x5B
    lui v0, 0x41F0
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x50
    jal func_0015F990
    addiu a2, zero, 0x5E
    lui v0, 0x41F0
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x50
    jal func_0015F990
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    daddu a1, zero, zero
    jal func_0015F5A0
    addiu a2, zero, 0x51
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_0015F5A0
    addiu a2, zero, 0x51
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x57
    jal func_0015F5A0
    addiu a2, zero, 0x51
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x58
    jal func_0015F5A0
    addiu a2, zero, 0x51
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5B
    jal func_0015F5A0
    addiu a2, zero, 0x51
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x5E
    jal func_0015F5A0
    addiu a2, zero, 0x51
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x61
    jal func_0015F5A0
    addiu a2, zero, 0x51
    lwc1 $f12, -0x7E1C(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x51
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x51
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x51
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x51
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x51
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x51
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x51
    jal func_0015F5A0
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7E1C(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    daddu a2, zero, zero
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x61
    addiu a1, zero, 0x51
    daddu a0, s0, zero
    jal func_0015F500
    daddu a2, a1, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x51
    jal func_0015F500
    addiu a2, zero, 0x52
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x53
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x53
    jal func_0015F640
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x53
    jal func_0015F640
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x53
    jal func_0015F640
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x53
    jal func_0015F640
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x53
    jal func_0015F640
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x53
    jal func_0015F640
    addiu a2, zero, 0x61
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x1
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x57
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x58
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x5B
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x5E
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x52
    jal func_0015F5A0
    addiu a2, zero, 0x61
    daddu a0, s0, zero
    addiu a1, zero, 0x33
    jal func_0015F500
    addiu a2, zero, 0x34
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0x34
    jal func_0015F5A0
    addiu a2, zero, 0x33
    daddu a0, s0, zero
    addiu a1, zero, 0xCA
    jal func_0015F7B0
    addiu a2, zero, 0xCB
    daddu a0, s0, zero
    addiu a1, zero, 0xCB
    jal func_0015F7B0
    addiu a2, zero, 0xCC
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xCA
    jal func_0015F5A0
    addiu a2, zero, 0xCB
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s0, zero
    addiu a1, zero, 0xCB
    jal func_0015F5A0
    addiu a2, zero, 0xCC
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0xD2
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0xD3
    daddu a0, s0, zero
    jal func_0015F6E0
    addiu a1, zero, 0xD4
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

