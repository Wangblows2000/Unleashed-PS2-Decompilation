#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct M { f32 m[16]; };
struct Out { f32 a; f32 b; f32 px, py, pz; f32 qx, qy, qz; f32 rx, ry, rz; };
extern "C" {
C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 f);
C_0084A2C0 func_001DA790(const M& m, const C_0084A2C0& v);
C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
C_0084A2C0 func_001FA620(const M& m, const C_0084A2C0& v);
C_0084A2C0 func_001DA7A0(const C_0084A2C0& a, const C_0084A2C0& b);
f32 func_001F93A0(C_0084A2C0* v);
f32 Vec3_Normalize(C_0084A2C0* v);
}
extern "C" void func_00226AB0(Out* out, const C_0084A2C0* p1, const C_0084A2C0* p2, const C_0084A2C0* p3,
                              C_0084A2C0* up, const M* m, f32* acc, s32 flat, f32 b, C_0084A2C0* dir) {
    func_000DB420(*up, func_001DA790(*m, func_0016F6D0(func_000ED300(*p2, *p3), 0.5f)));
    C_0084A2C0 v140(*p1);
    if (flat) {
        up->y = 0.0f;
        v140.y = 0.0f;
    }
    C_0084A2C0 v130 = func_000ED2F0(*up, v140);
    f32 len = 0.0f;
    if (flat) {
        v130.y = 0.0f;
        if (func_001F93A0(&v130) < 0.01f) {
            func_000DB420(v130, *dir);
        } else {
            len = Vec3_Normalize(&v130);
            func_000DB420(*dir, v130);
        }
    } else {
        len = Vec3_Normalize(&v130);
    }
    C_0084A2C0 v120 = func_001FA620(*m, func_000ED2F0(*p2, *p3));
    C_0084A2C0 v110 = func_001DA7A0(v120, v130);
    Vec3_Normalize(&v110);
    out->a = *acc;
    out->b = b;
    out->px = v140.x;
    out->py = v140.y;
    out->pz = v140.z;
    out->rx = v130.x;
    out->ry = v130.y;
    out->rz = v130.z;
    out->qx = v110.x;
    out->qy = v110.y;
    out->qz = v110.z;
    *acc += len;
}
