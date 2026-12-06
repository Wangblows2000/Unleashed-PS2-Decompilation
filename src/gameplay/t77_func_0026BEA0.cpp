#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct S { char pad[0x37C]; u8 b37C; char pad2[0x418 - 0x37D]; s32 f418; };
extern "C" const CVector* func_001EF220(S*);
extern "C" CVector func_000ED2F0(CVector*, const CVector&);
extern "C" f32 func_001F93B0(CVector*);
extern "C" void func_002485E0(S*, s32, s32);
extern "C" void func_0026BEA0(void* self, S* s, CVector* t, f32 h) {
    if (s->f418 == 0) {
        CVector v = *func_001EF220(s);
        if (v.y < h) return;
        {
            CVector d = func_000ED2F0(t, v);
            d.y *= 0.25f;
            f32 len = func_001F93B0(&d);
            f32 lim = 4.0f;
            if (!s->b37C) lim = 1.0f;
            if (len < lim) func_002485E0(s, 1, 0);
        }
    }
}
