/*
 * func_000E4D50 -- SLUS_218.46, 0x000E4D50, 60 bytes. Names are placeholders.
 * Stores self at self+0x24, clears halfword at self+0x1A, then calls func_000E4D90, func_000E4E40, func_000E4E50 with self.
 * TENTATIVE: parameter type; meaning of fields.
 */
#include "common.h"
extern "C" void func_000E4D90(void* self);
extern "C" void func_000E4E40(void* self);
extern "C" void func_000E4E50(void* self);
extern "C" void func_000E4D50(void* self) {
    *(void**)((u8*)self + 0x24) = self;
    *(u16*)((u8*)self + 0x1A) = 0;
    func_000E4D90(self);
    func_000E4E40(self);
    func_000E4E50(self);
}
