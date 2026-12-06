#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct Q { f32 v[4]; Q() {} Q(const Q& o); };
struct M { f32 m[16]; M() {} M(const M& o); };
struct SV { f32 x, y, z; void* vt; };
extern "C" {
extern s8 D_008736C0;
extern SV D_00897AA0;
extern u8 D_00897A88[];
extern u8 __vt__10C_0084A2C0[];
extern f32 D_008700EC;
void CVector_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_00170A40(void* p);
C_0084A2C0 func_000ED2F0(const void* a, const void* b);
C_0084A2C0 func_0016F6D0(const C_0084A2C0& a, f32 t);
C_0084A2C0 func_000ED300(const void* a, const C_0084A2C0& b);
C_0084A2C0 func_000DB420(C_0084A2C0* d, const C_0084A2C0& s);
Q func_001F8BE0(const SV& a, const void* p);
Q func_001F9290(const Q& a, const Q& b, f32 t);
M func_001F8A30(const Q& q);
C_0084A2C0 func_001FA590(const M& m, const SV& v);
void func_001E6E80(void* o, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* c, f32* f);
}
extern "C" void func_0043FC20(void* o, char* to, char* from, f32 t) {
    f32 f;
    void* p = func_00170A40(o);
    if (!D_008736C0) {
        D_00897AA0.vt = __vt__10C_0084A2C0;
        D_00897AA0.x = 0.0f;
        D_00897AA0.y = 1.0f;
        D_00897AA0.z = 0.0f;
        func_00539F80(&D_00897AA0, (void*)CVector_Destruct, D_00897A88);
        D_008736C0 = 1;
    }
    C_0084A2C0 a, b, c;
    func_000DB420(&b, func_000ED300(from, func_0016F6D0(func_000ED2F0(to, from), t)));
    func_000DB420(&a, func_000ED300(from + 0x10, func_0016F6D0(func_000ED2F0(to + 0x10, from + 0x10), t)));
    Q q1 = func_001F8BE0(D_00897AA0, from + 0x20);
    Q q2 = func_001F8BE0(D_00897AA0, to + 0x20);
    Q q3 = func_001F9290(q1, q2, t);
    func_000DB420(&c, func_001FA590(func_001F8A30(q3), D_00897AA0));
    f = D_008700EC * (*(f32*)(from + 0x78) + t * (*(f32*)(to + 0x78) - *(f32*)(from + 0x78)));
    func_001E6E80(p, &a, &b, &c, &f);
}
