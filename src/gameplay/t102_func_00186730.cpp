#include "common.h"
// Updates the velocity at self+0x3E0 from parameter-table values (TENTATIVE roles).
extern "C" void func_001F94C0(void* v);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
struct T102O { char pad[0x114]; int h114; char pad2[0x120 - 0x118]; char s120[0x284 - 0x120]; u8 b284; char pad3[0x3E0 - 0x285]; CVector v3E0; };
extern f32 D_00872E4C;
extern "C" void func_00178660(void* p);
extern "C" int func_00167510(int h, int* a, f32* b, int n);
extern "C" f32 func_00167660(int a);
extern "C" CVector func_001835D0(void* o);
extern "C" CVector func_0016F6D0(const CVector* v, f32 s);
extern "C" CVector func_000DB420(void* d, const CVector* s);
extern "C" CVector func_000ED2F0(const CVector* a, const CVector* b);
extern "C" void func_001F92E0(void* d, const CVector* s);
inline f32 T102P(T102O* o, int* a, f32* b, int k) {
    if (func_00167510(o->h114, a, b, k)) return *b * func_00167660(*a);
    return D_00872E4C;
}
inline f32 T102Min1(f32 f) { return (1.0f < f) ? 1.0f : f; }
extern "C" void func_00186730(T102O* self, f32* scale) {
    int a1;
    f32 b1;
    int a2;
    f32 b2;
    int a3;
    f32 b3;
    func_00178660(self->s120);
    CVector v;
    if (self->b284) {
        func_000DB420(&v, &func_0016F6D0(&func_001835D0(self), T102P(self, &a1, &b1, 0x59)));
    } else {
        func_000DB420(&v, &func_0016F6D0(&func_001835D0(self), T102P(self, &a2, &b2, 0x5A)));
    }
    func_001F92E0(&self->v3E0, &func_0016F6D0(&func_000ED2F0(&v, &self->v3E0), T102Min1(*scale * T102P(self, &a3, &b3, 0x5B))));
}
