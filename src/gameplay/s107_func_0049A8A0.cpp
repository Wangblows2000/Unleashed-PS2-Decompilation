#include "common.h"
class UnkVirt_0049A8A0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    char pad[0x1C];
};
struct P14 { char pad[0x14]; s32 f14; };
extern "C" void func_001C57E0(void* a, void* b, void* c, void* d);
extern "C" void func_0015F430(void* a, s32 b, void* c);
extern "C" void func_0015F4C0(void* a, void* b);
extern "C" void func_0028FB40(void* a, s32 b, s32 c);
extern "C" void func_0049A970(void* a, void* b, void* c);
extern "C" void func_0049A8A0(void* a0, UnkVirt_0049A8A0* a1, P14* a2, void* a3, P14* t0, void* t1, void* t2) {
    func_001C57E0(a0, a1, a2, a3);
    a1->v21();
    func_0015F430(a1, a2->f14, a3);
    if (t2) func_0015F4C0(a1, t2);
    if (t0) func_0028FB40((char*)a1 + 0x20, t0->f14, 0);
    func_0049A970(a0, a1, t1);
}
