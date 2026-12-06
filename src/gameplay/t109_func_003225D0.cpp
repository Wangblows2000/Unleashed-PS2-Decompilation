#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" CVector func_000DB420(CVector* self, const CVector& o);
extern "C" CVector func_001FA590(void* m, const CVector* v);
extern "C" CVector func_001FA620(void* m, const CVector* v);
extern "C" CVector func_001DA7A0(const CVector* a, const CVector* b);
extern "C" void func_002384E0(void* p, CVector* a, CVector* b, CVector* c, f32 t);
extern "C" void Vec3_Normalize(CVector* v);
extern "C" void func_001F9D30(void* o, CVector* v);
extern "C" void func_001F9D50(void* o, CVector* v);
extern "C" void func_001F9D10(void* o, CVector* v);
extern "C" void func_001F9D70(void* o, CVector* v);
struct S25D { void* p; char pad[0xC]; char m10[4]; };
extern "C" int func_003225D0(S25D* s, void* o, f32 t) {
    CVector a;
    CVector b;
    CVector c;
    CVector d;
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
