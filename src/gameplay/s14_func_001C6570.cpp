#include "common.h"
struct S14Self { char pad[0x170]; char* f170; };
struct S14Tmp { char b[16]; };
extern "C" s32 func_00178630(void*, s32);
extern "C" void func_000DCC90(S14Tmp*, s32);
extern "C" void func_0016B4F0(void*, S14Tmp*);
extern "C" void func_000D2760(S14Tmp*, s32);
extern s32 D_00871004;
extern "C" void func_001C6570(S14Self* self) {
    if (func_00178630(self->f170 + 0x120, 9)) {
        S14Tmp t;
        func_000DCC90(&t, D_00871004);
        func_0016B4F0(self, &t);
        func_000D2760(&t, -1);
    } else {
        func_00178630(self->f170 + 0x120, 10);
    }
}
