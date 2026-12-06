/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000F6230(void);
extern "C" void func_000F6240(void);
extern "C" void func_000F6A30(void);
extern "C" void func_00119AD0(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void func_001F5340(void);
extern "C" void SquirrelObject_GetFloatByName(void);
extern "C" void func_00304CA0(void);
extern "C" void sq_getinstanceup_Wrapper13(void);
extern "C" void sq_getinstanceup_Wrapper14(void);
extern "C" void func_0030A730(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void CVectorSq_Construct3(void);
extern "C" void func_003173C0(void);
extern "C" void CVectorSq_Construct4(void);
#pragma schedule off
extern "C" asm void func_00306E00(void) {
    addiu sp, sp, -0x1F0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s0, a0, zero
    swc1 $f21, 0x4(sp)
    daddu a0, s2, zero
    jal func_00119AD0
    swc1 $f20, 0x0(sp)
    addiu a1, zero, 0x2
    bnel v0, a1, L003072D8
    addiu v0, zero, -0x1
    jal sq_getinstanceup_Wrapper14
    daddu a0, s2, zero
    beql v0, zero, L00306E5C
    daddu v0, zero, zero
    daddu a0, s2, zero
    jal sq_getinstanceup_Wrapper13
    addiu a1, zero, 0x2
    daddu s1, v0, zero
    daddiu v0, zero, 0x1
L00306E5C:
    beql v0, zero, L00306EF4
    addiu a0, sp, 0x1D8
    lw v0, 0x0(s0)
    lw v0, 0x0(v0)
    beql v0, zero, L003072D8
    daddu v0, zero, zero
    daddu a1, s1, zero
    jal func_00304CA0
    addiu a0, sp, 0xF0
    lw v1, 0x0(s0)
    addiu a2, sp, 0x100
    lw v0, 0xF0(sp)
    addiu a0, zero, 0x8
    lw a3, 0x0(v1)
    lw a1, 0x340(a3)
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 4
    addu v1, a3, v1
    sw v0, 0x200(v1)
    addiu v0, v1, 0x200
    addiu a1, v0, 0x10
    lw v0, 0xF4(sp)
    sw v0, 0x204(v1)
L00306EBC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L00306EBC
    addiu a1, a1, 0x8
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    daddu v0, zero, zero
    b L003072D8
    nop
L00306EF4:
    jal SquirrelObject_Construct
    nop
    daddu a1, s2, zero
    addiu a0, sp, 0x1D8
    jal func_0030A730
    addiu a2, zero, 0x2
    beql v0, zero, L003072CC
    addiu a0, sp, 0x1D8
    lui a1, 0x7D
    addiu a0, sp, 0x1D8
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2738
    lwc1 $f1, -0x7E78(gp)
    lw v0, 0x0(s0)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_000F6230
    lw a0, 0x0(v0)
    lui a1, 0x7D
    addiu a0, sp, 0x1D8
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2740
    lui a1, 0x7D
    addiu a0, sp, 0x1D8
    mov.s $f20, $f0
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2748
    lw v0, 0x0(s0)
    lw a0, 0x0(v0)
    beqz a0, L00306F80
    nop
    mov.s $f12, $f0
    jal func_000F6240
    mov.s $f13, $f20
L00306F80:
    mtc1 zero, $f12
    addiu s1, sp, 0x174
    daddu a0, s1, zero
    mov.s $f13, $f12
    jal CVectorSq_Construct3
    mov.s $f14, $f12
    mtc1 zero, $f12
    lui v0, 0x3F80
    mtc1 v0, $f13
    addiu a0, s1, 0x8
    jal CVectorSq_Construct3
    mov.s $f14, $f12
    lui v0, 0x3F80
    addiu a0, s1, 0x10
    mtc1 zero, $f12
    mtc1 v0, $f14
    jal CVectorSq_Construct3
    mov.s $f13, $f12
    lui v0, 0xBF80
    lui a2, 0x7D
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x1C8
    addiu a1, sp, 0x1D8
    addiu a2, a2, 0x2750
    jal func_001F5340
    sw zero, 0x170(sp)
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2758
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    mov.s $f21, $f0
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2760
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    mov.s $f20, $f0
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2768
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x160
    swc1 $f0, 0x160(sp)
    sw v0, 0x16C(sp)
    swc1 $f20, 0x164(sp)
    jal CVectorSq_Construct4
    swc1 $f21, 0x168(sp)
    daddu a0, s1, zero
    jal func_003173C0
    addiu a1, sp, 0x1C0
    addiu a0, sp, 0x1C0
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lui v0, 0x85
    lui a2, 0x7D
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1B0
    sw v0, 0x16C(sp)
    addiu a1, sp, 0x1D8
    jal func_001F5340
    addiu a2, a2, 0x2770
    addiu a0, sp, 0x1C8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x1B0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2758
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    mov.s $f21, $f0
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2760
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    mov.s $f20, $f0
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2768
    lui v0, 0x85
    addiu a0, sp, 0x1A8
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x150
    swc1 $f0, 0x150(sp)
    sw v0, 0x15C(sp)
    swc1 $f20, 0x154(sp)
    jal CVectorSq_Construct4
    swc1 $f21, 0x158(sp)
    addiu a0, sp, 0x17C
    jal func_003173C0
    addiu a1, sp, 0x1A8
    addiu a0, sp, 0x1A8
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lui v0, 0x85
    lui a2, 0x7D
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x198
    sw v0, 0x15C(sp)
    addiu a1, sp, 0x1D8
    jal func_001F5340
    addiu a2, a2, 0x2778
    addiu a0, sp, 0x1C8
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x198
    addiu a0, sp, 0x198
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2758
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    mov.s $f21, $f0
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2760
    lui a1, 0x7D
    addiu a0, sp, 0x1C8
    mov.s $f20, $f0
    jal SquirrelObject_GetFloatByName
    addiu a1, a1, 0x2768
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x140
    swc1 $f0, 0x140(sp)
    sw v0, 0x14C(sp)
    swc1 $f20, 0x144(sp)
    jal CVectorSq_Construct4
    swc1 $f21, 0x148(sp)
    addiu a0, sp, 0x184
    jal func_003173C0
    addiu a1, sp, 0x190
    addiu a0, sp, 0x190
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    lw v0, 0x0(s0)
    lw v0, 0x0(v0)
    beql v0, zero, L00307208
    lw v0, 0x0(s0)
    addiu a0, sp, 0xA0
    jal func_00304CA0
    addiu a1, sp, 0x170
    lw v0, 0x0(s0)
    mtc1 zero, $f12
    daddu a1, zero, zero
    addiu a2, sp, 0xA0
    lw a0, 0x0(v0)
    jal func_000F6A30
    daddu a3, zero, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    lw v0, 0x0(s0)
L00307208:
    lw v0, 0x0(v0)
    beql v0, zero, L0030728C
    addiu a0, sp, 0x1C8
    addiu a0, sp, 0x50
    jal func_00304CA0
    addiu a1, sp, 0x170
    lw v1, 0x0(s0)
    addiu a2, sp, 0x60
    lw v0, 0x50(sp)
    addiu a0, zero, 0x8
    lw a3, 0x0(v1)
    lw a1, 0x340(a3)
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 4
    addu v1, a3, v1
    sw v0, 0x200(v1)
    addiu v0, v1, 0x200
    addiu a1, v0, 0x10
    lw v0, 0x54(sp)
    sw v0, 0x204(v1)
L0030725C:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L0030725C
    addiu a1, a1, 0x8
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x1C8
L0030728C:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x184
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x17C
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x174
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1D8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L003072D8
    daddu v0, zero, zero
L003072CC:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu v0, zero, -0x1
L003072D8:
    ld ra, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1F0
}
#pragma schedule on

