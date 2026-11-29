#include "common.h"
class UnkVirt_003C6F90 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
};
struct S { UnkVirt_003C6F90* obj; char pad[0x20]; s32 f24; };
extern "C" s32 D_008709A4;
extern "C" s32 func_003C7080(S*);
extern "C" s32 func_003C71F0(S*);
extern "C" void func_003C72F0(S*);
extern "C" void func_000D93D0(UnkVirt_003C6F90*);
extern "C" void func_000D0780();
extern "C" s32 func_000D06B0(s32);
extern "C" void func_000D0520();
extern "C" void func_000D9250(UnkVirt_003C6F90*, s32);
extern "C" s32 func_003C6F90(S* self) {
    s32 r = 0;
    s32 n;
    self->obj->v6();
    n = D_008709A4;
    goto test;
body:
    if (D_008709A4 != 0) {
        r = func_003C7080(self);
        D_008709A4--;
    } else {
        r = func_003C71F0(self);
    }
    if (self->f24) func_000D93D0(self->obj);
    n--;
test:
    {
        s32 m = 0u < (u32)n;
        m ^= 1;
        if (m) goto end;
    }
    if (r == 0) goto body;
end:
    func_003C72F0(self);
    func_000D0780();
    if (func_000D06B0(0) && r == 0) {
        r = 3;
        func_000D0520();
        func_000D9250(self->obj, 12);
    }
    return r;
}
