#include "common.h"
class UnkVirt_0013EF10 { public: virtual void v0(); virtual void v1(); s32 rc; char pad[0x18 - 8]; UnkVirt_0013EF10* link; };
extern "C" s32 func_0013EF10(UnkVirt_0013EF10* self, UnkVirt_0013EF10* n) {
    UnkVirt_0013EF10* p = n;
    for (; p; p = p->link) {
        if (p->link == self) return 0;
    }
    if (n) n->rc++;
    UnkVirt_0013EF10* old = self->link;
    if (old) {
        old->rc--;
        if (self->link->rc == 0) self->link->v1();
        self->link = 0;
    }
    self->link = n;
    return 1;
}
