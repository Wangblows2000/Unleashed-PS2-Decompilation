#include "common.h"
struct T { u8 p0[0x1C]; void* vt1C; u8 p1[0x48 - 0x20]; void* vt48; };
extern "C" char D_0086D2C0[];
extern "C" char D_0086D2F0[];
extern "C" void func_003BF880(T* s);
extern "C" T* func_0099F8A0(T* s) {
    func_003BF880(s);
    s->vt1C = D_0086D2C0;
    s->vt48 = D_0086D2F0;
    return s;
}
