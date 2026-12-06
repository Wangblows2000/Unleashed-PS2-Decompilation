#include "common.h"
struct P { char pad[0x2C]; f32 a, b, c; int d, e, f; };
extern "C" void func_00265B20(P*, int, int, int);
extern "C" void* func_000D6BD0(int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_GimSonicJumpSelector { public: char pad[0x250]; CC_GimSonicJumpSelector(P*); };
extern "C" void* func_003FEC00(int x) {
    P p;
    func_00265B20(&p, 0x44, 0x1002000C, x);
    p.a = 10.0f; p.b = 0.5f; p.c = 10.0f; p.d = 0; p.e = 0; p.f = 1;
    return new CC_GimSonicJumpSelector(&p);
}
