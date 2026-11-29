#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
struct Cmp { Cmp() {} }; struct Al { Al() {} };
extern "C" void func_002E75A0(void*, const Cmp&, const Al&);
struct Node {
    void* owner; char m[0x10];
    Node(void* o) : owner(o) { func_002E75A0(m, Cmp(), Al()); }
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" Node** func_002E4BF0(Node** self) {
    *self = new Node(self);
    return self;
}
