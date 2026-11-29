#include "common.h"
struct T35_4BE310b { char pad[0x180]; u8 f; };
struct T35_4BE310 { char pad[0x50]; T35_4BE310b* p; };
extern "C" bool func_004BE310(T35_4BE310* s) {
    T35_4BE310b* p = s->p;
    if (p == 0) {
        return false;
    }
    return p->f == 1;
}
