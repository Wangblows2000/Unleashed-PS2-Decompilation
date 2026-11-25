// Family template: `*out = func_@A0@();` for a 16-byte struct of four floats returned by value (hidden
// result pointer to a stack temporary, then a member-wise float copy). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4VEC4
#define DEF_W4VEC4
struct W4Vec4 {
    f32 x, y, z, w;
};
#endif
extern "C" W4Vec4 func_@A0@(void);
extern "C" void func_@SELF@(W4Vec4* out) {
    *out = func_@A0@();
}
