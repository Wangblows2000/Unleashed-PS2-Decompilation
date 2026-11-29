#include "common.h"
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_00897AE0[];
extern "C" void func_000E1670(char*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" char* func_000E19A0(char*);
extern "C" void func_004443E0(char*);
extern "C" void func_003A5E60(int, int);
extern "C" void func_002C5C30(int, int, int, int);
extern "C" void func_00444240(char* self) {
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897AE0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    if (*(int*)(func_000E19A0(D_00872CC0) + 8) & 1) {
        func_004443E0(self);
        func_003A5E60(*(int*)self, 0);
        func_002C5C30(0x002403A9, 0x10, 1, 0);
    }
}
