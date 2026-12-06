#include "common.h"
struct L { char pad[0x2C]; int f2C; int f30; int f34; int f38; int f3C; };
extern "C" void func_00265B20(L* l, int n, int id, void* o);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimEvilBreakable {
public:
    char pad[0x220];
    CC_GimEvilBreakable(L* l);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CC_GimEvilBreakable* func_0044BEB0(void* o) {
    L l;
    func_00265B20(&l, sizeof(L), 0x1003000F, o);
    l.f2C = 0; l.f30 = 1; l.f34 = 0; l.f38 = 0; l.f3C = 0;
    return new CC_GimEvilBreakable(&l);
}
