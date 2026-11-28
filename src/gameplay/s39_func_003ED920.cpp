#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct O { char p0[0x10]; int f10; };
struct P { char p0[0x3E0]; f32 f3E0; };
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" int func_003ED9E0(O*, C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6F0(f32, C_0084A2C0*);
extern "C" void func_001F92E0(void*, const C_0084A2C0&);
extern "C" void func_003ED920(O* s, P* p, void* d) {
    if (s->f10) {
        C_0084A2C0 t1;
        func_001F94C0(&t1);
        if (func_003ED9E0(s, &t1)) {
            func_001F92E0(d, func_0016F6F0(p->f3E0, &t1));
        }
    }
}
