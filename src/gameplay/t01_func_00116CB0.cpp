#include "common.h"
class R_00116CB0 { public: virtual void v0(); virtual void v1(); int ref; };
struct Msg_00116CB0 { u32 id; R_00116CB0* obj; };
extern "C" void func_001576B0(void*, Msg_00116CB0*);
extern "C" void func_00116CB0(void* a, R_00116CB0* o) {
    Msg_00116CB0 m;
    m.id = 0x05000002;
    m.obj = o;
    func_001576B0(a, &m);
    if (m.id & 0x08000000) {
        if (--m.obj->ref == 0) m.obj->v1();
    }
}
