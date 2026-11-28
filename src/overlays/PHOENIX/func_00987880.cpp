#include "common.h"
struct O { u8 unk0[0x520]; u8 unk520[0x534]; f32 unkA54; f32 unkA58; f32 unkA5C; u8 padA60[0xA6C - 0xA60]; s32 unkA6C; };
extern "C" s32 func_00322280(void*);
extern "C" f32 func_00322830(void*);
extern "C" f32 func_003228E0(void*, void*, f32, f32);
extern "C" void func_00322870(void*, f32);
extern "C" void func_00987880(O* s, s32 idx) {
    if (idx != s->unkA6C) {
        s->unkA6C = idx;
        void* q = ((void**)((u8*)s + 0xA18))[idx];
        if (func_00322280(q)) {
            s->unkA5C = func_00322830(q);
            s->unkA54 = func_003228E0(q, s->unk520, 100.0f, 1.0f);
            func_00322870(q, s->unkA54);
            s->unkA58 = s->unkA5C;
        }
    }
}
