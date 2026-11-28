#include "common.h"
extern "C" void* func_000E59B0();
extern "C" void func_000D3120(void*, int);
extern "C" void func_000DED30();
class Q { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
struct S { char pad[8]; Q* q; char pad2[0x64]; int f70; };
extern "C" void func_000EFCD0(S* s) {
    if (s->q && s->f70 == 1) s->q->v1();
    func_000D3120(func_000E59B0(), 0x10);
    if (s->q && s->f70 == 0) s->q->v1();
    func_000DED30();
}
