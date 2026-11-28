#include "common.h"
extern "C" void func_00167BA0(void* a, void* b, void* c);
extern "C" void func_00167E30(void* a, void* b, void* c);
struct P { s32 a; long* b; };
extern "C" char* func_001670B0(char* self, P* p) {
    s32 w, x, y, z;
    func_00167BA0(self, &w, &x);
    func_00167E30(self + 0x10, &y, &z);
    *(s32*)(self + 0x20) = p->a;
    long* r = p->b;
    *(long**)(self + 0x24) = r;
    if (r) *r += 1;
    return self;
}
