#include "common.h"
extern "C" char D_00802F48[];
extern "C" char D_00802F58[];
extern "C" char D_00802F60[];
extern "C" char D_00802F70[];
extern "C" char D_00802F78[];
extern "C" char D_00802F88[];
extern "C" char D_00802F90[];
extern "C" void func_00681230(char*, char*, ...);
struct S { char pad[0x624]; int f624; };
extern "C" s16 func_004B5820(S* s);
extern "C" void func_004B2000(S* s, char* out) {
    int m = s->f624;
    if (m == 0) {
        if (func_004B5820(s) >= 2) func_00681230(out, D_00802F48);
        else func_00681230(out, D_00802F58);
    } else if (m == 1) {
        if (func_004B5820(s) >= 2) func_00681230(out, D_00802F60);
        else func_00681230(out, D_00802F70);
    } else if (m == 2) {
        if (func_004B5820(s) >= 2) func_00681230(out, D_00802F78);
        else func_00681230(out, D_00802F88);
    } else if (m == 3) {
        if (func_004B5820(s) >= 2) func_00681230(out, D_00802F90);
        else func_00681230(out, D_00802F58);
    }
}
