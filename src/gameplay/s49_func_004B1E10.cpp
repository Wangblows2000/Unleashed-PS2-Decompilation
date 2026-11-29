#include "common.h"
extern "C" char D_00802ED0[];
extern "C" char D_00802EE0[];
extern "C" char D_00802EF0[];
extern "C" char D_00802F00[];
extern "C" void func_00681230(char*, char*, ...);
extern "C" void func_004B1E10(char* self, char* a1) {
    int k = *(int*)(self + 0x624);
    if (k == 0) func_00681230(a1, D_00802ED0);
    else if (k == 1) func_00681230(a1, D_00802EE0);
    else if (k == 2) func_00681230(a1, D_00802EF0);
    else if (k == 3) func_00681230(a1, D_00802F00);
}
