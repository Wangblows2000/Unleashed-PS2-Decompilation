#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, const CVector&);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" CVector func_0016F6D0(const CVector&, f32);
struct Sub { char pad[0x30]; CVector v; };
extern "C" void func_00290160(void* s, Sub* p, void* q);
extern "C" f32 func_001EC4E0(f32 t);
struct S {
    u8 b0; s32 n4;
    char pad[0x20 - 8];
    CVector v20;
    CVector v30;
    Sub a;
    Sub b;
};
extern "C" void CNNExtractMotion_vfunc02(S* s, void* pa, void* pb, f32 t, f32 u) {
    if (s->b0 && s->n4 > 0) {
        Sub* a = &s->a;
        Sub* b = &s->b;
        func_00290160(s, a, pa);
        func_00290160(s, b, pb);
        func_000DB420(&s->v20, func_000ED300(func_0016F6D0(b->v, 1.0f - u), func_0016F6D0(a->v, u)));
        func_000DB420(&s->v30, func_0016F6D0(s->v20, 1.0f / func_001EC4E0(t)));
    }
}
/* CNNExtractMotion_vfunc02 was func_00290020 (address 0x00290020); evidence: analysis/naming/names.csv */
