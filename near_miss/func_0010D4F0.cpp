// near miss: 17/22, table pointer and key registers swapped (a3/a2)
#include "common.h"
struct E0010D4F0 {
    u16 id;
    char pad[58];
};
struct T0010D4F0 {
    char pad[0xC];
    E0010D4F0* e;
    u32 n;
};
struct O0010D4F0 {
    char pad[0xD0];
    T0010D4F0* volatile t;
};
extern "C" E0010D4F0* func_0010D4F0(O0010D4F0* o, u16 key) {
    T0010D4F0* t = o->t;
    s32 n = t->n;
    for (u32 i = 0; i < n; i++) {
        if (key == t->e[i].id) {
            return &o->t->e[i];
        }
    }
    return 0;
}
