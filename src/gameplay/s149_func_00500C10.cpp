#include "common.h"
struct R { char pad[0x10]; int a; int b; };
extern int D_00873A40;
extern R* D_00873B80;
extern int D_00873A80;
extern R* D_00873BC0;
extern int D_00873AC0;
extern "C" u64 D_00899DC0[];
extern "C" u64 D_00899DD0[];
extern "C" void func_005381F0(int);
extern "C" void func_005371C0(int, u64);
extern "C" void func_00538480(char*, int);
extern "C" void func_00537220(int, int, int);
extern "C" void func_005380D0(int);
extern "C" void func_006A6440();
extern "C" void func_00537170(int);
extern "C" void func_00500C10(char* t, int flags) {
    char* s = t + 0x30;
    *(int*)(t + 0x110) = (int)((*(volatile u64*)0x12001000 >> 13) & 1);
    func_005381F0(D_00873A40);
    func_005371C0(0x18, D_00899DC0[*(int*)(s + 0xE0)]);
    func_00538480(s + 0xC0, 0);
    func_00537220(D_00873B80->a, D_00873B80->b, 0);
    func_005381F0(D_00873A80);
    func_005371C0(0x18, D_00899DD0[*(int*)(s + 0xE0)]);
    func_005371C0(1, *(u64*)(s + 0xF8));
    func_00537220(D_00873BC0->a, D_00873BC0->b, 0);
    func_005381F0(D_00873AC0);
    func_005371C0(0x19, D_00899DD0[*(int*)(s + 0xE0)]);
    func_005380D0(0);
    if (!(flags & 2)) func_006A6440();
    if (flags & 1) func_00537170(0x24);
    else func_00537170(0);
}
