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
struct Node : NodeB { void* data; };
struct It {
    NodeB* p;
    It(NodeB* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    bool operator!=(It o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
    Node* operator->() const { return (Node*)p; }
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
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct S { char pad0[0x20]; char o20[0xA0]; char vC0[0xC4]; int i184; };
extern "C" char D_007C2DD0[];
extern "C" char D_007F2F40[];
extern "C" void* func_00109540(S* s, s32 n);
extern "C" void func_001FD0F0(void* o, List* l, s32 f);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* d, const void* s);
extern "C" void* func_00201C00(void* p);
extern "C" SP func_002DA830(const int& id, const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void* func_0010BB70(void* p);
extern "C" void func_0010BD30(void* o, const char* file, int line, void* h, f32 f, SP sp);
extern "C" void func_003CEFA0(S* self) {
    List l;
    C_0084A2C0 a;
    C_0084A2C0 b;
    func_001FD0F0(func_00109540(self, 0), &l, 0);
    if (l.size == 0) return;
    func_000DB420(&a, &func_001F9D00(self->vC0));
    func_000DB420(&b, D_007C2DD0);
    It it = l.begin(), e = l.end();
    int id = self->i184;
    for (; it != e; ++it) {
        void* o = func_00201C00(it->data);
        if (o) {
            SP s = func_002DA830(id, a, b);
            func_0010BD30(self->o20, D_007F2F40, 0xC5, func_0010BB70(o), 0.0f, s);
        }
    }
}
