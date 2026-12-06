#include "common.h"
extern "C" void __dla__FPv_thunk_Forward(void*, s32);
extern "C" void* func_0011C850(s32);
extern "C" void* func_0067ECC8(void*, s32, s32);
extern "C" void* func_0067EB10(void*, void*, s32);
static inline void fr(s32 n, void* p) { __dla__FPv_thunk_Forward(p, n); }
struct S { void* vp; s32 n4; volatile s32 n8; s32 nC; void* p10; u8 b14; };
extern "C" s32 func_00158920(S* self, s32 n) {
    if (!self->b14) return 0;
    if (n != self->n8) {
        void* p = func_0011C850(n);
        func_0067ECC8(p, 0, n);
        if (n < self->n4) {
            func_0067EB10(p, self->p10, n);
        } else {
            func_0067EB10(p, self->p10, self->n4);
        }
        __dla__FPv_thunk_Forward(self->p10, self->n8);
        self->p10 = p;
        self->n8 = n;
        if (n < self->n4) self->n4 = n;
        s32 c = self->n8;
        if (c < self->nC) self->nC = c;
    }
    return 1;
}
