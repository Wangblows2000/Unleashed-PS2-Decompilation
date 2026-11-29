#include "common.h"
class R_00136A20 { public: virtual void v0(); virtual void v1(); int ref; };
struct Msg_00136A20 { u32 id; R_00136A20* obj; };
extern "C" int func_00136AA0(void*, Msg_00136A20*);
extern "C" int func_00136A20(void* a, R_00136A20* o) {
    Msg_00136A20 m;
    m.id = 0x05000002;
    m.obj = o;
    int r = func_00136AA0(a, &m);
    if (m.id & 0x08000000) {
        if (--m.obj->ref == 0) m.obj->v1();
    }
    return r;
}
