#include "common.h"
class R_00116E00 { public: virtual void v0(); virtual void v1(); int ref; };
struct Msg_00116E00 { u32 id; R_00116E00* obj; };
extern "C" void func_001576B0(void*, Msg_00116E00*);
extern "C" void func_00116E00(void* a, R_00116E00* o) {
    Msg_00116E00 m;
    m.id = 0x800;
    m.obj = o;
    func_001576B0(a, &m);
    if (m.id & 0x08000000) {
        if (--m.obj->ref == 0) m.obj->v1();
    }
}
