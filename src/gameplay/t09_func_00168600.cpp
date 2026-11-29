#include "common.h"
class UnkVirt_00168600 { public: virtual void v0(); virtual void v1(); };
struct LN { LN* prev; LN* next; UnkVirt_00168600* val; };
struct It {
    LN* p;
    It() {}
    It(LN* q) : p(q) {}
    bool operator!=(const It& o) const { return p != o.p; }
};
struct MN { char pad[0x18]; UnkVirt_00168600* val; };
struct MIt { MN* p; };
struct Sys {
    char pad[0x1C];
    s32 msize; MN* root; u8 cmp; char pad2[3]; MN* leftmost;
    s32 lsize; LN head;
};
extern "C" void func_000FEA60(MIt* it);
extern "C" void func_000F9A80(It* ret, void* l, It* a, It* b);
extern "C" void func_00169320(void* m);
extern "C" void func_00168600(Sys* s) {
    It i(s->head.next);
    MIt j;
    It r;
    It b;
    It e;
    LN* end = &s->head;
    for (; i.p != end; i.p = i.p->next) {
        i.p->val->v1();
    }
    for (j.p = s->leftmost; j.p != (MN*)&s->root; func_000FEA60(&j)) {
        j.p->val->v1();
    }
    e.p = &s->head;
    b.p = s->head.next;
    func_000F9A80(&r, &s->lsize, &b, &e);
    func_00169320(&s->msize);
}
