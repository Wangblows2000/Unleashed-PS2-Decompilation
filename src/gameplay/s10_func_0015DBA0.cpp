#include "common.h"
extern "C" void func_001199F0(void*, int, int*, int);
extern "C" void func_001192E0(void*, int, int*);
extern "C" int func_0015C0A0(int, int);
extern "C" void func_00116D20(void*, int);
extern "C" int func_0015DBA0(void* a0) {
    int x = 0;
    int y;
    func_001199F0(a0, 1, &x, 0);
    func_001192E0(a0, 2, &y);
    if (func_0015C0A0(x, y) == 1) { func_00116D20(a0, 1); return 1; }
    func_00116D20(a0, 0);
    return 1;
}
