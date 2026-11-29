#include "common.h"
struct NodeB { NodeB* prev; NodeB* next; };
struct Node : NodeB { void* data; };
struct It {
    NodeB* p;
    It(NodeB* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
};
struct List;
extern "C" void func_00109CA0(List* l);
extern "C" It func_00109B10(List* l, It first, It last);
struct List {
    s32 size;
    NodeB head;
    List() { func_00109CA0(this); }
    ~List() { func_00109B10(this, begin(), end()); }
    It begin() { return It(head.next); }
    It end() { return It(&head); }
};
struct S { char pad[0x28E]; u8 b28E; };
extern "C" void* D_00872F48;
extern "C" void* func_00109540(S* s, s32 n);
extern "C" void func_001FD0F0(void* o, List* l, s32 f);
extern "C" void* func_00201C00(void* p);
extern "C" void* func_0010BB70(void* p);
extern "C" void* func_001ED750(void* o, s32 a, s32 b);
extern "C" s32 func_001ED7D0(void* o, s32 a, s32 b);
extern "C" void func_0040C510(S* s, void* v);
extern "C" void func_0040C670(S* s, void* v);
extern "C" void func_0040C7A0(S* s, void* v);
extern "C" void func_0040C010(S* s) {
    List l;
    if (s->b28E == 2) return;
    func_001FD0F0(func_00109540(s, 0), &l, 0);
    if (l.size == 0) return;
    for (It it = l.begin(), e = l.end(); it != e; ++it) {
        void* v = func_0010BB70(func_00201C00(((Node*)it.p)->data));
        if (v == func_001ED750(D_00872F48, 0, 0)) {
            if (func_001ED7D0(D_00872F48, 0, 0) == 0) func_0040C510(s, v);
            else if (func_001ED7D0(D_00872F48, 0, 0) == 1) func_0040C670(s, v);
        } else {
            func_0040C7A0(s, v);
        }
    }
}
