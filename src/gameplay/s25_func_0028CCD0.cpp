#include "common.h"
extern "C" void* func_0027F570();
extern "C" void func_0027F5D0(void* p);
extern "C" void func_00286560(void* p, s32 f);
class UnkVirt_0028CCD0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(void* p, s32 n); virtual void v7(); virtual void v8(); virtual void v9(void* p, s32 n); };
struct S25T { char pad[4]; s32 a; char pad2[4]; char sub[0x24]; s32 b; char data[4]; };
extern "C" void func_0028CCD0(S25T* t) {
    func_0027F5D0(func_0027F570());
    func_00286560(t->sub, 0);
    if (t->a) {
        if (t->b) ((UnkVirt_0028CCD0*)func_0027F570())->v6(t->data, 3);
        else ((UnkVirt_0028CCD0*)func_0027F570())->v9(t->data, 3);
    }
}
