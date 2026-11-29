#include "common.h"
struct V4 { f32 x, y, z, w; };
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_001F9760(C_0084A2C0* v, const V4* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const V4& s) { func_001F9760(this, &s); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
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
extern "C" C_0084A2C0 func_004DFE50(Self* s);
extern "C" C_0084A2C0 func_001DA790(const void* p, const C_0084A2C0& v);
extern "C" s32 func_003D5460(C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* c, C_0084A2C0* d, C_0084A2C0* e, C_0084A2C0* f, C_0084A2C0* g);
extern "C" void func_001EE750(G* g, f32 f);
extern "C" void func_004DFEE0(Self* s);
extern "C" void func_001F8130(void* p, s32 a);
extern "C" void func_004DF9F0(Self* self) {
    C_0084A2C0 d = func_004DFE50(self);
    C_0084A2C0 a(D_00872F48->vF0);
    C_0084A2C0 b(D_00872F48->v100);
    C_0084A2C0 r0 = func_001DA790(self->aC0, C_0084A2C0(-d.x, d.y, 0.0f));
    C_0084A2C0 r1 = func_001DA790(self->aC0, C_0084A2C0(-d.x, -d.y, 0.0f));
    C_0084A2C0 r2 = func_001DA790(self->aC0, C_0084A2C0(d.x, -d.y, 0.0f));
    C_0084A2C0 r3 = func_001DA790(self->aC0, C_0084A2C0(d.x, d.y, 0.0f));
    C_0084A2C0 o;
    if (func_003D5460(&b, &a, &r0, &r1, &r2, &r3, &o)) {
        func_001EE750(D_00872F48, self->f19C);
        func_004DFEE0(self);
        func_001F8130(self->p1A4 + 0xBB8, 1);
        self->b2A0 = 1;
        self->b2A1 = 0;
    }
}
