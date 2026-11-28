#include "common.h"
class O38 { public: virtual void v0(); virtual void v1(); int rc; };
struct H38 {
    u32 flags; O38* p;
    H38() : flags(0x01000001), p(0) {}
    ~H38() { if (flags & 0x08000000) { if (--p->rc == 0) p->v1(); } }
};
struct S38 { char pad[8]; void* p8; };
extern "C" s32 func_0014B650(void* a, void* b, H38* c);
extern "C" s32 func_00149AA0(S38* s, u32* k) {
    if (*k != 0x08000010) return -1;
    H38 loc;
    if (func_0014B650(s->p8, k, &loc)) return (s32)loc.p;
    return -1;
}
