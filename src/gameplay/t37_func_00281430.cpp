#include "common.h"
struct R4 { s32 v; };
extern "C" R4 func_002826D0(void* p, s32 z);
struct Inner { char pad0[0x28]; s32 val; char pad1[0x74 - 0x2C]; u32 flags; s32* ptr; char pad2[0x140 - 0x7C]; s32 has; };
struct Obj { char pad0[0xC]; Inner* in; void* src; };
extern "C" s32 func_00281430(Obj* self) {
    Inner* in = self->in;
    if (in->flags & 1) return *in->ptr;
    if (in->has) return in->val;
    if (self->src != 0) return func_002826D0(self->src, 0).v;
    return 0;
}
