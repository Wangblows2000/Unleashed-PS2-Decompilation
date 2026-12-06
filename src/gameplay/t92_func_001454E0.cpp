#include "common.h"
extern "C" void func_00149EA0(void* a, void* b);
extern "C" void __dla__FPv_thunk(void* p, u32 n);
extern "C" void func_000D6BF0(void* p);
class RC { public: virtual void v0(); virtual void v1(); s32 rc; };
struct Entry {
    u32 flags;
    RC* p;
    ~Entry() {
        if (flags & 0x08000000) {
            if (--p->rc == 0) p->v1();
        }
    }
};
struct Vec {
    Entry* data;
    u32 count;
    u32 cap;
    ~Vec() {
        if (cap) {
            for (u32 i = 0; i < count; i++) data[i].~Entry();
            __dla__FPv_thunk(data, cap * 8);
        }
    }
};
struct Obj8 { char pad[0xC]; u32 fC; u32 f10; };
class C_0084B1E0 {
public:
    virtual ~C_0084B1E0() {
        if (f8) {
            f8->fC = 0x1000001;
            f8->f10 = 0;
        }
    }
    u32 f4;
    Obj8* f8;
};
class SQCollectable : public C_0084B1E0 {
public:
    virtual ~SQCollectable() {}
};
class C_0084B190 : public SQCollectable {
public:
    char padC[0x14 - 0xC];
    char* f14;
    Vec v;
    static void operator delete(void* p) { func_000D6BF0(p); }
    virtual ~C_0084B190();
};
C_0084B190::~C_0084B190() {
    if (!(f4 & 0x80000000)) func_00149EA0(f14 + 0x3C, this);
}
