#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_0041B960(void*);
extern "C" int func_0041B970(void*);
extern "C" int func_0041B980(void*);
extern "C" CVector func_000ED2F0(int, int);
extern "C" void func_001F9760(CVector*, CVector*);
extern "C" f32 func_001F93A0(CVector*);
extern "C" f32 func_0041FA10(char* p) {
    int a, b, c;
    a = func_0041B960(p);
    b = func_0041B970(p);
    c = func_0041B980(p);
    f32 d = *(f32*)(p + 0x210) - *(f32*)(p + 0x214);
    f32 l, m;
    {
        CVector t = func_000ED2F0(c, b);
        CVector x;
        func_001F9760(&x, &t);
        l = func_001F93A0(&x);
    }
    {
        CVector t2 = func_000ED2F0(a, b);
        CVector y;
        func_001F9760(&y, &t2);
        m = func_001F93A0(&y);
    }
    return *(f32*)(p + 0x214) + d * (l / m);
}
