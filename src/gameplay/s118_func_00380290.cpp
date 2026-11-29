#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct R16 { char b[16]; };
struct R40 { char b[0x40]; };
extern "C" C_0084A2C0 func_000ED2F0(int, void*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" R16 func_001F8AC0(void*, int);
extern "C" void func_00278BB0(void*, const R16&);
extern "C" R40 func_001F8A30(void*);
extern "C" C_0084A2C0 func_001DA790(const R40&, void*);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" char D_00880F90[];
extern "C" char D_00880F30[];
extern "C" f32 D_00870668;
extern "C" void func_00380290(char* s, int a, int lim) {
    C_0084A2C0 t = func_000ED2F0(a, s + 0x520);
    f32 x = *(f32*)((char*)&t + 0);
    f32 z = *(f32*)((char*)&t + 8);
    f32 r = func_0067B4B8(-z, x);
    int d = ((int)(D_00870668 * r) + 0x4000 - *(int*)(s + 0xA4C)) & 0xFFFF;
    if (d & 0x8000) { d -= 0x10000; if (d < -lim) d = -lim; }
    else if (d > lim) d = lim;
    int n = *(volatile int*)(s + 0xA4C) + d;
    *(int*)(s + 0xA4C) = n;
    func_00278BB0(s, func_001F8AC0(D_00880F90, n));
    func_000DB420(s + 0xA50, func_001DA790(func_001F8A30(s + 0x530), D_00880F30));
}
