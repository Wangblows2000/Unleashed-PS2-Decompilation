// near miss: 14/38, beqz+nop vs bnel delay-slot doit=0 placement (compiler block)
#include "common.h"
class V_002485E0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(int a);
};
struct T_002485E0 {
    char pad0[0x3A0];
    u8 b3A0;
    char pad3A1[0x418 - 0x3A1];
    int n418;
    char pad41C[0x55C - 0x41C];
    V_002485E0* p55C;
};
extern "C" int func_00248930(T_002485E0* t, int id);
extern "C" void func_002485E0(T_002485E0* t, int id, int mode) {
    if (t->p55C) {
        int doit = 1;
        if (mode == 1) {
            t->b3A0 = 1;
        } else if (mode == 2) {
            t->b3A0 = 0;
        } else if (t->b3A0) {
            doit = 0;
        }
        if (doit && t->n418 != id) {
            t->p55C->v3(func_00248930(t, id));
            t->n418 = id;
        }
    }
}
