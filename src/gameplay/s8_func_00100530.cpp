#include "common.h"
struct S { char pad[0xC]; void* p; };
extern "C" void BasicString_AssignCStr(S*);
extern "C" void* func_00108500(int);
extern "C" void func_0067EB10(void*, int, int);
extern "C" void func_00108680(void*, int, void*);
extern "C" void func_00100530(S* s, int a1, int b, int c) {
    BasicString_AssignCStr(s);
    s->p = func_00108500(c);
    if (s->p) func_0067EB10(s->p, b, c);
    func_00108680((char*)s + 0x10, 0, s->p);
}
