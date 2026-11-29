#include "common.h"
struct E002C5080 { char pad[0x3C]; };
struct S002C5080 { char pad[0x28]; E002C5080 e[0x30]; };
extern "C" void func_002C5670(E002C5080* e, s32 x);
extern "C" void func_002C5080(S002C5080* s, s32 i, s32 x) {
    if (i < 0 || i >= 0x30) return;
    func_002C5670(&s->e[i], x);
}
