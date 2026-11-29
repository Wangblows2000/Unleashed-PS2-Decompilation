#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct M { char b[0x50]; } __attribute__((aligned(16)));
struct F4 { f32 x, y, z, w; };
struct E { f32 v[5]; };
extern "C" E D_0080454C[];
extern "C" void func_0034EEC0(M*);
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" void func_0034EF10(M*, void*);
extern "C" C_0084A2C0 func_001F9D00(M*);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" F4 func_001F8B90(M*);
extern "C" C_0084A2C0 func_001FA620(M*, const C_0084A2C0&);
extern "C" void func_001FA0A0(void*);
extern "C" void func_001FA0B0(void*, C_0084A2C0*);
extern "C" void func_001F9E80(void*, F4*);
extern "C" int func_004D17A0(char* self, void* a1) {
    M m;
    func_0034EEC0(&m);
    C_0084A2C0 vA;
    func_001F94C0(&vA);
    func_0034EF10(&m, a1);
    func_000DB420(vA, func_001F9D00(&m));
    F4 b;
    b = func_001F8B90(&m);
    C_0084A2C0 t4 = func_001FA620(&m, C_0084A2C0(0.0f, D_0080454C[*(int*)(self + 0x1A0)].v[0], 0.0f));
    func_000DB420(vA, func_000ED300(vA, t4));
    func_001FA0A0(self + 0xC0);
    func_001FA0B0(self + 0xC0, &vA);
    func_001F9E80(self + 0xC0, &b);
    return 1;
}
