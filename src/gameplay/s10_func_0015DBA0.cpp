#include "common.h"
extern "C" void sq_getinstanceup(void*, int, int*, int);
extern "C" void sq_getstring(void*, int, int*);
extern "C" int func_0015C0A0(int, int);
extern "C" void func_00116D20(void*, int);
extern "C" int func_0015DBA0(void* a0) {
    int x = 0;
    int y;
    sq_getinstanceup(a0, 1, &x, 0);
    sq_getstring(a0, 2, &y);
    if (func_0015C0A0(x, y) == 1) { func_00116D20(a0, 1); return 1; }
    func_00116D20(a0, 0);
    return 1;
}
