#include "common.h"
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC {
    SpCB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SP { void* px; SC pn; };
struct NodeB { NodeB* prev; NodeB* next; };
struct Node : NodeB { int id; void* obj; };
struct Node;
struct It {
    NodeB* p;
    It(NodeB* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
    Node* operator->() const { return (Node*)p; }
};
struct S {
    void* p0;
    char b4[4];
    s32 size;
    NodeB head;
    It begin() { return It(head.next); }
    It end() { return It(&head); }
};
extern "C" char D_007EAE40[];
extern "C" SP Message_MsgYouGoIntoSwitchID_MakeSharedPtr(const int& id, void* b);
extern "C" SP Message_MsgYouGoOutFromSwitchID_MakeSharedPtr(const int& id, void* b);
extern "C" void* func_0010BB70(void* p);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, int, void*, SP);
static inline void lgA(S* self, const int& id, const It& n) {
    SP s = Message_MsgYouGoIntoSwitchID_MakeSharedPtr(id, self->b4);
    InvokeTargetByIdWithFileLine(self->p0, D_007EAE40, 0x5F, func_0010BB70(n->obj), s);
}
static inline void lgB(S* self, const int& id, const It& n) {
    SP s = Message_MsgYouGoOutFromSwitchID_MakeSharedPtr(id, self->b4);
    InvokeTargetByIdWithFileLine(self->p0, D_007EAE40, 0x62, func_0010BB70(n->obj), s);
}
extern "C" void CIdPostOffice_NotifySwitchId(S* self, int flag, int id) {
    if (self->p0 == 0) return;
    for (It it = self->begin(), e = self->end(); it != e; ++it) {
        if (id == it->id) {
            if (flag) lgA(self, id, it);
            else lgB(self, id, it);
        }
    }
}
/* CIdPostOffice_NotifySwitchId was func_003639D0 (address 0x003639D0); evidence: analysis/naming/names.csv */
