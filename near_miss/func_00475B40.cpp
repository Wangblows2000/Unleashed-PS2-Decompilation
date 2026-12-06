// near miss: 21/44, identical if/else calls merge; switch gives beql not bnel
#include "common.h"
struct X178 { char b[0x10]; };
struct P { char pad[0x14C]; X178 m; };
struct W { P* p; };
struct S { W* w; };
struct E { s32 id; s32 x; };
class C_0084A2C0;
extern "C" void func_00517E30(C_0084A2C0* v, const X178* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const X178& s) { func_00517E30(this, &s); }
    virtual ~C_0084A2C0() {}
};
extern "C" E D_007FD9C0[];
extern "C" S* D_00872D68;
extern "C" void func_002C5C30(s32, s32, s32, s32);
extern "C" void func_00475B40(void* self, s32 idx) {
    s32 id = D_007FD9C0[idx].id;
    W* w = D_00872D68->w;
    P* p = w ? w->p : 0;
    C_0084A2C0 v(p->m);
    switch (idx) {
    default:
        func_002C5C30(id, 0, 0, 0);
        break;
    case 7:
        func_002C5C30(id, 0, 0, 0);
        break;
    }
}
