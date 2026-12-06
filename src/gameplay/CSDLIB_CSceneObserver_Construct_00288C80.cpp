#include "common.h"

struct BF {};
struct Eq : BF {};
struct Node { Node* prev; Node* next; void* v; };
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
    It operator++(int) { It t = *this; p = p->next; return t; }
    void* operator*() const { return p->v; }
};
struct Pred {
    Eq e;
    void* const* val;
    Pred(const Eq& a, void* const& v) : e(a), val(&v) {}
};
struct List;
extern "C" void func_0010A300(List* l, Pred p);
inline Pred bind2(const Eq& op, void* const& v) { return Pred(op, v); }
struct List {
    s32 count;
    Node* tail;
    Node* head;
    It begin() { return It(head); }
    It end() { return It((Node*)&tail); }
    void remove(void* const& v) { func_0010A300(this, bind2(Eq(), v)); }
};
extern "C" void func_0021FE80(void* p, s32 f);

class SubBase {
public:
    virtual void v0();
    virtual void* v1();
};
class Sub : public SubBase {
public:
    List list;
};
struct Target {
    char pad[0x10];
    Sub sub;
};
class Alloc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void* p);
};
extern "C" Alloc* func_0028DEE0(void);
extern "C" u8 D_00852010[];

struct Obs {
    void* vt;
    List list;
    void drop(void* r) { list.remove(r); }
};

inline void unlink(Sub* s, Obs* o) {
    o->drop(s->v1());
    s->list.remove(o);
}

extern "C" Obs* CSDLIB_CSceneObserver_Construct(Obs* self, s16 flag)
{
    if (self) {
        self->vt = D_00852010;
        It it = self->list.begin();
        goto test;
    body:
        unlink(&((Target*)*it++)->sub, self);
    test:
        if (it != self->list.end()) goto body;
        func_0021FE80(self, 0);
        if (flag > 0) {
            func_0028DEE0()->v4(self);
        }
    }
    return self;
}
/* CSDLIB_CSceneObserver_Construct was func_00288C80 (address 0x00288C80); evidence: analysis/naming/names.csv */
