// tmp, call, dtor-like, compare
// Names unknown.
#include "common.h"
struct T { u8 p[0xC]; void* vp; };
extern "C" void func_000F98C0(void* t);
extern "C" void func_00365FA0(u8* o, void* t, int* x);
extern "C" void func_000D2760(void* t, int a);
extern "C" int func_00365510(u8* o) {
    u8 t[0xC];
    int x;
    func_000F98C0(t);
    func_00365FA0(o, t, &x);
    func_000D2760(t, -1);
    return x == *(int*)(o + 0x10000 - 0x5FEC);
}
