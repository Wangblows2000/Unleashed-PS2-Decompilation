/* ASM FALLBACK: original fills no delay slots (bnez+nop, trailing nop); MW C output uses bnel (3 C attempts, C below) */
#include "common.h"
struct E { char p0[0x38]; s32 n38; char p3c[0x4C - 0x3C]; u32 f4c; };
struct L { s32 n; E* e; };
extern "C" s32 func_005344D0(E*);
/* C equivalent (matches except delay-slot filling):
extern "C" s32 func_00528290(L* l) {
    E* e = l->e; s32 i = 0; s32 sum = 0;
    if (l->n > 0) { do { if (!(e->f4c & 0x600)) { if (!e->n38) e->n38 = func_005344D0(e); sum += e->n38; }
        i++; e++; } while (i < l->n); }
    return sum;
}
*/
#pragma schedule off
extern "C" asm s32 func_00528290(L* l) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, zero, zero
    lw v0, 0x0(a0)
    lw s2, 0x4(a0)
    blez v0, @out
    daddu s0, zero, zero
@loop:
    lw v0, 0x4C(s2)
    andi v0, v0, 0x600
    bnez v0, @next
    nop
    lw v0, 0x38(s2)
    bnez v0, @add
    nop
    jal func_005344D0
    daddu a0, s2, zero
    sw v0, 0x38(s2)
@add:
    lw v0, 0x38(s2)
    addu s0, s0, v0
@next:
    lw v0, 0x0(s3)
    addiu s1, s1, 0x1
    slt v0, s1, v0
    bnez v0, @loop
    addiu s2, s2, 0x50
    nop
@out:
    daddu v0, s0, zero
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
