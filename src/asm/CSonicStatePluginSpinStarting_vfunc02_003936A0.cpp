/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00168CE0(void);
extern "C" void func_0016DF70(void);
extern "C" void func_0016E760(void);
extern "C" void func_0016E830(void);
extern "C" void func_001761D0(void);
extern "C" void func_001856C0(void);
extern "C" void func_001D9340(void);
extern "C" void func_001E42E0(void);
extern "C" void func_00393A90(void);
#pragma schedule off
extern "C" asm void CSonicStatePluginSpinStarting_vfunc02(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00168CE0
    sq s0, 0x0(sp)
    daddu s1, v0, zero
    addiu a1, zero, 0x800
    jal func_0016DF70
    daddu a0, s1, zero
    andi s0, v0, 0xFF
    lbu v0, 0x1A(s2)
    beql v0, zero, L003936EC
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x59
    daddu a0, s1, zero
L003936EC:
    jal func_001856C0
    addiu a1, zero, 0x5A
    bnel v0, zero, L00393970
    lbu v0, 0x18(s2)
    lw v0, 0x14(s2)
    bnel v0, zero, L00393A0C
    ld ra, 0x30(sp)
    beqz s0, L00393A08
    nop
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x58
    bnel v0, zero, L003937E8
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x59
    bnez v0, L003937E4
    nop
    lui a1, 0x7F
    addiu a0, sp, 0x98
    jal func_000DCC90
    addiu a1, a1, -0xCA8
    jal func_0016E830
    daddu a0, s1, zero
    addiu a0, v0, 0x28
    jal func_001761D0
    addiu a1, sp, 0x98
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00393794
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    lwc1 $f0, -0x63C0(gp)
    swc1 $f0, 0x4(v0)
    lw a0, 0x0(s0)
L00393794:
    beqz a0, L003937AC
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L003937AC:
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x63CC(gp)
    jal func_000DCC90
    addiu a0, sp, 0x88
    daddu a0, s1, zero
    jal func_0016E760
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    b L00393A08
    nop
L003937E4:
    daddu a0, s1, zero
L003937E8:
    jal func_001856C0
    addiu a1, zero, 0x59
    beql v0, zero, L003938AC
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    lui a1, 0x7F
    addiu a0, sp, 0x78
    sw v0, 0x14(s2)
    jal func_000DCC90
    addiu a1, a1, -0xCA8
    jal func_0016E830
    daddu a0, s1, zero
    addiu a0, v0, 0x28
    jal func_001761D0
    addiu a1, sp, 0x78
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L0039385C
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    lwc1 $f0, -0x63BC(gp)
    swc1 $f0, 0x4(v0)
    lw a0, 0x0(s0)
L0039385C:
    beqz a0, L00393874
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00393874:
    addiu a0, sp, 0x78
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x63CC(gp)
    jal func_000DCC90
    addiu a0, sp, 0x68
    daddu a0, s1, zero
    jal func_0016E760
    addiu a1, sp, 0x68
    addiu a0, sp, 0x68
    jal func_000D2760
    addiu a1, zero, -0x1
    b L00393A08
    nop
L003938AC:
    jal func_001856C0
    addiu a1, zero, 0x58
    beqz v0, L00393A08
    nop
    addiu v0, zero, 0x2
    lui a1, 0x7F
    addiu a0, sp, 0x58
    sw v0, 0x14(s2)
    jal func_000DCC90
    addiu a1, a1, -0xCA8
    jal func_0016E830
    daddu a0, s1, zero
    addiu a0, v0, 0x28
    jal func_001761D0
    addiu a1, sp, 0x58
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00393920
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    lwc1 $f0, -0x63B8(gp)
    swc1 $f0, 0x4(v0)
    lw a0, 0x0(s0)
L00393920:
    beqz a0, L00393938
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00393938:
    addiu a0, sp, 0x58
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x63CC(gp)
    jal func_000DCC90
    addiu a0, sp, 0x48
    daddu a0, s1, zero
    jal func_0016E760
    addiu a1, sp, 0x48
    addiu a0, sp, 0x48
    jal func_000D2760
    addiu a1, zero, -0x1
    b L00393A08
    nop
L00393970:
    bnel v0, zero, L00393990
    lbu v0, 0x19(s2)
    addiu v0, zero, 0x1
    sb v0, 0x18(s2)
    lw a1, 0x14(s2)
    jal func_00393A90
    daddu a0, s2, zero
    lbu v0, 0x19(s2)
L00393990:
    beql v0, zero, L00393A00
    daddu a0, s1, zero
    beqz s0, L00393A08
    nop
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x59
    beql v0, zero, L003939D8
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    jal func_00393A90
    sw a1, 0x14(s2)
    daddu a0, s1, zero
    jal func_001D9340
    addiu a1, zero, 0x1
    b L00393A08
    nop
L003939D8:
    jal func_001856C0
    addiu a1, zero, 0x58
    beqz v0, L00393A08
    nop
    addiu a1, zero, 0x2
    daddu a0, s2, zero
    jal func_00393A90
    sw a1, 0x14(s2)
    b L00393A08
    nop
L00393A00:
    jal func_001E42E0
    nop
L00393A08:
    ld ra, 0x30(sp)
L00393A0C:
    addiu v0, zero, 0x1
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on
/* CSonicStatePluginSpinStarting_vfunc02 was func_003936A0 (address 0x003936A0); evidence: analysis/naming/names.csv */
