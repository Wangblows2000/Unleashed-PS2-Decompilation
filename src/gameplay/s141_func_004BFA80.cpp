#include "common.h"
extern "C" u32 D_008033D0[];
extern "C" int func_00364F90();
extern "C" int func_003677D0(int a, u32 b, int c, int d);
extern "C" void func_004BFA80(char* self) {
    u32 s = D_008033D0[*(int*)(self + 0x1A0)];
    int r = 0;
    switch (s) {
    case 0: case 1: case 2:
        *(u8*)(self + 0x267) = 0;
        r = func_003677D0(func_00364F90(), s, 0xFF, 0xFF);
        break;
    case 3: case 4: case 5: case 6: case 7:
        *(u8*)(self + 0x267) = 1;
        r = func_003677D0(func_00364F90(), s, *(u8*)(self + 0x1A4), *(u8*)(self + 0x1A8));
        break;
    }
    switch (r) {
    case 0: *(u8*)(self + 0x266) = 2; break;
    case 1: *(u8*)(self + 0x266) = 1; break;
    case 2: *(u8*)(self + 0x266) = 0; break;
    default: *(u8*)(self + 0x266) = 2; break;
    }
    if (*(u8*)(self + 0x266) == 1) {
        if (*(u8*)(self + 0x267) == 0) *(int*)(self + 0x278) = 1;
    }
    for (u32 i = 0; i < 0x70; i++) *(u8*)(self + 0x280 + i) = 0;
}
