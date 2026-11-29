#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016F6D0(f32, const C_0084A2C0&);
extern "C" C_0084A2C0 func_00184270(void*);
extern "C" f32 func_001F9300(C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F94D0(C_0084A2C0&, f32);
extern "C" void func_001F92E0(C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_0016DE50(void*, const C_0084A2C0&);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void* func_0016E760(void*, void*);
extern "C" void func_001B9CB0(void*, f32, f32, f32, f32, f32);
extern "C" void* D_0087109C;
extern "C" void func_001DD840(void* s, const C_0084A2C0& a1, const C_0084A2C0& a2, const C_0084A2C0& a3, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    char la0[16];
    C_0084A2C0 l90 = func_0016F6D0(0.5f, a2);
    bool pos = func_001F9300(l90, func_00184270(s)) > 0.0f;
    if (pos) func_001F94D0(l90, -1.0f);
    func_001F92E0(l90, func_0016F6D0(0.25f, a3));
    func_0016DE50(s, func_000ED300(a1, l90));
    func_000DCC90(la0, D_0087109C);
    void* r = func_0016E760(s, la0);
    func_000D2760(la0, -1);
    func_001B9CB0(r, f0, f1, f2, f3, f4);
}
