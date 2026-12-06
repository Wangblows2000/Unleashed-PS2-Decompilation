#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct M { f32 m[16]; };
struct Out { f32 a; f32 b; f32 px, py, pz; f32 qx, qy, qz; f32 rx, ry, rz; };
extern "C" {
CVector func_000ED300(const CVector& a, const CVector& b);
CVector func_000ED2F0(const CVector& a, const CVector& b);
CVector func_0016F6D0(const CVector& v, f32 f);
CVector func_001DA790(const M& m, const CVector& v);
CVector func_000DB420(CVector& a, const CVector& b);
CVector func_001FA620(const M& m, const CVector& v);
CVector func_001DA7A0(const CVector& a, const CVector& b);
f32 func_001F93A0(CVector* v);
f32 Vec3_Normalize(CVector* v);
}
extern "C" void func_00226AB0(Out* out, const CVector* p1, const CVector* p2, const CVector* p3,
                              CVector* up, const M* m, f32* acc, s32 flat, f32 b, CVector* dir) {
    func_000DB420(*up, func_001DA790(*m, func_0016F6D0(func_000ED300(*p2, *p3), 0.5f)));
    CVector v140(*p1);
    if (flat) {
        up->y = 0.0f;
        v140.y = 0.0f;
    }
    CVector v130 = func_000ED2F0(*up, v140);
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
    CVector v120 = func_001FA620(*m, func_000ED2F0(*p2, *p3));
    CVector v110 = func_001DA7A0(v120, v130);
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
