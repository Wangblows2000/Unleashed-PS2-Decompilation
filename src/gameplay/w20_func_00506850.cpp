// call if set, call and bool
// Names unknown.
#include "common.h"
struct O { u8 p[0x164]; int w164; int w168; };
extern "C" void func_005068B0(O* o);
extern "C" int func_00506B50(O* o);
extern "C" int func_00506850(O* o) {
    if (o->w164) func_005068B0(o);
    if (o->w168) {
        if (func_00506B50(o)) return 1;
    }
    return 0;
}
