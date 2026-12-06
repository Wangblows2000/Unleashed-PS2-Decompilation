#include "common.h"
struct P {
    char pad[0x2C];
    f32 a0, a1, a2;
    f32 b0, b1, b2;
    f32 c;
    s32 d;
    s32 e0, e1, e2;
};
extern "C" void func_00265B20(P* p, int size, int id, void* owner);
extern "C" void* func_000D6BD0(int n);
class CC_GimSonicCannon {
public:
    char pad[0x280];
    CC_GimSonicCannon(P* p);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CC_GimSonicCannon* func_00430830(void* owner) {
    P p;
    func_00265B20(&p, 0x58, 0x10020013, owner);
    p.a0 = 40.0f;
    p.a1 = 45.0f;
    p.a2 = 1.0f;
    p.b0 = 40.0f;
    p.b1 = 45.0f;
    p.b2 = 1.0f;
    p.c = 1.0f;
    p.d = 0;
    p.e0 = -1;
    p.e1 = -1;
    p.e2 = -1;
    return new CC_GimSonicCannon(&p);
}
