#include "common.h"
struct S { char pad[0x16C]; u8 a : 1; u8 b : 1; char pad2[0x174 - 0x16D]; int f174; };
extern "C" void func_00454530(S* s);
extern "C" void func_00454790(S* s);
extern "C" void func_00454B10(S* s) {
    if (!s->b) {
        if (s->f174) {
            func_00454530(s);
        } else {
            func_00454790(s);
        }
    }
}
