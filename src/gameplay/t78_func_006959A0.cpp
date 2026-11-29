#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct V4_006959A0 { f32 x, y, z, w; };
struct M_006959A0 { f32 a, b; };
extern "C" void* func_00164070();
extern "C" void func_001F94D0(M_006959A0* m, f32 r);
extern "C" C_0084A2C0 func_0016DE60(void* p);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& v, M_006959A0* m);
extern "C" void func_001F97A0(V4_006959A0* d, const C_0084A2C0* v);
extern "C" void func_00298CE0(void* o, int a, const V4_006959A0& b, const V4_006959A0& c, const V4_006959A0& d, f32 f);
struct G_006959A0 { char pad[0x6F8]; void* p6F8; };
extern G_006959A0* D_00872CE8;
struct S_006959A0 { char pad[0xAC]; f32 fAC; char pad2[0x34]; int aE4; };
extern "C" void func_006959A0(S_006959A0* self, M_006959A0* m) {
    V4_006959A0 vb, vc, va;
    void* p = func_00164070();
    func_001F94D0(m, -self->fAC);
    m->b += 1.0f;
    C_0084A2C0 a = func_0016DE60(p);
    C_0084A2C0 b = func_000ED300(a, m);
    C_0084A2C0 c(0.0f, 1.0f, 0.0f);
    void* o = D_00872CE8->p6F8;
    func_001F97A0(&va, &a);
    func_001F97A0(&vc, &c);
    func_001F97A0(&vb, &b);
    func_00298CE0(o, self->aE4, vb, vc, va, -1.0f);
}
