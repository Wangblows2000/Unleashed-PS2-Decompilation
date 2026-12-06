/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00332690(void);
extern "C" void func_00332790(void);
extern "C" void func_00333270(void);
#pragma schedule off
extern "C" asm void func_0033A760(void) {
    addiu sp, sp, -0x90
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x58(a0)
    beqz v1, L0033AB1C
    daddu s0, a0, zero
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x88
    addiu a1, s0, 0x1BC
    addiu a2, a2, 0x51B0
    addiu a3, a3, 0x5360
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x80
    addiu a1, s0, 0x1BC
    addiu a2, a2, 0x51E0
    addiu a3, a3, 0x4FB8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L0033A838
    daddu a0, s0, zero
    lbu v0, -0x64E8(gp)
    beql v0, zero, L0033A828
    daddiu v0, zero, 0x1
    lw v0, -0x5028(gp)
    lw v0, 0x38(v0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    beql v0, zero, L0033A828
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L0033A828:
    beql v0, zero, L0033A8FC
    daddu v0, zero, zero
    b L0033A8FC
    daddiu v0, zero, 0x1
L0033A838:
    jal func_00332690
    nop
    lui a0, 0x88
    mov.s $f20, $f0
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L0033A8E4
    daddu a0, s0, zero
    lui v0, 0x88
    lw v1, -0x850(v0)
    mtc1 zero, $f0
    addiu v0, zero, 0x58
    beql v1, v0, L0033A8D8
    lui v0, 0x43E1
    addiu v0, zero, 0x57
    beql v1, v0, L0033A8CC
    lui v0, 0x43D2
    addiu v0, zero, 0x4C
    beql v1, v0, L0033A8C0
    lui v0, 0x4396
    addiu v0, zero, 0x46
    beql v1, v0, L0033A8B4
    lui v0, 0x4396
    addiu v0, zero, 0x3A
    beql v1, v0, L0033A8A8
    lui v0, 0x4396
    b L0033A8DC
    nop
L0033A8A8:
    mtc1 v0, $f0
    b L0033A8DC
    nop
L0033A8B4:
    mtc1 v0, $f0
    b L0033A8DC
    nop
L0033A8C0:
    mtc1 v0, $f0
    b L0033A8DC
    nop
L0033A8CC:
    mtc1 v0, $f0
    b L0033A8DC
    nop
L0033A8D8:
    mtc1 v0, $f0
L0033A8DC:
    b L0033A8EC
    nop
L0033A8E4:
    jal func_00333270
    nop
L0033A8EC:
    c.lt.s $f20, $f0
    bc1fl L0033A8FC
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L0033A8FC:
    beqz v0, L0033A964
    nop
    addiu a0, sp, 0x70
    daddu a1, s0, zero
    jal func_00332790
    daddu a2, zero, zero
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0033A928
    addiu a2, sp, 0x71
    lw a2, 0x78(sp)
L0033A928:
    lui a3, 0x7D
    addiu a0, sp, 0x68
    addiu a1, s0, 0x1BC
    addiu a3, a3, 0x4FB8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
L0033A964:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L0033A9D8
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L0033A998
    lbu v0, -0x64FC(gp)
    daddu v0, zero, zero
    b L0033A9D8
    nop
L0033A998:
    beql v0, zero, L0033A9BC
    lwc1 $f1, 0x148(s0)
    lwc1 $f1, 0x148(s0)
    lwc1 $f0, 0x14C(s0)
    c.lt.s $f1, $f0
    bc1tl L0033A9D8
    daddu v0, zero, zero
    b L0033A9D8
    daddiu v0, zero, 0x1
L0033A9BC:
    lwc1 $f0, 0x14C(s0)
    c.lt.s $f1, $f0
    bc1t L0033A9D4
    nop
    b L0033A9D8
    daddiu v0, zero, 0x1
L0033A9D4:
    daddu v0, zero, zero
L0033A9D8:
    beqz v0, L0033AA40
    nop
    addiu a0, sp, 0x58
    daddu a1, s0, zero
    jal func_00332790
    addiu a2, zero, 0x1
    lw v0, 0x58(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0033AA04
    addiu a2, sp, 0x59
    lw a2, 0x60(sp)
L0033AA04:
    lui a3, 0x7D
    addiu a0, sp, 0x50
    addiu a1, s0, 0x1BC
    addiu a3, a3, 0x4FB8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
    addiu a0, sp, 0x58
    jal func_000D2760
    addiu a1, zero, -0x1
L0033AA40:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L0033AAB4
    daddu v1, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L0033AA74
    lbu v1, -0x64F8(gp)
    daddu v1, zero, zero
    b L0033AAB4
    nop
L0033AA74:
    beql v1, zero, L0033AA98
    lwc1 $f1, 0x13C(s0)
    lwc1 $f1, 0x13C(s0)
    lwc1 $f0, 0x140(s0)
    c.lt.s $f1, $f0
    bc1tl L0033AAB4
    daddu v1, zero, zero
    b L0033AAB4
    daddiu v1, zero, 0x1
L0033AA98:
    lwc1 $f0, 0x140(s0)
    c.lt.s $f1, $f0
    bc1t L0033AAB0
    nop
    b L0033AAB4
    daddiu v1, zero, 0x1
L0033AAB0:
    daddu v1, zero, zero
L0033AAB4:
    beql v1, zero, L0033AB20
    ld ra, 0x20(sp)
    addiu a0, sp, 0x40
    daddu a1, s0, zero
    jal func_00332790
    addiu a2, zero, 0x2
    lw v0, 0x40(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0033AAE0
    addiu a2, sp, 0x41
    lw a2, 0x48(sp)
L0033AAE0:
    lui a3, 0x7D
    addiu a1, s0, 0x1BC
    addiu a0, sp, 0x38
    addiu a3, a3, 0x4FB8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
L0033AB1C:
    ld ra, 0x20(sp)
L0033AB20:
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

