#include "common.h"
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000E1CD0(void*, int);
extern char D_00874C40[];
extern char D_00880FC0[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern "C" void func_00251280(char* p, f32 v) {
    f32 cur = *(f32*)(p + 0x3E4);
    if (cur <= 0.0f && v > 0.0f) {
        *(f32*)(p + 0x3E4) = v;
        if (!D_00872CC0) {
            if (!D_00872C34) {
                func_000E1670(D_00874C40);
                func_00539F80(D_00874C40, (void*)func_000E16E0, D_00880FC0);
                D_00872C34 = 1;
            }
            D_00872CC0 = D_00874C40;
        }
        func_000E1CD0(D_00872CC0, 0);
    } else if (cur < v) {
        *(f32*)(p + 0x3E4) = v;
    }
}
