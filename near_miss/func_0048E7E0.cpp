// near miss: 23/32, tail bool test gives beql, original beqz+nop to return-0 block
#include "common.h"
struct E_0048E7E0 {
    char pad[0x424];
    int n424;
};
struct I_0048E7E0 {
    char pad[0x5C];
    E_0048E7E0* p5C;
};
struct T_0048E7E0 {
    char pad[0xC];
    I_0048E7E0** p0C;
    u32 n10;
    char pad14[0x28 - 0x14];
    E_0048E7E0* p28;
};
static inline bool Active_0048E7E0(E_0048E7E0* e) {
    if (e != 0) return e->n424 != 2;
    return false;
}
extern "C" bool func_0048E7E0(T_0048E7E0* t) {
    u32 n = t->n10;
    for (u32 i = 0; i < n; i++) {
        if (Active_0048E7E0(t->p0C[i]->p5C)) return true;
    }
    if (Active_0048E7E0(t->p28)) return true;
    return false;
}
