#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Opt { u8 valid; char pad[0xF]; C_0084A2C0 v; };
extern "C" C_0084A2C0 D_007C2DD0;
extern "C" C_0084A2C0 func_0043CCC0(const Opt* o) {
    if (o->valid) return o->v;
    return D_007C2DD0;
}
