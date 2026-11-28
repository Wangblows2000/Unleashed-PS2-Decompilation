#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_00201160(void* a, void* b, void* c);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_00200B20 { public: char pad[0x18]; CC_00200B20(void* p); };
struct P0 { char pad[0x20]; };
struct P1 { char pad[0x2C]; CC_00200B20* p; };
struct Sub { char pad[0x10]; };
struct B : public P0, public Sub { char pad2[0x1C]; CC_00200B20* p; };
extern "C" void func_0023AEE0(void* a, B* b, void* c) {
    if (!b->p) {
        b->p = new CC_00200B20((Sub*)b);
    }
    func_00201160(a, b->p, c);
}
