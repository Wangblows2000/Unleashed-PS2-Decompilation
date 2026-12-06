#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct S { int i0; int i4; char pad8[8]; C_0084A2C0 arr[128]; };
extern "C" s8 D_008732D4;
extern "C" char D_00885EB0[];
extern "C" char D_00885EA0[];
extern "C" void* D_00885EBC[];
extern "C" u8 D_0084A2C0[];
extern "C" void CVector_Destruct();
extern "C" void func_001F94C0(void* p);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_001F92E0(C_0084A2C0* d, const C_0084A2C0* s);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0& v, f32 d);
extern "C" C_0084A2C0 func_000DB420(void* d, const C_0084A2C0& s);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F93B0(C_0084A2C0* v);
extern "C" f32 func_00516E00(f32 v);
extern "C" C_0084A2C0* func_002FADD0(S* self, f32 a, f32 b) {
    if (!D_008732D4) {
        D_00885EBC[0] = D_0084A2C0;
        func_001F94C0(D_00885EB0);
        func_00539F80(D_00885EB0, (void*)CVector_Destruct, D_00885EA0);
        D_008732D4 = 1;
    }
    int n = (int)(60.0f * a / b);
    if (n >= 0x80) n = 0x7F;
    int h = n / 2;
    self->i4 = (self->i0 - h) & 0x7F;
    C_0084A2C0 sum(0.0f, 0.0f, 0.0f);
    int idx = (self->i0 - h) & 0x7F;
    for (int i = 0; i < h; i++) {
        func_001F92E0(&sum, &self->arr[idx]);
        idx = (idx - 1) & 0x7F;
    }
    func_000DB420(D_00885EB0, func_0016F6F0(sum, (f32)h));
    C_0084A2C0 d1 = func_000ED2F0(self->arr[(self->i0 - n / 4) & 0x7F], self->arr[self->i0]);
    d1.y = 0.0f;
    f32 l1 = func_001F93B0(&d1);
    C_0084A2C0 d2 = func_000ED2F0(*(C_0084A2C0*)D_00885EB0, self->arr[self->i0]);
    d2.y = 0.0f;
    f32 l2 = func_001F93B0(&d2);
    if (l1 < l2 && !(l1 <= 0.002499999711290002f)) {
        f32 r = func_00516E00(l1) / func_00516E00(l2);
        C_0084A2C0* c = (C_0084A2C0*)((self->i0 << 4) + (char*)self->arr);
        ((C_0084A2C0*)D_00885EB0)->x = c->x + d2.x * r;
        ((C_0084A2C0*)D_00885EB0)->z = c->z + d2.z * r;
    }
    return (C_0084A2C0*)D_00885EB0;
}
