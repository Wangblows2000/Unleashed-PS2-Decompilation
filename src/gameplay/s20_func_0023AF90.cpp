#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_00201100(void* a, void* b, void* c);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_00200B20 { public: char pad[0x18]; CC_00200B20(void* p); };
struct P0 { char pad[0x20]; };
struct Sub { char pad[0x10]; };
struct B : public P0, public Sub { char pad2[0x1C]; CC_00200B20* p; };
extern "C" void func_0023AF90(B* b, void* x, void* y) {
    if (!b->p) {
        b->p = new CC_00200B20((Sub*)b);
    }
    func_00201100(b->p, x, y);
}
