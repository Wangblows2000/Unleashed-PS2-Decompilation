#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" void func_00149EA0(void* a, void* b);
extern "C" void __dla__FPv_thunk(void* p, u32 n);
struct RB { virtual void v0(); virtual void destroy(); };
struct RefObj : RB { int ref; };
struct Val {
    u32 flags; RefObj* obj;
    ~Val() { if (flags & 0x08000000) { if (--obj->ref == 0) obj->destroy(); } }
};
struct Vec {
    Val* p; u32 n; u32 cap;
    ~Vec() {
        if (cap) {
            for (u32 i = 0; i < n; i++) p[i].~Val();
            __dla__FPv_thunk(p, cap * 8);
        }
    }
};
struct Info { char pad[0xC]; s32 mC; s32 m10; };
class SQRefCounted {
public:
    virtual ~SQRefCounted() { if (m8) { m8->mC = 0x1000001; m8->m10 = 0; } }
    u32 m4; Info* m8;
};
class SQCollectable : public SQRefCounted {
public:
    virtual ~SQCollectable() {}
    char padC[8]; char* m14;
};
class SQClosure : public SQCollectable {
public:
    Val v18; Val v20; Vec v28;
    virtual ~SQClosure();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
SQClosure::~SQClosure() {
    if (!(m4 & 0x80000000)) func_00149EA0(m14 + 0x3C, this);
}
