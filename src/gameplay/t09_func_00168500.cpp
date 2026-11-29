#include "common.h"
class UnkVirt_00168500 { public: virtual void v0(); virtual void v1(); };
struct LN { LN* prev; LN* next; UnkVirt_00168500* val; };
struct It {
    LN* p;
    It() {}
    It(LN* q) : p(q) {}
};
struct MN { char pad[0x18]; UnkVirt_00168500* val; };
struct MIt { MN* p; };
struct Sys {
    char pad[0x1C];
    s32 msize; MN* root; u8 cmp; char pad2[3]; MN* leftmost;
    s32 lsize; LN head;
};
extern "C" void func_000FEA60(MIt* it);
extern "C" void func_001690E0(It* ret, void* l, It* pos);
extern "C" void func_00169360(void* m, MIt* pos);
extern "C" void func_00168500(Sys* s, UnkVirt_00168500** key) {
    It i(s->head.next);
    MIt j;
    It r;
    It t;
    MIt t2;
    LN* end = &s->head;
    while (i.p != end) {
        if (i.p->val == *key) {
            i.p->val->v1();
            t = i;
            func_001690E0(&r, &s->lsize, &t);
            i = r;
        } else {
            i.p = i.p->next;
        }
    }
    for (j.p = s->leftmost; j.p != (MN*)&s->root;) {
        if (j.p->val == *key) {
            j.p->val->v1();
            t2 = j;
            func_00169360(&s->msize, &t2);
            func_000FEA60(&j);
        } else {
            func_000FEA60(&j);
        }
    }
}
