#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* self, const C_0084A2C0& o);
extern "C" C_0084A2C0 func_001FA590(void* m, const C_0084A2C0* v);
extern "C" C_0084A2C0 func_001FA620(void* m, const C_0084A2C0* v);
extern "C" C_0084A2C0 func_001DA7A0(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" void func_002384E0(void* p, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* c, f32 t);
extern "C" void Vec3_Normalize(C_0084A2C0* v);
extern "C" void func_001F9D30(void* o, C_0084A2C0* v);
extern "C" void func_001F9D50(void* o, C_0084A2C0* v);
extern "C" void func_001F9D10(void* o, C_0084A2C0* v);
extern "C" void func_001F9D70(void* o, C_0084A2C0* v);
struct S25D { void* p; char pad[0xC]; char m10[4]; };
extern "C" int func_003225D0(S25D* s, void* o, f32 t) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    C_0084A2C0 d;
    if (s->p) {
    func_002384E0(s->p, &a, &b, &c, t);
    func_000DB420(&a, func_001FA590(s->m10, &a));
    func_000DB420(&c, func_001FA620(s->m10, &c));
    func_000DB420(&b, func_001FA620(s->m10, &b));
    func_000DB420(&d, func_001DA7A0(&b, &c));
    Vec3_Normalize(&c);
    Vec3_Normalize(&b);
    Vec3_Normalize(&d);
    func_001F9D30(o, &d);
    func_001F9D50(o, &b);
    func_001F9D10(o, &c);
    func_001F9D70(o, &a);
    return 1;
    }
    return 0;
}
