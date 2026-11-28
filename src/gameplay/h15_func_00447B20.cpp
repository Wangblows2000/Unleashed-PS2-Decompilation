#include "common.h"
extern "C" f32 fabsf(f32);
struct H15Obj447B20 {
    char pad[0x28];
    f32 f28;
    char pad2[0x70 - 0x2C];
    f32 f70;
};
extern "C" u8 func_00447B20(H15Obj447B20* a0, f32 eps, f32 t) {
    f32 d = a0->f70 - a0->f28;
    u8 r = fabsf(d) < eps;
    a0->f28 = a0->f28 + d * t;
    return r;
}
