#include "common.h"
struct Sub_001196E0 { char pad[0x4C]; int v; };
struct Obj_001196E0 { char pad[0x1C]; Sub_001196E0* sub; char pad2[4]; int f24; char pad3[0x24]; int f4C; };
struct Msg_001196E0 { u32 id; Obj_001196E0* obj; };
extern "C" int func_001196E0(Msg_001196E0* m, int* out) {
    switch (m->id) {
    case 0x0A008000: *out = m->obj->sub->v; break;
    case 0x0A000080: *out = m->obj->f24; break;
    case 0x08004000: *out = m->obj->f4C; break;
    default: return -1;
    }
    return 0;
}
