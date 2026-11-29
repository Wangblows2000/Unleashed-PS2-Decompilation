#include "common.h"
struct F { f32 v; };
extern "C" f32 D_00872694;
extern "C" void func_001D1A80(char*);
extern "C" int func_002E1840(char*, int);
extern "C" void func_000DCC90(char*, int);
extern "C" void func_002E1730(char*, int, char*);
extern "C" void func_000D2760(char*, int);
extern "C" void func_0049CE80(char* self) {
    F g;
    func_001D1A80(self);
    g.v = D_00872694;
    if (!func_002E1840(self + 0xD68, 0x32)) {
        char t[0xC];
        func_000DCC90(t, *(int*)&g);
        func_002E1730(self + 0xD68, 0x32, t);
        func_000D2760(t, -1);
    }
}
