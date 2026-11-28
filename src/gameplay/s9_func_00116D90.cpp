#include "common.h"
class UnkVirt_00116D90 { public: virtual void v0(); virtual void v1(); s32 cnt; };
struct S { u32 flags; UnkVirt_00116D90* o; };
extern "C" void func_001576B0(void* a, S* s);
extern "C" void func_00116D90(void* a, f32 f) {
    S s;
    s.flags = 0x05000004;
    s.o = 0;
    *(f32*)&s.o = f;
    func_001576B0(a, &s);
    if (s.flags & 0x08000000) {
        if (--s.o->cnt == 0) s.o->v1();
    }
}
