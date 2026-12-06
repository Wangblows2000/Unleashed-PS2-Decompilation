/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010D330(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C20A0(void);
extern "C" void func_002C23E0(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5420(void);
extern "C" void func_003249B0(void);
extern "C" void func_00324B20(void);
extern "C" void func_003B86C0(void);
extern "C" void func_003B8B50(void);
extern "C" void func_003B8CE0(void);
extern "C" void func_003B8EF0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_003B9EE0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_003B8CE0
    daddu s0, a0, zero
    jal func_003B8EF0
    daddu a0, s0, zero
    lbu v1, 0xA41(s0)
    beql v1, zero, L003BA1D8
    ld ra, 0x10(sp)
    jal func_003B8B50
    daddu a0, s0, zero
    lw a0, 0x874(s0)
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x1870
    beqz v0, L003B9F88
    nop
    lw a0, 0x874(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x1870
    jal func_00217440
    addiu a2, a2, 0x18D0
    beqz v0, L003B9F88
    nop
    lw a1, 0x874(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x28
    addiu a2, a2, 0x1870
    addiu a3, a3, 0x1880
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x28
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x28(sp)
    jal func_003B86C0
    daddu a0, s0, zero
L003B9F88:
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L003B9FE0
    lw a0, -0x5028(gp)
    lw a0, 0x874(s0)
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x18B0
    beql v0, zero, L003BA07C
    daddu v1, zero, zero
    lw a0, 0x874(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x18B0
    jal func_00217440
    addiu a2, a2, 0x1938
    bnel v0, zero, L003BA07C
    daddiu v1, zero, 0x1
    daddu v1, zero, zero
    b L003BA07C
    nop
L003B9FE0:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003BA038
    lw a0, 0x874(s0)
    lw a0, 0x874(s0)
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x18B0
    beql v0, zero, L003BA07C
    daddu v1, zero, zero
    lw a0, 0x874(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x18B0
    jal func_00217440
    addiu a2, a2, 0x1938
    bnez v0, L003BA078
    nop
    daddu v1, zero, zero
    b L003BA07C
    nop
L003BA038:
    lui a1, 0x7F
    jal func_002173B0
    addiu a1, a1, 0x18B0
    beql v0, zero, L003BA07C
    daddu v1, zero, zero
    lw a0, 0x874(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x18B0
    jal func_00217440
    addiu a2, a2, 0x1938
    bnez v0, L003BA078
    nop
    daddu v1, zero, zero
    b L003BA07C
    nop
L003BA078:
    daddiu v1, zero, 0x1
L003BA07C:
    beqz v1, L003BA1D4
    nop
    addiu a0, zero, 0x2
    jal func_003249B0
    sb zero, 0xA41(s0)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003BA0E8
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003BA0D8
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
    addiu a2, a2, 0xFD0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003BA0D8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L003BA0E8:
    lw v0, 0x8(v1)
    beql v0, zero, L003BA1B8
    addiu a0, zero, 0x3
    bnel v1, zero, L003BA148
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003BA138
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
    addiu a2, a2, 0xFD0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003BA138:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L003BA148:
    lw a0, 0x8(v0)
    jal func_002C20A0
    addiu a1, zero, 0x9
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003BA1AC
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003BA19C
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
    addiu a2, a2, 0xFD0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003BA19C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L003BA1AC:
    jal func_002C23E0
    lw a0, 0x8(v0)
    addiu a0, zero, 0x3
L003BA1B8:
    jal func_00324B20
    nop
    bnez v0, L003BA1D4
    nop
    lw a0, -0x4D00(gp)
    jal func_002C5420
    daddu a1, zero, zero
L003BA1D4:
    ld ra, 0x10(sp)
L003BA1D8:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

