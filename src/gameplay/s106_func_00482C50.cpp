#include "common.h"
extern "C" void* func_000E62E0(void*, int);
extern "C" void func_000F6200(void*);
extern "C" int func_000E67B0(void*);
extern "C" void func_000F6280(void*);
extern "C" void* func_000E59B0();
extern "C" void func_000D3120(void*, int);
extern "C" void func_000F6260(void*);
extern "C" void func_000DED30();
class W { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
struct O { char pad[0x38]; void* f38; W* f3c; };
extern "C" void func_00482C50(O* self) {
    if (func_000E62E0(self->f38, 0)) func_000F6200(func_000E62E0(self->f38, 0));
    bool s = false;
    if (func_000E62E0(self->f38, 0)) {
        if (func_000E67B0(func_000E62E0(self->f38, 0))) {
            s = true;
            func_000F6280(func_000E62E0(self->f38, 0));
        }
    }
    func_000D3120(func_000E59B0(), 0xB);
    if (s) func_000F6260(func_000E62E0(self->f38, 0));
    if (self->f3c) self->f3c->v1();
    func_000DED30();
}
