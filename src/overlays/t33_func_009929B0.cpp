#include "common.h"
struct C_0086DC28;
extern "C" void func_001F97A0(C_0086DC28*, const C_0086DC28*);
struct C_0086DC28 {
    f32 x; f32 y; f32 z;
    virtual ~C_0086DC28() {}
};
struct A {
    u8 b[16];
    A(const C_0086DC28& o) { func_001F97A0((C_0086DC28*)this, &o); }
    A(const A&);
};
struct G { u8 p[0x6F8]; void* u6F8; };
struct H { u8 p[0xD0]; C_0086DC28 uD0; };
struct S { s32 u0; s32 u4; s32 u8; s32 uC; C_0086DC28 u10; C_0086DC28 u20; C_0086DC28 u30; };
extern G* D_00872CE8;
extern H* D_00872F48;
extern "C" s32 func_00298870(void*, s32);
extern "C" void func_00298C50(void*, s32, s32);
extern "C" void func_00298CE0(void*, s32, A, A, A, f32);
extern "C" C_0086DC28 func_00985EE0(const C_0086DC28&, const C_0086DC28&);
inline void set(const C_0086DC28& d, const C_0086DC28& v) { func_00985EE0(d, v); }
extern "C" void func_009929B0(S* s, const C_0086DC28& a, const C_0086DC28& b) {
    if (s->u8 != -1) {
        s->u0 = 1;
    } else {
        void* p = D_00872CE8->u6F8;
        if (p != 0) {
            set(s->u10, a);
            set(s->u20, b);
            s->u0 = 1;
            if (s->u0 != 0) { set(s->u30, D_00872F48->uD0); s->u4 = 0; }
            s->u8 = func_00298870(p, 5);
            func_00298C50(p, s->u8, 1);
            func_00298CE0(p, s->u8, A(s->u10), A(s->u20), A(s->u30), -1.0f);
        }
    }
}
