#include "common.h"
extern "C" int func_0025FE80(void*);
extern "C" int func_00260020(void*);
extern "C" int func_0024C300(char* s) {
    if (func_0025FE80(s + 0x860)) return 1;
    char* p = *(char**)(s + 0x430);
    if (p) {
        bool b = *(u16*)(p + 4) & 1;
        if (b == 0) {
            if (func_00260020(s + 0x860) > 0) return 1;
        }
    }
    return 0;
}
