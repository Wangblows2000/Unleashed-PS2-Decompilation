#include "common.h"
struct Node { Node* prev; Node* next; s32 v; };
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    It& operator++() { p = p->next; return *this; }
    s32& operator*() const { return p->v; }
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
struct List;
extern "C" It func_008F4A80(List* l, It pos);
struct List {
    s32 size; Node head;
    It begin() { return It(head.next); }
    It end() { return It(&head); }
    It erase(It pos) { return func_008F4A80(this, pos); }
};
extern "C" u8 D_00983290[];
extern "C" u8 D_00983710[];
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" s32 func_002AF860(void* m, s32 id);
extern "C" u8* func_002AFD00(void* m, s32 id);
inline void* GetMgr() {
    if (D_00873234 == 0) {
        if (D_00874144 == 0) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983710);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void func_00913640(u8* self, s32 flag) {
    if (*(s32*)(self + 0x1118) != 0 && *(s32*)(self + 0x1184) == flag) {
        s32 n = 0;
        Node* e = &((List*)(self + 0x1118))->head;
        for (It it = ((List*)(self + 0x1118))->begin(); it.p != e; ++it) {
            if (func_002AF860(GetMgr(), *it)) {
                u8* q = *(u8**)(func_002AFD00(GetMgr(), *it) + 4);
                if (flag) {
                    q[0x21] |= 4;
                } else {
                    q[0x21] &= ~4;
                }
                n++;
            } else {
                ((List*)(self + 0x1118))->erase(it);
                n--;
            }
        }
        if (n == *(s32*)(self + 0x1118)) {
            *(s32*)(self + 0x1184) = (u8)!(flag != 0);
        }
    }
}
