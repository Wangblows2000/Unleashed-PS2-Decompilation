#include "common.h"
struct Node { Node* next; char* str; void* obj; };
struct List { Node* head; Node* tail; void (*cb)(void*); };
extern "C" int func_00681AF0(char* s);
extern "C" Node* func_000D6550(int n, int a, int b, int c);
extern "C" void func_006819D8(char* d, char* s);
extern "C" void func_00225060(List* l, void* obj, char* name) {
    Node* n;
    if (obj && name && (n = func_000D6550(func_00681AF0(name) + 0xD, 0, 0, 0))) {
        n->next = 0;
        n->str = (char*)n + 0xC;
        func_006819D8((char*)n + 0xC, name);
        n->obj = obj;
        if (!l->head) l->head = n;
        if (l->tail) l->tail->next = n;
        l->tail = n;
    } else if (obj) {
        if (l->cb) l->cb(obj);
    }
}
