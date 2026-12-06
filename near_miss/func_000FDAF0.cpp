// near miss: 16/33, original keeps duplicated i<n check (slt v1 value + slt at branch)
#include "common.h"
struct E_000FDAF0 {
    char pad[0x2C];
};
struct S_000FDAF0 {
    char pad[0x1C];
    int n1C;
    E_000FDAF0* p20;
};
extern "C" int func_000FE040(S_000FDAF0* s);
static inline bool Valid_000FDAF0(S_000FDAF0* s, int i) {
    return i >= 0 && i < s->n1C;
}
extern "C" void* func_000FDAF0(S_000FDAF0* s) {
    int i = func_000FE040(s);
    if (!Valid_000FDAF0(s, i)) return s;
    if (i >= s->n1C) return s;
    void* r = s;
    if (s->p20) r = &s->p20[i];
    return r;
}
