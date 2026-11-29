#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct G1 { char p0[0x50]; int s50; int p54; int s58; int s5c; char p60[8]; int s68; };
extern G1* D_008733D0;
extern int D_0087F7B0[];
extern f32 D_00870888, D_0087088C, D_00870890;
extern char* D_00872F48;
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, char*);
extern "C" f32 func_001F93B0(C_0084A2C0*);
extern "C" int func_0042D1F0();
extern "C" void func_0042D560(int, int);
extern "C" void func_0037B070() {
    G1* g = D_008733D0;
    if (g->s50 == 4) {
        g->s58 = 1;
        if (D_0087F7B0[0] == 0x35) {
            C_0084A2C0 v(D_00870888, D_0087088C, D_00870890);
            C_0084A2C0 r = func_000ED2F0(v, D_00872F48 + 0xD0);
            r.y = 0;
            if (func_001F93B0(&r) < 2.0f) func_0042D560(func_0042D1F0(), 0x11);
        }
    }
    G1* h = D_008733D0;
    h->s5c = 0;
    h->s68 = 0;
}
