#include "common.h"
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0(void*, s32);
extern "C" void func_00539F80(void* obj, void* dtor, void* node);
extern "C" int func_00501280();
extern "C" void func_000D0CD0(void* p);
extern "C" int func_00671100();
struct G_00502480 { char pad[0x18]; s8 b18; };
extern G_00502480* D_00872C08;
extern s8 D_00872C04;
extern u8 D_00874500[];
extern u8 D_0089B360[];
extern int D_00872C38;
extern int D_00873BF4;
extern "C" int func_00502480() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_0089B360);
            D_00872C04 = 1;
        }
        D_00872C08 = (G_00502480*)D_00874500;
    }
    if (D_00872C08->b18 == 0) {
        if (func_00501280()) func_000D0CD0(&D_00872C38);
    }
    switch (func_00671100()) {
    case 0:
        D_00873BF4 = 0;
        return 7;
    case 0x20: return 2;
    case 1: return 6;
    case 2: return 6;
    case 6: return 6;
    case 0xA: return 6;
    case 0x12: return 6;
    default: return 5;
    }
}
