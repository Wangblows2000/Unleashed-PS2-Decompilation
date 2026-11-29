#include "common.h"
struct E002C5000 { char pad[0x10]; s32 a; s32 b; char pad2[0x3C - 0x18]; };
struct S002C5000 { char pad[0x28]; E002C5000 e[0x30]; };
extern "C" void func_002C5620(E002C5000* e);
extern "C" void func_002C5000(S002C5000* s, s32 i, s32 a, s32 b) {
    if (i < 0 || i >= 0x30) return;
    E002C5000* e = &s->e[i];
    if (a != -1 && e->a != a) return;
    if (b != -1 && e->b != b) return;
    func_002C5620(e);
}
