#include "common.h"
struct Buf { char b[0x2C]; s32 a, c, d, e; };
extern "C" void func_00265B20(Buf* b, int n, u32 id, void* a);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* GimEvilShutter_Construct(void* p, Buf* b);
extern "C" void* func_003C01B0(void* a) {
    Buf b;
    func_00265B20(&b, 0x3C, 0x10030009, a);
    b.a = 0;
    b.c = 0;
    b.d = 0;
    b.e = 0;
    void* p = func_000D6BD0(0x250);
    if (p) p = GimEvilShutter_Construct(p, &b);
    return p;
}
