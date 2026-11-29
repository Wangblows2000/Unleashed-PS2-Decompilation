#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* func_00200B20(void* p, void* q);
extern "C" int func_00200C00(void* p, int a, int b, int c, int d);
extern "C" void func_00201040(void* p, int a, int b);
extern "C" int func_0023AE20(char* self, int a, int b, int c, int d, int e) {
    if (*(void**)(self + 0x4C) == 0) {
        void* p = func_000D6BD0(0x18);
        if (p) { char* q = self; if (self) q = self + 0x20; p = func_00200B20(p, q); }
        *(void**)(self + 0x4C) = p;
    }
    int r = func_00200C00(*(void**)(self + 0x4C), a, b, c, d);
    func_00201040(*(void**)(self + 0x4C), r, e);
    return r;
}
