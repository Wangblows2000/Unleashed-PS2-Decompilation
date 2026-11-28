#include "common.h"
extern "C" char* func_0053A0D0(char*, s32*);
extern "C" char* func_0053B5C0(char* p) {
    s32 buf;
    s32 f = *p & 0x40;
    char* q = func_0053A0D0(p + 1, &buf);
    q = func_0053A0D0(q, &buf);
    if (f) q = func_0053A0D0(q, &buf);
    return q;
}
