#include "common.h"
struct Q { f32 a, b, c, d; Q(f32 x, f32 y, f32 z, f32 w) : a(x), b(y), c(z), d(w) {} };
struct H { char pad[4]; s16 n; };
struct O { char pad[8]; f32 f8; f32 fC; f32 f10; char p1[8]; void* r1C; char p2[4]; void* r24; void* r28; };
extern "C" void* D_00872F58;
extern "C" void* D_00872F48;
extern "C" f32 D_008711E0;
extern "C" H* func_00552A30(void* g, s32 a, s32 b);
extern "C" void* hkpCylinderShape_Construct(H* h, Q* a, Q* b, f32 f, f32 g);
extern "C" void* func_000D6BD0(unsigned n);
extern "C" void func_001ECFB0(void* g, void* p);
class CC_CShapeCollision {
public:
    char pad[0x44];
    CC_CShapeCollision(void* a, void* b);
    static void* operator new(unsigned n) { return func_000D6BD0(n); }
};
extern "C" void func_0035E360(O* o) {
    if (!o->r24) {
        Q a(0, o->f10, 0, 0);
        Q b(0, o->fC, 0, 0);
        H* h = func_00552A30(D_00872F58, 0x60, 0x26);
        h->n = 0x60;
        void* r = h;
        if (h) r = hkpCylinderShape_Construct(h, &a, &b, o->f8, D_008711E0);
        o->r24 = r;
    }
    if (!o->r28) {
        o->r28 = new CC_CShapeCollision(o->r24, o->r1C);
        func_001ECFB0(D_00872F48, o->r28);
    }
}
