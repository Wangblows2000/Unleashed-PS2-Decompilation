// When +0x590 is set, compares func_0039CC40 of the word at +0x594 with the argument; otherwise returns func_00278830.
// Names unknown.
#include "common.h"
extern "C" int func_0039CC40(int p);
extern "C" int func_00278830();
struct O { u8 p[0x590]; int w590; int w594; };
extern "C" int func_00417A00(O* o, int a) {
    if (o->w590) return func_0039CC40(o->w594) == a;
    return func_00278830();
}
