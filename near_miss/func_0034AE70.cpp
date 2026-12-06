// near miss: 57/66, -O0 flags; only s-register allocation of locals differs
#include "common.h"
struct E_0034AE70 {
    char pad[0x50];
};
extern "C" void func_00341E70(E_0034AE70*, s32);
extern "C" void func_0034AF80(E_0034AE70*, E_0034AE70*, E_0034AE70*);
struct V_0034AE70 {
    char pad0[4];
    u32 n;
    E_0034AE70* d;
    E_0034AE70*& data() { return d; }
    E_0034AE70* end() { return data() + n; }
    V_0034AE70& alloc() { return *this; }
    void destroy(E_0034AE70* p) { func_00341E70(p, -1); }
};
extern "C" E_0034AE70* func_0034AE70(V_0034AE70* v, E_0034AE70* pos) {
    E_0034AE70* last = v->end();
    s32 k = last - pos - 1;
    if (k) func_0034AF80(pos + 1, last, pos);
    E_0034AE70* p = &v->data()[--v->n];
    V_0034AE70* a = v;
    V_0034AE70* a2 = a;
    a2->destroy(p);
    return pos;
}
