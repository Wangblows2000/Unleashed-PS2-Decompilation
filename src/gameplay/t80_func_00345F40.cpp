#include "common.h"
struct E345F40 { char pad[0x18]; f32 f18; f32 f1C; char pad20[0x48 - 0x20]; s32 key; char pad4C[4]; };
struct S345F40 {
    char pad[0xB8]; u32 n; E345F40* data;
    u32 size() { return n; }
    E345F40*& d() { return data; }
    E345F40& at(u32 i) { return d()[i]; }
};
extern "C" void func_00345F40(S345F40* s, s32 key, f32* a, f32* b) {
    for (u32 i = 0; i < s->size(); i++) {
        if (key == s->at(i).key) {
            *a = s->at(i).f18;
            *b = s->at(i).f1C;
            return;
        }
    }
}
