#include "common.h"
struct S14Tmp { char b[16]; };
extern "C" s32 func_001E47D0(void*);
extern "C" void func_000DCC90(S14Tmp*, s32);
extern "C" void func_0016E760(void*, S14Tmp*);
extern "C" void func_000D2760(S14Tmp*, s32);
extern s32 D_008710F8;
extern s32 D_008710B4;
extern "C" void func_001DB630(void* self) {
    if (func_001E47D0(self)) {
        S14Tmp t;
        func_000DCC90(&t, D_008710F8);
        func_0016E760(self, &t);
        func_000D2760(&t, -1);
    } else {
        S14Tmp t;
        func_000DCC90(&t, D_008710B4);
        func_0016E760(self, &t);
        func_000D2760(&t, -1);
    }
}
