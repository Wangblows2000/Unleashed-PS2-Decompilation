#include "common.h"
class R_00116D20 { public: virtual void v0(); virtual void v1(); int ref; };
struct Msg_00116D20 { u32 id; union { R_00116D20* obj; s32 i; } u; };
extern "C" void SQVM_Push(void*, Msg_00116D20*);
extern "C" void func_00116D20(void* a, s32 b) {
    Msg_00116D20 m;
    m.id = 0x01000008;
    m.u.i = b ? 1 : 0;
    SQVM_Push(a, &m);
    if (m.id & 0x08000000) {
        if (--m.u.obj->ref == 0) m.u.obj->v1();
    }
}
