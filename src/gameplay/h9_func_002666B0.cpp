#include "common.h"
struct H9Vec3_002666B0 { f32 x, y, z; };
struct H9Obj_002666B0 { f32 a; H9Vec3_002666B0 b; f32 c; f32 d; f32 e; };
extern "C" H9Obj_002666B0* func_002666B0(H9Obj_002666B0* dst, H9Obj_002666B0* src) {
    *dst = *src;
    return dst;
}
