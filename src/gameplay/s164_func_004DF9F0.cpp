#include "common.h"
struct V4 { f32 x, y, z, w; };
class CVector;
extern "C" void func_001F94C0(CVector* v);
extern "C" void func_001F9760(CVector* v, const V4* s);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const V4& s) { func_001F9760(this, &s); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct G { char pad[0xF0]; V4 vF0; V4 v100; };
struct Self {
    char pad[0xC0];
    char aC0[0x19C - 0xC0];
    f32 f19C;
    char pad1A0[4];
    char* p1A4;
    char pad1A8[0x2A0 - 0x1A8];
    u8 b2A0;
    u8 b2A1;
};
extern "C" G* D_00872F48;
extern "C" CVector func_004DFE50(Self* s);
extern "C" CVector func_001DA790(const void* p, const CVector& v);
extern "C" s32 func_003D5460(CVector* a, CVector* b, CVector* c, CVector* d, CVector* e, CVector* f, CVector* g);
extern "C" void func_001EE750(G* g, f32 f);
extern "C" void func_004DFEE0(Self* s);
extern "C" void func_001F8130(void* p, s32 a);
extern "C" void func_004DF9F0(Self* self) {
    CVector d = func_004DFE50(self);
    CVector a(D_00872F48->vF0);
    CVector b(D_00872F48->v100);
    CVector r0 = func_001DA790(self->aC0, CVector(-d.x, d.y, 0.0f));
    CVector r1 = func_001DA790(self->aC0, CVector(-d.x, -d.y, 0.0f));
    CVector r2 = func_001DA790(self->aC0, CVector(d.x, -d.y, 0.0f));
    CVector r3 = func_001DA790(self->aC0, CVector(d.x, d.y, 0.0f));
    CVector o;
    if (func_003D5460(&b, &a, &r0, &r1, &r2, &r3, &o)) {
        func_001EE750(D_00872F48, self->f19C);
        func_004DFEE0(self);
        func_001F8130(self->p1A4 + 0xBB8, 1);
        self->b2A0 = 1;
        self->b2A1 = 0;
    }
}
