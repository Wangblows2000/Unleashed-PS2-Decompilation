#include "common.h"
struct Sub { char pad[0x1C]; u32 fl; };
struct Obj { char pad[0x23]; u8 b; char pad2[0xD0 - 0x24]; Sub sub; };
struct S2B0610 { u8 a; u8 b; char pad[2]; Obj* o; };
extern "C" void func_002B0610(S2B0610* s) {
    if (s->a) {
        if (s->b) s->o->b = 1;
        Obj* o = s->o;
        if (&o->sub != 0) o->sub.fl |= 8;
    }
}
