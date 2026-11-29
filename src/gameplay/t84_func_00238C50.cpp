#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0();
    C_0084A2C0(const C_0084A2C0& o);
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
inline C_0084A2C0::C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
extern "C" const C_0084A2C0 D_007C2DD0;
extern "C" void func_00229910(int h, C_0084A2C0* c, C_0084A2C0* a, C_0084A2C0* b);
extern "C" void func_00238F00(void* s, C_0084A2C0* v);
extern "C" void func_00238F60(void* s, C_0084A2C0* v);
extern "C" f32 func_001F9300(C_0084A2C0* a, const void* b);
extern "C" C_0084A2C0 func_00238C50(char* s, const void* v) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    func_00229910(*(int*)(s + 8), &c, &a, &b);
    func_00238F00(s, &a);
    func_00238F00(s, &b);
    func_00238F60(s, &c);
    C_0084A2C0 r(D_007C2DD0);
    r.x = func_001F9300(&b, v);
    r.y = func_001F9300(&a, v);
    return r;
}
