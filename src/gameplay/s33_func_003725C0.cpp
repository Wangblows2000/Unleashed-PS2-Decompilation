#include "common.h"
extern "C" s32 func_00372660(void* self);
extern "C" void func_00369F60(void* self, int v);
extern "C" void func_001EE0A0(void* p, int k, int v);
extern "C" void* D_00872F48;
extern "C" void func_003725C0(void* self) {
    s16 t[5] = { 12, 38, 49, 56, 88 };
    s32 n = (u16)func_00372660(self);
    if (n != 0) {
        u16 k = (u16)n;
        func_001EE0A0(D_00872F48, 4, (u16)(k + 0x16));
        func_00369F60(self, (u16)t[k - 1]);
    }
}
