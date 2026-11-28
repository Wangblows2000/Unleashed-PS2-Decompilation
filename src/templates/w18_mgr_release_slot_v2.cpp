// Family template: if (this->unk@N0@ != -1) { m = D_@A0@->unk@N1@; if (m) { func_@A1@(m, this->unk@N0@, {30.0f, 0.0f});
// func_@A2@(m, this->unk@N0@, 0); } this->unk@N0@ = -1; }  (release a slot held in a manager, $gp global). TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct M_@SELF@;
struct G_@SELF@ { u8 unk0[@N1@]; M_@SELF@* unkM; };
struct V2_@SELF@ { f32 x; f32 y; };
struct O_@SELF@ { u8 unk0[@N0@]; s32 unkS; };
extern G_@SELF@* D_@A0@;
extern "C" void func_@A1@(M_@SELF@*, s32, V2_@SELF@);
extern "C" void func_@A2@(M_@SELF@*, s32, s32);
extern "C" void func_@SELF@(O_@SELF@* s) {
    if (s->unkS != -1) {
        M_@SELF@* m = D_@A0@->unkM;
        if (m) {
            V2_@SELF@ v;
            v.x = 30.0f; v.y = 0.0f;
            func_@A1@(m, s->unkS, v);
            func_@A2@(m, s->unkS, 0);
        }
        s->unkS = -1;
    }
}
