// Family template (TENTATIVE): p = this->unk@N0@; if !p return; if bit 0 of p->unk4 (u16) is set: unk@N0@ = 0,
// return. Otherwise m = func_@A0@(this, 0.0f) (0x40-byte value); func_@A2@(&p->unk1C0, func_@A1@(m)) (vector
// temporaries, vptr C_@A3@ at +0xC; result discarded); then p->unk1E0 = this->unk530 (four-f32 struct).
// Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A3@() {}
};
struct W9M40 {
    u32 unk0[16];
    W9M40(const W9M40& o);
};
struct W9Quat {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};
struct W9Attached {
    u8 unk0[4];
    u16 unk4;
    u8 unk6[0x1BA];
    u8 unk1C0[0x20];
    W9Quat unk1E0;
};
struct W9Holder {
    u8 unk0[0x530];
    W9Quat unk530;
};
struct W9HolderP {
    u8 pad[@N0@];
    W9Attached* p;
};
extern "C" {
W9M40 func_@A0@(void* self, f32 t);
C_@A3@ func_@A1@(const W9M40& m);
C_@A3@ func_@A2@(void* dst, const C_@A3@& v);
}
extern "C" void func_@SELF@(W9Holder* self) {
    W9HolderP* h = (W9HolderP*)self;
    if (!h->p) {
        return;
    }
    if (h->p->unk4 & 1) {
        h->p = 0;
        return;
    }
    func_@A2@(h->p->unk1C0, func_@A1@(func_@A0@(self, 0.0f)));
    h->p->unk1E0 = self->unk530;
}
