#include "common.h"
struct S14Tmp { char b[16]; };
extern "C" s32 func_00184920(void*);
extern "C" s32 func_001DD750(void*, void*);
extern "C" void func_000DCC90(S14Tmp*, s32);
extern "C" void func_0016E760(void*, S14Tmp*);
extern "C" void func_000D2760(S14Tmp*, s32);
extern s32 D_00871098;
extern "C" s32 func_001DD6D0(void* self, void* a) {
    if (!func_00184920(self)) {
        if (func_001DD750(self, a)) {
            S14Tmp t;
            func_000DCC90(&t, D_00871098);
            func_0016E760(self, &t);
            func_000D2760(&t, -1);
            return 1;
        }
    }
    return 0;
}
