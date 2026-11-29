#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct W { f32 x, y, z, w; };
struct Bf { char b[0x40]; };
extern "C" {
extern void* D_00872F48;
void func_001F94C0(C_0084A2C0* a);
void func_001EDF90(void* g, void* b);
C_0084A2C0 func_001F9D00(void* b);
C_0084A2C0 func_000DB420(C_0084A2C0& a, C_0084A2C0 b);
W func_001F8B90(void* b);
void func_001EF1E0(void* o, C_0084A2C0* a);
void func_001EF2A0(void* o, W* c);
}
struct O { char pad[0xD0]; void* fD0; };
extern "C" void func_0016ECF0(O* o) {
    Bf b;
    C_0084A2C0 a;
    func_001F94C0(&a);
    func_001EDF90(D_00872F48, &b);
    func_000DB420(a, func_001F9D00(&b));
    W c;
    c = func_001F8B90(&b);
    func_001EF1E0(o->fD0, &a);
    func_001EF2A0(o->fD0, &c);
}
