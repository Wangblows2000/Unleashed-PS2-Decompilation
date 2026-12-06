#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct Obj { char pad[4]; void* owner; };
struct NodeBase { NodeBase* prev; NodeBase* next; };
struct Node : NodeBase { Obj* val; };
struct It {
    NodeBase* n;
    It(NodeBase* p) : n(p) {}
    It(const It& o) : n(o.n) {}
    bool operator!=(const It& o) const { return n != o.n; }
    It& operator++() { n = n->next; return *this; }
    Obj* operator*() const { return ((Node*)n)->val; }
};
struct List1;
struct List2;
extern "C" It func_00109B10(List1* l, It a, It b);
extern "C" It func_00214550(List2* l, It a, It b);
struct L1B {
    s32 x0; NodeBase s;
    It begin() { return It(s.next); }
    It end() { return It(&s); }
    void clear() { func_00109B10((List1*)this, begin(), end()); }
    ~L1B() { func_00109B10((List1*)this, begin(), end()); }
};
struct L1M : L1B { ~L1M() {} };
struct List1 : L1M { ~List1() {} };
struct L2B {
    s32 x0; NodeBase s;
    It begin() { return It(s.next); }
    It end() { return It(&s); }
    ~L2B() { func_00214550((List2*)this, begin(), end()); }
};
struct L2M : L2B { ~L2M() {} };
struct List2 : L2M { ~List2() {} };
class CMatrixNode;
extern "C" void func_002144D0(void* p, CMatrixNode* t);
class CMatrixNode {
public:
    virtual ~CMatrixNode();
    void* x4;
    char pad[8];
    List1 l1;
    List2 l2;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CMatrixNode::~CMatrixNode() {
    if (x4) func_002144D0(x4, this);
    It e = l1.end();
    for (It it = l1.begin(); it != e; ++it) (*it)->owner = 0;
    l1.clear();
}
