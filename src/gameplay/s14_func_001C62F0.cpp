#include "common.h"
struct S14Self { char pad[0x170]; char* f170; };
struct S14Tmp { char b[16]; };
extern "C" s32 func_00178630(void*, s32);
extern "C" s32 func_00186DB0(void*, s32);
extern "C" s32 func_001856C0(void*, s32);
extern "C" void func_000DCC90(S14Tmp*, s32);
extern "C" void func_0016B4F0(void*, S14Tmp*);
extern "C" void func_000D2760(S14Tmp*, s32);
extern s32 D_00870FDC;
extern "C" void func_001C62F0(S14Self* self) {
    char* p = self->f170;
    if (func_00178630(p + 0x120, 6)) {
        if (!func_00186DB0(p, 8) && !func_001856C0(self->f170, 0x46)) {
            S14Tmp t;
            func_000DCC90(&t, D_00870FDC);
            func_0016B4F0(self, &t);
            func_000D2760(&t, -1);
        }
    }
}
