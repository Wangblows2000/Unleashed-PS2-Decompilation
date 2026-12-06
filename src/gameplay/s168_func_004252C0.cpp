#include "common.h"
struct L { char pad[0x2C]; int f2C; char pad2[0x50 - 0x30]; };
extern "C" void func_00265B20(L* l, int n, int id, void* o);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimCommonFloor {
public:
    char pad[0x210];
    CC_GimCommonFloor(L* l);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CC_GimCommonFloor* func_004252C0(void* o) {
    L l;
    func_00265B20(&l, sizeof(L), 0x10010007, o);
    l.f2C = 0;
    return new CC_GimCommonFloor(&l);
}
