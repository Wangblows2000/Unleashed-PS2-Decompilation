#include "common.h"
extern "C" char D_00802F10[];
extern "C" char D_00802F18[];
extern "C" char D_00802F20[];
extern "C" char D_00802F28[];
extern "C" char D_00802F30[];
extern "C" char D_00802F38[];
extern "C" char D_00802F40[];
extern "C" void func_00681230(char*, char*, ...);
struct S { char pad[0x624]; int f624; };
extern "C" s16 func_004B5820(S* s);
extern "C" void func_004B1EA0(S* s, char* out) {
    int m = s->f624;
    if (m == 0) {
        if (func_004B5820(s) >= 2) func_00681230(out, D_00802F10);
        else func_00681230(out, D_00802F18);
    } else if (m == 1) {
        if (func_004B5820(s) >= 2) func_00681230(out, D_00802F20);
        else func_00681230(out, D_00802F28);
    } else if (m == 2) {
        if (func_004B5820(s) >= 2) func_00681230(out, D_00802F30);
        else func_00681230(out, D_00802F38);
    } else if (m == 3) {
        if (func_004B5820(s) >= 2) func_00681230(out, D_00802F40);
        else func_00681230(out, D_00802F18);
    }
}
