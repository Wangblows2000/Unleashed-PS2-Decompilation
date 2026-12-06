#include "common.h"
struct H { char pad[4]; s16 sz; };
struct Q { f32 x, y, z, w; Q(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void* D_00872F58;
extern "C" f32 D_008701F0;
extern "C" f32 D_008711E0;
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpCylinderShape_Construct(H* o, Q* a, Q* b, f32 c, f32 d);
extern "C" void* hkpCapsuleShape_Construct(H* o, Q* a, Q* b, f32 c);
extern "C" void func_00430430(char* t) {
    H* o = func_00552A30(D_00872F58, 0x60, 0x26);
    o->sz = 0x60;
    if (o) {
        Q b(0.0f, D_008701F0, 0.0f, 0.0f);
        Q a(0.0f, 0.0f, 0.0f, 0.0f);
        o = (H*)hkpCylinderShape_Construct(o, &a, &b, 1.0f, D_008711E0);
    }
    *(void**)(t + 0x20) = o;
    H* p = func_00552A30(D_00872F58, 0x40, 0x26);
    p->sz = 0x40;
    if (p) {
        Q b(0.0f, 1.0f, 0.0f, 0.0f);
        Q a(0.0f, 0.0f, 0.0f, 0.0f);
        p = (H*)hkpCapsuleShape_Construct(p, &a, &b, 1.5f);
    }
    *(void**)(t + 0x24) = p;
}
