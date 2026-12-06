#include "common.h"
struct L { char pad[0x2C]; f32 f2C; };
extern "C" void func_00265B20(L* l, int n, int id, void* o);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimSonicFerrisWheel {
public:
    char pad[0x290];
    CC_GimSonicFerrisWheel(L* l);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CC_GimSonicFerrisWheel* func_00441450(void* o) {
    L l;
    func_00265B20(&l, sizeof(L), 0x10020015, o);
    l.f2C = 240.0f;
    return new CC_GimSonicFerrisWheel(&l);
}
