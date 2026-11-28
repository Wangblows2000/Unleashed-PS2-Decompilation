#include "common.h"
struct H12Dst930 { s32 a; s32 b; };
struct H12Ent930 { s32 a; s32 b; };
struct H12Src930 { char pad[0xC]; char* p; };
extern "C" void func_002FB930(H12Dst930* d, H12Src930* s, s32 idx) {
    H12Ent930* e = (H12Ent930*)(s->p + (idx << 3));
    s32 t;
    d->a = e->a;
    t = e->b;
    d->b = t;
    if (t != 0) {
        *(s64*)t += 1;
    }
}
