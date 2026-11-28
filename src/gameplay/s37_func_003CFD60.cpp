#include "common.h"
extern "C" double func_00688688(f32 a);
extern "C" double func_0067A730(double a);
extern "C" f32 func_00689188(double a);
extern "C" void func_003CFD60(char* self) {
    f32 r = func_00689188(-func_0067A730(func_00688688(*(f32*)(self + 0x1A4))));
    f32 d = *(f32*)(self + 0x1EC);
    *(f32*)(self + 0x1E8) -= d;
    f32 t = *(f32*)(self + 0x1E8);
    if (t < r) {
        *(f32*)(self + 0x1E8) = r;
        *(u8*)(self + 0x1E4) = 1;
    }
}
