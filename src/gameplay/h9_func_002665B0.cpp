#include "common.h"
struct H9Vec3_002665B0 { f32 x, y, z; };
struct H9Obj_002665B0 { H9Vec3_002665B0 a; H9Vec3_002665B0 b; f32 c; f32 e; H9Vec3_002665B0 d; };
extern "C" H9Obj_002665B0* func_002665B0(H9Obj_002665B0* dst, H9Obj_002665B0* src) {
    *dst = *src;
    return dst;
}
