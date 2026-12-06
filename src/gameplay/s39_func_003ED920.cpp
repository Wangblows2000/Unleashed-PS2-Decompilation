#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct O { char p0[0x10]; int f10; };
struct P { char p0[0x3E0]; f32 f3E0; };
extern "C" void func_001F94C0(CVector*);
extern "C" int func_003ED9E0(O*, CVector*);
extern "C" CVector func_0016F6F0(f32, CVector*);
extern "C" void func_001F92E0(void*, const CVector&);
extern "C" void func_003ED920(O* s, P* p, void* d) {
    if (s->f10) {
        CVector t1;
        func_001F94C0(&t1);
        if (func_003ED9E0(s, &t1)) {
            func_001F92E0(d, func_0016F6F0(p->f3E0, &t1));
        }
    }
}
