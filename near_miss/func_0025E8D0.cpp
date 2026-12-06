// near miss: 0/43, MW chains cross msub into madda; original keeps adda+madd per step
#include "common.h"
struct V4 {
    f32 x, y, z, w;
    V4() {}
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
static inline V4 operator*(f32 s, const V4& v) {
    return V4(s * v.x, s * v.y, s * v.z, s * v.w);
}
static inline V4 operator+(const V4& a, const V4& v) {
    return V4(a.x + v.x, a.y + v.y, a.z + v.z, a.w + v.w);
}
static inline void cross(V4* c, const V4& a, const V4& b) {
    c->x = a.y * b.z - a.z * b.y;
    c->y = a.z * b.x - a.x * b.z;
    c->z = a.x * b.y - a.y * b.x;
    c->w = 0.0f;
}
extern "C" void func_0025E8D0(V4* r, const V4* pa, const V4* pb) {
    V4 a = *pa;
    V4 b = *pb;
    V4 c;
    cross(&c, a, b);
    *r = c + a.w * b + b.w * a;
    r->w = a.w * b.w - (a.x * b.x + a.y * b.y + a.z * b.z);
}
