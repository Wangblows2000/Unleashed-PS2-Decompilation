#include "common.h"
extern "C" {
void func_000D0230(void* p);
void func_000D02D0();
void func_00539F80(void* p, void* a, void* b);
void func_0050AC30(void*);
}
extern u8 D_00874500[]; extern u8 D_008914C0[];
extern char* D_00872C08;
extern s8 D_00872C04;
static inline char* G144() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_008914C0);
            D_00872C04 = 1;
        }
        D_00872C08 = (char*)D_00874500;
    }
    return D_00872C08;
}
extern "C" void func_003DF950(void* self) {
    int a = *(int*)(G144() + 0x28) == 0x11;
    if (a) func_0050AC30(self);
    int b = *(int*)(G144() + 0x28) == 0x12;
    if (b) goto L;
    int c = *(int*)(G144() + 0x28) == 0x13;
    if (c) goto L;
    int d = *(int*)(G144() + 0x28) == 0x14;
    if (d) { L: func_0050AC30(self); }
}
