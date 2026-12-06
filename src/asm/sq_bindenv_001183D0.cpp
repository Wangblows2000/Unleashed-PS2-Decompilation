/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00118880(void);
extern "C" void func_00118980(void);
extern "C" void func_00118A50(void);
extern "C" void func_00118C60(void);
extern "C" void func_00118CF0(void);
extern "C" void sq_throwerror(void);
extern "C" void func_0013ED00(void);
extern "C" void func_00157540(void);
extern "C" void SQVM_Push(void);
extern "C" void func_00157770(void);
extern "C" void func_00157790(void);
#pragma schedule off
extern "C" asm void sq_bindenv(void) {
    addiu sp, sp, -0x70
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    bltz a1, L00118404
    daddu s1, a0, zero
    lw v0, 0x34(s1)
    addu v0, a1, v0
    jal func_00157790
    addiu a1, v0, -0x1
    b L00118410
    daddu s0, v0, zero
L00118404:
    jal func_00157770
    nop
    daddu s0, v0, zero
L00118410:
    lw a0, 0x0(s0)
    lui v0, 0x800
    ori v1, v0, 0x200
    beql a0, v1, L0011844C
    daddu a0, s1, zero
    ori v0, v0, 0x100
    beq a0, v0, L00118448
    nop
    lui a1, 0x7B
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, -0x54B0
    b L00118860
    ld ra, 0x30(sp)
L00118448:
    daddu a0, s1, zero
L0011844C:
    jal func_00157770
    addiu a1, zero, -0x1
    lw a1, 0x0(v0)
    lui a0, 0xA00
    ori v1, a0, 0x20
    beql a1, v1, L001184A0
    lw a0, 0x4(v0)
    lui v1, 0x800
    ori v1, v1, 0x4000
    beq a1, v1, L0011849C
    nop
    ori v1, a0, 0x8000
    beq a1, v1, L0011849C
    nop
    lui a1, 0x7B
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, -0x5490
    b L0011885C
    nop
L0011849C:
    lw a0, 0x4(v0)
L001184A0:
    jal func_0013ED00
    lw a1, 0x0(v0)
    lui a0, 0x801
    lui v1, 0x800
    and v1, a0, v1
    sw v0, 0x5C(sp)
    beqz v1, L001184CC
    sw a0, 0x58(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001184CC:
    lui v0, 0x100
    sw zero, 0x54(sp)
    ori v1, v0, 0x1
    sw v1, 0x50(sp)
    lui v0, 0x800
    lw v1, 0x0(s0)
    ori v0, v0, 0x100
    bnel v1, v0, L00118654
    lw s2, 0x4(s0)
    lw s2, 0x4(s0)
    lw a1, 0x24(s2)
    jal func_00118CF0
    lw a0, 0x14(s2)
    daddu s0, v0, zero
    addiu a1, s2, 0x18
    jal func_00118C60
    addiu a0, s0, 0x18
    addiu a1, s2, 0x28
    jal func_00118A50
    addiu a0, s0, 0x28
    lwc1 $f1, 0x1C(s0)
    lw a0, 0x18(s0)
    lwc1 $f0, 0x5C(sp)
    lw v1, 0x58(sp)
    lui v0, 0x800
    swc1 $f1, 0x6C(sp)
    swc1 $f0, 0x1C(s0)
    and v0, v1, v0
    beqz v0, L00118554
    sw v1, 0x18(s0)
    lw v1, 0x1C(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00118554:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0011858C
    lui v0, 0x800
    lw a0, 0x6C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00118588
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00118588:
    lui v0, 0x800
L0011858C:
    sw s0, 0x4C(sp)
    ori v1, v0, 0x100
    and v0, v1, v0
    beqz v0, L001185AC
    sw v1, 0x48(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L001185AC:
    lw a0, 0x48(sp)
    lui v1, 0x800
    lw a2, 0x50(sp)
    lw v0, 0x54(sp)
    lw a1, 0x4C(sp)
    and v1, a0, v1
    sw a0, 0x50(sp)
    beqz v1, L001185DC
    sw a1, 0x54(sp)
    lw v1, 0x4(a1)
    addiu v1, v1, 0x1
    sw v1, 0x4(a1)
L001185DC:
    lui v1, 0x800
    and v1, a2, v1
    beql v1, zero, L00118618
    lw v1, 0x48(sp)
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00118614
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00118614:
    lw v1, 0x48(sp)
L00118618:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001187D0
    daddu a0, s1, zero
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001187CC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001187CC
    nop
L00118654:
    lw a1, 0x3C(s2)
    jal func_00118980
    lw a0, 0x14(s2)
    daddu s0, v0, zero
    addiu a1, s2, 0x34
    jal func_00118C60
    addiu a0, s0, 0x34
    addiu a0, s0, 0x40
    jal func_00118C60
    addiu a1, s2, 0x40
    addiu a0, s0, 0x28
    jal func_00118A50
    addiu a1, s2, 0x28
    addiu a0, s0, 0x1C
    jal func_00118880
    addiu a1, s2, 0x1C
    lw a0, 0x18(s2)
    lwc1 $f0, 0x5C(sp)
    lw v1, 0x58(sp)
    lui v0, 0x800
    sw a0, 0x18(s0)
    lwc1 $f1, 0x38(s0)
    lw a0, 0x34(s0)
    and v0, v1, v0
    swc1 $f0, 0x38(s0)
    swc1 $f1, 0x64(sp)
    beqz v0, L001186D4
    sw v1, 0x34(s0)
    lw v1, 0x38(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001186D4:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0011870C
    lui v0, 0x800
    lw a0, 0x64(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00118708
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00118708:
    lui v0, 0x800
L0011870C:
    sw s0, 0x44(sp)
    ori v1, v0, 0x200
    and v0, v1, v0
    beqz v0, L0011872C
    sw v1, 0x40(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L0011872C:
    lw a0, 0x40(sp)
    lui v1, 0x800
    lw a2, 0x50(sp)
    lw v0, 0x54(sp)
    lw a1, 0x44(sp)
    and v1, a0, v1
    sw a0, 0x50(sp)
    beqz v1, L0011875C
    sw a1, 0x54(sp)
    lw v1, 0x4(a1)
    addiu v1, v1, 0x1
    sw v1, 0x4(a1)
L0011875C:
    lui v1, 0x800
    and v1, a2, v1
    beql v1, zero, L00118798
    lw v1, 0x40(sp)
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00118794
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00118794:
    lw v1, 0x40(sp)
L00118798:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001187CC
    nop
    lw a0, 0x44(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001187CC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001187CC:
    daddu a0, s1, zero
L001187D0:
    jal func_00157540
    nop
    daddu a0, s1, zero
    jal SQVM_Push
    addiu a1, sp, 0x50
    lw v1, 0x50(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00118824
    lw v1, 0x58(sp)
    lw v1, 0x54(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00118820
    sw v0, 0x4(v1)
    lw a0, 0x54(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00118820:
    lw v1, 0x58(sp)
L00118824:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011885C
    daddu v0, zero, zero
    lw a0, 0x5C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00118858
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00118858:
    daddu v0, zero, zero
L0011885C:
    ld ra, 0x30(sp)
L00118860:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on
/* sq_bindenv was func_001183D0 (address 0x001183D0); evidence: analysis/naming/names.csv */
