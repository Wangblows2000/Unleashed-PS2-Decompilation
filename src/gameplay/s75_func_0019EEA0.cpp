#include "common.h"
struct Mgr { char pad[8]; void* f8; };
struct Me { char pad[0x25]; u8 b25; };
extern Mgr* D_00873264;
extern s8 D_00872C2C;
extern "C" void func_002C2510(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C0B90(void*, s32, s32);
extern "C" void func_002C0B40(void*, s32, s32);
extern u8 D_00874A00[];
extern u8 D_008801D0[];
extern "C" void func_002C2570();
static inline Mgr* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008801D0);
            D_00872C2C = 1;
        }
        D_00873264 = (Mgr*)D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_0019EEA0(Me* s0) {
    if (inst()->f8 && s0->b25) {
        func_002C0B40(inst()->f8, 1, 0x1E);
        func_002C0B90(inst()->f8, 0, 0x1E);
        s0->b25 = 0;
    }
}
