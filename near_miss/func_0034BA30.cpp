// near miss: 22/68, -O0: src/dst registers s0/s1 swapped, dead copy s2
#include "common.h"
struct Sub0034B110;
extern "C" void func_0034B110(Sub0034B110* dst, const Sub0034B110* src);
struct Sub0034B110 {
    u32 d[3];
    Sub0034B110& operator=(const Sub0034B110& o) {
        func_0034B110(this, &o);
        return *this;
    }
};
struct E0034BA30 {
    u32 a;
    u32 b;
    u8 c;
    Sub0034B110 sub;
    f32 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11;
    u32 g;
    u8 h;
};
extern "C" E0034BA30* func_0034BA30(E0034BA30* first, E0034BA30* last, E0034BA30* result) {
    while (first < last) {
        E0034BA30* s = --last;
        E0034BA30* d = --result;
        E0034BA30* t = d;
        *d = *s;
    }
    return result;
}
