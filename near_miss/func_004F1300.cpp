// near miss: 19/32, f0/f1 swap and A.x load order in copy block
#include "common.h"
extern "C" void func_002B99D0(void*, int);

struct V_004F1300 { f32 x, y, z; };
struct A_004F1300 { f32 v[3]; };
extern "C" V_004F1300 D_00768430;
extern "C" const A_004F1300 D_00768440;

struct O_004F1300 {
    char pad[0x52C];
    void* m52C;
    char pad2[0x7B8 - 0x530];
    V_004F1300 a;
    V_004F1300 b;
};

extern "C" void func_004F1300(O_004F1300* o) {
    func_002B99D0(o->m52C, 1);
    A_004F1300 t = D_00768440;
    V_004F1300 la = D_00768430;
    o->a = la;
    o->b.x = t.v[0];
    o->b.y = t.v[1];
    o->b.z = t.v[2];
}
