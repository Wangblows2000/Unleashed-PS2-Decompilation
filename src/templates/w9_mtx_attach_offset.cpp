// Family template (TENTATIVE): m = local 0x40-byte matrix filled by func_@A0@(other->unk594, D_@A1@, &m, 0);
// func_@A3@(&m, func_@A2@(other + 0x4D0, m)); if t != 0: { v1 = func_@A4@(m); v2 = func_@A5@(m);
// func_@A8@(&m, func_@A7@(v2, func_@A6@(v1, t))) } ; func_@A3@(this, m). Vector class: vptr C_@A9@ at +0xC.
// Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A9@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A9@(const C_@A9@& o);
    virtual ~C_@A9@() {}
};
struct W9M40 {
    u32 unk0[16];
    W9M40() {}
    W9M40(const W9M40& o);
};
extern "C" {
extern u32 D_@A1@;
void func_@A0@(void* obj, u32 id, W9M40* m, s32 a);
W9M40 func_@A2@(void* a, const W9M40& b);
void func_@A3@(void* dst, const W9M40& src);
C_@A9@ func_@A4@(const W9M40& m);
C_@A9@ func_@A5@(const W9M40& m);
C_@A9@ func_@A6@(const C_@A9@& v, f32 t);
C_@A9@ func_@A7@(const C_@A9@& a, const C_@A9@& b);
void func_@A8@(W9M40* m, const C_@A9@& v);
}
extern "C" void func_@SELF@(void* self, u8* other, f32 t) {
    W9M40 m;
    func_@A0@(*(void**)(other + 0x594), D_@A1@, &m, 0);
    func_@A3@(&m, func_@A2@(other + 0x4D0, m));
    if (t != 0.0f) {
        C_@A9@ v1 = func_@A4@(m);
        C_@A9@ v2 = func_@A5@(m);
        C_@A9@ v3 = func_@A6@(v1, t);
        func_@A8@(&m, func_@A7@(v2, v3));
    }
    func_@A3@(self, m);
}
