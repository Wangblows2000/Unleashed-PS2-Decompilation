#include "common.h"
struct Node { Node* prev; Node* next; };
struct It { Node* p; It(Node* n) : p(n) {} It(const It& o) : p(o.p) {} };
struct List;
extern "C" void func_00109CA0(List*);
extern "C" It func_00109B10(List*, It, It);
struct List {
    s32 size;
    Node head;
    List() { func_00109CA0(this); }
    ~List() { func_00109B10(this, It(head.next), It(&head)); }
};
extern "C" void* func_00109540(void*, s32);
extern "C" void func_001FD0F0(void*, List*, s32);
extern "C" s32 func_00425FE0(void* p) {
    void* r = func_00109540(p, 1);
    List c;
    if (r) {
        func_001FD0F0(r, &c, 0);
        if (c.size == 0) return 0;
        return 1;
    }
    return 0;
}
