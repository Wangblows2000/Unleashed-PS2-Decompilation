// new 16 bytes, copy four floats if set
// Names unknown.
#include "common.h"
struct V { f32 a, b, c, d; };
struct O { V* p; };
extern "C" void* func_000D6BD0(unsigned n);
extern "C" O* func_00312B80(O* o, V* s) {
    V* p = (V*)func_000D6BD0(0x10);
    if (p) *p = *s;
    o->p = p;
    return o;
}
