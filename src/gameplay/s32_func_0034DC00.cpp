#include "common.h"
struct S32Str { u32 a, b, c, d; };
extern void* D_00871AD4;
extern "C" void* func_00164070(void*);
extern "C" s32 func_001DB6B0(void*, void*);
extern "C" s32 func_0016E260(void*);
extern "C" void func_000DCC90(S32Str*, void*);
extern "C" void func_0016E760(void*, S32Str*);
extern "C" void func_000D2760(S32Str*, s32);
extern "C" void func_00176D90(void*);
extern "C" void func_0034DC00(void* self) {
    void* p = func_00164070(self);
    if (func_001DB6B0(p, self) == 0) {
        if (func_0016E260(p)) {
            S32Str s;
            func_000DCC90(&s, D_00871AD4);
            func_0016E760(p, &s);
            func_000D2760(&s, -1);
        }
        func_00176D90(self);
    }
}
