#include "common.h"
class UnkVirt_000D8EE0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual s32 v3(); virtual void v4(); virtual void v5(); virtual void v6(); };
extern "C" s32 D_008709A4;
extern "C" void func_000D93D0(void*);
extern "C" void func_000D93E0(void*);
extern "C" void func_000D0780();
static inline bool has() { return D_008709A4 != 0; }
static inline bool empty() { bool b = has(); return b ^ 1; }
extern "C" s32 func_000D8EE0(UnkVirt_000D8EE0* self) {
    s32 r = 0;
    self->v6();
    while (!empty() && r == 0) {
        r = self->v3();
        func_000D93D0(self);
        D_008709A4--;
    }
    func_000D0780();
    self->v4();
    func_000D93E0(self);
    return r;
}
