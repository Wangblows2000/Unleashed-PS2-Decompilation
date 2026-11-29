#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct Obj874500 { char pad[0x14]; s8 f14; };
extern "C" Obj874500* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" Obj874500 D_00874500[];
extern "C" u8 D_00899228[];
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0(void*, s32);
extern "C" void* func_000D6BD0(u32);
extern "C" s32 func_004FC230(void*, s32);
extern "C" void func_004FBDF0(void*, s32);
struct N {
    s32 f0, f4, f8, fC, f10, f14;
    u8 f18[8];
    u8 f20; char p21[3]; s32 f24, f28; u8 f2C, f2D;
};
extern "C" N* func_004FA7B0(s32 a) {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            __register_global_object(D_00874500, (void*)func_000D02D0, D_00899228);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    if (!D_00872C08->f14) return 0;
    N* p = (N*)func_000D6BD0(0x30);
    if (p) {
        p->f0 = a;
        p->f4 = 0xC;
        p->f10 = 0;
        p->f8 = 0xD;
        p->fC = 7;
        p->f14 = func_004FC230(p, p->f0);
        p->f20 = 0;
        p->f24 = 0x1A;
        p->f28 = 0;
        p->f2C = 0;
        p->f2D = 0;
        func_004FBDF0(p, p->f14);
    }
    return p;
}
