#include "common.h"
class UnkVirt_001F3100 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4(int k);
};
struct N { char pad[0xC]; N* next; char pad2[0xC]; int val; };
struct R { u8 b; R(u8 v) : b(v) {} };
extern "C" int func_001EF830(int self, int a, int b);
extern "C" R func_001F3100(int self, int x, N* n, int z, UnkVirt_001F3100* o, int k) {
    while (n->next) n = n->next;
    int v = n->val;
    return R(func_001EF830(self, v, o->v4(k)));
}
