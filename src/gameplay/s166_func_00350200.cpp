#include "common.h"
struct Buf { char b[0x2C]; };
extern "C" void func_00265B20(Buf* b, int n, u32 id, void* a);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* GimEvilFlame_Construct(void* p, Buf* b);
extern "C" void* func_00350200(void* a) {
    Buf b;
    func_00265B20(&b, 0x2C, 0x10030006, a);
    void* p = func_000D6BD0(0x1B0);
    if (p) p = GimEvilFlame_Construct(p, &b);
    return p;
}
