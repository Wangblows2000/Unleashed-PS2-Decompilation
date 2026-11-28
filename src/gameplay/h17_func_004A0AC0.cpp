/*
 * func_004A0AC0 -- SLUS_218.46, 0x004A0AC0, 68 bytes. Names are placeholders.
 * For i in [0, self->count(+0x19C)): if the pointer at self + (i*4) + 0x1A8 is nonnull, sets bit 0 of
 * its halfword at +4 and clears that pointer.
 * TENTATIVE: element type, field meaning, loop bound type.
 */
#include "common.h"
struct H17Elem0AC0 { char pad[4]; u16 flags; };
extern "C" void func_004A0AC0(char* self) {
    u32 i = 0;
    while (i < *(u32*)(self + 0x19C)) {
        H17Elem0AC0** slot = (H17Elem0AC0**)(self + (i << 2) + 0x1A8);
        if (*slot != 0) {
            (*slot)->flags |= 1;
            *slot = 0;
        }
        i++;
    }
}
