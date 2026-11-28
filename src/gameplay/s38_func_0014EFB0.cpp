#include "common.h"
class O38 { public: virtual void v0(); virtual void v1(); int rc; };
struct H38 {
    u32 flags; f32 pf;
    O38* P() { return *(O38**)&pf; }
};
extern "C" int func_0014C440(void* a, void* b);
extern "C" int func_0014EFB0(void* a0, void* a1, H38* src, H38* dst) {
    if (!func_0014C440(a0, a1)) return 0;
    u32 of = dst->flags;
    f32 op = dst->pf;
    dst->pf = src->pf;
    dst->flags = src->flags;
    if (dst->flags & 0x08000000) ((O38*)*(O38**)&dst->pf)->rc++;
    if (of & 0x08000000) {
        O38* o = *(O38**)&op;
        if (--o->rc == 0) o->v1();
    }
    return 1;
}
