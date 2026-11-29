#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern f32 D_0087392C;
extern const char* D_00872760;
extern "C" char* func_00164070(void*);
extern "C" int func_00182E50(void*);
extern "C" int func_00167510(void*, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 func_00184230(void*);
extern "C" void func_0016E2C0(void*, int);
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" f32 func_001F93A0(C_0084A2C0*);
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_004CAAA0(char* self) {
    int a1; f32 b1; int a2; f32 b2; char t1[16];
    char* s0 = func_00164070(self);
    if (!*(u8*)(self + 0x68)) {
        if (func_00182E50(s0)) {
            f32 f20;
            if (func_00167510(*(void**)(s0 + 0x114), &a1, &b1, 0x3E)) f20 = b1 * func_00167660(a1);
            else f20 = D_0087392C;
            if (!(func_00184230(s0) <= f20)) func_0016E2C0(s0, 1);
            else func_0016E2C0(s0, 8);
            *(u8*)(self + 0x68) = 1;
        }
    }
    if (func_00182E50(s0)) {
        f32 f20;
        {
            C_0084A2C0 t = func_00183250(s0);
            f20 = func_001F93A0(&t);
        }
        f32 f0;
        if (func_00167510(*(void**)(s0 + 0x114), &a2, &b2, 0x68)) f0 = b2 * func_00167660(a2);
        else f0 = D_0087392C;
        if (f20 < f0) {
            func_000DCC90(t1, D_00872760);
            func_0016E760(s0, t1);
            func_000D2760(t1, -1);
        }
    }
}
