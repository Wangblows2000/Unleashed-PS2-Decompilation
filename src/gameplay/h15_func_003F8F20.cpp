#include "common.h"
extern s32 D_00871FE0;
extern f32 D_00871FDC;
struct H15Obj3F8F20 {
    char pad0[0x10];
    s32 f10;
    char pad1[0x4];
    s32 f18;
    s32 f1C;
    char pad2[0x1090 - 0x20];
    f32 f1090;
};
extern "C" void func_003F8F20(H15Obj3F8F20* a0) {
    if (a0->f1C != 0) {
        a0->f10 = a0->f10 + D_00871FE0;
        a0->f1090 = a0->f1090 + D_00871FDC;
        if (a0->f10 <= 0) {
            a0->f10 = 0;
            a0->f18 = 0;
            a0->f1C = 0;
        }
    }
}
