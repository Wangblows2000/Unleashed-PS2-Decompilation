#include "common.h"
struct T { char pad[0x270]; f32 f270; f32 f274; };
struct S { char pad[0x55C]; s32 f55C; char pad2[0x5A8 - 0x560]; void* p5A8; char pad3[0x648 - 0x5AC]; f32 f648; char pad4[0x694 - 0x64C]; T* p694; };
extern "C" s32 D_0087393C;
extern "C" void func_004CB8B0(void*, int, f32);
extern "C" int func_004773A0(S* s) {
    s->f55C = 3;
    f32 v = s->p694->f270;
    s->f648 = v;
    func_004CB8B0(s->p5A8, 9, v);
    if (D_0087393C) s->f648 = s->p694->f274;
    return 0;
}
