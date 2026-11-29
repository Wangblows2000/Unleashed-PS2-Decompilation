#include "common.h"
extern "C" void func_006B16B8(void*);
extern "C" void func_006B1E90(void*, s32);
struct E0031D120 { void* p; char pad[0x20]; };
struct S0031D120 { char pad[0x28]; E0031D120 e[1]; };
extern "C" void func_0031D120(S0031D120* self, s32 i) {
    void* p = self->e[i].p;
    func_006B16B8(p);
    func_006B1E90(p, 0);
}
