#include "common.h"
class D { public: char pad[0x10]; virtual ~D(); };
class R { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct O { char p[0x3C]; D* d; s32 st; };
extern "C" R* func_000E5920(...);
extern "C" void func_000E5460(void*);
extern "C" void func_00216120(O* o) {
    if (o->d) { delete o->d;
    o->d = 0; }
    if (o->st != 4) o->st = 4;
    func_000E5920()->v3(1.0f);
    func_000E5460(func_000E5920());
}
