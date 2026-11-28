// new 16 bytes, copy four floats from other box
// Names unknown.
#include "common.h"
struct V { f32 a, b, c, d; };
struct O { V* p; };
extern "C" void* func_000D6BD0(unsigned n);
extern "C" O* func_003124F0(O* o, O* s) {
    o->p = (V*)func_000D6BD0(0x10);
    *o->p = *s->p;
    return o;
}
