#include "common.h"
class A { public: virtual ~A(); };
class B { public: virtual ~B(); u16 f4; s16 f6; };
struct NodeB { NodeB* prev; NodeB* next; };
template <class T> struct Node : NodeB { T* val; };
template <class T> struct It {
    NodeB* n;
    It(NodeB* p) : n(p) {}
    It(const It& o) : n(o.n) {}
    bool operator==(const It& o) const { return n == o.n; }
    bool operator!=(const It& o) const { return n != o.n; }
    It& operator++() { n = n->next; return *this; }
    T*& operator*() const { return ((Node<T>*)n)->val; }
};
template <class T> struct List {
    s32 size;
    NodeB sent;
    It<T> begin() { return It<T>(sent.next); }
    It<T> end() { return It<T>(&sent); }
};
struct S {
    char pad[0x118];
    List<B> l118;
    List<B> l124;
    List<B> l130;
};
extern "C" void* D_00872F48;
extern "C" void func_001ECFC0(void*, B*);

extern "C" It<B> func_00109B10(List<B>*, It<B>, It<B>);
extern "C" void func_00109270(S* self) {
    It<B> itl130 = self->l130.begin();
    It<B> el130 = self->l130.end();
    for (; itl130 != el130; ++itl130) {
        B* p = *itl130;
        func_001ECFC0(D_00872F48, p);
        if (p) delete p;
    }
    func_00109B10(&self->l130, self->l130.begin(), self->l130.end());
    It<B> itl124 = self->l124.begin();
    It<B> el124 = self->l124.end();
    for (; itl124 != el124; ++itl124) {
        B* p = *itl124;
        if (p->f4 && --p->f6 == 0) delete p;
    }
    func_00109B10(&self->l124, self->l124.begin(), self->l124.end());
    It<B> itl118 = self->l118.begin();
    It<B> el118 = self->l118.end();
    for (; itl118 != el118; ++itl118) {
        B* p = *itl118;
        if (p->f4 && --p->f6 == 0) delete p;
    }
    func_00109B10(&self->l118, self->l118.begin(), self->l118.end());
}
