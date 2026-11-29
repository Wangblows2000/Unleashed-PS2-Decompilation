#include "common.h"
struct V4 {
    f32 x, y, z, w;
    void setAddS(const V4& a, f32 s) { x = a.x + s; y = a.y + s; z = a.z + s; w = a.w + s; }
    void setMul(const V4& a, const V4& b) { x = a.x * b.x; y = a.y * b.y; z = a.z * b.z; w = a.w * b.w; }
    void addMul(f32 s, const V4& a) { x = x + s * a.x; y = y + s * a.y; z = z + s * a.z; w = w + s * a.w; }
    void addMulR(const V4& a, f32 s) { x = x + a.x * s; y = y + a.y * s; z = z + a.z * s; w = w + a.w * s; }
    void setAdd(const V4& a, const V4& b) { x = a.x + b.x; y = a.y + b.y; z = a.z + b.z; w = a.w + b.w; }
    void setCross(const V4& a, const V4& b) {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
        w = 0.0f;
    }
};
static inline f32 dot3(const V4& a, const V4& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
extern "C" void func_0025E9D0(V4* out, const V4* q, const V4* v) {
    f32 h[4] = { -0.5f, -0.5f, -0.5f, -0.5f };
    f32 w = q->w;
    V4 k;
    k.setAddS(*(V4*)h, w * w);
    V4 a;
    a.setMul(*v, k);
    f32 d = dot3(*q, *v);
    a.addMul(d, *q);
    V4 c;
    c.setCross(*q, *v);
    a.addMulR(c, w);
    out->setAdd(a, a);
}
