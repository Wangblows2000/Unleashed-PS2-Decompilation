/*
 * func_00148C40 -- SLUS_218.46, 0x00148C40, 84 bytes. Names are placeholders.
 * n = a1 != 0 ? a1 : 4. self->0 = func_0013EAE0(self->0, self->8 * 8, n * 8); self->8 = n.
 * TENTATIVE: parameter and field types and names; meaning of the 8-byte element size.
 */
#include "common.h"
struct H5Vec148C40 {
    void* p;
    u8 pad4[4];
    u32 cap;
};
extern "C" void* func_0013EAE0(void* p, u32 oldBytes, u32 newBytes);
extern "C" void func_00148C40(H5Vec148C40* self, u32 a1) {
    u32 n = (a1 != 0) ? a1 : 4;
    self->p = func_0013EAE0(self->p, self->cap << 3, n << 3);
    self->cap = n;
}
