#include "common.h"
struct T { u8 p0[4]; u16 unk4; u8 p1[0xE74 - 6]; void* unkE74; u8 p2[0xC]; s32 unkE84; };
extern "C" void func_009898D0(void* a, s32 b);
extern "C" void func_00998860(T* s) {
    func_009898D0(s->unkE74, s->unkE84);
    s->unk4 |= 1;
}
