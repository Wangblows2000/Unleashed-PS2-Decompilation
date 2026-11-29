#include "common.h"
struct S135Obj { char pad[0x17C]; s32 f17C; };
extern "C" char D_007FB938[];
extern "C" void func_00681230(void*, void*, s32);
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DB70(void*);
extern "C" void func_0047DB80(void*, s32);
extern "C" void func_00455F30(void*, void*, s32);
extern "C" void func_00455FB0(void*);
extern "C" void func_004CA9C0();
extern "C" void func_00455E00(S135Obj* self) {
    s8 b;
    u32 j;
    if (self->f17C >= 0) {
        switch (self->f17C) {
        case 0:
            func_0047DB80(func_0047D8A0(), 0);
            break;
        case 1:
            func_0047DB80(func_0047D8A0(), 1);
            break;
        case 2:
            func_0047DB80(func_0047D8A0(), 2);
            break;
        }
        func_00455FB0(self);
        b = func_0047DB70(func_0047D8A0());
        for (j = 0; j < 3; j++) {
            char buf2[0x20];
            func_00681230(buf2, D_007FB938, j + 1);
            if (j == b) {
                func_00455F30(self, buf2, 1);
            } else {
                func_00455F30(self, buf2, 0);
            }
        }
        func_004CA9C0();
    }
}
