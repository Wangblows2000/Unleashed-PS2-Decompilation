#include "common.h"
class UnkVirt_004AD710 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual s32 v3(); virtual void v4(); virtual void v5(); virtual void v6();
};
extern "C" s32 D_008709A4;
extern "C" s32 func_004AD950(UnkVirt_004AD710*);
extern "C" void func_000D93D0(UnkVirt_004AD710*);
extern "C" void func_000D0780();
extern "C" s32 func_000D06B0(s32);
extern "C" void func_000D0520();
extern "C" void func_000D9250(UnkVirt_004AD710*, s32);
static inline bool has(u32 n) { return n > 0; }
extern "C" s32 func_004AD710(UnkVirt_004AD710* self) {
    s32 r = 0;
    s32 n;
    self->v6();
    n = D_008709A4;
    goto test;
body:
    if (D_008709A4 != 0) {
        r = self->v3();
        D_008709A4--;
    } else {
        r = func_004AD950(self);
    }
    func_000D93D0(self);
    n--;
test:
    {
        s32 m = 0u < (u32)n;
        m ^= 1;
        if (m) goto end;
    }
    if (r == 0) goto body;
end:
    self->v4();
    func_000D0780();
    if (func_000D06B0(0) && r == 0) {
        r = 3;
        func_000D0520();
        func_000D9250(self, 12);
    }
    return r;
}
