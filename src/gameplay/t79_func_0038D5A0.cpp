#include "common.h"
struct E { s32 m0; s32 m4; };
extern "C" void func_00404150(s32 f);
extern "C" void func_0037A6F0(s32 f);
extern "C" void func_000E5580(void* s, s32 f);
extern "C" void func_00324900(s32 id);
extern "C" void func_003249B0(s32 id);
extern "C" s32 func_0038D5A0(void* s, E* e) {
    s32 id;
    switch (e->m4) {
    case 0: id = 3; break;
    case 1: id = 6; break;
    case 2:
        if (e->m0) func_00404150(1); else func_00404150(0);
        return 1;
    case 3:
        if (e->m0) func_0037A6F0(1); else func_0037A6F0(0);
        return 1;
    }
    if (e->m0 == 1) {
        func_000E5580(s, 0);
        func_00324900(id);
    } else {
        func_003249B0(id);
        func_000E5580(s, 1);
    }
    return 1;
}
