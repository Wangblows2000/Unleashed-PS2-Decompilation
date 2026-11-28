// Family template: f(self, const Vec3& v, x): func_@A1@(self->unk0, *func_@A0@(&self->unk8) /* 8-byte struct by
// value, unaligned ldl/ldr */, 0, v /* by value: FPU copy to a local first */, x); returns self.
// Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16FvV3 {
    float x;
    float y;
    float z;
};
struct W16FvS8 {
    u32 a;
    u32 b;
};
struct W16FvSelf {
    u32 unk0;
    u32 unk4;
    u32 unk8;
};
extern "C" const W16FvS8* func_@A0@(u32* p);
extern "C" void func_@A1@(u32 h, W16FvS8 s, u32 z, W16FvV3 v, u32 x);
extern "C" W16FvSelf* func_@SELF@(W16FvSelf* self, const W16FvV3* v, u32 x) {
    W16FvV3 t = *v;
    func_@A1@(self->unk0, *func_@A0@(&self->unk8), 0, t, x);
    return self;
}
