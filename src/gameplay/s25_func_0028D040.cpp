#include "common.h"
struct S25M { char pad[0x34]; u32 flags; };
struct S25L { s32 n; S25M** arr; };
extern "C" void func_0028D040(S25L* l) {
    s32 i = 0;
    goto test;
body:
    {
        S25M* m = l->arr[i];
        if (!(m->flags & 0xD000)) {
            if (m->flags & 1) m->flags |= 0x300;
            if (m->flags & 4) m->flags |= 0xC00;
        }
    }
    i++;
test:
    if (i < l->n) goto body;
}
