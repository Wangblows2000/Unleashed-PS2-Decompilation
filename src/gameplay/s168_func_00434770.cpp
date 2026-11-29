#include "common.h"
struct L { char pad[0x2C]; int f2C; int f30; };
extern "C" void func_00265B20(L* l, int n, int id, void* o);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_00434820 {
public:
    char pad[0x290];
    CC_00434820(L* l);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CC_00434820* func_00434770(void* o) {
    L l;
    func_00265B20(&l, sizeof(L), 0x10020014, o);
    l.f2C = 0;
    l.f30 = 4;
    return new CC_00434820(&l);
}
