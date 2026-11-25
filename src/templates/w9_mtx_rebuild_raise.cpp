// Family template (TENTATIVE): v = func_@A0@(*m) (vector, vptr C_@A1@ at +0xC); func_@A3@(m, func_@A2@(v));
// m->unk34 += 0.79999995f (0x3F4CCCCC, .lit4 literal). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A1@(const C_@A1@& o);
    virtual ~C_@A1@() {}
};
struct W9M40 {
    u8 unk0[0x34];
    f32 unk34;
    u8 unk38[8];
    W9M40(const W9M40& o);
};
extern "C" {
C_@A1@ func_@A0@(const W9M40& m);
W9M40 func_@A2@(const C_@A1@& v);
void func_@A3@(W9M40* dst, const W9M40& src);
}
extern "C" void func_@SELF@(void* self, W9M40* m) {
    C_@A1@ v = func_@A0@(*m);
    func_@A3@(m, func_@A2@(v));
    m->unk34 += 0.7999999523162842f;
}
