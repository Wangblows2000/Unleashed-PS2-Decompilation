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
    Val(Obj* o, u32 t) : flags(t | 0x8000000), p(o) { if (flags & 0x8000000) p->ref++; }
    ~Val() { if (flags & 0x8000000) { if (--p->ref == 0) p->v1(); } }
};
extern "C" char D_007AB7C8[];
extern "C" char D_007AB7D0[];
extern "C" char D_007AB7E0[];
extern "C" Obj* func_0013EB80(void*, char*, s32);
extern "C" char* func_0014DF20(u32);
extern "C" void func_0014DCF0(void*, Val*, Val*, Val*);
extern "C" void func_00135B70(void*, char*, void*, char*, char*);
struct S { char pad0[0x80]; void* m80; };
extern "C" void func_00136490(S* self, void* a, u32 mask, u32 b) {
    Val v(func_0013EB80(self->m80, D_007AB7C8, -1), 0x10);
    s32 n = 0;
    for (s32 i = 0; i < 16; i++) {
        u32 bit = 1 << i;
        if (mask & bit) {
            if (n > 0) {
                Val sep(func_0013EB80(self->m80, D_007AB7D0, -1), 0x10);
                func_0014DCF0(self, &v, &sep, &v);
            }
            n++;
            Val t(func_0013EB80(self->m80, func_0014DF20(bit), -1), 0x10);
            func_0014DCF0(self, &v, &t, &v);
        }
    }
    func_00135B70(self, D_007AB7E0, a, func_0014DF20(b), (char*)v.p + 0x1C);
}
