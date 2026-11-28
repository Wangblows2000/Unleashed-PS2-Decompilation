// Returns 1 when any of bits 2 to 6 of the flag byte at +0x2C is set.
// Names unknown.
#include "common.h"
struct F { unsigned f0:1; unsigned f1:1; unsigned e:1; unsigned d:1; unsigned c:1; unsigned b:1; unsigned a:1; unsigned f7:1; };
struct O { u8 p[0x2C]; F f; };
extern "C" int func_0046C830(O* o) {
    if (o->f.a || o->f.e || o->f.d || o->f.c || o->f.b) return 1;
    return 0;
}
