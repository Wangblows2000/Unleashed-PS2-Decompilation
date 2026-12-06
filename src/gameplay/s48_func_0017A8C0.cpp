#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_CSonicAnimation {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    char pad[0x26C];
    CC_CSonicAnimation();
};
struct S { char pad[0x374]; CC_CSonicAnimation* a; int x; CC_CSonicAnimation* b; };
extern "C" void func_0016AD80(void*, s32, s32, s32);
extern "C" void func_0017A8C0(S* s, s32 a1, s32 a2, s32 a3) {
    if (!s->a) {
        s->a = new CC_CSonicAnimation();
        s->a->v21();
    }
    if (!s->b) {
        s->b = new CC_CSonicAnimation();
        s->b->v21();
    }
    func_0016AD80(s, a1, a2, a3);
}
