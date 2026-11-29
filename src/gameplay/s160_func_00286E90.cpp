#include "common.h"
class UnkVirt_00286E90 { public: virtual void v0(int a); };
struct S { char pad[0x84]; UnkVirt_00286E90* p; char pad2[0xCC-0x88]; int k; };
extern "C" void func_00286E90(S* s) {
    if (s->p) { s->p->v0(-1); s->p = 0; }
    s->k = -1;
}
