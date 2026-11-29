#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Tb { f32 a, b, c, d; };
struct G { char pad[0x34]; int f; };
extern "C" Tb D_007F8DE4[];
extern "C" int D_0087F7C4[];
extern "C" G* D_00872F48;
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" int func_001F81F0(const C_0084A2C0& v, f32 f);
extern "C" void func_001ECC90(void* g, int a);
extern "C" f32 func_001F7DE0();
extern "C" void func_001EE310(void* g, f32 v);
extern "C" void func_0042B580(void* t);
struct T { char pad[4]; u16 f; char pad2[0x196]; int idx; };
extern "C" void func_0042B270(T* t) {
    int i = t->idx;
    f32 f;
    if (D_0087F7C4[0] == 0) f = D_007F8DE4[i].a;
    else f = D_007F8DE4[i].b;
    if (func_001F81F0(func_001F9D00((char*)t + 0xC0), f)) {
        G* g = D_00872F48;
        g->f = 1;
        func_001ECC90(g, 0);
        G* g2 = D_00872F48;
        func_001EE310(g2, func_001F7DE0());
        func_0042B580(t);
        t->f |= 1;
    }
}
