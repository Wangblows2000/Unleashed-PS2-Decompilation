#include "common.h"
struct Q { f32 a; s32 b; Q() { *(s32*)&a = 0; b = 0; } };
struct T { u8 p0[0x520]; u8 unk520[0x59C - 0x520]; u8 unk59C[0x6A8 - 0x59C]; s32 unk6A8; u8 p1[0x720 - 0x6AC]; void* unk720; };
extern "C" void func_00161D50(void* a, Q* q);
extern "C" void func_00388EA0(void* a, void* b);
extern "C" void func_00992230(T* s, f32 v) {
    if (s->unk6A8) {
        Q q;
        q.a = v;
        func_00161D50(s->unk59C, &q);
        if (s->unk720) func_00388EA0(s->unk720, s->unk520);
    }
}
