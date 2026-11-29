#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Tb { f32 f; char pad[0x18]; };
extern "C" Tb D_007F5EB0[];
extern "C" C_0084A2C0 func_001F9CF0(const void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(f32, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
struct S { char pad[0xC0]; char c0[0xE0]; s32 idx; };
extern "C" C_0084A2C0 func_003FE500(S* s) {
    C_0084A2C0 v;
    func_000DB420(&v, func_0016F6D0(D_007F5EB0[s->idx].f, func_001F93C0(func_001F9CF0(s->c0))));
    return v;
}
