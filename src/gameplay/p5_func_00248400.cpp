#include "common.h"
struct A_00248400 { char pad[0x20]; };
struct B_00248400 { int x; };
class V_00248400 {
public:
    char pad[0x128];
    virtual void v0();
    virtual f32 v1(int a, int b, B_00248400* c, int d);
};
struct P_00248400 : public A_00248400, public B_00248400 {
    char pad[0x1680 - 0x24];
    V_00248400 v;
};
extern "C" int func_001EF220(P_00248400* p);
extern "C" int func_001EF2D0(P_00248400* p);
extern "C" bool func_00248400(P_00248400* p) {
    if (p->v.v1(func_001EF220(p), func_001EF2D0(p), p, 0) > 0.0f) return true;
    return false;
}
