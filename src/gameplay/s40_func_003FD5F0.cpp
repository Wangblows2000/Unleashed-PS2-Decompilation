#include "common.h"
struct P { char pad[0x2C]; int a; f32 b, c, d; int e, f, g; };
extern "C" void func_00265B20(P*, int, int, int);
extern "C" void* func_000D6BD0(int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_GimSonicSpring { public: char pad[0x260]; CC_GimSonicSpring(P*); };
extern "C" void* func_003FD5F0(int x) {
    P p;
    func_00265B20(&p, 0x50, 0x1002000D, x);
    p.a = 0; p.b = 17.0f; p.c = 0.5f; p.d = 5.0f; p.e = 0; p.f = 0; p.g = 1;
    return new CC_GimSonicSpring(&p);
}
