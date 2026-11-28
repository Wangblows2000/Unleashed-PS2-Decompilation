#include "common.h"
struct S32Str { u32 flag; u32 pad; char* p; u32 pad2; };
extern "C" void func_00332790(S32Str*, void*, s32);
extern "C" void func_00336360(void*);
extern "C" s32 func_002173B0(void*, void*);
extern "C" void func_00331570(void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_003371D0(char* self) {
    S32Str s;
    func_00332790(&s, self, 1);
    func_00336360(self);
    void* a = (s.flag & 1) ? (void*)s.p : (void*)((char*)&s + 1);
    if (func_002173B0(self + 0x1BC, a)) func_00331570(self);
    func_000D2760(&s, -1);
}
