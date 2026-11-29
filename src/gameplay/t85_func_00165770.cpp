#include "common.h"
// List range insert at end (TENTATIVE): for each node in [first, last) allocates a node (func_001658A0)
// under a node holder (ctor func_001659D0, dtor func_00165970), copy-constructs the value (+8),
// links it before end (func_00165940) and increments the size.
struct Tag {};
struct It {
    char* p;
    It(char* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
struct CO_001659D0_00165970 {
    char raw[0x8];
    CO_001659D0_00165970(void* n, void* a, Tag t);
    ~CO_001659D0_00165970();
};
extern "C" void* func_000FA360(char* self);
extern "C" void* func_001658A0(void* a, s32 n, s32 z);
extern "C" void* func_000FA420(char* self);
extern "C" char* func_00165900(CO_001659D0_00165970* h);
extern "C" void func_00165910(void* a, char* d, char* s);
extern "C" void* func_00165960(CO_001659D0_00165970* h);
extern "C" void* func_000FA450(It* pos);
extern "C" void func_00165940(void* p, void* a, void* b);
extern "C" s32* func_000FA340(char* self);
extern "C" void func_00165770(char* self, It first, It last) {
    if (first.p == last.p) return;
    char* e = self + 4;
    for (; first != last; first.p = *(char**)(first.p + 4)) {
        It pos(e);
        void* n = func_001658A0(func_000FA360(self), 1, 0);
        CO_001659D0_00165970 h(n, func_000FA360(self), Tag());
        func_00165910(func_000FA420(self), func_00165900(&h) + 8, first.p + 8);
        void* r = func_00165960(&h);
        func_00165940(func_000FA450(&pos), r, r);
        ++*func_000FA340(self);
    }
}
