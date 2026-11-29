#include "common.h"
extern "C" u8 D_008728C8;
extern "C" u8 D_008728C9;
extern "C" u8 D_008728CA;
extern "C" u8 D_008728CB;
extern "C" void func_00529F80();
extern "C" void func_00529C50(f32 r, f32 g, f32 b, f32 a) {
    D_008728C8 = r * 255.0f;
    D_008728C9 = g * 255.0f;
    D_008728CA = b * 255.0f;
    D_008728CB = a * 128.0f;
    func_00529F80();
}
