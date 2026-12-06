// near miss: 64/68 words, two float stores to out swapped (load order vs store order)
#include "common.h"
class UnkVirt_001386C0 {
public:
    virtual void v0();
    virtual void v1();
    s32 rc;
};
struct Var_1386C0 {
    u32 type;
    UnkVirt_001386C0* p;
    Var_1386C0(u32 t, UnkVirt_001386C0* q) : type(t), p(q) {
        if (type & 0x08000000) p->rc++;
    }
    Var_1386C0(s32 i) : type(0x05000002), p((UnkVirt_001386C0*)i) {}
    ~Var_1386C0() {
        if (type & 0x08000000) {
            if (--p->rc == 0) p->v1();
        }
    }
};
struct F2_1386C0 { f32 a, b; };
struct S_1386C0 {
    char pad0[0x84];
    void* u84;
    char pad88[0xD0 - 0x88];
    void* uD0;
};
extern "C" UnkVirt_001386C0* func_0013EB80(void*, s32, s32);
extern "C" void func_0014B7D0(void*, Var_1386C0*, Var_1386C0*);
extern "C" s32 func_001386C0(F2_1386C0* out, S_1386C0* s, s32 a, s32 b) {
    Var_1386C0 v(0x08000010, func_0013EB80(s->uD0, a, b));
    {
        Var_1386C0 w(1);
        func_0014B7D0(s->u84, &v, &w);
    }
    f32 fa = ((F2_1386C0*)&v)->a;
    f32 fb = ((F2_1386C0*)&v)->b;
    out->b = fb;
    out->a = fa;
    return 0;
}
