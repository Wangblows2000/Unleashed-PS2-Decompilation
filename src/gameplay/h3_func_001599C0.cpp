/*
 * func_001599C0 -- SLUS_218.46, 0x001599C0, 80 bytes. Names are placeholders.
 * Returns (self->v3() == self->v4()) using virtual calls on the object (vptr at object start).
 * TENTATIVE: parameter type; meaning of slots 3 and 4; return convention.
 */
#include "common.h"
class W { public: virtual s32 v0(); virtual s32 v1(); virtual s32 v2(); virtual s32 v3(); virtual s32 v4(); };
extern "C" s32 func_001599C0(W* self) {
    s32 a = self->v3();
    s32 b = self->v4();
    return a == b;
}
