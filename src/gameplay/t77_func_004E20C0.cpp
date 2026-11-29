#include "common.h"
struct N { char pad[0x14]; s32 f14; s32 f18; };
extern "C" void func_0039C850(void*, u32, s32, s32);
extern "C" void func_0039C910(void*, s32, s32, s32);
extern "C" N* func_000FDA10(void*, s32);
extern "C" void func_00473250(char*);
extern "C" void func_004E20C0(char* self, N* p, s32* arr, u32 n) {
    if (*(s32*)(self + 0x370) != 0) {
        func_0039C850(self + 0x380, n, p->f14, 0);
        for (u32 i = 0; i < n; i++) {
            s32* e = &arr[i];
            s32 v = func_000FDA10(func_000FDA10(p, 2), *e)->f18;
            func_0039C910(self + 0x380, *e, func_000FDA10(func_000FDA10(p, 2), *e)->f14, v);
        }
    } else {
        func_00473250(self);
    }
}
