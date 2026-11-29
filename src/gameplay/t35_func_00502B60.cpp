#include "common.h"
struct T35_502B60 { char pad[0x274]; void* x; char pad2[0x287 - 0x278]; s8 f; };
extern "C" bool func_00502B60(T35_502B60* p) {
    bool r = false;
    if (p->f || p->x) {
        r = true;
    }
    return r;
}
