#include "common.h"
extern "C" void* func_00480640(void*);
extern "C" void* func_001F7D20(void*);
extern "C" void* func_000FDA10(void*, int);
struct A { char b[0x20]; };
struct B { char b[0x18]; };
struct Cc { char b[0x28]; };
struct D { char b[0x10]; };
struct O { char pad[0x1A0]; A a; B b; Cc c; D d; };
extern "C" void func_003D7B70(A*, int, int);
extern "C" void func_000DA540(B*, A*, void*);
extern "C" void func_003D7F10(Cc*, A*, int);
extern "C" void func_003D8080(Cc*, int, int);
extern "C" void func_003D85F0(D*, int);
extern "C" void func_003D8630(D*, A*);
extern "C" void func_0047FD20(O* self) {
    void* h = func_001F7D20(func_00480640(self));
    void* t = func_000FDA10(func_000FDA10(h, 0), 0);
    func_003D7B70(&self->a, *(int*)((char*)t + 0x14), 1);
    func_000DA540(&self->b, &self->a, func_000FDA10(h, 1));
    func_003D7F10(&self->c, &self->a, 1);
    void* u = func_000FDA10(func_000FDA10(h, 2), 0);
    func_003D8080(&self->c, 0, *(int*)((char*)u + 0x14));
    void* w = func_000FDA10(func_000FDA10(h, 2), 1);
    func_003D85F0(&self->d, *(int*)((char*)w + 0x14));
    func_003D8630(&self->d, &self->a);
}
