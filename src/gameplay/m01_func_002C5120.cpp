#include "common.h"
struct E002C5120 { char pad[0x3C]; };
struct S002C5120 { char pad[0x28]; E002C5120 e[0x30]; };
extern "C" void func_002C5700(E002C5120* e, s32 x);
extern "C" void func_002C5120(S002C5120* s, s32 i, s32 x) {
    if (i < 0 || i >= 0x30) return;
    func_002C5700(&s->e[i], x);
}
