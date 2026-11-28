#include "common.h"
struct M;
struct G { u8 unk0[0x6F8]; M* unk6F8; };
struct V2 { f32 x; f32 y; };
struct O { u8 unk0[8]; s32 unk8; };
extern G* D_00872CE8;
extern "C" void func_00298E00(M*, s32, V2);
extern "C" void func_00298C50(M*, s32, s32);
extern "C" void func_00992BD0(O* s, f32 d) {
    if (s->unk8 != -1) {
        M* m = D_00872CE8->unk6F8;
        if (m) {
            V2 v;
            v.x = d; v.y = 0.0f;
            func_00298E00(m, s->unk8, v);
            func_00298C50(m, s->unk8, 0);
        }
        s->unk8 = -1;
    }
}
