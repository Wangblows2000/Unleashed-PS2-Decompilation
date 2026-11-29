#include "common.h"
class Obj { public: virtual void v0(); virtual void v1(); int ref; };
union U { f32 f; Obj* p; int i; };
struct Val {
    u32 type; U u;
    Val(int v) { u.i = v; type = 0x01000001; }
    Val(const Val& o) { type = o.type; u = o.u; if (type & 0x08000000) u.p->ref++; }
    ~Val() { release(); }
    void release() { if (type & 0x08000000) { if (--u.p->ref == 0) u.p->v1(); } }
    void setU(int v) { release(); u.i = v; type = 0x05000002; }
};
extern "C" bool func_0014B650(void*, Val, Val*);
extern "C" void func_0014B7D0(void*, Val, Val*);
extern "C" int func_00136AA0(char* self, const Val& a) {
    Val r(0);
    if (!func_0014B650(*(void**)(self + 0x7C), a, &r)) {
        r.setU(*(int*)(self + 0x98));
        func_0014B7D0(*(void**)(self + 0x7C), a, &r);
        *(int*)(self + 0x98) += 1;
    }
    return r.u.i;
}
