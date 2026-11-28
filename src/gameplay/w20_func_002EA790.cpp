// base ctor call, init three bytes, return self
// Names unknown.
#include "common.h"
struct O { u8 p[0xC]; u8 b0C; s8 b0D; s8 b0E; };
extern "C" void func_002D96C0(O* o);
extern "C" O* func_002EA790(O* o) {
    func_002D96C0(o);
    o->b0C = 0;
    o->b0D = -1;
    o->b0E = -1;
    return o;
}
