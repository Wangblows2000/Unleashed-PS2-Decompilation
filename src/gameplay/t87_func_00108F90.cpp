#include "common.h"
struct Node { Node* prev; Node* next; void* val; };
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
};
struct Lst;
extern "C" It func_00109B10(Lst*, It, It);
struct Lst {
    int a; Node* sprev; Node* snext;
    It begin() { return It(snext); }
    It end() { return It((Node*)&sprev); }
    void clear() { func_00109B10(this, begin(), end()); }
};
class UnkVirt_00108F90 { public: virtual ~UnkVirt_00108F90(); };
extern "C" void* D_00872F48;
extern "C" void* func_00214F20(void*);
extern "C" void func_005CF460(void*);
extern "C" void func_001ECFC0(void*, void*);
extern "C" void func_005F4340(void*);
struct Obj { char pad[0x100]; Lst l2; Lst l1; };
extern "C" void func_00108F90(Obj* s) {
    for (It it = s->l1.begin(), e = s->l1.end(); it != e; ++it) {
        UnkVirt_00108F90* o = (UnkVirt_00108F90*)it.p->val;
        func_005CF460(func_00214F20(o));
        func_001ECFC0(D_00872F48, o);
        if (o) delete o;
    }
    s->l1.clear();
    for (It it = s->l2.begin(), e = s->l2.end(); it != e; ++it) {
        func_005F4340(it.p->val);
    }
    s->l2.clear();
}
