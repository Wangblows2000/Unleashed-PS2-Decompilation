#include "common.h"
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0(void*);
extern u8 D_00885600[];
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000E1E50(void*, int, void*, int);
extern char D_00874C40[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_008716C0;
extern "C" int func_002BC080(char* self, int v) {
    char* o = *(char**)(self + 0x4C);
    if (*(int*)(o + 0x50) != v) {
        *(int*)(o + 0x50) = v;
        if (!D_00872CC0) {
            if (!D_00872C34) {
                func_000E1670(D_00874C40);
                func_00539F80(D_00874C40, (void*)func_000E16E0, D_00885600);
                D_00872C34 = 1;
            }
            D_00872CC0 = D_00874C40;
        }
        func_000E1E50(D_00872CC0, 0, &D_008716C0, 1);
    }
    return 0;
}
