#include "common.h"
struct S_0015C0A0 { const char* end; const char* begin; char pad[0xC]; void* f14; char pad2[0x10]; int f28; };
extern "C" int func_00681AF0(const char*);
extern "C" const char* func_0015B810(S_0015C0A0*, void*, const char*, int);
extern "C" int func_0015C0A0(S_0015C0A0* s, const char* str) {
    s->begin = str;
    s->end = str + func_00681AF0(str);
    s->f28 = 0;
    const char* r = func_0015B810(s, s->f14, str, 0);
    if (r != 0) {
        if (r == s->end) goto yes;
    }
    return 0;
yes:
    return 1;
}
