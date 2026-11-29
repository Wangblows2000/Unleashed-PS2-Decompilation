#include "common.h"
struct S { char pad[0x2D0]; s32 tab[1]; };
extern "C" s32 func_00420310(S* self, s32 v);
extern "C" s32 func_00420280(S* self, s32 k, s32 idx);
extern "C" void func_004201B0(S* self, u16 idx, s32 v) {
    s32 r = func_00420310(self, v);
    if (func_00420280(self, 3, idx)) {
        self->tab[idx] = r;
    }
}
