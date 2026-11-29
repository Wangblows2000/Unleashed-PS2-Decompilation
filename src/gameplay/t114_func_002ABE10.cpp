#include "common.h"
class C_0084A2C0;
extern "C" void func_00517E30(C_0084A2C0* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const void* s) { func_00517E30(this, s); }
    virtual ~C_0084A2C0() {}
};
struct V3 { f32 x, y, z; };
struct M33 {
    V3 a, b, c;
    M33(f32 v) { a.x = v; a.y = v; a.z = v; b.x = v; b.y = v; b.z = v; c.x = v; c.y = v; c.z = v; }
};
struct M { f32 m[16]; M(const M&); };
struct R {
    s32 w0;
    s32 type;
    char pad8[8];
    f32 d10[4];
    C_0084A2C0 v20;
    f32 d30;
    char pad34[0x24];
};
struct S {
    char pad0[0x5C];
    M33 m5C;
    char pad80[0x90 - 0x80];
    f32 f90[4];
    char pada0[0xC0 - 0xA0];
    f32 fC0[3];
};
extern void* D_00872CE8;
extern "C" {
void* func_00164070(S*);
R func_00266320(void*);
void* func_000F01E0(void*, s32);
M func_005182E0(void*);
C_0084A2C0 func_001FA590(const M&, const C_0084A2C0&);
C_0084A2C0 func_001FA620(const M&, const C_0084A2C0&);
C_0084A2C0 func_000DB420(C_0084A2C0&, const C_0084A2C0&);
void func_000D7590(C_0084A2C0*, s32*, s32*);
}
extern "C" void func_002ABE10(S* self) {
    R r = func_00266320(func_00164070(self));
    s32 id = 0;
    if (r.type == 0x11) {
        self->m5C = *(M33*)r.d10;
        id = r.w0;
    } else {
        self->m5C = M33(0.0f);
    }
    M m = func_005182E0(func_000F01E0(D_00872CE8, id));
    C_0084A2C0 v(&self->m5C);
    func_000DB420(v, func_001FA590(m, v));
    self->m5C.a.x = v.x;
    self->m5C.a.y = v.y;
    self->m5C.a.z = v.z;
    C_0084A2C0 u(0.0f, 0.0f, 1.0f);
    func_000DB420(u, func_001FA620(m, u));
    s32 a, b;
    func_000D7590(&u, &a, &b);
    self->m5C.b.x = self->m5C.b.x + 0.0054931641f * (f32)a;
    self->m5C.b.y = self->m5C.b.y + 0.0054931641f * (f32)b;
}
