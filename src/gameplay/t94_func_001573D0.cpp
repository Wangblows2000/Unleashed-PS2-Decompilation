#include "common.h"
class UnkVirt_001573D0_b { public: virtual void v0(); virtual void v1(); };
class Obj15 : public UnkVirt_001573D0_b { public: int rc; };
union U15 { f32 f; Obj15* p; };
struct V15 {
    u32 type;
    U15 u;
    V15& operator=(const V15& o) {
        u32 ot = type;
        U15 ou = u;
        u = o.u;
        type = o.type;
        if (type & 0x08000000) u.p->rc++;
        if (ot & 0x08000000) {
            if (--ou.p->rc == 0) ou.p->v1();
        }
        return *this;
    }
};
struct St15 { char pad[0x18]; V15* data; char pad1C[0x30 - 0x1C]; int top; int base; };
extern "C" V15 D_00872DC0;
extern "C" void func_001573D0(St15* s, int idx) {
    int i = idx >= 0 ? idx + s->base - 1 : s->top + idx;
    while (i < s->top) {
        s->data[i] = s->data[i + 1];
        i++;
    }
    s->data[s->top] = D_00872DC0;
    s->top--;
}
