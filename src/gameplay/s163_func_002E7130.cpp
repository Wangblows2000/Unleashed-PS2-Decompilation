#include "common.h"
struct Node;
struct It { Node* n; It() {} It(const It& o) : n(o.n) {} };
struct Map { char pad[4]; char hdr[0xC]; };
extern "C" It func_002E7600(Map*, int);
extern "C" void func_002E7EC0(Map*, It);
extern "C" bool func_002E7130(Map* m, int key) {
    It it = func_002E7600(m, key);
    if (it.n == (Node*)m->hdr) return false;
    func_002E7EC0(m, it);
    return true;
}
