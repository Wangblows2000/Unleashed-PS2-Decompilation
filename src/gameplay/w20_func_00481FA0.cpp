// delete member, call, set state 4
// Names unknown.
#include "common.h"
struct Pa { u8 pad[0x10]; };
struct P : Pa { virtual ~P(); };
struct O { u8 p0[0x3C]; P* p; int w40; u8 p1[0xC]; void* w50; };
extern "C" void func_00482010(void* p, int a);
extern "C" void func_00481FA0(O* o) {
    if (o->p) { delete o->p; o->p = 0; }
    func_00482010(o->w50, 1);
    if (o->w40 != 4) o->w40 = 4;
}
