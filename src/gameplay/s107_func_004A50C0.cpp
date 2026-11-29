#include "common.h"
class UnkVirt_004A50C0 { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
struct S { char p0[4]; void* p4; UnkVirt_004A50C0* p8; };
extern "C" void* func_000E62E0(void* a, s32 b);
extern "C" void func_000F6200(void* a);
extern "C" s32 func_000E67B0(void* a);
extern "C" void func_000F6280(void* a);
extern "C" void* func_000E59B0();
extern "C" void func_000D3120(void* a, s32 b);
extern "C" void func_000F6260(void* a);
extern "C" void func_004A50C0(S* self) {
    if (func_000E62E0(self->p4, 0)) func_000F6200(func_000E62E0(self->p4, 0));
    bool flag = false;
    if (func_000E62E0(self->p4, 0)) {
        if (func_000E67B0(func_000E62E0(self->p4, 0))) {
            flag = true;
            func_000F6280(func_000E62E0(self->p4, 0));
        }
    }
    func_000D3120(func_000E59B0(), 0xB);
    if (flag) func_000F6260(func_000E62E0(self->p4, 0));
    if (self->p8) self->p8->v1();
}
