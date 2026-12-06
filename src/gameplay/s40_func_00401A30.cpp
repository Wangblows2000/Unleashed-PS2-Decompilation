#include "common.h"
struct P { char pad[0x2C]; int a, b, c, d; f32 e, f; int g, h; };
extern "C" f32 D_008708A8;
extern "C" void func_00265B20(P*, int, int, int);
extern "C" void* func_000D6BD0(int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_GimSonicReactionPlate { public: char pad[0x230]; CC_GimSonicReactionPlate(P*); };
extern "C" void* func_00401A30(int x) {
    P p;
    func_00265B20(&p, 0x4C, 0x1002000F, x);
    p.c = -1; p.d = 1; p.e = 0.5f; p.f = D_008708A8; p.g = 1; p.a = 0; p.b = 0; p.h = 0;
    return new CC_GimSonicReactionPlate(&p);
}
