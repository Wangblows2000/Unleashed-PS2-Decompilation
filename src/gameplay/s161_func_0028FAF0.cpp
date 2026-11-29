#include "common.h"
extern "C" void func_0028FD00(u8* p);
extern "C" void func_0028FAF0(u8* p, u8 v) {
    if (*p != v && *p == 0) func_0028FD00(p);
    *p = v;
}
