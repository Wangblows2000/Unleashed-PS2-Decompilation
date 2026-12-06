#include "common.h"
class CVector {
public:
    f32 x, y, z;
    virtual ~CVector() {}
};
struct Entry { CVector a; CVector b; char pad[0x20]; };
struct Self { s32 n; char pad[0x4C]; Entry e[64]; };
extern "C" CVector func_000ED2F0(void* q, const CVector& v);
extern "C" CVector func_000DB420(CVector& d, const CVector& s);
extern "C" CVector func_001F93C0(const CVector& v);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_001F9510(const CVector& a, const CVector& b, f32 t);
extern "C" void func_003F94D0(Self* self, void* q) {
    u32 c = self->n & 0x3F;
    func_000DB420(self->e[c].b, func_000ED2F0(q, self->e[c].a));
    func_000DB420(self->e[c].b, func_001F93C0(self->e[c].b));
    if (self->n >= 8) {
        u32 pv = (self->n - 8) & 0x3F;
        f32 f = 0.0f;
        for (s32 i = 1; i < 8; i++) {
            f += 0.125f;
            u32 k = (self->n - i) & 0x3F;
            CVector p = func_000ED300(self->e[c].a, self->e[c].b);
            CVector r = func_000ED300(self->e[pv].a, self->e[pv].b);
            func_000DB420(self->e[k].b, func_001F9510(p, r, f));
            func_000DB420(self->e[k].b, func_000ED2F0(&self->e[k].b, self->e[k].a));
            func_000DB420(self->e[k].b, func_001F93C0(self->e[k].b));
        }
    }
}
