#include "common.h"
struct E002C50D0 { char pad[0x3C]; };
struct S002C50D0 { char pad[0x28]; E002C50D0 e[0x30]; };
extern "C" void func_002C56D0(E002C50D0* e, s32 x);
extern "C" void func_002C50D0(S002C50D0* s, s32 i, s32 x) {
    if (i < 0 || i >= 0x30) return;
    func_002C56D0(&s->e[i], x);
}
