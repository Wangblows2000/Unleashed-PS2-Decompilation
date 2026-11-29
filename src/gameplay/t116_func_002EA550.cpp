#include "common.h"
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_002AFA30(void*, int, void*);
extern "C" void func_001FA490(void*, const void*);
extern "C" s8 D_00872CEC;
extern "C" char* D_00873234;
extern "C" char D_0087C600[];
extern "C" char D_00885E30[];
static inline char* inst() {
    if (D_00873234 == 0) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00885E30);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
struct M { f32 m[16]; M() {} M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct V4 { f32 x, y, z, w; };
struct Q { f32 x, y, z, w; Q(const V4& v) : x(v.x), y(v.y), z(v.z), w(v.w) {} Q() {} };
extern "C" char* func_002D6230(int);
extern "C" V4 func_0016DF10(char*);
extern "C" M func_001F8A30(const Q&);
extern "C" C_0084A2C0 func_001F9CF0(const M&);
extern "C" Q func_001F8B20(const C_0084A2C0&, f32);
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" C_0084A2C0 func_001FA620(const M&, const C_0084A2C0&);
extern "C" M func_001FA500(const M&, const M&);
extern "C" C_0084A2C0 func_0016DE60(char*);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F9D70(M*, const C_0084A2C0&);
extern "C" f32 D_008732B8;
struct S2E { char pad[0x20]; int x20; char pad24[4]; int x28; };
extern "C" void func_002EA550(S2E* s) {
    int h0; f32 r0; int h1; f32 r1; int h2; f32 r2;
    if (s->x28 == -1) return;
    char* o = func_002D6230(s->x20);
    M m = func_001F8A30(func_0016DF10(o));
    M m2 = func_001F8A30(func_001F8B20(func_001F9CF0(m), 3.14159203f));
    f32 c, b, a;
    if (func_00167510(*(int*)(o + 0x114), &h0, &r0, 0x122)) c = r0 * func_00167660(h0); else c = D_008732B8;
    if (func_00167510(*(int*)(o + 0x114), &h1, &r1, 0x121)) b = r1 * func_00167660(h1); else b = D_008732B8;
    if (func_00167510(*(int*)(o + 0x114), &h2, &r2, 0x120)) a = r2 * func_00167660(h2); else a = D_008732B8;
    C_0084A2C0 sc = func_001FA620(m, C_0084A2C0(a, b, c));
    m = func_001FA500(m2, m);
    func_001F9D70(&m, func_000ED300(func_0016DE60(o), sc));
    func_002AFA30(inst(), s->x28, &m);
}
