#include "common.h"
struct S { char pad[0x2C0]; void* p; };
extern "C" void* func_000D6550(s32, s32, s32, s32);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_0020EB00(void*);
extern "C" void func_005028E0(void*, void*);
extern "C" void func_0020E9E0(S* s, void* a) {
    if (s->p == 0) {
        s->p = func_000D6550(0x10, 0, 0, 0);
        func_0067ECC8(s->p, 0, 0x10);
        func_0020EB00(s);
    }
    func_005028E0(s, a);
}
