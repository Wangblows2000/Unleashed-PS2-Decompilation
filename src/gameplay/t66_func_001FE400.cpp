#include "common.h"
struct N1FE400 { N1FE400* prev; N1FE400* next; s32 v; };
struct It1FE400 {
    N1FE400* p;
    It1FE400(N1FE400* q) : p(q) {}
    It1FE400(const It1FE400& o) : p(o.p) {}
    bool operator==(const It1FE400& o) const { return p == o.p; }
    bool operator!=(const It1FE400& o) const { return p != o.p; }
    It1FE400& operator++() { p = p->next; return *this; }
    s32& operator*() const { return p->v; }
};
struct L1FE400;
extern "C" It1FE400 func_00109B10(L1FE400* l, It1FE400 a, It1FE400 b);
struct L1FE400 {
    void* f0; N1FE400 hdr;
    It1FE400 begin() { return It1FE400(hdr.next); }
    It1FE400 end() { return It1FE400(&hdr); }
};
extern "C" void func_001FE400(L1FE400* self) {
    It1FE400 it = self->begin();
    It1FE400 last = self->end();
    while (it != last) {
        It1FE400 j = it;
        ++j;
        while (j != last) {
            if (*it != *j) break;
            ++j;
        }
        ++it;
        if (it != j) {
            it = func_00109B10(self, it, j);
        }
    }
}
