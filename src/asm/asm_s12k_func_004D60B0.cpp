/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D23E0(void);
extern "C" void func_000DA1A0(void);
extern "C" void func_000DA330(void);
extern "C" void func_000DAC00(void);
extern "C" void func_000DB830(void);
extern "C" void func_000DB920(void);
extern "C" void func_000FDA10(void);
extern "C" void func_000FDA60(void);
extern "C" void func_000FDEA0(void);
extern "C" void func_000FE040(void);
extern "C" void func_0020EE60(void);
extern "C" void func_0020EE70(void);
extern "C" void StdVector_AssignFill_U32(void);
extern "C" void func_003518F0(void);
extern "C" void func_0039C850(void);
extern "C" void func_0039C910(void);
#pragma schedule off
extern "C" asm void func_004D60B0(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a1, 0xA4(a0)
    daddu s0, a0, zero
    sw a2, 0xA8(a0)
    sw a3, 0xAC(a0)
    lui a2, 0x80
    lw a1, 0xAC(s0)
    addiu a2, a2, 0x4F10
    jal func_000FDEA0
    addiu a0, sp, 0x80
    lw a1, 0xAC(s0)
    lui a2, 0x80
    addiu a0, sp, 0x70
    jal func_000FDEA0
    addiu a2, a2, 0x4F18
    lw v0, 0x74(sp)
    beql v0, zero, L004D6118
    lw v0, 0x84(sp)
    addiu v0, zero, 0x2
    b L004D6128
    sw v0, 0x450(s0)
L004D6118:
    beql v0, zero, L004D6128
    sw zero, 0x450(s0)
    addiu v0, zero, 0x1
    sw v0, 0x450(s0)
L004D6128:
    addiu a0, sp, 0x70
    jal func_000D23E0
    daddu a1, zero, zero
    addiu a0, sp, 0x80
    jal func_000D23E0
    daddu a1, zero, zero
    lw v1, 0x450(s0)
    addiu v0, zero, 0x2
    bnel v1, v0, L004D617C
    lw a0, 0xA4(s0)
    lw a0, 0xA4(s0)
    lui a1, 0x80
    jal func_000FDA60
    addiu a1, a1, 0x4F20
    lw t9, 0x1F0(s0)
    lw a1, 0x14(v0)
    lw t9, 0x10(t9)
    jalr ra, t9
    addiu a0, s0, 0x1F0
    b L004D61A0
    lw v1, 0x450(s0)
L004D617C:
    lui a1, 0x80
    jal func_000FDA60
    addiu a1, a1, 0x4F20
    lw t9, 0xB0(s0)
    lw a1, 0x14(v0)
    lw t9, 0x10(t9)
    jalr ra, t9
    addiu a0, s0, 0xB0
    lw v1, 0x450(s0)
L004D61A0:
    addiu v0, zero, 0x2
    bnel v1, v0, L004D61B8
    lw v0, 0xB8(s0)
    lw v0, 0x1F8(s0)
    b L004D61BC
    lw s1, 0x0(v0)
L004D61B8:
    lw s1, 0x0(v0)
L004D61BC:
    addiu a0, s0, 0x340
    jal func_000DA1A0
    daddu a1, s1, zero
    lw v1, 0x450(s0)
    addiu v0, zero, 0x2
    bnel v1, v0, L004D61E4
    lw v0, 0xB8(s0)
    lw v0, 0x1F8(s0)
    b L004D61E8
    lw s3, 0x4(v0)
L004D61E4:
    lw s3, 0x4(v0)
L004D61E8:
    b L004D6228
    daddu s2, zero, zero
L004D61F0:
    jal func_000FE040
    lw a0, 0xA4(s0)
    bltzl v0, L004D6224
    addiu s2, s2, 0x1
    lw a0, 0xA4(s0)
    jal func_000FDA10
    daddu a1, v0, zero
    lw a2, 0x14(v0)
    addiu a0, s0, 0x340
    daddu a1, s2, zero
    jal func_000DA330
    daddu a3, zero, zero
    addiu s2, s2, 0x1
L004D6224:
    addiu s3, s3, 0x14
L004D6228:
    slt v0, s2, s1
    bnel v0, zero, L004D61F0
    lw a1, 0x4(s3)
    jal func_000DAC00
    addiu a0, s0, 0x340
    lw a0, 0xA4(s0)
    lui a1, 0x80
    jal func_000FE040
    addiu a1, a1, 0x4F28
    blezl v0, L004D62B8
    lw v1, 0x450(s0)
    lw v1, 0x464(s0)
    addiu v0, zero, 0x2
    ori v1, v1, 0x1
    sw v1, 0x464(s0)
    lw v1, 0x450(s0)
    bnel v1, v0, L004D6298
    lw a0, 0xAC(s0)
    lw a0, 0xAC(s0)
    lui a1, 0x80
    jal func_000FDA60
    addiu a1, a1, 0x4F28
    lw a2, 0x14(v0)
    addiu a0, s0, 0x358
    jal func_0020EE60
    addiu a1, s0, 0x1F0
    b L004D62B4
    nop
L004D6298:
    lui a1, 0x80
    jal func_000FDA60
    addiu a1, a1, 0x4F28
    lw a2, 0x14(v0)
    addiu a0, s0, 0x358
    jal func_0020EE70
    addiu a1, s0, 0xB0
L004D62B4:
    lw v1, 0x450(s0)
L004D62B8:
    addiu v0, zero, 0x1
    bnel v1, v0, L004D63B0
    addiu v0, zero, 0x2
    lw a1, 0xAC(s0)
    lui a2, 0x80
    addiu a0, sp, 0x60
    jal func_000FDEA0
    addiu a2, a2, 0x4F10
    lw v0, 0x64(sp)
    beql v0, zero, L004D63A0
    addiu a0, sp, 0x60
    lw v0, 0x464(s0)
    ori v0, v0, 0x2
    sw v0, 0x464(s0)
    lw a1, 0x64(sp)
    jal func_000DB830
    addiu a0, s0, 0xB0
    lw v1, 0xAC(s0)
    addiu v0, zero, -0x1
    addiu a0, s0, 0x458
    addiu a2, sp, 0x94
    daddu s2, zero, zero
    lw a1, 0x1C(v1)
    jal StdVector_AssignFill_U32
    sw v0, 0x94(sp)
    lw v0, 0x64(sp)
    daddu s1, zero, zero
    b L004D638C
    sw v0, 0x454(s0)
L004D632C:
    lw v0, 0x68(sp)
    addu v1, v1, s1
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x1
    beql v0, zero, L004D6350
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L004D6350:
    jal func_000FE040
    lw a0, 0xAC(s0)
    lw v1, 0x460(s0)
    sll a0, v0, 2
    daddu a1, v0, zero
    addu v0, v1, a0
    sw s2, 0x0(v0)
    lw a0, 0xAC(s0)
    jal func_000FDA10
    addiu s2, s2, 0x1
    lw a2, 0x14(v0)
    addiu a0, s0, 0xB0
    jal func_000DB920
    daddu a1, s1, zero
    addiu s1, s1, 0x1
L004D638C:
    lw v0, 0x64(sp)
    sltu v0, s1, v0
    bnel v0, zero, L004D632C
    sll v1, s1, 1
    addiu a0, sp, 0x60
L004D63A0:
    jal func_000D23E0
    daddu a1, zero, zero
    b L004D64C4
    lw a0, 0xAC(s0)
L004D63B0:
    bne v1, v0, L004D64C0
    nop
    lw a1, 0xAC(s0)
    lui a2, 0x80
    addiu a0, sp, 0x50
    jal func_000FDEA0
    addiu a2, a2, 0x4F18
    lw v0, 0x54(sp)
    beql v0, zero, L004D64B8
    addiu a0, sp, 0x50
    lw v0, 0x464(s0)
    addiu a0, s0, 0x1F0
    ori v0, v0, 0x2
    sw v0, 0x464(s0)
    lw v0, 0xAC(s0)
    lw a1, 0x54(sp)
    lw a2, 0x14(v0)
    jal func_0039C850
    daddu a3, zero, zero
    lw v1, 0xAC(s0)
    addiu v0, zero, -0x1
    addiu a0, s0, 0x458
    addiu a2, sp, 0x90
    daddu s3, zero, zero
    lw a1, 0x1C(v1)
    jal StdVector_AssignFill_U32
    sw v0, 0x90(sp)
    lw v0, 0x54(sp)
    daddu s2, zero, zero
    b L004D64A4
    sw v0, 0x454(s0)
L004D642C:
    lw v0, 0x58(sp)
    addu v1, v1, s2
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x1
    beql v0, zero, L004D6450
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L004D6450:
    jal func_000FE040
    lw a0, 0xAC(s0)
    daddu s1, v0, zero
    lw v0, 0x460(s0)
    sll v1, s1, 2
    daddu a1, s1, zero
    addu v0, v0, v1
    sw s3, 0x0(v0)
    lw a0, 0xAC(s0)
    jal func_000FDA10
    addiu s3, s3, 0x1
    daddu a1, s1, zero
    lw s1, 0x18(v0)
    jal func_000FDA10
    lw a0, 0xAC(s0)
    lw a2, 0x14(v0)
    daddu a3, s1, zero
    addiu a0, s0, 0x1F0
    jal func_0039C910
    daddu a1, s2, zero
    addiu s2, s2, 0x1
L004D64A4:
    lw v0, 0x54(sp)
    sltu v0, s2, v0
    bnel v0, zero, L004D642C
    sll v1, s2, 1
    addiu a0, sp, 0x50
L004D64B8:
    jal func_000D23E0
    daddu a1, zero, zero
L004D64C0:
    lw a0, 0xAC(s0)
L004D64C4:
    lui a1, 0x80
    jal func_000FDA60
    addiu a1, a1, 0x4F30
    lw a1, 0x14(v0)
    jal func_003518F0
    addiu a0, s0, 0x370
    addiu v0, zero, 0x1
    sb v0, 0x468(s0)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

