#include "common.h"
struct S { char pad[0x20]; char* c; };
extern "C" void func_0054A540(void*, void*, void*, int);
extern "C" void func_005F4420(void*);
extern "C" void func_001FC2E0(S* s, short v) {
    short sv = v;
    char* c = s->c;
    char* o = *(char**)(c + 8);
    char* q = c + 0x68;
    func_0054A540(o ? o + 0x98 : 0, 0, q, 2);
    func_005F4420(c);
    *(short*)(c + 0x2A) = sv;
}
