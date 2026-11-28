#include "common.h"
struct S14Tmp { char b[16]; };
extern "C" s32 func_001856C0(void*, s32);
extern "C" s32 func_0016DF70(void*, s32);
extern "C" void func_000DCC90(S14Tmp*, s32);
extern "C" void func_0016E760(void*, S14Tmp*);
extern "C" void func_000D2760(S14Tmp*, s32);
extern s32 D_008710B0;
extern "C" s32 func_001E0640(void* self) {
    if (!func_001856C0(self, 0x1B)) {
        if (func_0016DF70(self, 0x200)) {
            S14Tmp t;
            func_000DCC90(&t, D_008710B0);
            func_0016E760(self, &t);
            func_000D2760(&t, -1);
            return 1;
        }
    }
    return 0;
}
