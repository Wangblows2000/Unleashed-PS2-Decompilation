#include "common.h"
class UnkVirt_A { public: char pad[0x10]; virtual ~UnkVirt_A(); };
class UnkVirt_B { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f); };
struct S { char pad[0x10]; UnkVirt_A* a; int st; };
extern "C" UnkVirt_B* func_000E5920();
extern "C" void func_000E5460(void* p);
extern "C" void func_0040DFD0(S* self) {
    if (self->a) {
        delete self->a;
        self->a = 0;
    }
    if (self->st != 2) self->st = 2;
    func_000E5920()->v3(1.0f);
    func_000E5460(func_000E5920());
}
