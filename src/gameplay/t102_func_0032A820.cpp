#include "common.h"
// Recomputes direction vectors at self+0x90/0xA0/0xB0 from the camera matrix, then a heading angle in degrees.
extern "C" void func_00517E30(void* d, void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(void* s) { func_00517E30(this, s); }
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct T102M {
    char b[0x40];
    T102M(const T102M& o) { func_001FA490(this, &o); }
};
extern "C" char* D_00872F48;
extern "C" void func_001ED790(void* p, int a, int b);
extern "C" C_0084A2C0 func_001FA590(T102M* m, C_0084A2C0* v);
extern "C" C_0084A2C0 func_001FA620(T102M* m, C_0084A2C0* v);
extern "C" C_0084A2C0 func_000DB420(void* d, C_0084A2C0* s);
extern "C" C_0084A2C0 func_001F9510(C_0084A2C0* a, void* b, f32 k);
extern "C" void Vec3_Normalize(void* v);
extern "C" C_0084A2C0 func_000ED2F0(void* a, void* b);
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" void func_0032A820(char* self) {
    func_001ED790(D_00872F48, 0, 0);
    T102M m(*(T102M*)(D_00872F48 + 0x120));
    func_000DB420(self + 0x90, &func_001FA590(&m, &C_0084A2C0(self + 0x64)));
    func_000DB420(self + 0xA0, &func_001FA620(&m, &C_0084A2C0(self + 0x70)));
    func_000DB420(self + 0xA0, &func_001F9510(&C_0084A2C0(0.0f, 1.0f, 0.0f), self + 0xA0, 0.1f));
    Vec3_Normalize(self + 0xA0);
    func_000DB420(self + 0xB0, &func_001FA590(&m, &C_0084A2C0(self + 0x7C)));
    *(f32*)(self + 0xC0) = 0.005f;
    C_0084A2C0 d = func_000ED2F0(self + 0xB0, self + 0x90);
    *(f32*)(self + 0xC4) = 57.295792f * func_0067B4B8(d.x, d.z);
}
