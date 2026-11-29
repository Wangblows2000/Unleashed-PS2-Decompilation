#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct Q { f32 x, y, z, w; };
struct M { char b[0x20]; };
class UnkVirt_002BECE0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(f32, void*, M*); };
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" char* func_00214F20(int);
extern "C" void func_005F4430(char*);
extern "C" C_0084A2C0 func_00214E20(int);
extern "C" Q func_00214EA0(int);
extern "C" void func_001F92E0(void*, const C_0084A2C0&);
extern "C" void func_002BECE0(char* s) {
    C_0084A2C0 a;
    if (*(int*)(s + 0x184)) {
        M m;
        func_000DB420(a, *(C_0084A2C0*)(s + 0x130));
        char* p = func_00214F20(*(int*)(s + 0x184));
        func_005F4430(p);
        (*(UnkVirt_002BECE0**)(p + 0x10))->v7(0.0f, p + 0xE0, &m);
        *(f32*)(s + 0x170) = *(f32*)(m.b + 0x14);
        *(f32*)(s + 0x174) = *(f32*)(m.b + 0x4);
        func_000DB420(*(C_0084A2C0*)(s + 0x130), func_00214E20(*(int*)(s + 0x184)));
        *(Q*)(s + 0x140) = func_00214EA0(*(int*)(s + 0x184));
        func_001F92E0(s + 0x150, func_000ED2F0(*(C_0084A2C0*)(s + 0x130), a));
    }
}
