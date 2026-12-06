#include "common.h"
struct L { char pad[0x2C]; int f2C; int f30; int f34; char p3[0x40-0x38]; };
extern "C" void func_00265B20(L* l, int n, int id, void* o);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimEvilNeedle2 {
public:
    char pad[0x2B0];
    CC_GimEvilNeedle2(L* l);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CC_GimEvilNeedle2* func_0045F920(void* o) {
    L l;
    func_00265B20(&l, sizeof(L), 0x10030011, o);
    l.f2C = 0; l.f30 = 0; l.f34 = 0;
    return new CC_GimEvilNeedle2(&l);
}
