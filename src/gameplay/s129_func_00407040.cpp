#include "common.h"
extern "C" char* func_000FDA60(void*, void*);
extern "C" void func_0029E220(void*, int, void*);
extern "C" void func_000FDEA0(void*, void*, void*);
extern "C" void func_000D23E0(void*, int);
extern "C" void* func_000D6BE0(unsigned int);
extern "C" void* func_000FE040(void*, void*);
extern "C" void func_0029E370(void*, void*);
extern "C" char D_007F6AE8[]; extern "C" char D_007F6AF0[];
struct L { s32 a; s32 n; char* p; s32 d; };
static inline void* nm(const L& l, s32 i) {
    char* e = l.p + i * 12;
    return (*(u32*)e & 1) ? *(void**)(e + 8) : (void*)(e + 1);
}
extern "C" void func_00407040(char* self, void* a) {
    *(void**)self = a;
    *(s32*)(self + 4) = 0;
    func_0029E220(self + 4, 0, *(void**)(func_000FDA60(*(void**)self, D_007F6AE8) + 0x14));
    L l;
    func_000FDEA0(&l, *(void**)self, D_007F6AF0);
    s32 n = l.n;
    if (!n) { func_000D23E0(&l, 0); return; }
    *(s32*)(self + 0xC) = n;
    *(void**)(self + 8) = func_000D6BE0(n << 3);
    s32 i = 0;
    goto test;
body:
    {
        *(void**)(*(char**)(self + 8) + i * 8 + 4) = func_000FE040(*(void**)self, nm(l, i));
        *(s32*)(*(char**)(self + 8) + i * 8) = 0;
        func_0029E370(*(char**)(self + 8) + i * 8, *(void**)(func_000FDA60(*(void**)self, (char*)nm(l, i)) + 0x14));
        i++;
    }
test:
    if (i < *(s32*)(self + 0xC)) goto body;
    func_000D23E0(&l, 0);
}
