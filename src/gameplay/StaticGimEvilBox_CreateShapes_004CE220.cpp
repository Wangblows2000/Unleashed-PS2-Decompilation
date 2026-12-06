#include "common.h"
struct Col { f32 r, g, b, a; Col(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {} };
extern "C" void* func_00552A30(void*, u32, s32);
extern "C" void* D_00872F58;
extern "C" f32 D_008711E0;
struct Hd {
    void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((char*)p + 4) = n;
        return p;
    }
};
class CC_hkpBoxShape : public Hd { char pad[0x30]; public: CC_hkpBoxShape(f32, const Col&); };
class CC_hkpSphereShape : public Hd { char pad[0x20]; public: CC_hkpSphereShape(f32); };
struct O { char pad[0x20]; CC_hkpBoxShape* a[4]; CC_hkpSphereShape* b[4]; CC_hkpBoxShape* c[4]; CC_hkpSphereShape* d[4]; };
extern "C" void StaticGimEvilBox_CreateShapes(O* s) {
    s->a[0] = new CC_hkpBoxShape(0.0f, Col(0.75f, 0.74f, 0.75f, 0.0f));
    s->a[1] = new CC_hkpBoxShape(0.0f, Col(0.75f, 0.74f, 0.75f, 0.0f));
    s->a[2] = new CC_hkpBoxShape(0.0f, Col(0.5f, 0.89f, 0.5f, 0.0f));
    s->a[3] = new CC_hkpBoxShape(0.0f, Col(0.5f, 0.89f, 0.5f, 0.0f));
    s->b[0] = new CC_hkpSphereShape(0.74f);
    s->b[1] = new CC_hkpSphereShape(0.74f);
    s->b[2] = new CC_hkpSphereShape(0.89f);
    s->b[3] = new CC_hkpSphereShape(0.89f);
    s->c[0] = new CC_hkpBoxShape(D_008711E0, Col(0.7f, 0.05f, 0.7f, 0.0f));
    s->c[1] = new CC_hkpBoxShape(D_008711E0, Col(0.7f, 0.05f, 0.7f, 0.0f));
    s->c[2] = new CC_hkpBoxShape(D_008711E0, Col(0.45f, 0.05f, 0.45f, 0.0f));
    s->c[3] = new CC_hkpBoxShape(D_008711E0, Col(0.45f, 0.05f, 0.45f, 0.0f));
    s->d[0] = new CC_hkpSphereShape(0.65f);
    s->d[1] = new CC_hkpSphereShape(0.65f);
    s->d[2] = new CC_hkpSphereShape(0.4f);
    s->d[3] = new CC_hkpSphereShape(0.4f);
}
/* StaticGimEvilBox_CreateShapes was func_004CE220 (address 0x004CE220); evidence: analysis/naming/names.csv */
