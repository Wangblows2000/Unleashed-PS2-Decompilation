#include "common.h"
class UnkVirt_0040DAF0 { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
extern "C" void* func_000E62E0(void*, int);
extern "C" void func_000F6200(void*);
extern "C" int func_000E67B0(void*);
extern "C" void func_000F6280(void*);
extern "C" void* func_000E59B0();
extern "C" void func_000D3120(void*, int);
extern "C" void func_000F6260(void*);
extern "C" void func_000DED30();
extern "C" void func_0040DAF0(char* self) {
    if (func_000E62E0(*(void**)(self + 0x38), 0)) func_000F6200(func_000E62E0(*(void**)(self + 0x38), 0));
    u8 s = 0;
    if (func_000E62E0(*(void**)(self + 0x38), 0)) {
        if (func_000E67B0(func_000E62E0(*(void**)(self + 0x38), 0))) {
            s = 1;
            func_000F6280(func_000E62E0(*(void**)(self + 0x38), 0));
        }
    }
    func_000D3120(func_000E59B0(), 0xB);
    if (s) func_000F6260(func_000E62E0(*(void**)(self + 0x38), 0));
    UnkVirt_0040DAF0* b = *(UnkVirt_0040DAF0**)(self + 0x3C);
    if (b) b->v1();
    func_000DED30();
}
