#include "common.h"
class UnkVirt_00921310 { public: virtual void v0(); virtual void v1(); };
struct S {
    char pad0[0x5A0];
    UnkVirt_00921310 a;
    char pad1[0xDC0 - 0x5A4];
    UnkVirt_00921310 b;
};
extern "C" void func_00921310(S* p) {
    p->a.v1();
    p->b.v1();
}
