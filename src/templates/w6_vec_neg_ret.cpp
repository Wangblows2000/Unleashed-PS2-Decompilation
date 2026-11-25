// Family template: returns by value the negation of a 3-float vector object of class C_@A0@ (x, y, z,
// vptr at +0xC, inline virtual destructor, inline constructor). Class name is a placeholder.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A0@_VEC
#define DEF_C_@A0@_VEC
struct C_@A0@ {
    f32 x, y, z;
    C_@A0@(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_@A0@() {}
};
#endif
extern "C" C_@A0@ func_@SELF@(const C_@A0@& v) {
    return C_@A0@(-v.x, -v.y, -v.z);
}
