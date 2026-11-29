#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" void func_001F9760(C_0084A2C0*, const C_0084A2C0*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
extern "C" {
extern f32 D_008732B4;
extern f32 D_00871874;
extern f32 D_0087188C;
extern f32 D_0087186C;
extern f32 D_00871890;
void* func_002D6230(void*);
void func_0010BB70(void*);
V func_0016DE60(void*);
V func_00183250(void*);
V func_0016E610(void*);
V func_001835D0(void*);
V func_00190210(void*);
void func_001856C0(void*, int);
V func_0016F6D0(const V&, f32);
V func_0016F6E0(const V&, f32);
V func_000ED300(const V&, const V&);
V func_000ED2F0(const V&, const V&);
V func_000DB420(V*, const V&);
void func_001F92E0(V*, const V&);
void func_001F92F0(V*, const V&);
f32 func_001F93A0(V*);
V func_001F93C0(V*);
f32 func_001F9300(V*, const V&);
void func_002E9470(void*, const V&, V, f32);
void func_002E94F0(void*, f32*);
}
extern "C" void func_002E9050(char* s, f32* t) {
    char* o = (char*)func_002D6230(*(void**)(s + 0x20));
    func_0010BB70(*(char**)(o + 0xD0) + 0x20);
    V pos = func_0016DE60(o);
    V vel = func_00183250(o);
    V up = func_0016E610(o);
    V fw = func_001835D0(o);
    V sd = func_00190210(o);
    func_001856C0(o, 0x4F);
    V acc;
    func_001F92E0(&pos, func_000ED300(func_0016F6D0(fw, 0.1f), func_0016F6D0(vel, 0.014f)));
    f32 len = func_001F93A0(&vel);
    func_000DB420(&acc, func_000ED2F0(func_0016F6D0(vel, D_00871874), func_0016F6D0(func_0016F6D0(sd, len), 0.3f)));
    f32 d = func_001F9300(&func_001F93C0(&vel), up);
    V a = func_0016F6D0(func_0016F6D0(func_0016F6D0(up, len), D_0087188C), d);
    func_001F92E0(&acc, a);
    func_001F92F0(&pos, func_0016F6D0(a, *t));
    func_001F92E0(&pos, func_0016F6E0(a, len * D_00871890));
    func_002E9470(s + 0x40, func_000ED300(pos, func_0016F6D0(up, D_008732B4)), acc, D_0087186C);
    func_002E94F0(s + 0x40, t);
}
