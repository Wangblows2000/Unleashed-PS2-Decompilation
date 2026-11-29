#include "common.h"
struct S44X { char pad[0x124]; char sub[0x10]; };
extern "C" u8 D_007FBA28[];
extern "C" void func_00681230(void*, void*, u32);
extern "C" void func_00218A70(void*, s32, void*, u8);
extern "C" void func_00455F30(S44X* self, s32 a, s32 b) {
    u32 i = 0;
    u8 bb = b;
    do {
        char tmp[0x20];
        func_00681230(tmp, D_007FBA28, i + 1);
        func_00218A70(self->sub, a, tmp, bb);
        i++;
    } while (i < 3);
}
