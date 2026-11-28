#include "common.h"
class O38 { public: virtual void v0(); virtual void v1(); int rc; };
struct H38 { u32 flags; f32 pf; };
struct E38 { H38 h; u32 pad[2]; };
struct S38 { u32 n; u32 p4; E38* arr; };
extern H38 D_00872DC0;
extern "C" void func_00149FA0(S38* s) {
    E38* e = s->arr;
    for (u32 i = 0; i < s->n; i++) {
        u32 of = e->h.flags;
        f32 op = e->h.pf;
        e->h.pf = D_00872DC0.pf;
        e->h.flags = D_00872DC0.flags;
        if (e->h.flags & 0x08000000) (*(O38**)&e->h.pf)->rc++;
        if (of & 0x08000000) {
            O38* o = *(O38**)&op;
            if (--o->rc == 0) o->v1();
        }
        e++;
    }
}
