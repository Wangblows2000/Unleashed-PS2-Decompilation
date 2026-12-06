#include "common.h"
class RC144AB0 { public: virtual void v0(); virtual void v1(); s32 rc; };
struct E144AB0 {
    u32 flags;
    RC144AB0* o;
    ~E144AB0() {
        if (flags & 0x8000000) {
            if (--o->rc == 0) o->v1();
        }
    }
};
extern "C" void __dla__FPv_thunk(void* p, u32 n);
extern "C" void func_00149EA0(void* a, void* b);
extern "C" void func_000D6BF0(void* p);
struct VE144AB0 {
    E144AB0* data;
    u32 size;
    u32 cap;
    ~VE144AB0() {
        if (cap) {
            for (u32 i = 0; i < size; i++) (data + i)->~E144AB0();
            __dla__FPv_thunk(data, cap << 3);
        }
    }
};
struct VP144AB0 {
    void** data;
    u32 size;
    u32 cap;
    ~VP144AB0() {
        if (cap) __dla__FPv_thunk(data, cap << 2);
    }
};
struct P8_144AB0 { char pad[0xC]; u32 c; u32 d; };
class SQRefCounted {
public:
    virtual ~SQRefCounted();
    void operator delete(void* p) { func_000D6BF0(p); }
};
class SQCollectable : public SQRefCounted {
public:
    u32 n4;
    P8_144AB0* p8;
    char padC[8];
    char* p14;
    char pad18[4];
    virtual ~SQCollectable() {}
};
inline SQRefCounted::~SQRefCounted() {
    SQCollectable* t = (SQCollectable*)this;
    if (t->p8) {
        t->p8->c = 0x1000001;
        t->p8->d = 0;
    }
}
class SQNativeClosure : public SQCollectable {
public:
    VP144AB0 v1C;
    VE144AB0 v28;
    E144AB0 e34;
    char pad3C[4];
    E144AB0 e40;
    virtual ~SQNativeClosure();
};
SQNativeClosure::~SQNativeClosure() {
    if (!(n4 & 0x80000000)) func_00149EA0(p14 + 0x3C, this);
}
