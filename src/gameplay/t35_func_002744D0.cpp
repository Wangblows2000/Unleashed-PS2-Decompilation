#include "common.h"
struct T35_2744D0 { char pad[0x35]; u8 a; char pad2[0x3C - 0x36]; u8 b; };
extern "C" bool func_002744D0(T35_2744D0* p) {
    bool m = (p->a & 1) != 0;
    if (m == 0) {
        return true;
    }
    return ((p->b & 1) != 0) != 0;
}
