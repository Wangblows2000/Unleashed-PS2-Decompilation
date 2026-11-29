#include "common.h"
struct Str { char pad[4]; u32 f; char b[4]; char* p; };
extern "C" Str* D_00873180;
extern "C" void func_00681F90(void* a, const char* s, void* c);
extern "C" void func_0028F420(void* a, void* c) {
    Str* s = D_00873180;
    func_00681F90(a, (s->f & 1) ? s->p : (char*)s + 5, c);
}
