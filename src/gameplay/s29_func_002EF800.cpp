#include "common.h"
struct H { int a, b; };
extern "C" void* func_000D6BD0(unsigned);
extern "C" void* func_0092F7F0(void*, int);
extern "C" void func_002EF8C0(H*, void*);
extern "C" void func_002EF890(H*, void*);
extern "C" void func_002EACD0(H*, int);
extern "C" void func_002A3540(void*, int);
extern "C" void* func_002EF800(char* t, int a1, int a2) {
    void* o = func_000D6BD0(0x50);
    void* r = o;
    if (o) r = func_0092F7F0(o, a2);
    H h;
    func_002EF8C0(&h, r);
    func_002EF890(&h, t + 0xE8);
    func_002EACD0(&h, -1);
    if (*(void**)(t + 0xE8)) func_002A3540(*(void**)(t + 0xE8), a1);
    return *(void**)(t + 0xE8);
}
