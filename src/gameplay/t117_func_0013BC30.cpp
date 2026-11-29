#include "common.h"
class Obj {
public:
    virtual void v0();
    virtual void v1();
    s32 ref;
};
struct Val {
    u32 flags;
    Obj* p;
    Val() : flags(0x1000001), p(0) {}
    ~Val() { rel(); }
    void rel() { if (flags & 0x8000000) { if (--p->ref == 0) p->v1(); } }
    void set(Obj* o, u32 f) { rel(); p = o; flags = f; }
};
extern "C" Obj* func_0014BD40(void*, s32, Val*, Val*, Val*);
struct S { s32 m0; void* m4; };
extern "C" char* func_0013BC30(S* self, Obj* key) {
    Val a, b, c;
    Obj* r;
    while ((r = func_0014BD40(self->m4, 0, &a, &b, &c)) != (Obj*)-1) {
        a.set(r, 0x5000002);
        if (c.p == key) return (char*)b.p + 0x1C;
    }
    return 0;
}
