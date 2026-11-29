#include "common.h"
struct X { s32 f0; s32 f4; };
struct Z { u8 c[1]; };
struct Arg { Z z; X** p; Arg(const Z& zz, X** pp) : z(zz), p(pp) {} };
extern "C" void func_00214530(void* o);
extern "C" void func_00214540(void* o);
extern "C" void func_0010A300(void* l, Arg a);
struct O { char pad[0x10]; char l[4]; };
extern "C" void func_002144D0(O* o, X* x) {
    func_00214530(o);
    Z z;
    func_0010A300(o->l, Arg(z, &x));
    func_00214540(o);
    x->f4 = 0;
}
