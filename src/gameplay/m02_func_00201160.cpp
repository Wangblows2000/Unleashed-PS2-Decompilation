#include "common.h"
struct Ref {
    void* p; s64* rc;
    Ref() : p(0), rc(0) {}
    Ref(const Ref& o) : p(o.p), rc(o.rc) { if (rc) ++*rc; }
};
struct Node { char pad[0x10]; Ref v; };
struct Map { char pad[4]; char tree[4]; char end[4]; };
extern "C" void func_002013C0(Node** it, void* tree, s32* key);
extern "C" Ref func_00201160(Map* m, s32 key) {
    Node* it;
    func_002013C0(&it, m->tree, &key);
    if (it != (Node*)m->end) {
        return it->v;
    }
    return Ref();
}
