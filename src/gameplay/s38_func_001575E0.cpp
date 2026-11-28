#include "common.h"
class O38 { public: virtual void v0(); virtual void v1(); int rc; };
struct H38 { u32 flags; f32 pf; };
struct S38 { char pad[0x18]; H38* arr; char pad2[0x14]; s32 n30; };
extern H38 D_00872DC0;
extern "C" void func_001575E0(S38* s, s32 cnt) {
    for (s32 j = 0; j < cnt; j++) {
        s32 k = --s->n30;
        H38* e = s->arr + k;
        u32 of = e->flags;
        f32 op = e->pf;
        e->pf = D_00872DC0.pf;
        e->flags = D_00872DC0.flags;
        if (e->flags & 0x08000000) (*(O38**)&e->pf)->rc++;
        if (of & 0x08000000) {
            O38* o = *(O38**)&op;
            if (--o->rc == 0) o->v1();
        }
    }
}
