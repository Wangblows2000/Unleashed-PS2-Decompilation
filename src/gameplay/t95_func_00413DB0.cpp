#include "common.h"
struct M { char b[0x40]; } __attribute__((aligned(16)));
struct Q4 { f32 x, y, z, w; };
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct S { char pad[0xC0]; M mC0; char pad2[0x1F0 - 0x100]; char m1F0[0x50]; M m240; };
extern "C" s32 func_003227C0(void* p, M* m, f32 dt);
extern "C" C_0084A2C0 func_001F9C80(const M* m);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001FA0A0(M* m);
extern "C" C_0084A2C0 func_001F9D00(const M* m);
extern "C" void func_001FA0B0(M* m, const C_0084A2C0& v);
extern "C" Q4 func_001F8E60(const C_0084A2C0& a, const C_0084A2C0& b, const C_0084A2C0& c);
extern "C" void func_001F9E80(M* m, const Q4& q);
extern "C" void func_001FA490(M* d, const M* s);
extern "C" void* func_001090D0(void* p, s32 n);
extern "C" M func_004145C0(S* s);
extern "C" void func_002152F0(void* p, const M& m);
extern "C" void func_00413DB0(S* s, f32 dt) {
    M m;
    C_0084A2C0 v;
    if (func_003227C0(s->m1F0, &m, dt)) {
        func_000DB420(v, func_001F9C80(&m));
        func_001FA0A0(&s->m240);
        func_001FA0B0(&s->m240, func_001F9D00(&m));
        func_001F9E80(&s->m240, func_001F8E60(C_0084A2C0(0.0f, 0.0f, 1.0f), C_0084A2C0(v.x, 0.0f, v.z), C_0084A2C0(0.0f, 1.0f, 0.0f)));
    } else {
        func_001FA490(&s->m240, &s->mC0);
    }
    func_002152F0(func_001090D0(s, 0), func_004145C0(s));
}
