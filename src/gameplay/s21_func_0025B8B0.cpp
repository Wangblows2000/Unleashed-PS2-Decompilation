#include "common.h"
class UnkVirt_0025B8B0 { public: char pad[0x10]; virtual ~UnkVirt_0025B8B0(); };
class UnkVirtB_0025B8B0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f); };
extern "C" UnkVirtB_0025B8B0* func_000E5920();
extern "C" void func_000E5460(void* p);
struct S25B8B0 { char pad[8]; UnkVirt_0025B8B0* f8; char p1[0x10]; s32 f1c; };
extern "C" void func_0025B8B0(S25B8B0* s) {
    if (s->f8) {
        delete s->f8;
        s->f8 = 0;
    }
    if (s->f1c != 6) s->f1c = 6;
    func_000E5920()->v3(1.0f);
    func_000E5460(func_000E5920());
}
