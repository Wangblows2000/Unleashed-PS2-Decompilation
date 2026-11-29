#include "common.h"
struct T { char pad[4]; void* f4; };
extern "C" void* func_000E62E0(void*, s32);
extern "C" void func_000F6200(void*);
extern "C" s32 func_000E67B0(void*);
extern "C" void func_000F6280(void*);
extern "C" void* func_000E59B0();
extern "C" void func_000D3120(void*, s32);
extern "C" void func_000F6260(void*);
extern "C" void func_000EFC00(T* self) {
    if (func_000E62E0(self->f4, 0)) func_000F6200(func_000E62E0(self->f4, 0));
    bool flag = false;
    if (func_000E62E0(self->f4, 0)) {
        if (func_000E67B0(func_000E62E0(self->f4, 0))) {
            flag = true;
            func_000F6280(func_000E62E0(self->f4, 0));
        }
    }
    func_000D3120(func_000E59B0(), 0xB);
    if (flag) func_000F6260(func_000E62E0(self->f4, 0));
}
