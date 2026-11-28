#include "common.h"
struct S25V { f32 v[3]; };
struct S25A { char pad[0xC]; void* e; };
extern "C" S25V* func_002892A0(void* k, void* e);
extern "C" void func_00287900(S25V* out, S25A* a, void* k) {
    S25V d;
    S25V* p = func_002892A0(k, a->e);
    if (p) { *out = *p; }
    else { *(s32*)&d.v[0] = 0; *out = d; }
}
