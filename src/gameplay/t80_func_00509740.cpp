#include "common.h"
struct N509740 { N509740* prev; N509740* next; char item[0x18]; u32 x20; };
struct It {
    N509740* p;
    It(N509740* q) : p(q) {}
    bool operator==(It o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    N509740* operator->() const { return p; }
    It& operator++() { p = p->next; return *this; }
};
struct S509740 { s32 x0; u32 x4; void* x8; s32 xC; s32 x10; s32 count; N509740 head; };
extern "C" void func_0051F1E0(void* p);
extern "C" void* func_0051F1D0(u32 n);
extern "C" void func_00509C50(void* item, void* buf);
extern "C" void func_00509740(S509740* s) {
    if (s->x8) {
        func_0051F1E0(s->x8);
        s->x8 = 0;
        s->x4 = 0;
    }
    if (s->count != 0) {
        It e(&s->head);
        for (It it(s->head.next); it != e; ++it) {
            if (s->x4 < it->x20) s->x4 = it->x20;
        }
        if (s->x4) s->x8 = func_0051F1D0(s->x4);
        for (It it(s->head.next); it != e; ++it) {
            func_00509C50(it->item, s->x8);
        }
        s->xC = 0;
        s->x10 = 0;
    }
}
