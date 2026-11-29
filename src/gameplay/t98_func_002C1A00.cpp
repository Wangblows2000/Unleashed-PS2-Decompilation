#include "common.h"
extern "C" char D_007CE510[];
extern "C" char D_007CE520[];
extern "C" char D_007CE528[];
extern "C" char D_007CE538[];
extern "C" char D_007CE540[];
extern "C" char D_007CE548[];
extern "C" char D_007CE558[];
extern "C" char D_007CE560[];
extern "C" u32* D_0077FF20[];
extern "C" char* func_006819D8(char*, const char*);
extern "C" s32 func_00681230(char*, const char*, ...);
extern "C" void* func_002C0940(void*, s32);
extern "C" void func_002C6FA0(void*, const char*);
extern "C" void func_002C1A00(void* t, u32 kind, s32 idx) {
    char name[0x20];
    char buf[0x40];
    s32 n;
    switch (kind) {
    case 0: n = 8; func_006819D8(name, D_007CE510); break;
    case 1: n = 2; func_006819D8(name, D_007CE520); break;
    case 2: n = 9; func_006819D8(name, D_007CE528); break;
    case 3: n = 3; func_006819D8(name, D_007CE538); break;
    case 4: n = 4; func_006819D8(name, D_007CE540); break;
    case 5: n = 7; func_006819D8(name, D_007CE548); break;
    case 6: n = 8; func_006819D8(name, D_007CE558); break;
    }
    if (idx < n) {
        void* p = func_002C0940(t, 0);
        func_00681230(buf, D_007CE560, name, D_0077FF20[kind][idx]);
        if (p) func_002C6FA0(p, buf);
    }
}
