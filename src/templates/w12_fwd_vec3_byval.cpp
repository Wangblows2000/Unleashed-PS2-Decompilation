// Family template: `return func_@A0@(a, v);` where func_@A0@ takes a 12-byte float vector by value (the copy is
// built on the stack and passed by address) and this function receives it by value as well. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_VEC3
#define DEF_W12_VEC3
struct W12Vec3 { f32 x, y, z; };
#endif
extern "C" s32 func_@A0@(void* a, W12Vec3 v);
extern "C" s32 func_@SELF@(void* a, W12Vec3 v) {
    return func_@A0@(a, v);
}
