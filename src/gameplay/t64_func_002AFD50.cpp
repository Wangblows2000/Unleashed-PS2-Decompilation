#include "common.h"
struct Node { char pad[0x14]; void* val; };
struct It {
    Node* n;
    It(Node* p) : n(p) {}
    It(const It& o) : n(o.n) {}
    bool operator==(It o) const { return n == o.n; }
    bool operator!=(It o) const { return n != o.n; }
};
struct Map {
    char pad[4]; char hdr[8]; Node* first; s32 cnt;
    It begin() { return It(first); }
    It end() { return It((Node*)hdr); }
};
extern "C" void func_000FEA60(It* it);
extern "C" void func_000D6700(void* p);
extern "C" void func_002B0110(Map* m, It it);
extern "C" void func_002AFD50(Map* m, void* v) {
    It it = m->begin();
    It e = m->end();
    for (it = m->begin(); it != e; func_000FEA60(&it)) {
        if (it.n->val == v) {
            if (it.n->val) {
                func_000D6700(it.n->val);
                it.n->val = 0;
            }
            m->cnt--;
            func_002B0110(m, it);
            return;
        }
    }
}
