#include "common.h"
struct S { char pad[0x210]; s32 tab[1]; };
extern "C" s32 func_00420310(S* self, s32 v);
extern "C" s32 func_00420280(S* self, s32 k, s32 idx);
extern "C" void func_004200E0(S* self, u16 idx, s32 v) {
    s32 r = func_00420310(self, v);
    if (func_00420280(self, 1, idx)) {
        self->tab[idx] = r;
    }
}
