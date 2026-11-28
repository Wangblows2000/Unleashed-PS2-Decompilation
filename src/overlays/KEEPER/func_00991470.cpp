#include "common.h"
struct M;
struct V2 { f32 x; f32 y; };
struct O { u8 unk0[0xCE8]; s32 unkCE8; s32 unkCEC; M* unkCF0; s32 unkCF4; u8 pad[0x11F4 - 0xCF8]; s32 unk11F4; u8 pad2[0x123C - 0x11F8]; s32 unk123C; s32 unk1240; };
extern "C" void func_009852C0(O*);
extern "C" s32 func_00298870(M*, s32);
extern "C" void func_00298E00(M*, s32, V2);
extern "C" void func_00298C50(M*, s32, s32);
extern "C" void func_00278B10(O*, f32, f32, f32);
extern "C" s32 func_00991470(O* s) {
    s->unk123C = 0;
    s->unk11F4 = 1;
    if (s->unk1240) s->unk1240 = 0;
    V2 v;
    v.y = 0.0f; v.x = 0.0f;
    func_009852C0(s);
    if (s->unkCE8 == 0xFFE) {
        s->unkCEC = s->unkCE8;
        s->unkCE8 = 0;
    }
    s->unkCF4 = func_00298870(s->unkCF0, 5);
    func_00298E00(s->unkCF0, s->unkCF4, v);
    func_00298C50(s->unkCF0, s->unkCF4, 1);
    func_00278B10(s, 2.5f, 2.5f, 2.5f);
    return 1;
}
