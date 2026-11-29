#include "common.h"
extern "C" int D_0087F7C4[];
extern "C" char D_007FA958[];
extern "C" char D_007FA868[];
extern "C" char D_007FAB48[];
extern "C" char D_007FAB50[];
extern "C" void func_00681230(void*, void*, int);
extern "C" void func_00218D20(void*, void*, void*, void*);
extern "C" void func_00444300(char* t, int a) {
    char buf[0x20];
    func_00681230(buf, D_007FAB48, a);
    if (D_0087F7C4[0] == 0) func_00218D20(t + 0x80C, D_007FA958, D_007FAB50, buf);
    else func_00218D20(t + 0x80C, D_007FA868, D_007FAB50, buf);
}
