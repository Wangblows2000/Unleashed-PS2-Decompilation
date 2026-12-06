#include "common.h"
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_00232C20(void* d, void* s);
extern "C" void BasicString_AssignCStr(void* d, void* s);
extern "C" void func_000F98C0(void* a, void* b);
extern "C" void func_000D2760(void* a, int f);
extern "C" char D_007EF9F8[];
extern "C" char D_007EFA00[];
extern "C" char D_007EFA08[];
extern "C" char D_007EFA10[];
extern "C" char D_007EFA18[];
extern "C" char D_007EFA20[];
extern "C" int func_0039D0A0(void* self, int unused, int k) {
    char tmp[16];
    func_000DCC90(tmp, D_007EF9F8);
    switch (k) {
    case 0: func_00232C20(tmp, D_007EFA00); break;
    case 1: func_00232C20(tmp, D_007EFA08); break;
    case 2: func_00232C20(tmp, D_007EFA10); break;
    case 3: func_00232C20(tmp, D_007EFA18); break;
    default: BasicString_AssignCStr(tmp, D_007EFA20); break;
    }
    func_000F98C0(self, tmp);
    func_000D2760(tmp, -1);
    return 0;
}
