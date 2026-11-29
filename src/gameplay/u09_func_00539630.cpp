/* ASM FALLBACK: MW C output hoists the free() argument into a beql delay slot; original keeps beqz+nop and fills the jal delay slot (4 C attempts) */
#include "common.h"
extern "C" void func_000D6C10(void* p);
/* C equivalent (differs only in that delay-slot placement):
typedef void (*DtorFn)(char*, s32);
extern "C" void func_00539630(char* p, s32 flag) {
    if (p) {
        if (flag) {
            DtorFn d = *(DtorFn*)(p - 0x8);
            u32 size = *(u32*)(p - 0x10);
            u32 i = 0;
            u32 n = *(u32*)(p - 0xC);
            char* q = p + size * n;
            if (n) { do { q -= size; d(q, -1); } while (++i < n); }
        }
        func_000D6C10(p - 0x10);
    }
}
*/
#pragma schedule off
extern "C" asm void func_00539630(char* p, s32 flag) {
    addiu sp, sp, -0x70
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    beqz s5, @out
    sq s0, 0x0(sp)
    beqz a1, @free
    nop
    lw s1, -0x10(s5)
    daddu s4, zero, zero
    lw s0, -0xC(s5)
    lw s2, -0x8(s5)
    mult v0, s1, s0
    beqz s0, @free
    addu s3, s5, v0
    subu s3, s3, s1
@loop:
    addiu a1, zero, -0x1
    jalr ra, s2
    daddu a0, s3, zero
    addiu s4, s4, 0x1
    sltu v0, s4, s0
    bnel v0, zero, @loop
    subu s3, s3, s1
    nop
@free:
    jal func_000D6C10
    addiu a0, s5, -0x10
@out:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
