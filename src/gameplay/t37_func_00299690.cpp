#include "common.h"
struct Obj { char pad0[0x1BC]; s32 id; char pad1[0x230 - 0x1C0]; char sub[0x3B4 - 0x230]; u8 flag; };
extern "C" s32 func_003518F0(void* p, s32 v);
static inline bool tryIt(Obj* self, s32 v) {
    if (!(u8)func_003518F0(self->sub, v)) return false;
    self->flag = 0;
    return true;
}
extern "C" bool func_00299690(Obj* self, s32 id, s32 v) {
    s32 same = self->id == id;
    if (!same) return false;
    return tryIt(self, v);
}
