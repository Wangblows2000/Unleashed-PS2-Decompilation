#include "common.h"
extern "C" void* func_000E62E0(void* a, int b);
extern "C" void func_000F6200(void* a);
extern "C" int func_000E67B0(void* a);
extern "C" void func_000F6280(void* a);
extern "C" void* func_000E59B0();
extern "C" void func_000D3120(void* a, int b);
extern "C" void func_000F6260(void* a);
extern "C" void func_000DED30();
class UnkVirt_000E66C0 { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
extern "C" void func_000E66C0(char* self) {
    if (func_000E62E0(*(void**)(self + 4), 0)) {
        func_000F6200(func_000E62E0(*(void**)(self + 4), 0));
    }
    bool s = 0;
    if (func_000E62E0(*(void**)(self + 4), 0)) {
        if (func_000E67B0(func_000E62E0(*(void**)(self + 4), 0))) {
            s = 1;
            func_000F6280(func_000E62E0(*(void**)(self + 4), 0));
        }
    }
    func_000D3120(func_000E59B0(), 0xB);
    if (s) {
        func_000F6260(func_000E62E0(*(void**)(self + 4), 0));
    }
    UnkVirt_000E66C0* o = *(UnkVirt_000E66C0**)(self + 8);
    if (o) o->v1();
    func_000DED30();
}
