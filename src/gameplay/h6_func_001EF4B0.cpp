#include "common.h"
class H6G {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual s32 v7();
};
extern H6G* D_00872CAC;
extern "C" void func_001FA4A0(void* self, s32 v);
extern "C" void func_001F9E60(void* self);
extern "C" void* func_001EF4B0(u8* self) {
    s32 v = D_00872CAC->v7();
    func_001FA4A0(self + 0xC0, v);
    func_001F9E60(self + 0xC0);
    return self + 0xC0;
}
