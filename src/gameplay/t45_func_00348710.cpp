#include "common.h"
extern "C" void func_00340820(int a, int b, int c, f32 x, f32 y, int d, int e, int f, f32 z, f32 w);
extern "C" void func_00348180(int a, int b, int c, int d);
extern "C" void func_00348710(int a, int b, int c, f32 x, f32 y, int e) {
    func_00340820(a, b, c, x, y, -1, e, 0, 0.0f, 0.0f);
    func_00348180(a, b, c, 0);
}
