#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void* func_00200B20(void*, void*);
static inline char* up(char* t) { char* q = t; if (t) q = t + 0x20; return q; }
extern "C" void func_0023AD20(char* t) {
    void* p = func_000D6BD0(0x18);
    if (p) p = func_00200B20(p, up(t));
    *(void**)(t + 0x4C) = p;
}
