#include "common.h"
struct T { u8 p0[0x510]; u8 unk510[0x9D0 - 0x510]; u8 unk9D0[0xE70 - 0x9D0]; void* unkE70; u8 p1[0xC]; u8 unkE80[4]; };
extern "C" u32 D_00872B30;
extern "C" char D_0099A3D0[];
extern "C" void func_003FA650(void* a, s32 b, s32 c, s32 d, s32 e, void* f, void* g, void* h, const char* i, void* j);
extern "C" void func_0098B140(T* s, s32 b, s32 c, s32 d, s32 e) {
    func_003FA650(s->unkE70, b, c, d, e, s->unkE80, s->unk9D0, &D_00872B30, D_0099A3D0, s->unk510);
}
