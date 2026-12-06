#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct S3EC720 { s32 x0; f32 f4; u8 b8; char pad9[7]; CVector v10; CVector v20; };
extern "C" s32 D_00871F78;
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" CVector func_001F9310(const CVector& a, const CVector& b);
extern "C" void func_003EC720(S3EC720* self, s32 v, const CVector& a, const CVector& b, const CVector& c) {
    self->x0 = v;
    func_000DB420(&self->v10, a);
    func_000DB420(&self->v20, b);
    self->b8 = 1;
    if (D_00871F78 == -1) {
        CVector d1 = func_000ED2F0(a, b);
        d1.y = 0.0f;
        CVector d2 = func_000ED2F0(c, b);
        d2.y = 0.0f;
        CVector cr = func_001F9310(d1, d2);
        f32 y = cr.y;
        self->f4 = y;
        if (y > 0.0f) D_00871F78 = 0;
        else D_00871F78 = 1;
    }
}
