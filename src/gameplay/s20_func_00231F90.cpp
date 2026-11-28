#include "common.h"
extern "C" u8 D_00873098;
extern "C" int D_0087309C;
extern "C" u8 D_00880DA0[];
extern "C" void func_000FAF80(void* p);
extern "C" void func_00232090(void* a, void* b);
extern "C" int func_0010C1A0(void* a, void* b, void* c);
extern "C" int func_00232D70(void* a, void* b);
extern "C" int func_00231F90(u8* self, void* x) {
    if (!D_00873098) {
        func_000FAF80(D_00880DA0);
        func_00232090(self, D_00880DA0);
        D_00873098 = 1;
    }
    void* g = D_00880DA0;
    if (!self[0x140]) {
        self[0x140] = 1;
        D_0087309C++;
    }
    if (func_0010C1A0(self + 0x20, x, g)) return 1;
    return func_00232D70(self, x);
}
