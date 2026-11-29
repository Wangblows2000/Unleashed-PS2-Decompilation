#include "common.h"
extern "C" int D_00872F48;
extern "C" int func_001ED970(int);
extern "C" void func_003B1D20(int);
extern "C" void func_003B1D70(int, int);
extern "C" int func_0038C630(char* s, int* p) {
    func_003B1D20(func_001ED970(D_00872F48));
    *(int*)(s + 0x200) = 1;
    *(int*)(s + 0x22C) = -1;
    if (*(int*)(s + 0x22C)) {
        func_003B1D70(func_001ED970(D_00872F48), *p);
        *(int*)(s + 0x1F4) = *p;
    }
    return 1;
}
