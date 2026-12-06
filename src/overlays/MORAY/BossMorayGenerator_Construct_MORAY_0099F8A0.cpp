#include "common.h"
struct T { u8 p0[0x1C]; void* vt1C; u8 p1[0x48 - 0x20]; void* vt48; };
extern "C" char D_0086D2C0[];
extern "C" char D_0086D2F0[];
extern "C" void ObjectGenerator_Construct(T* s);
extern "C" T* BossMorayGenerator_Construct_MORAY(T* s) {
    ObjectGenerator_Construct(s);
    s->vt1C = D_0086D2C0;
    s->vt48 = D_0086D2F0;
    return s;
}
