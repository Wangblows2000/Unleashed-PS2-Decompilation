#include "common.h"
struct It1648B0 { char* p; };
extern "C" void func_001660F0(It1648B0*);
extern "C" char* func_001648B0(char* s) {
    if (*(int*)(s + 0x20) == 0) return 0;
    It1648B0 it;
    it.p = s + 0x24;
    for (; it.p != *(char**)(s + 0x2C); func_001660F0(&it)) {
        It1648B0 u;
        It1648B0 t = it;
        func_001660F0(&t);
        if (*(int*)(t.p + 0x10)) {
            u = it;
            func_001660F0(&u);
            return u.p + 0x10;
        }
    }
    return 0;
}
