#include "common.h"
class UnkVirt_0025CD70 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); };
extern "C" s32 D_008709A4;
extern "C" s32 func_0025CE60(void* self);
extern "C" s32 func_0025D040(void* self);
extern "C" void func_0025D1B0(void* self);
extern "C" void func_000D93D0(void* o);
extern "C" void func_000D0780();
extern "C" s32 func_000D06B0(s32 a);
extern "C" void func_000D0520();
extern "C" void func_000D9250(void* o, s32 n);
struct Self { UnkVirt_0025CD70* obj; };
inline bool done(s32 n) { return !(bool)n; }
extern "C" s32 func_0025CD70(Self* self) {
    s32 r = 0;
    self->obj->v6();
    s32 n = D_008709A4;
    while (!done(n) && r == 0) {
        if (D_008709A4 != 0) {
            r = func_0025CE60(self);
            D_008709A4 = D_008709A4 - 1;
        } else {
            r = func_0025D040(self);
        }
        func_000D93D0(self->obj);
        n--;
    }
    func_0025D1B0(self);
    func_000D0780();
    if (func_000D06B0(0)) {
        if (r == 0) {
            r = 3;
            func_000D0520();
            func_000D9250(self->obj, 0xC);
        }
    }
    return r;
}
