#include "common.h"
extern "C" int D_008016E0[];
extern "C" u8 D_008016E4[];
extern "C" char D_007C2DD0[];
extern "C" int func_002C5D30(int, char*, int, int, f32);
extern "C" int func_002C5C30(int, int, int, int);
extern "C" void func_0049CCA0(char* self) {
    if (*(int*)(self + 0x1458) == -1) {
        u8 f = D_008016E4[0];
        int a = D_008016E0[0];
        if (f) *(int*)(self + 0x1458) = func_002C5D30(a, D_007C2DD0, 1, 0, 500.0f);
        else *(int*)(self + 0x1458) = func_002C5C30(a, 1, 0, 0);
    }
}
