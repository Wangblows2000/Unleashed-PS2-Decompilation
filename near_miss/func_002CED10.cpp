// near miss: 6/61, orig has dead b/nop and ternary filler; scheduling differs
#include "common.h"

class std_exception { public: std_exception() {} virtual ~std_exception() {} };
class C_00852F40 : public std_exception {
public:
    s32 a, b;
    C_00852F40(s32 x, s32 y) : a(x), b(y) {}
    virtual ~C_00852F40() {}
};
extern "C" void func_000D15C0(const std_exception&);

struct Ent { s32 key; char data[0x4C]; };
struct S {
    char pad0[4];
    u32 n;
    Ent* ents;
    char padC[0x10];
    s32 cur;
    s32 lim;
    char pad24[0x10];
    u8 flags;
    char pad35[3];
    char f38[0x24];
    u8 has60;
    char pad5D[3];
    char f60[4];
};
extern "C" void func_002D0540(void* d, Ent* e, void* data, void* p38, void* p60);

extern "C" void func_002CED10(S* s, void* d)
{
    s32 cur = s->cur;
    s32 lim = s->lim;
    if (!(cur < lim)) {
        if (!(s->flags & 4)) return;
        func_000D15C0(C_00852F40(cur, lim));
    }
    for (u64 i = 0; i < s->n; i++) {
        Ent* e = &s->ents[(s32)i];
        if (s->cur == e->key) {
            func_002D0540(d, e, e->data, s->f38, s->has60 ? s->f60 : 0);
        }
    }
}
