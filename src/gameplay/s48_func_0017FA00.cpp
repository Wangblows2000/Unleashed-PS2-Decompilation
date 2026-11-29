#include "common.h"
struct V { char b[16]; };
struct A { int v[30]; };
extern "C" int D_0075B040[30];
extern "C" s32 func_002E1840(void*, s32);
extern "C" void func_002E1730(void*, s32, V*);
extern "C" void func_000DCC90(V*, s32);
extern "C" void func_000D2760(V*, s32);
extern "C" void func_0017FA00(char* self) {
    V t;
    A a = *(A*)D_0075B040;
    for (int i = 0; i < 30; i++) {
        if (func_002E1840(self + 0xD68, i) == 0) {
            func_000DCC90(&t, a.v[i]);
            func_002E1730(self + 0xD68, i, &t);
            func_000D2760(&t, -1);
        }
    }
}
