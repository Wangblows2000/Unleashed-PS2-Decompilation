#include "common.h"
struct CVector {
    f32 x, y, z;
    virtual ~CVector() {}
};
struct N434200 { CVector a; CVector b; };
struct S434200 { s32 n; s32 n4; };
extern "C" N434200* func_00434400(S434200* s, s32 i);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" f32 func_001F94F0(const CVector* a, const CVector* b);
extern "C" CVector func_0016F6D0(f32 f, const CVector& v);
extern "C" void func_001F92E0(CVector* d, const CVector& v);
extern "C" void func_001F92F0(CVector* d, const CVector& v);
extern "C" void func_00434200(S434200* self) {
    for (s32 j = 0; j < 10; j++) {
        for (s32 i = 0; i < self->n; i++) {
            s32 p = i - 1;
            N434200* n = func_00434400(self, i);
            CVector a = func_000ED300(n->a, func_00434400(self, i)->b);
            n = func_00434400(self, p);
            CVector b = func_000ED300(n->a, func_00434400(self, p)->b);
            CVector d = func_000ED2F0(b, a);
            f32 f = func_001F94F0(&a, &b);
            if (f > 0.0f) {
                CVector e = func_0016F6D0((f - (f32)self->n4) / f, d);
                if (i == -1) {
                    func_001F92F0(&func_00434400(self, p)->b, e);
                } else if (p == -1) {
                    func_001F92E0(&func_00434400(self, i)->b, e);
                } else {
                    func_001F92E0(&func_00434400(self, i)->b, func_0016F6D0(0.5f, e));
                    func_001F92F0(&func_00434400(self, p)->b, func_0016F6D0(0.5f, e));
                }
            }
        }
    }
}
