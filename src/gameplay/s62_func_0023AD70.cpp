#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* func_00200B20(void* p, void* q);
extern "C" int func_00200B60(void* p, int a, int b, int c);
extern "C" void func_00201040(void* p, int a, int b);
extern "C" int func_0023AD70(char* self, int a, int b, int c, int d) {
    if (*(void**)(self + 0x4C) == 0) {
        void* p = func_000D6BD0(0x18);
        if (p) { char* q = self; if (self) q = self + 0x20; p = func_00200B20(p, q); }
        *(void**)(self + 0x4C) = p;
    }
    int r = func_00200B60(*(void**)(self + 0x4C), a, b, c);
    func_00201040(*(void**)(self + 0x4C), r, d);
    return r;
}
