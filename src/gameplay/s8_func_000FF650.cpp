#include "common.h"
extern "C" void func_0052AF30();
extern "C" void func_005246B0();
extern "C" void func_00527F50(int, int, int, int);
extern "C" void func_00528060(int, int);
extern "C" void func_00527EB0(int);
extern "C" void func_00528130(int);
extern int D_0087C850[];
extern int D_0087C84C[];
extern "C" int func_000FF650(char* self) {
    if (*(int*)(self + 0x34) & ~2) func_0052AF30();
    else func_005246B0();
    func_00527F50(1, 6, 0, 0);
    func_00528060(0, 0);
    func_00527EB0(D_0087C850[0]);
    func_00528130(D_0087C84C[0] ? 2 : 1);
    return 1;
}
