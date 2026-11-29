#include "common.h"
struct Str { u32 f; char pad[4]; char* p; };
struct Inner { char pad[0x10]; void* h; Str s; };
extern "C" bool func_00217530(void* h, const char* s, void* a);
extern "C" bool func_002B9AD0(char* self, void* a) {
    Inner* p = *(Inner**)(self + 0x4C);
    if (p->h) {
        char* str = (char*)&p->s;
        return func_00217530(p->h, (p->s.f & 1) ? *(char**)(str + 8) : str + 1, a);
    }
    return true;
}
