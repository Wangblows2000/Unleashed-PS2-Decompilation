#include "common.h"
extern "C" {
void func_000D6BF0(void* p);
void func_00149EA0(void* a, void* b);
void __dla__FPv_thunk(void* p, u32 n);
}
struct R { virtual void v0(); virtual void v1(); s32 cnt; };
struct E8 {
    u32 flags;
    R* r;
    ~E8() {
        if (flags & 0x08000000) {
            if (--r->cnt == 0) r->v1();
        }
    }
};
struct Vec8 {
    E8* p;
    u32 size;
    u32 cap;
    ~Vec8() {
        if (cap) {
            for (u32 i = 0; i < size; i++) p[i].~E8();
            __dla__FPv_thunk(p, cap << 3);
        }
    }
};
struct Vec16 {
    void* p;
    u32 x;
    u32 n;
    ~Vec16() {
        if (n) __dla__FPv_thunk(p, n << 4);
    }
};
struct Q { char pad[0xC]; u32 fC; u32 f10; };
class Root { public: virtual void r0(); };
class SQRefCounted : public Root {
public:
    u32 f4;
    Q* f8;
    virtual ~SQRefCounted() {
        if (f8) {
            f8->fC = 0x01000001;
            f8->f10 = 0;
        }
    }
};
class SQCollectable : public SQRefCounted {
public:
    char fC[8];
    char* f14;
    virtual ~SQCollectable() {}
};
class SQGenerator : public SQCollectable {
public:
    E8 m18;
    Vec8 m20;
    Vec8 m2C;
    char f38[0x34];
    Vec16 m6C;
    virtual ~SQGenerator();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
SQGenerator::~SQGenerator() {
    if (!(f4 & 0x80000000)) func_00149EA0(f14 + 0x3C, this);
}
