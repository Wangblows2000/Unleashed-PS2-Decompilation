#include "common.h"
extern "C" void func_000D9530(void*);
extern "C" void func_000D9CF0(void*, void*, s32, s32);
extern "C" void* func_001090D0(void*, u32);
extern "C" void func_00214DA0(void*, void*);
struct Buf { char b[0x40]; };
extern "C" void func_0044B220(char* self) {
    Buf tmp;
    s32 i;
    func_000D9530(self + 0x17C);
    for (i = 0; i < *(u32*)(self + 0x170); i++) {
        func_00214DA0(func_001090D0(self, i), &tmp);
        func_000D9CF0(&tmp, *(char**)(self + 0x178) + (i << 5), 0x105, 0);
    }
}
