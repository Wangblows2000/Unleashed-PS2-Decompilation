/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_0010D340(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001DA790(void);
extern "C" void func_001ECC90(void);
extern "C" void func_001ED790(void);
extern "C" void func_001EE310(void);
extern "C" void func_001F7D20(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA070(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA490(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00448130(void);
extern "C" void GimSonicBreakablePiece_Construct(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_004486A0(void) {
    addiu sp, sp, -0x290
    daddu a1, zero, zero
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x270
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    sw zero, 0x250(sp)
    addiu v0, v0, 0x998
    daddu a0, s0, zero
    sw v0, 0x25C(sp)
    addiu v0, sp, 0x270
    sw v0, 0x260(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x270
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x1C0
    lui v0, 0x3F80
    sw zero, 0x1C0(sp)
    sw v0, 0x1C4(sp)
    jal func_000ED300
    sw zero, 0x1C8(sp)
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, -0x5090
    sw zero, 0x230(sp)
    daddu a0, s0, zero
    sw v1, 0x1AC(sp)
    sw v0, 0x23C(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    sb zero, 0x240(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xB0(t9)
    jalr ra, t9
    addiu a1, sp, 0x230
    lbu v0, 0x240(sp)
    beqz v0, L004487C8
    nop
    lui v0, 0x3FC0
    addiu a0, sp, 0x190
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x270
    addiu a0, sp, 0x180
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
L004487C8:
    lui v0, 0x85
    sw zero, 0x210(sp)
    addiu v0, v0, 0x2A48
    sb zero, 0x220(sp)
    sw v0, 0x21C(sp)
    daddu a0, s0, zero
    sb zero, 0x221(sp)
    sb zero, 0x222(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xCC(t9)
    jalr ra, t9
    addiu a1, sp, 0x210
    lbu v0, 0x220(sp)
    beqz v0, L004488E8
    nop
    lbu v0, 0x222(sp)
    beql v0, zero, L00448880
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x120
    sw v0, 0x12C(sp)
    lwc1 $f12, -0x76BC(gp)
    lui v0, 0x3F80
    sw zero, 0x120(sp)
    sw v0, 0x124(sp)
    jal func_001F8B20
    sw zero, 0x128(sp)
    addiu a0, sp, 0x140
    jal func_001FA1B0
    addiu a1, sp, 0x130
    addiu a0, sp, 0x110
    addiu a1, sp, 0x140
    jal func_001DA790
    addiu a2, sp, 0x270
    addiu a0, sp, 0x100
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    b L004488E8
    sw v0, 0x12C(sp)
L00448880:
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA0
    sw v0, 0xAC(sp)
    lwc1 $f12, -0x7AEC(gp)
    lui v0, 0x3F80
    sw zero, 0xA0(sp)
    sw v0, 0xA4(sp)
    jal func_001F8B20
    sw zero, 0xA8(sp)
    addiu a0, sp, 0xC0
    jal func_001FA1B0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x90
    addiu a1, sp, 0xC0
    jal func_001DA790
    addiu a2, sp, 0x270
    addiu a0, sp, 0x80
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
L004488E8:
    lui v1, 0x85
    lui v0, 0x80
    addiu v1, v1, -0x59D0
    addiu v0, v0, -0x53E0
    sw v1, 0x21C(sp)
    sw v1, 0x23C(sp)
    sw v1, 0x25C(sp)
    lw v1, 0x19C(s1)
    sll v1, v1, 4
    addu v0, v0, v1
    jal func_001F7D20
    lw a0, 0x0(v0)
    daddu s3, v0, zero
    addiu a0, zero, 0x1A0
    jal func_000D6BD0
    daddu s2, zero, zero
    daddu s0, v0, zero
    beqz s0, L00448960
    nop
    addiu a0, sp, 0x70
    jal func_001F9D00
    addiu a1, s1, 0xC0
    lui v0, 0x3F80
    daddu a0, s0, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x70
    mtc1 v0, $f12
    addiu a3, sp, 0x270
    jal GimSonicBreakablePiece_Construct
    addiu s2, zero, 0x1
L00448960:
    beql s2, zero, L00448978
    addiu a0, sp, 0x1D0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x1D0
L00448978:
    jal func_001FA490
    addiu a1, s1, 0xC0
    lw a1, 0x19C(s1)
    jal func_00448130
    addiu a0, sp, 0x60
    addiu a0, sp, 0x1D0
    jal func_001FA070
    addiu a1, sp, 0x60
    lui v0, 0x85
    lui v1, 0x80
    addiu v0, v0, -0x5D40
    addiu v1, v1, -0x53DC
    sw v0, 0x6C(sp)
    lw a0, 0x19C(s1)
    lw v0, -0x4D3C(gp)
    sll a0, a0, 4
    addu v1, v1, a0
    bnez v0, L00448A0C
    lw s0, 0x0(v1)
    lb v0, -0x5284(gp)
    bnez v0, L00448A00
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x7B60
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00448A00:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L00448A0C:
    lw a0, -0x4D3C(gp)
    daddu a1, s0, zero
    addiu a2, sp, 0x1D0
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    addiu v1, zero, -0x1
    lui v0, 0x80
    sw v1, 0x288(sp)
    addiu v0, v0, -0x53D4
    sw v1, 0x28C(sp)
    lw v1, 0x19C(s1)
    sll v1, v1, 4
    addu v0, v0, v1
    jal func_00693480
    lw a0, 0x0(v0)
    daddu s0, v0, zero
    addiu a1, s1, 0xC0
    jal func_001F9D00
    addiu a0, sp, 0x50
    beqz s0, L00448B84
    nop
    lbu a0, 0x8(s0)
    andi v0, a0, 0x1
    beql v0, zero, L00448ABC
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0x288
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x50
    lbu v0, 0x8(s0)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L00448B54
    lbu t1, 0x8(s0)
    b L00448B84
    nop
L00448ABC:
    dsrl32 v0, v0, 31
    beql v0, zero, L00448B44
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00448B10
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x288
    jal func_00327F90
    addiu a3, sp, 0x50
    b L00448B84
    nop
L00448B10:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x288
    jal func_00327F90
    addiu a3, sp, 0x50
    b L00448B84
    nop
L00448B44:
    dsrl32 v0, v0, 31
    beqz v0, L00448B84
    nop
    lbu t1, 0x8(s0)
L00448B54:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, sp, 0x288
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00448B84:
    lui v0, 0x85
    lw v1, 0x288(sp)
    addiu v0, v0, -0x5D40
    daddu a0, zero, zero
    b L00448BB8
    sw v0, 0x5C(sp)
L00448B9C:
    addu v0, v0, sp
    addiu s1, v0, 0x288
    lw v0, 0x0(s1)
    bnel v1, v0, L00448BB8
    addiu a0, a0, 0x1
    b L00448BC4
    nop
L00448BB8:
    blezl a0, L00448B9C
    sll v0, a0, 3
    daddu s1, zero, zero
L00448BC4:
    beqz s1, L00448C70
    nop
    lw s0, 0x4(s1)
    addiu v0, zero, -0x1
    beql s0, v0, L00448C68
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00448C34
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00448C24
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7B70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00448C24:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00448C34:
    beqz v1, L00448C64
    nop
    lbu v0, 0x0(v1)
    beqz v0, L00448C64
    nop
    lw a0, 0x4(v1)
    beqz a0, L00448C64
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00448C64:
    addiu v0, zero, -0x1
L00448C68:
    sw v0, 0x4(s1)
    sw v0, 0x0(s1)
L00448C70:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beqz v0, L00448CEC
    nop
    lui v1, 0x88
    addiu a0, zero, 0x3
    lw a1, -0x7C0(v1)
    beql a1, a0, L00448CA8
    lw v1, -0x5028(gp)
    addiu v1, zero, 0x66
    bne a1, v1, L00448CEC
    nop
    lw v1, -0x5028(gp)
L00448CA8:
    lw v0, 0x34(v1)
    bnel v0, zero, L00448CC0
    lw a0, -0x5028(gp)
    addiu v0, zero, 0x2
    sw v0, 0x38(v1)
    lw a0, -0x5028(gp)
L00448CC0:
    addiu v0, zero, 0x1
    daddu a1, zero, zero
    jal func_001ECC90
    sw v0, 0x34(a0)
    lw v0, -0x5028(gp)
    addiu a0, v0, 0x40
    jal func_001FA490
    addiu a1, v0, 0x120
    lw a0, -0x5028(gp)
    jal func_001EE310
    lwc1 $f12, 0x28(a0)
L00448CEC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x27C(sp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x290
}
#pragma schedule on

