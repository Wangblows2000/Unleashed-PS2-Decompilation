#include "common.h"
extern "C" void* D_00872F48;
extern "C" char D_007B7600[];
extern "C" char D_007B7608[];
extern "C" char D_007B7610[];
extern "C" char D_007B7618[];
extern "C" char D_007B7620[];
extern "C" char D_007B7628[];
extern "C" char D_007B7630[];
extern "C" void func_00164070(void* o);
extern "C" char* func_00681230(char* d, const char* s);
extern "C" void* func_001ED970(void* a);
extern "C" void func_0039F920(void* a, const char* key, const char* val);
extern "C" void func_001B7B70(char* o, s32 which) {
    func_00164070(o);
    s32 t = *(s32*)(o + 0xD0);
    if (t == 0 || t == 3) return;
    char buf[16];
    if (t == 2) func_00681230(buf, D_007B7600);
    else func_00681230(buf, D_007B7608);
    switch (which) {
    case 0: func_0039F920(func_001ED970(D_00872F48), D_007B7610, buf); break;
    case 1: func_0039F920(func_001ED970(D_00872F48), D_007B7618, buf); break;
    case 2: func_0039F920(func_001ED970(D_00872F48), D_007B7620, buf); break;
    case 3: func_0039F920(func_001ED970(D_00872F48), D_007B7628, buf); break;
    case 4: func_0039F920(func_001ED970(D_00872F48), D_007B7630, buf); break;
    }
}
