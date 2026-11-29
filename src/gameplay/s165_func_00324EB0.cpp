#include "common.h"
extern "C" void* func_000D6BD0(u32);
extern "C" void* func_00324F10(void*);
extern "C" void* D_0087333C;
extern "C" s32 D_00873340;
extern "C" void func_00324EB0() {
    if (!D_0087333C) {
        void* p = func_000D6BD0(0x310D0);
        if (p) p = func_00324F10(p);
        D_0087333C = p;
    }
    D_00873340++;
}
