#include "common.h"
struct Pair { s32 first; void* second; };
struct Node { Node* l; Node* r; u32 parent; Pair v; };
struct It;
extern "C" void func_008F38F0(It* it);
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    It& operator++() { func_008F38F0(this); return *this; }
    Pair& operator*() const { return p->v; }
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
struct Tree {
    s32 size; Node* root; s32 u8_; Node* left;
    It begin() { return It(left); }
    It end() { return It((Node*)&root); }
};
class Self {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void* v24();
    char pad2[0x594 - 0x20];
    s32 u594;
    char pad3[0xAB4 - 0x598];
    s32 uAB4;
    char pad4[0xBC0 - 0xAB8];
    Tree t;
};
extern "C" void func_002F72F0(void* a, s32 b, Self* c);
extern "C" void func_002F7670(void* a, s32 b, void* c, Self* d);
extern "C" void func_008F1E30(Self* self) {
    It e = self->t.end();
    for (It it = self->t.begin(); it != e; ++it) {
        func_002F72F0((*it).second, self->uAB4, self);
        Pair& pr = *it;
        func_002F7670(pr.second, self->u594, self->v24(), self);
    }
}
