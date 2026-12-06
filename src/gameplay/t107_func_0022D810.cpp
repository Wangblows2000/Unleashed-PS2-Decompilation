#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector();
    virtual ~CVector() {}
};
extern "C" void func_001F94C0(CVector* v);
inline CVector::CVector() { func_001F94C0(this); }
struct Self { s32 x0; void* x4; };
extern "C" f32 func_00238420(void* h);
extern "C" f32 func_00238390(void* h);
extern "C" void func_002384E0(void* h, CVector* v, void* c, void* d, f32 t);
extern "C" void func_002383A0(void* h, CVector& out, void* c, void* d);
extern "C" CVector func_0016F6D0(void* d, f32 t);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_000DB420(CVector& d, const CVector& s);
extern "C" CVector func_001F9310(void* c, void* d);
extern "C" void func_0022DBD0(Self* s, CVector& out, void* b, CVector* w);
extern "C" s32 func_0022D810(Self* self, void* b, CVector& out, void* c, void* d) {
    f32 t = func_00238420(self->x4);
    if (t < 0.0f || t > func_00238390(self->x4)) {
        CVector v;
        if (t <= 0.0f) {
            func_002384E0(self->x4, &v, c, d, 0.0f);
            func_000DB420(out, func_000ED300(v, func_0016F6D0(d, t)));
        } else {
            void* h = self->x4;
            func_002384E0(h, &v, c, d, func_00238390(h));
            func_000DB420(out, func_000ED300(v, func_0016F6D0(d, t - func_00238390(self->x4))));
        }
    } else {
        func_002383A0(self->x4, out, c, d);
    }
    CVector w = func_001F9310(c, d);
    func_0022DBD0(self, out, b, &w);
    return 1;
}
