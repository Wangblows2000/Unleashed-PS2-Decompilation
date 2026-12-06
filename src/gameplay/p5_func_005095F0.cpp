#include "common.h"

struct Node005095F0 {
    Node005095F0* prev;
    Node005095F0* next;
    s32 pad8;
    s32 count;
    s32 key;
};

struct It005095F0 {
    Node005095F0* p;
    It005095F0(Node005095F0* n) : p(n) {}
    It005095F0(const It005095F0& o) : p(o.p) {}
    bool operator==(const It005095F0& o) const { return p == o.p; }
    bool operator!=(const It005095F0& o) const { return p != o.p; }
    Node005095F0* operator->() const { return p; }
    It005095F0& operator++() { p = p->next; return *this; }
};

struct List005095F0 {
    s32 size;
    Node005095F0 head;
    It005095F0 begin() { return It005095F0(head.next); }
    It005095F0 end() { return It005095F0(&head); }
};

extern "C" It005095F0 func_0050A0E0(List005095F0* l, It005095F0 pos);

struct Obj005095F0 {
    char pad0[0xC];
    s32 current;
    s32 pad10;
    List005095F0 list;
};

extern "C" void func_005095F0(Obj005095F0* s, const s32& key) {
    if (s->list.size == 0) {
        return;
    }
    It005095F0 it = s->list.begin();
    It005095F0 end = s->list.end();
    while (it != end) {
        if (key == it->key) {
            if (--it->count < 0) {
                func_0050A0E0(&s->list, it);
                if (s->current == key) {
                    s->current = 0;
                }
            }
            break;
        }
        ++it;
    }
}
