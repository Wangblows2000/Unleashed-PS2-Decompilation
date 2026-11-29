#include "common.h"
extern "C" void func_000D6BF0(void*);
inline void operator delete(void* p) { func_000D6BF0(p); }
struct CB {
    long use; long weak;
    virtual ~CB(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC { CB* pi; ~SC() { if (pi) pi->release(); } };
struct SPt { void* px; SC pn; };
struct Inner { u32 unk0; SPt a; SPt b; };
struct Outer { Inner* p; ~Outer() { delete p; } };
extern "C" int func_002E4220(s32 o) {
    if (o) { Outer* q = (Outer*)o; delete q; }
    return 0;
}
