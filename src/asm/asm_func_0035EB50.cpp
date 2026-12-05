/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00100740(void);
#pragma schedule off
extern "C" asm void func_0035EB50(void) {
    addiu sp, sp, -0x30
    sd ra, 0x10(sp)
    addiu a0, sp, 0x20
    jal func_000DCC90
    sq s0, 0x0(sp)
    lui a1, 0x7F
    addiu a0, sp, 0x20
    addiu a1, a1, -0x60F8
    jal func_00100740
    addiu s0, zero, -0x1
    bnel v0, zero, L0035EB88
    lui a1, 0x7F
    b L0035F3A0
    addiu a0, sp, 0x20
L0035EB88:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5A78
    bnel v0, zero, L0035EBA4
    lui a1, 0x7F
    b L0035F39C
    daddu s0, zero, zero
L0035EBA4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5A68
    bnel v0, zero, L0035EBC0
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x1
L0035EBC0:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5A50
    bnel v0, zero, L0035EBDC
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x2
L0035EBDC:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5A38
    bnel v0, zero, L0035EBF8
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x4F
L0035EBF8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5A20
    bnel v0, zero, L0035EC14
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x4
L0035EC14:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5A10
    bnel v0, zero, L0035EC30
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x5
L0035EC30:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5A00
    bnel v0, zero, L0035EC4C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x6
L0035EC4C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x59F0
    bnel v0, zero, L0035EC68
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x7
L0035EC68:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x59E0
    bnel v0, zero, L0035EC84
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x8
L0035EC84:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x59D0
    bnel v0, zero, L0035ECA0
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x9
L0035ECA0:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x59C0
    bnel v0, zero, L0035ECBC
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0xA
L0035ECBC:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x59A0
    bnel v0, zero, L0035ECD8
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0xB
L0035ECD8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5980
    bnel v0, zero, L0035ECF4
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0xD
L0035ECF4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5960
    bnel v0, zero, L0035ED10
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0xE
L0035ED10:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5940
    bnel v0, zero, L0035ED2C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0xF
L0035ED2C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5920
    bnel v0, zero, L0035ED48
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x10
L0035ED48:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5900
    bnel v0, zero, L0035ED64
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x11
L0035ED64:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x58E8
    bnel v0, zero, L0035ED80
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x12
L0035ED80:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x58D0
    bnel v0, zero, L0035ED9C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x13
L0035ED9C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x58C0
    bnel v0, zero, L0035EDB8
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x14
L0035EDB8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x58B0
    bnel v0, zero, L0035EDD4
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x15
L0035EDD4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x58A0
    bnel v0, zero, L0035EDF0
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x16
L0035EDF0:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5890
    bnel v0, zero, L0035EE0C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x17
L0035EE0C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5880
    bnel v0, zero, L0035EE28
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x18
L0035EE28:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5870
    bnel v0, zero, L0035EE44
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x19
L0035EE44:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5860
    bnel v0, zero, L0035EE60
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x1A
L0035EE60:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5850
    bnel v0, zero, L0035EE7C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x1B
L0035EE7C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5840
    bnel v0, zero, L0035EE98
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x1C
L0035EE98:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5830
    bnel v0, zero, L0035EEB4
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x1D
L0035EEB4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5820
    bnel v0, zero, L0035EED0
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x1E
L0035EED0:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5810
    bnel v0, zero, L0035EEEC
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x1F
L0035EEEC:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x57F0
    bnel v0, zero, L0035EF08
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x20
L0035EF08:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x57D8
    bnel v0, zero, L0035EF24
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x21
L0035EF24:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x57C8
    bnel v0, zero, L0035EF40
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x22
L0035EF40:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x57B0
    bnel v0, zero, L0035EF5C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x23
L0035EF5C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5790
    bnel v0, zero, L0035EF78
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x24
L0035EF78:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5770
    bnel v0, zero, L0035EF94
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x26
L0035EF94:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5750
    bnel v0, zero, L0035EFB0
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x27
L0035EFB0:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5740
    bnel v0, zero, L0035EFCC
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x28
L0035EFCC:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5728
    bnel v0, zero, L0035EFE8
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x29
L0035EFE8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5710
    bnel v0, zero, L0035F004
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x2A
L0035F004:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5700
    bnel v0, zero, L0035F020
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x2B
L0035F020:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x56E8
    bnel v0, zero, L0035F03C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x2C
L0035F03C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x56D0
    bnel v0, zero, L0035F058
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x2D
L0035F058:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x56C0
    bnel v0, zero, L0035F074
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x2E
L0035F074:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x56A8
    bnel v0, zero, L0035F090
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x2F
L0035F090:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5690
    bnel v0, zero, L0035F0AC
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x30
L0035F0AC:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5680
    bnel v0, zero, L0035F0C8
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x31
L0035F0C8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5668
    bnel v0, zero, L0035F0E4
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x32
L0035F0E4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5650
    bnel v0, zero, L0035F100
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x33
L0035F100:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5640
    bnel v0, zero, L0035F11C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x34
L0035F11C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5628
    bnel v0, zero, L0035F138
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x35
L0035F138:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5610
    bnel v0, zero, L0035F154
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x36
L0035F154:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5600
    bnel v0, zero, L0035F170
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x37
L0035F170:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x55E8
    bnel v0, zero, L0035F18C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x38
L0035F18C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x55D0
    bnel v0, zero, L0035F1A8
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x39
L0035F1A8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x55C0
    bnel v0, zero, L0035F1C4
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x3A
L0035F1C4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x55A8
    bnel v0, zero, L0035F1E0
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x3B
L0035F1E0:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5590
    bnel v0, zero, L0035F1FC
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x3C
L0035F1FC:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5570
    bnel v0, zero, L0035F218
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x3D
L0035F218:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5558
    bnel v0, zero, L0035F234
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x3F
L0035F234:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5540
    bnel v0, zero, L0035F250
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x41
L0035F250:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5530
    bnel v0, zero, L0035F26C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x42
L0035F26C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5510
    bnel v0, zero, L0035F288
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x43
L0035F288:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x54F8
    bnel v0, zero, L0035F2A4
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x45
L0035F2A4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x54E8
    bnel v0, zero, L0035F2C0
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x46
L0035F2C0:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x54D8
    bnel v0, zero, L0035F2DC
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x47
L0035F2DC:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x54C0
    bnel v0, zero, L0035F2F8
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x48
L0035F2F8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x54A0
    bnel v0, zero, L0035F314
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x49
L0035F314:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5490
    bnel v0, zero, L0035F330
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x4A
L0035F330:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5480
    bnel v0, zero, L0035F34C
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x4B
L0035F34C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5460
    bnel v0, zero, L0035F368
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x4C
L0035F368:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5440
    bnel v0, zero, L0035F384
    lui a1, 0x7F
    b L0035F39C
    addiu s0, zero, 0x4D
L0035F384:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5430
    bnez v0, L0035F39C
    nop
    addiu s0, zero, 0x4E
L0035F39C:
    addiu a0, sp, 0x20
L0035F3A0:
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu v0, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

